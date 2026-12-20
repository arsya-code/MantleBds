# Panduan Singkat Membuat Plugin MantleBDS (`MantleAPI v1`)

Dokumen ini menjelaskan ringkasan cepat (*quick-start*) cara membuat, meng-compile, memasang, dan mengamankan plugin eksternal (`.so`) untuk **MantleBDS v1.0.0** menggunakan **Modular `MantleAPI v1`** ([`MantleAPI.h`](sdk/include/mantle/MantleAPI.h) untuk C ABI & [`MantleAPI.hpp`](sdk/include/mantle/MantleAPI.hpp) untuk wrapper C++17 RAII).

> *Contoh Referensi:* [`examples/sample_plugin/SamplePlugin.cpp`](examples/sample_plugin/SamplePlugin.cpp)

---

## 1. Arsitektur Modular `MantleAPI v1`

- **14 Domain Sub-Interfaces:** `MantleServerContext` terbagi rapi ke 14 modul (`logger`, `events`, `commands`, `permissions`, `services`, `scheduler`, `players`, `worlds`, `entities`, `ui`, `scoreboard`, `messenger`, `diagnostics`, `unsafe`), masing-masing memiliki `uint32_t structSize` agar stabil lintas update.
- **C++17 RAII Wrapper (`MantleAPI.hpp`):** Menyediakan `mantle::sdk::Server`, `ScopedListener` (auto-unregister saat unload), `ScopedService<T>` (auto-publish/unpublish API plugin), `ServiceClient<T>` (auto-refresh & anti dangling pointer via `onServiceEvent`), `ItemStackBuilder`, `PermissionManager`, `CommandManager`, `EventManager`, `Scheduler`, `ServiceManager`, dan `PlayerManager`.
- **Built-in Permission Engine:** Mendukung `registerPermission` (`TRUE` / `FALSE` / `OP` / `NOT_OP`), `hasPermission`, `PermissionAttachment` dengan wildcard (`a.b.*` / `*`), membaca `permissions.json` BDS otomatis, serta *External Provider Hook* (seperti `MantlePerms`).
- **Safe API by Default:** Fungsi raw memory di `ctx->unsafe` (`scanSignature` & `installHook`) **diblokir secara default** (`PrivilegedHooks: BLOCKED`).
- **Hosting-Safe:** Mendukung verifikasi **SHA-256**, audit simbol ELF (`system`/`popen`/`execve`/`mprotect`), dan kunci mode `MANTLE_PLUGIN_MODE=open|strict|off`.

---

## 2. Struktur Minimal Plugin

Setiap plugin berupa *shared library* Linux x64 (`.so`) yang ditaruh di `mantle/plugins/` dan mengekspor **3 fungsi `extern "C"`** (plus opsional `Mantle_OnPostLoad`):

1. `const MantlePluginInfo* Mantle_GetInfo(void)` — Metadata nama, versi, author, deskripsi, `depend`, dan `softDepend`.
2. `bool Mantle_OnLoad(const MantleServerContext* ctx)` — Dipanggil saat server start; tempat mendaftarkan permission, event, command, dan service. Return `true` jika berhasil.
3. `void Mantle_OnUnload(void)` — Dipanggil saat server shutdown bersih. *(Catatan: panggilan `ctx->commands->dispatch()` di dalam `Mantle_OnUnload()` otomatis diabaikan secara aman oleh `ConsoleInterceptor` karena server sudah dalam fase teardown.)*

---

## 3. Ringkasan Sub-Interface Utama (`MantleAPI v1`)

### A. Inisialisasi & Logging (`MantleAPI.hpp`)
```cpp
#include "mantle/MantleAPI.hpp"

mantle::sdk::Server g_server(ctx);
if (!g_server.valid()) return false;

g_server.logger().info("MyPlugin", "Plugin aktif!");
g_server.logger().warn("MyPlugin", "Peringatan...");
g_server.logger().error("MyPlugin", "Terjadi kesalahan.");
```

### B. Performa & RAM (`diagnostics`)
```cpp
MantleStatsSnapshot st{};
g_server.diagnostics()->getStats(&st);
// st.tps, st.averageMspt, st.currentMspt, st.ramRssMb, st.totalTicks, st.zone (GREEN/YELLOW/RED)

g_server.diagnostics()->triggerMemoryTrim(); // Paksa pembersihan RAM heap (malloc_trim)
```

