<p align="center">
  <img src="assets/mantle-wordmark-color.png" alt="MantleBDS Logo" width="540">
</p>

<h3 align="center">Native C++17 Runtime Optimizer, Bundled mimalloc, Built-in Live Web Profiler, Pure Native Anti-Xray &amp; Safe Plugin Framework for Minecraft Bedrock Dedicated Server (Linux x64)</h3>

<p align="center">
  <strong>🇮🇩 Bahasa Indonesia</strong> &nbsp;|&nbsp; <a href="README.en.md">🇺🇸 English</a>
</p>

<p align="center">
  <a href="https://github.com/arsya-code/MantleBds/releases/latest"><strong>Download Latest Release (v1.4.1)</strong></a> •
  <a href="CONFIGURATION.md">Configuration Guide</a> •
  <a href="PLUGIN_DEV_GUIDE.md">Plugin SDK Guide</a> •
  <a href="api-docs/">API Docs (27 Domains)</a> •
  <a href="CHANGELOG.md">Changelog</a> •
  <a href="https://github.com/arsya-code/MantleBds/issues">Report Issue</a>
</p>

---

## Apa itu MantleBDS?

**MantleBDS** adalah runtime optimizer native (`LD_PRELOAD`), web profiler real-time bawaan (**Mantle Web Profiler**), proteksi keamanan server (**Hide Seed**, **Pure Native Anti-Xray**, **CrashGuard**, **BanList**), dan framework plugin `.mpl` multi-bahasa untuk **Minecraft Bedrock Dedicated Server (Linux x64)** — berjalan tanpa memodifikasi binary asli Mojang (`bedrock_server.bin`) dan tanpa menyentuh data world LevelDB.

### Fitur Utama (`v1.4.1`)
- **Bundled Microsoft `mimalloc v2.1.7` (MIT) & Dual-Allocator `MemoryTrimmer`:**
  `libmimalloc.so` (~180 KB, *lock-free multi-thread heap*) dibundel otomatis dan di-preload oleh launcher (`memory_trim.allocator: "auto"`), memangkas pemakaian RAM ~20–27% lebih hemat serta menghilangkan *lock contention* `glibc` saat generasi chunk multi-thread (fallback aman ke `glibc`).
- **52 Active Native Hooks, Adaptive TPS Guard & Idle-Server Sleep Mode:**
  Menjaga TPS stabil di `20.00` dengan Zona Hijau/Kuning/Merah, **Proactive ECS Throttling**, **True Native Tiered Distance EAR**, **Per-Entity Collision Cap** (grid spasial 3D + Round-Robin Fairness), **Idle-Server Sleep Mode** (jeda pekerjaan background otomatis saat 0 player `> 60s`), **ChunkGuard Adaptive & Auto-Clean Projectile** (`arrow`/`snowball`/`egg`; `trident` terlindungi), serta **1-Click Presets** (`mantle preset <default|smp|anarchy|vanilla>`).
- **Rolling Multi-Version Hook Profiles & `mantle verify` (BDS `1.26.70.x` – `1.26.71.x` Terverifikasi):**
  Profil AOB otomatis (`mantle/signatures.json` v2) + **Universal Auto-Calibrator** lintas versi + **Signature Offset Cache** untuk restart instan (`< 0.5 detik`).
- **Hide Seed (`fake_seed`) & 100% Pure Native C++ Anti-Xray (`anti_xray`):**
  Menyembunyikan seed asli world (`random` / `fixed` / `per_player_random`) dan melindungi ore melalui **Mode 1** (*Hide Ores*) serta **Mode 2** (*Fake Ores* di Overworld & Nether) dengan instant neighbor reveal native C++ (0% beban JS, anti-ghost-block).
- **Built-in Live Web Profiler, QuickJS Split & TPS Auto-Alert:**
  Pantau TPS, MSPT, CPU, RAM, Allocator (`[mimalloc v2.1.7]`), pemisahan murni **`% QuickJS Script Engine`** vs BDS Internal, `MobSpawnSkipped`, Add-on Health Monitor, serta hotspot entity/chunk langsung dari browser — dengan **0% beban** saat dimatikan, token 256-bit, dan **TPS Drop Auto-Alert** (console + Discord Webhook opsional).
- **Native Chat Hook Tanpa Beta APIs & Telemetry Scoreboard:**
  Hook `TextPacket::_read` native untuk `onChat` & opsi console `log_player_chat` (default `false`), plus sinkronisasi ping RTT asli & TPS desimal ke scoreboard (`mantle_ping`, `mantle_tps`, `mantle_tps_dec`).
- **Modular Plugin Framework (`MantleAPI v1` — 27 Domain, 1.512 API):**
  Mendukung **C, C++17, Rust, Zig** (native `.mpl`) serta adapter opsional **TypeScript/JS** (`MantleJS.mpl`) & **Lua** (`MantleLua.mpl`), termasuk **Native WorldGen & Mega-Structure API** (`.schem`/`.litematic`/`.nbt`/`.mcstructure`), **Companion RP/BP Auto-Installer (`MantlePackApi`)**, `MantleCryptoApi`, `MantleNbtApi`, dan kontrak ABI `structSize` standar.

---

## Preview Fitur

### Hide Seed (`fake_seed`)
| Sebelum (`enabled: false`) | Sesudah (`mode: "fixed"`, `seed: 999`) |
| :---: | :---: |
| ![Seed Asli](assets/showcase/fake-seed-before.png) | ![Seed Palsu](assets/showcase/fake-seed-after.png) |

