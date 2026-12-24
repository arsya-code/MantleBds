// Contoh Referensi Bacaan: Plugin Konsumen API (Gaya Chat Plugin + Expansion)
// Compile:
//   g++ -std=c++17 -O2 -Wall -Wextra -fPIC -shared \
//       -Isdk/include -Iexamples/plugin_api_demo/include \
//       examples/plugin_api_demo/DemoChatConsumer.cpp \
//       -o DemoChatConsumer.so

#include "mantle/MantleAPI.hpp"
#include "DemoPlaceholderAPI.h"

#include <cstdio>
#include <cstring>

namespace {

mantle::sdk::Server g_server;
mantle::sdk::ServiceClient<DemoPlaceholderApiV1> g_papi;
mantle::sdk::ScopedListener g_chatListener;
bool g_expansionRegistered = false;

// Ekspansi milik DemoChatConsumer: %server_tps%
bool resolveServerPlaceholder(const char* /*playerName*/, const char* params,
                              char* outBuf, size_t bufSize, void* /*userData*/) {
    if (!params || std::strcmp(params, "tps") != 0) return false;
    MantleStatsSnapshot st{};
    g_server.diagnostics()->getStats(&st);
    std::snprintf(outBuf, bufSize, "%.1f", st.tps);
    return true;
}

void onPlayerChat(MantleChatEvent* ev, void* /*userData*/) {
    if (!ev || !ev->senderName || !ev->message) return;

    // ServiceClient::acquire() memegang ServiceLease yang aman terhadap hot-reload
    if (auto papi = g_papi.acquire()) {
        char formatted[512] = {};
        if (papi->parse(ev->senderName, ev->message, formatted, sizeof(formatted)) > 0) {
            g_server.logger().info("DemoChatConsumer", formatted);
        }
    }
}

} // namespace

extern "C" {

const MantlePluginInfo* Mantle_GetInfo(void) {
    static const char* kSoftDeps[] = {"DemoPlaceholderProvider"};
    static const MantlePluginInfo info{
        "DemoChatConsumer",
        "1.0.0",
        "MantleBDS",
        "Contoh plugin konsumen yang memakai DemoPlaceholderAPI secara opsional (softDepend)",
        nullptr, 0,
        kSoftDeps, 1,
        MANTLE_API_VERSION,
        nullptr,
        nullptr, 0,
        nullptr, 0,
        nullptr,
        nullptr,
        false
    };
    return &info;
}

bool Mantle_OnLoad(const MantleServerContext* ctx) {
    g_server = mantle::sdk::Server(ctx);
    if (!g_server.valid()) return false;

    g_chatListener = g_server.events().onPlayerChat(onPlayerChat);
    return true;
}

void Mantle_OnPostLoad(const MantleServerContext* /*ctx*/) {
    // Bind ServiceClient setelah semua plugin selesai Mantle_OnLoad()
    if (g_papi.bind(g_server.services(), DEMO_PLACEHOLDER_SERVICE_NAME, DEMO_PLACEHOLDER_API_VERSION)) {
        if (auto papi = g_papi.acquire()) {
            g_expansionRegistered = papi->registerExpansion("server", "DemoChatConsumer", resolveServerPlaceholder, nullptr);
            g_server.logger().info("DemoChatConsumer", "Terhubung ke DemoPlaceholderAPI & mendaftarkan %server_tps%.");
        }
    } else {
        g_server.logger().info("DemoChatConsumer", "DemoPlaceholderProvider tidak terpasang; berjalan tanpa placeholder.");
    }
}

void Mantle_OnUnload(const MantleServerContext* /*ctx*/) {
    if (g_expansionRegistered) {
        if (auto papi = g_papi.acquire()) {
            papi->unregisterExpansion("server");
        }
        g_expansionRegistered = false;
    }
    g_papi.reset();
    g_chatListener.reset();
}

} // extern "C"