### C. Built-in Permission & Command Registry (`permissions` & `commands`)
```cpp
// 1) Daftarkan node permission (bekerja walau tanpa plugin permission eksternal)
g_server.permissions().registerPermission("myplugin.status", "Lihat status server", MANTLE_PERM_DEFAULT_TRUE);

// 2) Native Slash Command + Tab-Completion + Auto Permission Check
if (g_server.commands().isNativeBridgeAvailable()) {
    g_server.commands().registerNative("status", "Cek TPS & MSPT server", MANTLE_CMD_PERM_ANY, "st");
    g_server.commands().raw()->registerOverload("status", nullptr, 0, onStatusCmd, nullptr);
    g_server.commands().setNativePermission("status", "myplugin.status", "§cKamu butuh izin myplugin.status!");
}

// 3) Chat Command (!ping) & Console Command
g_server.commands().raw()->registerConsole("mycmd", "Perintah console", onConsoleCmd, nullptr);
g_server.commands().raw()->registerChatCommand("ping", "Cek respon server", onPingChat, nullptr);
g_server.commands().raw()->setChatCommandPermission("ping", "myplugin.status", "§cTidak punya izin!");

// 4) Jalankan perintah vanilla BDS secara aman (silent=true menekan output console)
g_server.commands().dispatch("title @a actionbar §aMantleBDS Aktif!", true);
```

### D. Event Bus dengan RAII `ScopedListener` & Prioritas (`events`)
```cpp
// Otomatis unregister saat variabel ScopedListener di-reset() / dihancurkan
mantle::sdk::ScopedListener g_tick = g_server.events().onTick(onTick);
mantle::sdk::ScopedListener g_join = g_server.events().onPlayerJoin(onJoin, MANTLE_PRIORITY_NORMAL);
mantle::sdk::ScopedListener g_chat = g_server.events().onPlayerChat(onChat, MANTLE_PRIORITY_NORMAL, true);
```

### E. Player, ItemStackBuilder, Scheduler & Safe World Bridge
```cpp
// Kirim pesan ke player (atau "" untuk broadcast ke @a)
g_server.players().sendMessage(playerName, "§a[MyPlugin] Selamat datang!");

// Beri item kustom dengan ItemStackBuilder
g_server.players().giveItem(
    playerName,
    mantle::sdk::ItemStackBuilder("minecraft:diamond_sword", 1)
        .name("§bPedang Mantle")
        .addLore("§7Ditempa dengan MantleAPI v1")
        .addEnchant("sharpness", 5)
        .keepOnDeath(true));

// Jadwalkan task di Main Thread (delay 20 tick = 1 detik)
g_server.scheduler().runTaskLater(20, onDelayedTask, nullptr);

// Kirim sinyal ke Behavior Pack (@minecraft/server) via ScriptEvent
g_server.messenger()->sendScriptEvent("myplugin:sync", "ok");

// Dapatkan folder data khusus plugin: "mantle/plugins/MyPlugin"
char dataDir[256];
if (g_server.raw()->getPluginDataDir("MyPlugin", dataDir, sizeof(dataDir))) {
    // Simpan config / database di dataDir
}
```

---

## 4. Contoh Plugin Lengkap Siap Pakai (`WelcomePlugin.cpp`)

```cpp
#include "mantle/MantleAPI.hpp"

#include <cstdio>

namespace {

mantle::sdk::Server g_server;
mantle::sdk::ScopedListener g_joinListener;

void onJoin(const MantlePlayerJoinEvent* ev, void* /*userData*/) {
    if (!ev || !ev->playerName) return;
    char msg[256];
    std::snprintf(msg, sizeof(msg), "§eSelamat datang §a%s§e di server!", ev->playerName);
    g_server.players().sendMessage(ev->playerName, msg);

    char logBuf[256];
    std::snprintf(logBuf, sizeof(logBuf), "Join: %s (XUID: %s)", ev->playerName, ev->xuid ? ev->xuid : "-");
    g_server.logger().info("WelcomePlugin", logBuf);
}

void onStatusCmd(const MantleNativeCmdContext* cmdCtx, void* /*userData*/) {
    if (!cmdCtx) return;
    MantleStatsSnapshot st{};
    g_server.diagnostics()->getStats(&st);

    char msg[256];
    std::snprintf(msg, sizeof(msg),
                  "§b[Status] §aTPS: %.2f §7| §eMSPT: %.2f ms §7| §fRAM: %.1f MiB",
                  st.tps, st.averageMspt, st.ramRssMb);
    if (cmdCtx->isConsole) {
        g_server.logger().info("WelcomePlugin", msg);
    } else {
        g_server.players().sendMessage(cmdCtx->senderName, msg);
    }
}

} // namespace

extern "C" {

const MantlePluginInfo* Mantle_GetInfo(void) {
    static const MantlePluginInfo info{
        "WelcomePlugin",
        "1.0.0",
        "ArsyaDev",
        "Pesan sambutan player & perintah native /status",
        nullptr, 0, // depend
        nullptr, 0  // softDepend
    };
    return &info;
}

bool Mantle_OnLoad(const MantleServerContext* ctx) {
    g_server = mantle::sdk::Server(ctx);
    if (!g_server.valid()) return false;

    g_server.permissions().registerPermission("welcome.status", "Cek status server", MANTLE_PERM_DEFAULT_TRUE);

    if (g_server.commands().isNativeBridgeAvailable()) {
        g_server.commands().registerNative("status", "Lihat status TPS/MSPT server", MANTLE_CMD_PERM_ANY, "st");
        g_server.commands().raw()->registerOverload("status", nullptr, 0, onStatusCmd, nullptr);
        g_server.commands().setNativePermission("status", "welcome.status", "§cButuh izin welcome.status!");
    }

    g_joinListener = g_server.events().onPlayerJoin(onJoin);
    g_server.logger().info("WelcomePlugin", "WelcomePlugin v1 aktif!");
    return true;
}

void Mantle_OnUnload(void) {
    g_joinListener.reset();
    if (g_server.valid()) {
        g_server.logger().info("WelcomePlugin", "WelcomePlugin dimatikan.");
    }
}

} // extern "C"
```

