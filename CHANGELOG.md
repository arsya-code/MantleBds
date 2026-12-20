# Changelog MantleBDS

> **🇮🇩 Bahasa Indonesia** | [🇺🇸 English](CHANGELOG.en.md)

Semua pembaruan rilis publik **MantleBDS** dicatat di dokumen ini.

## [1.3.0] - 2026-12-20

### Ekosistem Plugin Terbuka (MantleAPI v1 — 24 Domain & Multi-Bahasa)
- **MantleAPI v1 Lengkap (24 Domain, 1.260/1.260 C++17 SDK Parity):**
  - C++17 RAII SDK penuh (`MantleAPI.hpp`, `MantleBinaryStream.hpp`, `MantleNbt.hpp`, `MantleCommandBuilder.hpp`), dokumentasi lengkap di `api-docs/`, serta **Inter-Plugin Service Registry** agar plugin dapat saling menyediakan API dengan auto-cleanup aman sebelum `dlclose()`.
  - **Standar Bundel Plugin `.mpl` & `MantlePackApi` (Domain #24):** Auto-install companion `resource_pack/` & `behavior_pack/`, `mantle plugin inspect`, dan CLI validator/packager `scripts/mantle_sdk_check.py`.
  - **Native Packets untuk UI Forms, Scoreboard/Sidebar & Per-Player Time/Weather:** Pengiriman langsung tanpa latensi via `NativePacketSender`, plus **Dynamic Custom Dimension Registry**, **HTTP Client & HTTP Server/Webhook (Domain #23)**, **WebSocket/TLS Client**, dan **Hardened SQLite/MySQL Database Engine**.
  - **Multi-Language Plugin Ecosystem (Tier 1 & Tier 2, 0% overhead di core):**
    - **Rust SDK** (`sdk/rust/mantle-sdk/` + `examples/rust_starter/`) & **Zig SDK** (`sdk/zig/mantle.zig` + `examples/zig_starter/`) — 100% native `.mpl`.
    - **TypeScript / JavaScript Adapter** (`MantleJS.mpl` via QuickJS-NG + `sdk/typescript/mantle-api.d.ts` + `examples/ts_starter/`) & **Lua 5.4 Adapter** (`MantleLua.mpl` + `sdk/lua/mantle.lua` + `examples/lua_starter/`) — opsional & hot-reloadable.
- **Mantle API Debugger (`mantle/config/api_debug.json`):** Perintah `mantle debug [status|on|off|trace|events|stats|inspect|dump]` + endpoint `GET /api/debug` (default nonaktif, 0% overhead).

### Native Anti-Xray Pure C++, Telemetry Ping/TPS & Multi-Version Hooks
- **Anti-Xray 100% Pure Native C++ Instant Reveal:** Seluruh reveal blok tetangga (mining tunggal & ledakan TNT masif Mode 1/2) kini berjalan 100% di native C++ (`AntiXrayShadowCache` 16.384 subchunk 4-bit packed + `UpdateSubChunkBlocksPacket` & `UpdateBlockPacket` dengan dukungan ZigZag `Y` BDS 1.26.71 & anti-ghost-block), 0% beban JS.
- **Native Ping & TPS Scoreboard Telemetry (`mantle_ping`, `mantle_tps`, `mantle_tps_dec`):** Mengukur ping asli langsung dari layer jaringan (**NetherNet STUN** + **RakNet**, 0 Beta APIs), perintah `mantle ping`, dan sinkronisasi otomatis ke scoreboard vanilla (termasuk 1 angka desimal TPS via `mantle_tps` + `mantle_tps_dec`).
- **Rolling Multi-Version Hook Profiles (`signatures.json` v2) & `mantle verify`:** Profil terverifikasi untuk **`1.26.70.x`** & **`1.26.71.x`** (50 hook aktif), 5-byte near jump fallback (`PushActorsSystem::pushActors`), `MountPathingGoal::tick` CrashGuard, dan Chained Crash Backtrace Handler.
- **Konfigurasi Modular (`mantle/config/*.json`) & Bahasa Eksternal (`.lang`):** Pemisahan config (`optimization`, `anti_xray`, `fake_seed`, `api_debug`) dengan auto-migrator `*.json.old` serta file bahasa eksternal `mantle/lang/{id,en}.lang` (hot-reload via `mantle reload` / `mantle lang`).
- **Built-in Anti-Dupe dipisahkan dari Core:** Primitif native `MantleAPI v1` (`onItemStackRequest`, `onPlayerItemDrop`, `onPlayerItemPickup`, `onPlayerContainerOpen`) tetap dipertahankan 100% agar fitur Anti-Dupe dapat dijalankan secara modular sebagai plugin `.mpl` eksternal.

### Perbaikan Bug
- **CrashGuard `MountPathingGoal::tick` & Hardening Core:** Menutup crash `SIGSEGV` saat mob tunggangan/jockey despawn, hardening deadlock/UAF/data-race lintas subsistem, serta bounds-check `densePagesEnd` di `EarDistanceOptimizer`.
- **Per-Entity Collision (`CollisionOptimizer`):** Rename `allow_entity_cramming_on_player` → `bypass_collision_limit_on_player`, fix *double-skip* Zona Hijau, upgrade grid spasial 3D `(bx, by, bz)`, dan fix *Round-Robin Fairness*.

---

## [1.2.0] - 2026-12-16

### Performa & Optimasi Inti
- **Per-Entity Collision Cap (`PushActorsSystem::pushActors` — 28 Active Hooks):** Membatasi dorongan kolisi per-entity (`max_collisions_per_tick: 2` default) dengan *Round-Robin Fairness* dan `allow_entity_cramming_on_player: true` agar kandang mob padat tetap ringan tanpa mengganggu dorongan ke player.
- **Villager Trading Hall & Stationary 1×1 Mob Optimizer:** Menurunkan beban AI villager trading hall (`DwellerSystem`) dan mob yang diam terus-menerus di kotak 1×1 tanpa merusak mekanik restock/trading.
- **Smart Hopper & Crammed Mob Physics Throttling:** Pengaturan tick hopper adaptif (Zona Hijau `1` = 100% vanilla, Kuning `3`, Merah `6`) dan throttling fisika berbasis sel 4×4 untuk area mob menumpuk (`>= 8` mob/sel).
- **Anti-Xray Mode 1 Disempurnakan & SubChunk LRU Cache:** Mode 1 (*Hide Ores*) kini menyembunyikan ore hingga tepi sub-chunk (`0..15`), Mode 2 otomatis mengisi full fake ore, ditambah cache LRU 2048 sub-chunk untuk menurunkan beban CPU.
- **Signature Offset Cache (`mantle/sig_cache.dat`):** Waktu restart berkurang drastis menjadi `< 0.5 detik` (otomatis tervalidasi jika binary BDS diperbarui) serta deteksi versi BDS yang akurat.

### Kemudahan Penggunaan & Kualitas Log
- **Multi-Bahasa (`id` / `en`):** Dukungan Bahasa Indonesia (default) & English melalui `"language"` di `mantle/config.json` atau perintah `mantle lang <id|en>`, beserta dokumentasi repo publik dua bahasa.
- **Auto-Simpan Perintah Konsol:** Perubahan lewat `mantle lang`, `mantle guard`, `mantle antidupe`, dan `mantle preset` otomatis tersimpan ke `mantle/config.json` agar tetap bertahan setelah restart.
- **Log Konsol Lebih Rapi & Berwarna:** Warna ANSI untuk `[Mantle/WARN]` (kuning) dan `[Mantle/ERROR]` (merah) di konsol, serta ringkasan startup yang bersih tanpa spam daftar hook.

---

## [1.1.0] - 2026-12-14

### Fitur Baru
- **Hide Seed (`fake_seed`):** Menyembunyikan seed asli world dari client dengan mode `random`, `fixed` (seed kustom), dan `per_player_random`, dilengkapi auto-guard `client-side-chunk-generation-enabled`.
- **Native Anti-Xray (`anti_xray`):**
  - **Mode 1 (*Hide Ores*):** Menyembunyikan sebagian ore tersembunyi di dalam batu/deepslate (saat ini masih tahap awal dan akan terus disempurnakan di rilis berikutnya).
  - **Mode 2 (*Fake Ores*):** Mengisi dinding batu/deepslate/netherrack dengan fake ore secara menyeluruh di Overworld & Nether.
- **Built-in Anti-Dupe Engine (`anti_dupe`):** Proteksi terhadap celah duplikasi (Bundle+Redstone, Piston Container, Concurrent Container, Portal Container, Illegal Stacks) dengan pilihan hukuman (`warn`, `kick`, `tempban`, `ban`, `ban-ip`) serta pesan kustom `kick_message` dan `ban_message`.
- **Sistem BanList & Perintah Konsol:** Penambahan perintah `mantle ban`, `mantle tempban`, `mantle unban`, dan `mantle banlist` dengan penegakan otomatis saat player mencoba masuk kembali.
- **Auto-Migrasi Config (`ConfigMigrator`):** Opsi baru otomatis ditambahkan ke `mantle/config.json` saat update versi tanpa menghapus settingan lama (dengan backup `mantle/config.json.bak`).
- **Keamanan & Stabilitas:** Autentikasi token 256-bit + rate limit pada Web Profiler (`bind_address` default `127.0.0.1`), mode keamanan plugin `strict` default (`mantle trust`), monitoring Heap/Fragmentation, `ChunkGuard` `merge_only` default + perbaikan sinkronisasi `chunk_guard.enabled` saat startup.

---

## [1.0.0] - 2026-12-14 (Public Debut Release)

Rilis publik perdana **MantleBDS v1.0.0** beserta **Modular Plugin SDK `MantleAPI v1`** untuk Minecraft Bedrock Dedicated Server (Linux x64, Universal GLIBC ≥ 2.30).

### Runtime Optimizer & Performa
- **25 Active Native Hooks & 18+ Auto-Resolvers:** Intersepsi aman lintas update BDS untuk `Level::tick`, `Dimension::tick`, `EntitySystemsManager`, `LevelChunkSaveManager`, `NetworkSystem`, serta 12+ sistem ECS AI/sensor/navigasi/hopper/liquid.
- **True Native Tiered Distance EAR & NoAI:** Pengaturan frekuensi AI mob bertingkat berdasarkan jarak real-time ke player terdekat (dekat / sedang / jauh) hingga **True Native NoAI** di luar jarak beku (`ear_freeze_range: 40`), tanpa efek slowness palsu, serta dapat dikonfigurasi di `mantle/config.json`.
- **Adaptive TPS Guard & Proactive Green-Zone Throttling:** Menjaga TPS tetap stabil di `20.00` dengan sistem Zona Hijau/Kuning/Merah, Tick Staggering, Smart Idle-Stroll Throttling, serta perlindungan penuh untuk Add-on, Villager, Boss, Pet, dan mob ber-NameTag.
- **1-Click Performance Presets:** Perintah console `mantle preset <smp|ramai|anarchy|vanilla>` untuk menyesuaikan profil optimasi secara instan.
- **Smart Memory Trimmer & Item/XP Guard:** Allocator tuning & auto `malloc_trim` berkala, plus penggabungan item stackable dan penjagaan XP-orb ekstrem di chunk padat.

### Live Web Profiler & Diagnostik
- **Built-in Live Web Profiler:** Grafik real-time TPS/MSPT/CPU/RAM, breakdown ECS/Dimension/Network, daftar Active Native Hooks, Custom Add-ons (termasuk pack di dalam folder world), serta deteksi IP publik otomatis — dengan 0% overhead saat dimatikan.
- **Script & Add-on Health Monitor:** Memantau error & warning `[Scripting]` per 60 detik secara real-time untuk mendeteksi add-on penyebab lag (`HIGH LAG RISK` / `ERROR` / `SPAM WARN`).
- **Auto-Spike Forensics & Hang Watchdog:** Peringatan otomatis saat terjadi lag spike (`>= 75 ms`) beserta breakdown penyebabnya, dump hang otomatis jika tick membeku `>= 20s`, **Startup Performance Advisor**, dan file log baru per-start (`mantle/logs/mantle-YYYY-MM-DD_HH-MM-SS.log`).
- **Auto-Install World Inspector:** Behavior Pack pendamping terpasang dan terdaftar otomatis tanpa menimpa pack lain di `world_behavior_packs.json`.

### Modular Plugin Framework (`MantleAPI v1`)
- **14 Domain Sub-Interfaces (`MantleAPI.h`) + C++17 RAII Wrapper (`MantleAPI.hpp`):** `logger`, `events`, `commands`, `permissions`, `services`, `scheduler`, `players`, `worlds`, `entities`, `ui`, `scoreboard`, `messenger`, `diagnostics`, dan `unsafe`.
- **Built-in Permission Engine:** Mendukung `registerPermission` (`TRUE`/`FALSE`/`OP`/`NOT_OP`), `hasPermission`, wildcard `PermissionAttachment`, pembacaan otomatis `permissions.json` BDS, integrasi command permission, dan *External Provider Hook*.
- **Native Slash Commands, Events & Safe World Bridge:** Tab-completion native, `Silent Command Execution`, `EventBus` 6-level prioritas (`LOWEST`..`MONITOR`), `Plugin Dependency Ordering` (`depend`/`softDepend`), `Service Registry`, `Main-Thread Scheduler`, `Chunk State Query`, `Sync Block R/W`, `Pre-Login`, `Fake Seed`, `Anti-Xray`, `Anti-Dupe`, dan Native UI Forms.
- **Keamanan Hosting & Distribusi:** Safe API by default, audit simbol ELF, verifikasi hash **SHA-256** (`MANTLE_PLUGIN_MODE=open|strict|off`), serta **SHA-256 Verified Auto-Updater** opsional di launcher.