### Native Anti-Xray (`anti_xray`)
| Overworld (OFF) | Overworld (Mode 1) | Overworld (Mode 2 — Fake Ores) |
| :---: | :---: | :---: |
| ![Overworld OFF](assets/showcase/antixray-overworld-off.jpg) | ![Overworld Mode 1](assets/showcase/antixray-overworld-mode1.jpg) | ![Overworld Mode 2](assets/showcase/antixray-overworld-mode2.jpg) |

| Nether (OFF) | Nether (Mode 2 — Fake Ores) |
| :---: | :---: |
| ![Nether OFF](assets/showcase/antixray-nether-off.jpg) | ![Nether Mode 2](assets/showcase/antixray-nether-mode2.jpg) |

> Lihat panduan lengkap setiap opsi konfigurasi di [**CONFIGURATION.md**](CONFIGURATION.md).

---

## Platform yang Didukung

| Platform / OS | Status | Catatan |
| --- | --- | --- |
| **Linux x86_64** (Debian 11/12/13, Ubuntu 20.04/22.04/24.04+, Rocky/Alma 9, Fedora, Arch) | ✅ Didukung | Universal GLIBC ≥ 2.31 (Pterodactyl, Pelican, Calagopus, Docker) |
| **Windows (`bedrock_server.exe`)** | ❌ Tidak Didukung | Gunakan **WSL2 (Ubuntu/Debian)** atau **Docker Desktop** |
| **Linux ARM64 / macOS** | ❌ Tidak Didukung | Binary resmi Mojang BDS hanya tersedia untuk x86_64 |

---

## Instalasi Baru (Panel Hosting & VPS Linux)

> **PERINGATAN:** **JANGAN langsung ekstrak** file zip sebelum me-rename `bedrock_server` asli Mojang (~260 MB) menjadi `bedrock_server.bin`, karena binary asli Mojang bisa tertimpa!

### Cara A — Lewat Panel Hosting (Pterodactyl / Calagopus / Pelican)
1. **Stop** server terlebih dahulu (disarankan backup folder `worlds/`).
2. Buka menu **Files** di folder root server BDS.
3. Cari file `bedrock_server` asli Mojang (~250–270 MB), lalu **Rename DULU** menjadi:
   ```text
   bedrock_server.bin
   ```
4. Unduh `MantleBDS-v1.4.1-linux-x64.zip` dari [**Releases**](https://github.com/arsya-code/MantleBds/releases/latest), lalu **Upload & Extract** ke folder root server.
5. Pastikan permission `bedrock_server`, `bedrock_server.bin`, `mantle.so`, dan `libmimalloc.so` = `755`.
6. Klik **Start** — pastikan muncul banner **MANTLE** dan `Allocator: mimalloc v2.1.7 aktif`.

### Cara B — Lewat Terminal / SSH VPS
```bash
# 1. WAJIB rename binary asli Mojang DULU
mv bedrock_server bedrock_server.bin
chmod +x bedrock_server.bin

# 2. Baru ekstrak paket rilis v1.4.1 (bedrock_server, mantle.so, libmimalloc.so)
unzip -o MantleBDS-v1.4.1-linux-x64.zip
chmod +x bedrock_server mantle.so libmimalloc.so

# 3. (Opsional) Verifikasi keaslian file
sha256sum -c sha256sums.txt --ignore-missing
```

### Cara Update dari `v1.3.0` → `v1.4.1` (Panel Hosting & VPS)
Karena `v1.4.1` menyertakan launcher baru (`bedrock_server`) + **`libmimalloc.so`**:
1. **Stop** server *(pastikan `bedrock_server.bin` sudah ada dari versi sebelumnya — **jangan rename lagi**)*.
2. Upload & ekstrak **`MantleBDS-v1.4.1-linux-x64.zip`** langsung ke folder root server (`worlds/` & `mantle/config.json` aman tidak tertimpa).
3. Pastikan permission `bedrock_server`, `mantle.so`, `libmimalloc.so` = `755`, lalu **Start** server.

---

## Plugin SDK (Untuk Developer)

Developer komunitas dapat membuat plugin `.mpl` untuk MantleBDS menggunakan SDK publik (`27` domain, `1.512` API) di repositori ini:
- C ABI Headers: [`sdk/include/mantle/MantleAPI.h`](sdk/include/mantle/MantleAPI.h) (`sdk/include/mantle/c_api/*.h`)
- C++17 RAII Wrapper: [`sdk/include/mantle/MantleAPI.hpp`](sdk/include/mantle/MantleAPI.hpp)
- Multi-Language SDK: [`sdk/rust/mantle-sdk/`](sdk/rust/mantle-sdk/), [`sdk/zig/mantle.zig`](sdk/zig/mantle.zig), [`sdk/typescript/`](sdk/typescript/), [`sdk/lua/`](sdk/lua/)
- Referensi API Lengkap: [`api-docs/`](api-docs/)
- Panduan Quick-Start: [`PLUGIN_DEV_GUIDE.md`](PLUGIN_DEV_GUIDE.md)

---

## Dukung Pengembangan (Donasi)

MantleBDS disediakan **gratis** untuk seluruh komunitas Minecraft Bedrock. Jika MantleBDS membantu menjaga server kamu tetap lancar, dukungan donasi sangat berarti untuk biaya riset, server pengujian, dan pengembangan berkelanjutan!

> **https://saweria.co/MantleBDS**

---

## Lisensi & Keamanan

MantleBDS dirilis sebagai **Proprietary Freeware** (lihat [`LICENSE`](LICENSE)).  
Selalu unduh binary resmi hanya dari [**github.com/arsya-code/MantleBds/releases**](https://github.com/arsya-code/MantleBds/releases) dan cocokkan `sha256sums.txt`.
