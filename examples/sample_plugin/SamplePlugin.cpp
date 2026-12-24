// Contoh referensi plugin eksternal MantleAPI v1 (Modular Native SDK).
// HANYA untuk bacaan developer — tidak masuk build produksi atau paket rilis dist/.
#include "mantle/MantleAPI.hpp"

#include <cstdio>
#include <cstring>

namespace {

mantle::sdk::Server g_server;
mantle::sdk::ScopedListener g_tickListener;
mantle::sdk::ScopedListener g_chatListener;
uint64_t g_observedTicks = 0;

void onTick(const MantleTickEvent* ev, void* /*userData*/) {
    if (!ev) return;
    g_observedTicks = ev->tickCount;
    if (ev->tickCount == 100 && g_server.worlds()->isNativeChunkQueryAvailable()) {
        bool spawnReady = g_server.worlds()->areChunksLoaded("overworld", -1, -1, 1, 1);
        g_server.logger().info("SamplePlugin",
                               spawnReady ? "Spawn 3x3 chunks loaded!" : "Spawn 3x3 chunks belum loaded.");
    }
}

void onChat(MantleChatEvent* ev, void* /*userData*/) {
    if (!ev || !ev->senderName || !ev->message) return;
    if (g_server.permissions().hasPermission(ev->senderName, "sample.chat.vip")) {
        const std::string formatted = std::string("§6[VIP] §f") + ev->message;
        if (ev->setMessage) {
            ev->setMessage(ev, formatted.c_str());
        }
    }
}

void onSampleCmd(const MantleNativeCmdContext* cmdCtx, void* /*userData*/) {
    if (!cmdCtx) return;
    MantleStatsSnapshot st{};
    g_server.diagnostics()->getStats(&st);

    char msg[192];
    std::snprintf(msg, sizeof(msg), "§a[SamplePlugin] TPS: %.2f | MSPT: %.2f ms | Ticks: %llu",
                  st.tps, st.averageMspt, static_cast<unsigned long long>(g_observedTicks));

    if (cmdCtx->isConsole) {
        g_server.logger().info("SamplePlugin", msg);
    } else {
        g_server.players().sendMessage(cmdCtx->senderName, msg);
    }
}

} // namespace

extern "C" {

const MantlePluginInfo* Mantle_GetInfo(void) {
    static const char* kSoftDeps[] = {"MantlePerms"};
    static const MantlePluginInfo info{
        "SamplePlugin",
        "1.0.0",
        "MantleBDS Team",
        "Contoh plugin Modular MantleAPI v1 (khusus referensi bacaan)",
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

    // 1. Daftarkan node permission dengan default bawaan (bekerja walau tanpa plugin permission!)
    g_server.permissions().registerPermission("sample.use", "Gunakan perintah /sample", MANTLE_PERM_DEFAULT_TRUE);
    g_server.permissions().registerPermission("sample.chat.vip", "Prefix chat VIP", MANTLE_PERM_DEFAULT_OP);

    // 2. Daftarkan native command + kaitkan permission node
    if (g_server.commands().isNativeBridgeAvailable()) {
        g_server.commands().registerNative("sample", "Cek status MantleBDS", MANTLE_CMD_PERM_ANY, "smp");
        g_server.commands().raw()->registerOverload("sample", nullptr, 0, onSampleCmd, nullptr);
        g_server.commands().setNativePermission("sample", "sample.use", "§cKamu butuh izin sample.use!");
    }

    // 3. Daftarkan event listener dengan RAII ScopedListener & prioritas event
    g_tickListener = g_server.events().onTick(onTick);
    g_chatListener = g_server.events().onPlayerChat(onChat, MANTLE_PRIORITY_NORMAL, true);

    g_server.logger().info("SamplePlugin", "SamplePlugin v1 aktif dengan MantleAPI v1!");
    return true;
}

void Mantle_OnUnload(const MantleServerContext* /*ctx*/) {
    g_tickListener.reset();
    g_chatListener.reset();
    if (g_server.valid()) {
        g_server.logger().info("SamplePlugin", "SamplePlugin dimatikan dengan bersih.");
    }
}

} // extern "C"