---

## 5. Cara Compile Plugin menjadi `.so`

### A. Compile Lokal (Ubuntu / Debian)
```bash
g++ -std=c++17 -O2 -Wall -Wextra -fPIC -shared \
    -I./sdk/include \
    WelcomePlugin.cpp \
    -o WelcomePlugin.so
```

### B. Compile Universal untuk Hosting & Container (GLIBC ≥ 2.31)
Agar `.so` berjalan lancar di hampir semua distro Linux & panel hosting (Ubuntu 20.04/22.04/24.04+, Debian 11/12/13, Pterodactyl, Pelican, Calagopus) tanpa error `GLIBC_2.38 not found`, compile menggunakan Docker `gcc:11-bullseye`:
```bash
docker run --rm -v "$PWD:/src" -w /src gcc:11-bullseye \
    g++ -std=c++17 -O2 -Wall -Wextra -fPIC -shared \
    -I./sdk/include \
    WelcomePlugin.cpp \
    -o WelcomePlugin.so
```

---

## 6. Pemasangan & Keamanan (Hosting Store)

1. Salin file `.so` ke folder `mantle/plugins/` di server BDS dan pastikan izin file aman (jangan `777`):
   ```bash
   chmod 755 mantle/plugins/WelcomePlugin.so
   ```
2. Restart server, lalu cek di console:
   ```text
   mantle plugins
   ```
   Mantle akan menampilkan status plugin, dependency, beserta **hash SHA-256** setiap `.so`.
2. **Mode Keamanan & Trust Model (Default: `strict`):**
   - **Penting:** Plugin native `.so` dimuat ke dalam proses BDS yang sama (`dlopen`) dan memiliki hak akses proses penuh — **verifikasi SHA-256, audit simbol ELF, dan Permission Engine bukan merupakan OS sandbox**. Hanya muat plugin dari sumber tepercaya.
   - `MANTLE_PLUGIN_MODE=strict` *(default aman)*: semua `.so` pihak ketiga dianggap **tidak tepercaya secara default** sampai hash SHA-256-nya terdaftar di `mantle/trusted_plugins.txt` (jalankan `mantle trust NamaPlugin.so` di console, atau arahkan ke file *read-only* hosting via `MANTLE_TRUSTED_PLUGINS`).
   - `MANTLE_PLUGIN_MODE=open`: muat `.so` dengan Safe API + anti-symlink + tolak `777` + peringatan audit simbol sensitif (hanya untuk server dev/pribadi).
   - `MANTLE_PLUGIN_MODE=off`: blokir total semua `.so` eksternal (mode *Optimizer + Profiler Only*).

---

## 7. Debugging API untuk Developer Plugin & Core (`mantle debug`)

MantleBDS menyediakan **API Debugger** bawaan (`mantle/config/api_debug.json`, default nonaktif / *0% overhead* saat mati) untuk memudahkan pengujian panggilan API dan event:

- **Kontrol Konsol Live:**
  - `mantle debug on` / `mantle debug off` — menyalakan/mematikan API Debugger sekaligus mengaktifkan `ctx->logger->debug(...)`.
  - `mantle debug trace players,worlds` atau `mantle debug trace failures` — filter trace per domain atau khusus panggilan gagal/lambat.
  - `mantle debug events on` — lacak dispatch EventBus (jumlah listener, status *cancelled*, dan durasi ms).
  - `mantle debug slow 2.0` — tandai & log panggilan API atau listener yang melebihi 2 ms.
  - `mantle debug inspect api|events|services|commands|permissions` — inspeksi matriks kapabilitas 19 domain & native backend, listener aktif, service, command, dan permission.
  - `mantle debug stats` / `mantle debug dump save` — lihat metrik top API & simpan snapshot JSON ke `mantle/logs/api-debug-dump-*.json`.
- **Helper dari Kode Plugin (`MantleAPI.hpp` / `MantleAPI.h`):**
  ```cpp
  mantle::sdk::Server server(ctx);
  if (!ctx->players->sendMessage("Steve", "")) {
      // Membaca alasan kegagalan panggilan API terakhir pada thread ini
      ctx->logger->warn("MyPlugin", ("API error: " + server.debug().lastError()).c_str());
  }
  // Kirim marker trace kustom ke ring-buffer, console, log file & GET /api/debug
  server.debug().trace("MyPlugin", "shop_buy", "player=Steve,item=diamond");
  ```
- **Live HTTP Endpoint:** Bila Web Profiler aktif (`mantle web on`), akses `GET /api/debug?token=<token>` untuk melihat trace dan metrik API dalam format JSON.
