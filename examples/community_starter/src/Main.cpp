#include "mantle/MantleAPI.hpp"

#include <string>

namespace {

mantle::sdk::Server g_server;
mantle::sdk::ScopedConfig g_config;
mantle::sdk::ScopedListener g_joinListener;
mantle::sdk::ScopedListener g_breakListener;
mantle::sdk::ScopedCommand g_helloCmd;

} // namespace

extern "C" {

const MantlePluginInfo* Mantle_GetInfo(void) {
    static const MantlePluginInfo info{
        "MantleStarterPlugin",
        "1.0.0",
        "CommunityDev",
        "Official MantleBDS C++17 community plugin starter template",
        nullptr, 0, // depend
        nullptr, 0, // softDepend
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

    // 1. Load & save default JSON config using RAII ScopedConfig
    g_server.plugins().saveDefaultConfig(
        "MantleStarterPlugin", "config.json",
        "{\n  \"welcomeMessage\": \"<green>Selamat datang di server MantleBDS!</green>\"\n}\n");
    g_config = g_server.plugins().openConfig("MantleStarterPlugin", "config.json");

    // 2. Runtime capability check for graceful degradation
    const bool hasNativeUi = g_server.hasCapability(MANTLE_CAP_NATIVE_UI_PACKETS);
    const bool hasTls = g_server.hasCapability("tls_openssl");
    g_server.logger().info("MantleStarterPlugin",
                           std::string("Loaded! NativeUI=") + (hasNativeUi ? "ON" : "FALLBACK") +
                           " | TLS(OpenSSL)=" + (hasTls ? "ON" : "OFF"));

    // 3. Register C++17 lambda events (auto-unregistered on unload via ScopedListener)
    g_joinListener = g_server.events().onPlayerJoin([](const MantlePlayerJoinEvent* ev) {
        if (!ev || !ev->playerName) return;
        const std::string raw = g_config.getString("welcomeMessage", "<green>Welcome!</green>");
        const std::string formatted = g_server.text().format(raw);
        g_server.players().sendMessage(ev->playerName, formatted);
    });

    g_breakListener = g_server.events().onBlockBreak([](MantleBlockEvent* ev) {
        if (!ev || !ev->blockId) return;
        // Example protection check
        if (std::string(ev->blockId) == "minecraft:bedrock") {
            ev->cancelled = true;
        }
    }, MANTLE_PRIORITY_HIGH, true);

    // 4. Register native slash command using fluent CommandBuilder
    mantle::sdk::CommandBuilder builder("starter", "Contoh perintah starter plugin");
    builder.permission("starter.use", "Kamu tidak punya izin starter.use")
           .executes([](const mantle::sdk::CommandContext& c) {
               c.reply("§aMantleStarterPlugin aktif pada MantleBDS v" + std::string(g_server.mantleVersion()));
           });
    g_helloCmd = builder.registerTo(g_server);

    return true;
}

void Mantle_OnPostLoad(const MantleServerContext* /*ctx*/) {
    // Safe place to bind optional cross-plugin services via g_server.services()
}

void Mantle_OnUnload(const MantleServerContext* /*ctx*/) {
    g_helloCmd.reset();
    g_breakListener.reset();
    g_joinListener.reset();
    g_config.close();
    g_server = mantle::sdk::Server();
}

} // extern "C"
