// Contoh Referensi Bacaan: Plugin Penyedia API (Gaya PlaceholderAPI)
// Compile:
//   g++ -std=c++17 -O2 -Wall -Wextra -fPIC -shared \
//       -Isdk/include -Iexamples/plugin_api_demo/include \
//       examples/plugin_api_demo/DemoPlaceholderProvider.cpp \
//       -o DemoPlaceholderProvider.so

#include "mantle/MantleAPI.hpp"
#include "DemoPlaceholderAPI.h"

#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>

namespace {

struct ExpansionEntry {
    std::string authorPlugin;
    DemoPlaceholderResolveFn resolver = nullptr;
    void* userData = nullptr;
};

mantle::sdk::Server g_server;
mantle::sdk::ScopedService<DemoPlaceholderApiV1> g_publishedApi;
std::mutex g_expMutex;
std::unordered_map<std::string, ExpansionEntry> g_expansions;

bool implRegisterExpansion(const char* identifier, const char* authorPlugin,
                           DemoPlaceholderResolveFn resolver, void* userData) {
    if (!identifier || !identifier[0] || !resolver) return false;
    std::lock_guard<std::mutex> lock(g_expMutex);
    g_expansions[identifier] = {authorPlugin ? authorPlugin : "unknown", resolver, userData};
    return true;
}

bool implUnregisterExpansion(const char* identifier) {
    if (!identifier || !identifier[0]) return false;
    std::lock_guard<std::mutex> lock(g_expMutex);
    return g_expansions.erase(identifier) > 0;
}

size_t implParse(const char* playerName, const char* text, char* outBuf, size_t bufSize) {
    if (!text || !outBuf || bufSize == 0) return 0;
    std::string input(text);
    std::string result;
    result.reserve(input.size() + 32);

    size_t i = 0;
    while (i < input.size()) {
        if (input[i] == '%') {
            const size_t closePos = input.find('%', i + 1);
            if (closePos != std::string::npos && closePos > i + 1) {
                const std::string token = input.substr(i + 1, closePos - i - 1);
                const size_t sep = token.find('_');
                const std::string ident = (sep == std::string::npos) ? token : token.substr(0, sep);
                const std::string params = (sep == std::string::npos) ? "" : token.substr(sep + 1);

                ExpansionEntry entry{};
                bool found = false;
                {
                    std::lock_guard<std::mutex> lock(g_expMutex);
                    auto it = g_expansions.find(ident);
                    if (it != g_expansions.end()) {
                        entry = it->second;
                        found = true;
                    }
                }
                if (found && entry.resolver) {
                    char resolved[256] = {};
                    if (entry.resolver(playerName ? playerName : "", params.c_str(), resolved, sizeof(resolved), entry.userData)) {
                        result += resolved;
                        i = closePos + 1;
                        continue;
                    }
                }
            }
        }
        result.push_back(input[i]);
        ++i;
    }

    // Broadcast Custom Event agar plugin lain bisa memantau/memodifikasi hasil parse
    DemoPlaceholderParseEvent ev{};
    ev.structSize = sizeof(ev);
    ev.playerName = playerName ? playerName : "";
    ev.inputText = text;
    std::snprintf(ev.resultText, sizeof(ev.resultText), "%s", result.c_str());
    g_server.events().fireCustomEvent(DEMO_PLACEHOLDER_EVENT_PARSE, ev);

    std::snprintf(outBuf, bufSize, "%s", ev.resultText);
    return std::strlen(outBuf);
}

const DemoPlaceholderApiV1 kDemoPlaceholderApi{
    sizeof(DemoPlaceholderApiV1),
    implRegisterExpansion,
    implUnregisterExpansion,
    implParse
};

} // namespace

extern "C" {

const MantlePluginInfo* Mantle_GetInfo(void) {
    static const MantlePluginInfo info{
        "DemoPlaceholderProvider",
        "1.0.0",
        "MantleBDS",
        "Contoh plugin penyedia PlaceholderAPI menggunakan ServiceRegistry MantleBDS",
        nullptr, 0,
        nullptr, 0,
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

    g_server.events().registerCustomEvent(DEMO_PLACEHOLDER_EVENT_PARSE);

    // Daftarkan API kita ke ServiceRegistry dengan validasi structSize & ownership otomatis
    const bool ok = g_publishedApi.publish(
        g_server.services(),
        DEMO_PLACEHOLDER_SERVICE_NAME,
        DEMO_PLACEHOLDER_API_VERSION,
        &kDemoPlaceholderApi,
        MANTLE_SERVICE_NORMAL,
        DEMO_PLACEHOLDER_API_VERSION,
        "Placeholder parser & expansion registry");

    if (!ok) {
        g_server.logger().error("DemoPlaceholderProvider", "Gagal mendaftarkan DemoPlaceholderAPI!");
        return false;
    }

    g_server.logger().info("DemoPlaceholderProvider", "DemoPlaceholderAPI v1 siap digunakan plugin lain.");
    return true;
}

void Mantle_OnUnload(const MantleServerContext* /*ctx*/) {
    // Otomatis memanggil unregisterService & memicu MANTLE_SERVICE_UNREGISTERED ke semua konsumen!
    g_publishedApi.reset();
    std::lock_guard<std::mutex> lock(g_expMutex);
    g_expansions.clear();
}

} // extern "C"
