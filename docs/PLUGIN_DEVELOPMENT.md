# Panduan Developer Plugin MantleBDS (`MantleAPI v1`)

Panduan lengkap pengembangan plugin native (`.so`) untuk **MantleBDS v1.0.0** (`MantleAPI v1`) — lengkap dengan contoh nyata siap pakai untuk membuat plugin seperti **Server Utility & Home**, **Region & Land Claim**, **Chunk Pre-Generator**, **Shop/Economy**, **Menu UI Native Bedrock**, serta **komunikasi dua arah Addon JS ↔ Plugin C++**.

> Untuk daftar lengkap seluruh struct, flag, dan fungsi C ABI, lihat **[Referensi API (`API_REFERENCE.md`)](API_REFERENCE.md)**.

---

## Daftar Isi
1. [Prasyarat & Struktur Proyek Plugin](#1-prasyarat--struktur-proyek-plugin)
2. [Template Minimal Plugin (`OnLoad` + `OnPostLoad` + `OnUnload`)](#2-template-minimal-plugin-v1)
3. [Cookbook Contoh Penggunaan Nyata](#3-cookbook-contoh-penggunaan-nyata)
   - [A. Service Registry Lintas Plugin](#a-service-registry-lintas-plugin)
   - [B. Home & Utility Pattern (`/sethome`, `/home` + Warmup 3 Detik + Cancel-on-Move, `/heal`, `/day`)](#b-home--utility-pattern-home-warmup--vitals)
   - [C. Event-Based Protection & Permission Provider Pattern](#c-event-based-protection--permission-provider-pattern)
   - [D. Bedrock Native UI Forms (ActionForm & ModalForm)](#d-bedrock-native-ui-forms-actionform--modalform)
   - [E. Shop, Custom Item (Nama + Lore) & Cek Inventory](#e-shop-custom-item--cek-inventory)
   - [F. Anti-Lag Auto-Pause & Background Worker (SQLite/HTTP)](#f-anti-lag-auto-pause--background-worker)
   - [G. Komunikasi Dua Arah Behavior Pack ↔ Plugin C++](#g-komunikasi-dua-arah-behavior-pack--plugin-c)
   - [H. Region CommandPreprocess & Native Pre-Damage](#h-region-commandpreprocess--native-pre-damage)
   - [I. Pre-Generator Chunk State Query (`areChunksLoaded`)](#i-pre-generator-chunk-state-query-arechunksloaded)
   - [J. Fake World Seed, Anti-Dupe, Lifecycle & Icon Forms](#j-fake-world-seed-anti-dupe-lifecycle--icon-forms)
4. [Cara Compile Plugin (Lokal, CMake & Docker GLIBC 2.36)](#4-cara-compile-plugin)
5. [Keamanan, Audit & Troubleshooting](#5-keamanan-audit--troubleshooting)

---

## 1. Prasyarat & Struktur Proyek Plugin

Anda cukup menyalin 1 file header dari repositori MantleBDS (0 dependensi eksternal):
- [`sdk/include/mantle/MantleAPI.h`](../sdk/include/mantle/MantleAPI.h) (Wajib)

```text
my-mantle-plugin/
├── CMakeLists.txt
├── include/
│   └── mantle/
│       └── MantleAPI.h
└── src/
    └── MyPlugin.cpp
```

### Contoh `CMakeLists.txt`
```cmake
cmake_minimum_required(VERSION 3.16)
project(MyPlugin VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(MyPlugin SHARED src/MyPlugin.cpp)
set_target_properties(MyPlugin PROPERTIES PREFIX "") # Hasil: MyPlugin.so
target_include_directories(MyPlugin PRIVATE include)
target_compile_options(MyPlugin PRIVATE -Wall -Wextra -O2 -fPIC)
```

---

## 2. Template Minimal Plugin v1

```cpp
#include "mantle/MantleAPI.h"

namespace {
const MantleServerContext* g_ctx = nullptr;
} // namespace

extern "C" {

const MantlePluginInfo* Mantle_GetInfo(void) {
    static const MantlePluginInfo info{
        "MyPlugin", "1.0.0", "YourName", "Plugin MantleBDS berbasis MantleAPI v6"
    };
    return &info;
}

bool Mantle_OnLoad(const MantleServerContext* ctx) {
    if (!ctx || ctx->apiVersion < 6) return false;
    g_ctx = ctx;

    // 1. Daftarkan command, event listener, dan service milik plugin ini di sini
    ctx->logInfo("MyPlugin", "Loaded!");
    return true;
}

void Mantle_OnPostLoad(const MantleServerContext* ctx) {
    // 2. Dipanggil setelah SELURUH plugin selesai Mantle_OnLoad()
    //    Aman untuk memanggil ctx->getService(...) dari plugin eksternal lain
    (void)ctx;
}

void Mantle_OnUnload(void) {
    if (g_ctx) g_ctx->logInfo("MyPlugin", "Unloaded cleanly.");
}

} // extern "C"
```

---

## 3. Cookbook Contoh Penggunaan Nyata

### A. Membuat & Memakai API Antar-Plugin (Ala LuckPerms / PlaceholderAPI / WorldGuard)

Karena setiap plugin `.so` di MantleBDS dimuat secara terisolasi (`RTLD_LOCAL`), pola standar untuk membuat plugin yang punya API sendiri (seperti **PlaceholderAPI**, **LuckPerms**, atau **WorldGuard** di Paper) adalah **Header-Only C ABI Contract + ServiceRegistry**:

1. **Plugin Penyedia** membagikan 1 file header publik (mis. `DemoPlaceholderAPI.h`) berisi struct vtable C ABI (`structSize` + function pointers) & konstanta nama service.
2. **Plugin Konsumen** cukup `#include "DemoPlaceholderAPI.h"` (sama seperti `compileOnly` di Gradle/Maven Paper, tanpa linking ke `.so` penyedia) lalu memakai `mantle::sdk::ServiceClient<T>`.

> *Contoh Lengkap 2-Plugin Siap Baca:* [`examples/plugin_api_demo/`](../examples/plugin_api_demo/) (`DemoPlaceholderAPI.h`, `DemoPlaceholderProvider.cpp`, `DemoChatConsumer.cpp`).

**Plugin Penyedia (di `Mantle_OnLoad` & `Mantle_OnUnload`):**
```cpp
#include "mantle/MantleAPI.hpp"
#include "DemoPlaceholderAPI.h"

mantle::sdk::ScopedService<DemoPlaceholderApiV1> g_publishedApi;

// Daftarkan di Mantle_OnLoad() — otomatis melacak ownerPlugin & apiStructSize:
g_publishedApi.publish(
    g_server.services(),
    DEMO_PLACEHOLDER_SERVICE_NAME,
    DEMO_PLACEHOLDER_API_VERSION,
    &kDemoPlaceholderApi,
    MANTLE_SERVICE_NORMAL,
    DEMO_PLACEHOLDER_API_VERSION, // minCompatibleVersion
    "Placeholder parser & expansion registry");

// Di Mantle_OnUnload() — otomatis memicu MANTLE_SERVICE_UNREGISTERED ke semua konsumen:
g_publishedApi.reset();
```
*(Jika plugin lupa memanggil `unregisterService`, `PluginLoader::unloadAll()` tetap otomatis membersihkan seluruh service milik plugin tersebut sebelum `dlclose()` demi mencegah dangling pointer / SIGSEGV.)*

**Plugin Konsumen (dengan `softDepend` + `ServiceClient<T>`):**
```cpp
#include "mantle/MantleAPI.hpp"
#include "DemoPlaceholderAPI.h"

mantle::sdk::ServiceClient<DemoPlaceholderApiV1> g_papi;

// Di Mantle_OnPostLoad() — memvalidasi versi & structSize serta otomatis menyimak ServiceEvent:
g_papi.bind(g_server.services(), DEMO_PLACEHOLDER_SERVICE_NAME, DEMO_PLACEHOLDER_API_VERSION);

// Kapan saja saat dibutuhkan (aman: otomatis menjadi nullptr bila penyedia di-unload):
if (auto papi = g_papi.acquire()) {
    char buf[256] = {};
    papi->parse("Steve", "TPS: %server_tps%", buf, sizeof(buf));
}
```

**Custom Event Lintas-Plugin (`TypedCustomEvent`):**
```cpp
// Penyedia menembakkan event kustom:
DemoPlaceholderParseEvent ev{sizeof(ev), "Steve", "%server_tps%", {}};
g_server.events().fireCustomEvent(DEMO_PLACEHOLDER_EVENT_PARSE, ev);

// Konsumen menyimak & membaca payload dengan validasi ukuran otomatis:
g_server.events().onCustomEvent(DEMO_PLACEHOLDER_EVENT_PARSE, [](MantleCustomEvent* raw, void*) {
    if (auto* ev = mantle::sdk::EventManager::extractCustomPayload<DemoPlaceholderParseEvent>(raw)) {
        // Baca atau modifikasi ev->resultText
    }
});
```

---

### B. Home & Utility Pattern (`/home` + Warmup & Vitals)

```cpp
struct PendingTp {
    std::string player;
    std::string dim;
    double x, y, z;
    uint64_t taskId = 0;
};
std::unordered_map<std::string, PendingTp> g_pendingTp; // lindungi dengan std::mutex

// 1. Saat /home dipanggil: jadwalkan teleport 3 detik (60 tick)
void startHomeTeleport(const char* player, const char* dim, double x, double y, double z) {
    g_ctx->sendActionBar(player, "§eJangan bergerak! Teleport dalam 3 detik...");
    auto* req = new PendingTp{player, dim, x, y, z, 0};
    req->taskId = g_ctx->scheduleDelayedTask(60, [](void* ud) {
        auto* r = static_cast<PendingTp*>(ud);
        g_ctx->teleportPlayer(r->player.c_str(), r->dim.c_str(), r->x, r->y, r->z, 0.0f, 0.0f);
        g_ctx->playSound(r->player.c_str(), "mob.endermen.portal", 1.0f, 1.0f);
        g_ctx->sendActionBar(r->player.c_str(), "§aTeleport berhasil!");
        g_pendingTp.erase(r->player);
        delete r;
    }, req);
    g_pendingTp[player] = *req;
}

// 2. Batalkan warmup jika player bergerak (registerPlayerMoveCallback)
void onPlayerMove(MantlePlayerMoveEvent* ev, void*) {
    auto it = g_pendingTp.find(ev->playerName);
    if (it != g_pendingTp.end()) {
        g_ctx->cancelTask(it->second.taskId);
        g_pendingTp.erase(it);
        g_ctx->sendActionBar(ev->playerName, "§cTeleport dibatalkan karena kamu bergerak!");
    }
}

// 3. Perintah /heal & /day (dengan cek permission bawaan):
void cmdHeal(const char* player) {
    if (!g_ctx->permissions->hasPermission(player, "essentials.heal")) {
        g_ctx->players->sendMessage(player, "§cKamu tidak memiliki izin essentials.heal!");
        return;
    }
    g_ctx->players->setHealth(player, 20.0f);
    g_ctx->players->clearEffects(player);
    g_ctx->players->addEffect(player, "saturation", 3, 20, false);
    g_ctx->players->sendMessage(player, "§aDarah & lapar dipulihkan!");
}
void cmdDay() {
    g_ctx->worlds->setTime(1000);
    g_ctx->worlds->setWeather("clear", 600);
}
// Untuk /mute, simpan daftar muted di plugin Anda dan batalkan MantleChatEvent:
void onChatMuteFilter(MantleChatEvent* ev, void*) {
    if (isPlayerMutedInMyPlugin(ev->senderName)) {
        ev->cancelled = true;
        g_ctx->players->sendActionBar(ev->senderName, "§cKamu sedang di-mute.");
    }
}
```

---

### C. Event-Based Protection & Permission Provider Pattern

Core MantleBDS murni *event-based* (tidak menyimpan region di core). Plugin proteksi wilayah mendengarkan event gameplay dan mengecek bypass melalui `ctx->permissions`:

```cpp
// 1. Deteksi klik kanan Golden Shovel untuk seleksi sudut claim:
void onBlockInteract(MantleBlockEvent* ev, void*) {
    if (!ev->itemId || std::strcmp(ev->itemId, "minecraft:golden_shovel") != 0) return;
    g_ctx->worlds->spawnParticle(ev->dimension, "minecraft:villager_happy", ev->x + 0.5, ev->y + 1.2, ev->z + 0.5);
    g_ctx->players->sendActionBar(ev->playerName, "§eSudut claim dipilih!");
}

// 2. Contoh mendaftarkan External Permission Provider (seperti MantlePerms):
MantleTriState myPermCheck(const char* nameOrXuid, const char* xuid, const char* perm, void*) {
    // Kembalikan TRUE/FALSE jika grup/user diatur di database plugin Anda,
    // atau MANTLE_TRISTATE_UNDEFINED agar core fallback ke built-in default (OP/PermDefault).
    return queryMyDatabase(nameOrXuid, xuid, perm);
}
void registerMyPermissionProvider() {
    MantlePermissionProvider prov{};
    prov.providerName = "MantlePerms";
    prov.priority = 100;
    prov.checkPermission = myPermCheck;
    g_ctx->permissions->registerProvider(&prov);
}
```

---

### D. Bedrock Native UI Forms (`ActionForm` & `ModalForm`)

```cpp
// Buka menu server saat player klik kanan Compass:
void onItemUse(MantleItemUseEvent* ev, void*) {
    if (!ev->itemId || std::strcmp(ev->itemId, "minecraft:compass") != 0) return;
    MantleActionFormButton buttons[] = {
        {"§aTeleport Spawn", "textures/items/compass_item"},
        {"§bBuka Shop", "textures/items/emerald"},
        {"§eKelola Claim", nullptr}
    };
    g_ctx->ui->showActionForm(ev->playerName, "§lMenu Server", "Pilih menu di bawah:", buttons, 3,
        [](const char* player, bool cancelled, int32_t sel, const char*, void*) {
            if (cancelled) return;
            if (sel == 0) g_ctx->teleportPlayer(player, "overworld", 0, 64, 0, 0, 0);
        }, nullptr);
}
```

---

### E. Shop, Custom Item & Cek Inventory

```cpp
// Beri item kustom dengan nama & lore:
const char* lore[] = {"§7Klik kanan 2 sudut untuk klaim", "§eSisa Claim Blocks: 500"};
g_ctx->giveCustomItem("Steve", "minecraft:golden_shovel", 1, "§6Golden Claim Shovel", lore, 2);

// Cek seluruh isi tas player (mis. untuk /sell all):
g_ctx->queryPlayerInventory("Steve", [](const char* player, const char* itemsJson, void*) {
    // itemsJson: [{"slot":0,"id":"minecraft:diamond","count":16,"name":""}, ...]
    // Parse JSON, hitung harga jual, lalu hapus item dengan g_ctx->clearItem(...)
}, nullptr);
```

---

### F. Anti-Lag Auto-Pause & Background Worker

Jangan pernah menjalankan query SQLite berat atau HTTP request di dalam `onTick` / event callback! Jalankan di `std::thread`, lalu kembalikan hasilnya ke main thread menggunakan `scheduleMainThreadTask`:

```cpp
std::thread([player = std::string(playerName)]() {
    std::string homeData = querySqliteOffThread(player);
    auto* payload = new std::pair<std::string, std::string>(player, homeData);
    g_ctx->scheduleMainThreadTask([](void* ud) {
        auto* p = static_cast<std::pair<std::string, std::string>*>(ud);
        g_ctx->sendPlayerMessage(p->first.c_str(), p->second.c_str());
        delete p;
    }, payload);
}).detach();
```

---

### G. Komunikasi Dua Arah Behavior Pack ↔ Plugin C++

Jika Anda memiliki Behavior Pack kustom (`@minecraft/server`) dan ingin mengirim data balik ke plugin C++ tanpa mengotori console server:

**Sisi Behavior Pack (`scripts/main.js`):**
```js
import { system } from "@minecraft/server";

// Terima perintah dari Plugin C++ via sendScriptEvent("myplugin:ping", "hello")
system.afterEvents.scriptEventReceive.subscribe((ev) => {
    if (ev.id === "myplugin:ping") {
        // Kirim balasan balik ke Plugin C++ (ditelan otomatis oleh ConsoleInterceptor)
        console.warn(`[MANTLE_PLUGIN_MSG]${JSON.stringify({ ch: "myplugin:pong", d: `ack:${ev.message}` })}`);
    }
});
```

**Sisi Plugin C++ (`Mantle_OnLoad`):**
```cpp
// Daftar listener inbound untuk channel "myplugin:pong" (case-insensitive, atau "*" untuk semua channel)
ctx->registerPluginMessageCallback("myplugin:pong", [](const char* ch, const char* payload, void*) {
    g_ctx->logInfo("MyPlugin", std::string("Pesan dari addon [") + ch + "]: " + payload);
}, nullptr);

// Kirim outbound ke Behavior Pack:
ctx->sendScriptEvent("myplugin:ping", "hello");
```

---

### H. Region CommandPreprocess & Native Pre-Damage

Untuk memblokir slash command tertentu di dalam region (`blocked-cmds` / `allowed-cmds`) dan mendeteksi mode pre-damage 0-knockback:

```cpp
if (ctx->apiVersion >= 1 && ctx->registerCommandPreprocessCallback && ctx->isNativePreDamageHookAvailable) {
    ctx->registerCommandPreprocessCallback([](MantleCommandPreprocessEvent* ev, void*) {
        if (!ev || ev->isConsole || !ev->rawCommand) return;
        if (std::strncmp(ev->rawCommand, "tp ", 3) == 0) {
            ev->cancelled = true; // Batal sebelum diteruskan ke BDS / NativeCommandBridge
            g_ctx->sendPlayerMessage(ev->playerName, "§cPerintah /tp tidak diizinkan di area ini!");
        }
    }, MANTLE_PRIORITY_HIGH, nullptr);

    if (ctx->isNativePreDamageHookAvailable()) {
        g_ctx->logInfo("RegionGuard", "Native Pre-Damage Hook aktif (0-knockback cancel).");
    }
}
```

---

### I. Pre-Generator Chunk State Query (`areChunksLoaded`)

Untuk plugin pre-generator (seperti **MantleChunky**) agar melepas `tickingarea` segera setelah seluruh chunk target benar-benar `Loaded`, dengan *fallback* otomatis ke timer tetap jika signature BDS belum terkalibrasi:

```cpp
bool slotReadyToRelease = false;
if (g_ctx->apiVersion >= 1 && g_ctx->isNativeChunkQueryAvailable &&
    g_ctx->isNativeChunkQueryAvailable() && g_ctx->areChunksLoaded) {
    if ((tickCount - slot.addedAtTick) >= 10ULL) {
        slotReadyToRelease = g_ctx->areChunksLoaded(
            "overworld", slot.minCx, slot.minCz, slot.maxCx, slot.maxCz
        );
    }
} else {
    slotReadyToRelease = (tickCount - slot.addedAtTick) >= dwellTicks;
}
```

---

### J. Fake World Seed, Anti-Dupe, Lifecycle & Icon Forms

```cpp
// 1) Fake World Seed (ubah seed yang dikirim ke client tanpa menyentuh seed server asli)
if (ctx->isFakeSeedAvailable && ctx->isFakeSeedAvailable() && ctx->setFakeWorldSeed) {
    ctx->setFakeWorldSeed(true, 1337420LL);
}

// 2) Anti-Dupe: blokir stack count ilegal & donkey-portal container
if (ctx->registerItemStackRequestCallback) {
    ctx->registerItemStackRequestCallback([](MantleItemStackRequestEvent* ev, void*) {
        if (ev && (ev->count <= 0 || ev->count > 64)) ev->cancelled = true;
    }, MANTLE_PRIORITY_HIGH, nullptr);
}
if (ctx->registerContainerOpenCallback) {
    ctx->registerContainerOpenCallback([](MantleContainerOpenEvent* ev, void*) {
        if (ev && ev->isEntityContainer && ev->targetId &&
            std::strcmp(ev->targetId, "minecraft:donkey") == 0) {
            ev->cancelled = true;
        }
    }, MANTLE_PRIORITY_HIGH, nullptr);
}

// 3) Lifecycle OnReload & OnServerStopping + ActionForm dengan Icon
ctx->registerConfigReloadCallback([](void*) { /* reload config plugin */ }, nullptr);
ctx->registerServerStoppingCallback([](void*) { /* flush SQLite */ }, nullptr);

MantleActionFormButton btns[] = {
    {"§aShop", "textures/items/diamond"},
    {"§bWarp", "textures/items/ender_pearl"}
};
ctx->showActionFormWithIcons("Steve", "§lMain Menu", "Pilih fitur:", btns, 2, onFormRes, nullptr);
```

---

## 4. Cara Compile Plugin

### Compile Langsung (Linux x64)
```bash
g++ -std=c++17 -Wall -Wextra -O2 -fPIC -shared -Iinclude src/MyPlugin.cpp -o MyPlugin.so
```

### Compile via Docker Debian Bookworm (Direkomendasikan untuk Panel Hosting / GLIBC 2.36)
```bash
docker run --rm -v "$(pwd):/work" -w /work gcc:12-bookworm \
  g++ -std=c++17 -Wall -Wextra -O2 -fPIC -shared -Iinclude src/MyPlugin.cpp -o MyPlugin.so
```

Letakkan `MyPlugin.so` ke folder `mantle/plugins/` di server BDS Anda, lalu jalankan `mantle plugins` di console untuk memastikan plugin aktif.

---

## 4b. WorldGen Plugin & Header Helper C++-Only

Untuk plugin worldgen (ganti/modifikasi generator chunk), gunakan domain `MantleWorldGenApi` (`sdk/include/mantle/domains/WorldGenManager.hpp`):
- Mode `MANTLE_WORLDGEN_REPLACE_VANILLA` (timpa vanilla per dimensi) atau `MANTLE_WORLDGEN_MODIFY_VANILLA` (post-process vanilla).
- Safeguard `MANTLE_WG_PRESERVE_END_CENTRAL_ISLAND` mempertahankan pulau tengah End (radius 128 blok dari 0,0) vanilla — wajib untuk plugin yang mengganti the_end agar Ender Dragon & Exit Portal aman.
- Contoh lengkap 3 dimensi REPLACE_VANILLA + struktur besar (chunk-sliced): [`examples/worldgen_starter/WorldGenStarter.cpp`](../examples/worldgen_starter/WorldGenStarter.cpp).

Dua header helper berikut **C++-only** (murni komputasi, tanpa permukaan ABI C — tidak dibungkus ke SDK Rust/Zig/TS/Lua, aman dipakai langsung di plugin C++):
- `sdk/include/mantle/MantleNoise.hpp` (`mantle::noise`): PRNG deterministik `Rng`, `PerlinNoise` (Perlin/FBM/Ridged/Domain Warp), `CellularNoise` (Voronoi), `Spline` (Hermite/Smoothstep), `WwooClimateNoise` (shaper iklim 6-parameter gaya WWOO), grid sampler batch (WG-33) & domain warp 3D (WG-62).
- `sdk/include/mantle/MantleProcedural.hpp` (`mantle::procedural`): geometri prosedural murni — `interpolateDensityGrid` (WG-37), rasterizer ellipsoid/spline-branch/root-system (WG-44), Poisson-disk scatter (WG-45), surface spline path (WG-52), SDF/CSG (WG-63), crystal spire (WG-64), `StrataPalette` (WG-65), ruin fracture (WG-67), Voronoi/MST graph (WG-68), BSP dungeon solver (WG-72). Rasterisasi dilakukan via `ctx->setBlockWorld`/`setExtraBlockWorld` pada `MantlePostProcessContext`.

Plugin non-C++ yang butuh noise tetap bisa memakai batch sampler berbasis pointer dari `MantleWorldGenApi` (buffer float row-major, lihat `sdk/rust` & `sdk/zig` bindings).

---

## 5. Keamanan, Audit & Troubleshooting

- **Safe API by Default:** Jangan gunakan `system()`, `popen()`, atau `installHook()` mentah di plugin agar lolos audit `PluginLoader` dan mode `strict` di hosting.
- **Prasyarat `server.properties`:** Pastikan `content-log-console-output-enabled=true` agar jembatan `Mantle World Inspector` (UI Forms, Protection Engine, Player State, Inventory Query) berjalan mulus.
- **Periksa diagnostik:** Ketik `mantle info` dan `mantle plugins` di console untuk melihat status `MantleAPI v7`, jumlah hook aktif, `NativeCmds`, `PreDamageHook`, serta jumlah `services` & `regions` aktif.
