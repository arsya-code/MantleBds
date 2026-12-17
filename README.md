<p align="center">
  <img src="assets/mantle-wordmark-color.png" alt="MantleBDS Logo" width="540">
</p>

<h3 align="center">Native C++17 Runtime Optimizer, Built-in Live Web Profiler, Anti-Xray, Anti-Dupe & Safe Plugin Framework for Minecraft Bedrock Dedicated Server (Linux x64)</h3>

<p align="center">
  <strong>🇮🇩 Bahasa Indonesia</strong> &nbsp;|&nbsp; <a href="README.en.md">🇺🇸 English</a>
</p>

<p align="center">
  <a href="https://github.com/arsya-code/MantleBds/releases/latest"><strong>Download Latest Release</strong></a> •
  <a href="CONFIGURATION.md">Configuration Guide</a> •
  <a href="PLUGIN_DEV_GUIDE.md">Plugin SDK Guide</a> •
  <a href="CHANGELOG.md">Changelog</a> •
  <a href="https://github.com/arsya-code/MantleBds/issues">Report Issue</a>
</p>

---

## Apa itu MantleBDS?

**MantleBDS** adalah runtime optimizer native (`LD_PRELOAD`), web profiler real-time bawaan (**Mantle Web Profiler**), proteksi keamanan server (**Hide Seed**, **Native Anti-Xray**, **Built-in Anti-Dupe**, **BanList**), dan framework plugin C/C++ aman untuk **Minecraft Bedrock Dedicated Server (Linux x64)** — berjalan tanpa memodifikasi binary asli Mojang (`bedrock_server.bin`) dan tanpa menyentuh data world LevelDB.

### Fitur Utama (`v1.3.0`)
- **Rolling Multi-Version Hook Profiles & `mantle verify` (BDS `1.26.70.x` – `1.26.71.x` Terverifikasi):**
  Profil AOB otomatis mengikuti versi BDS yang terdeteksi (`mantle/signatures.json` v2, menyimpan 3–4 versi terakhir + validasi prologue & `.text` sebelum detour dipasang), dilengkapi **Universal Auto-Calibrator** lintas versi untuk update BDS baru serta perintah **`mantle verify`** untuk self-check kompatibilitas & struct offset secara langsung.
- **Adaptive TPS Guard & 28 Active Native Hooks:**
  Menjaga TPS tetap stabil di `20.00` dengan sistem Zona Hijau/Kuning/Merah, **Proactive Green-Zone ECS Throttling**, **True Native Tiered Distance EAR & NoAI** (`> 40` blok, tanpa efek slowness palsu, melindungi Add-on/Villager/Boss/Pet/NameTag), **Per-Entity Collision Cap** (grid spasial 3D + Round-Robin Fairness + `bypass_collision_limit_on_player`), serta **1-Click Presets** (`mantle preset <smp|ramai|anarchy|vanilla>`).
- **Konfigurasi Modular (`mantle/config/*.json`) & Auto-Migrator:**
  Pengaturan dipisah rapi menjadi `mantle/config.json` (inti), `optimization.json`, `anti_xray.json`, `fake_seed.json`, dan `anti_dupe.json` dengan `config_version` + `mantle_version` — otomatis mempertahankan semua settingan lama saat update (file lama di-rename menjadi `*.json.old`).
- **File Bahasa Eksternal (`.lang`) & Startup Instan:**
  Bahasa konsol tersimpan di `mantle/lang/id.lang` & `mantle/lang/en.lang` (format `.lang` Minecraft Bedrock, bebas diedit atau tambah `mantle/lang/<kode>.lang`, hot-reload via `mantle reload` / `mantle lang <kode>`), ditambah **Signature Offset Cache** untuk restart super cepat (`< 0.5 detik`).
- **Hide Seed (`fake_seed`) & Native Anti-Xray (`anti_xray`):**
  Menyembunyikan seed asli world dari client (`random` / `fixed` / `per_player_random`) dan melindungi ore dari X-ray melalui **Mode 1** (*Hide Ores*) serta **Mode 2** (*Fake Ores* yang memenuhi dinding batu/deepslate/netherrack di Overworld & Nether).
- **Built-in Modular Anti-Dupe & Sistem BanList:**
  Arsitektur Anti-Dupe modular (`scripts/antidupe/*.js`, 1 file per jenis dupe) mencegah celah duplikasi populer (Bundle+Redstone, Piston Container, Concurrent Container, Portal Container, Illegal Stacks) dengan hukuman fleksibel (`warn`, `kick`, `tempban`, `ban`, `ban-ip`), custom `kick_message` / `ban_message`, serta manajemen ban langsung dari konsol (`mantle ban`, `mantle tempban`, `mantle unban`, `mantle banlist`).
- **Built-in Live Web Profiler + Auto-Install World Inspector:**
  Pantau TPS, MSPT, CPU, RAM, Heap/Fragmentation, breakdown ECS/Dimension/Network, Add-on Health Monitor, serta hotspot entity/chunk langsung dari browser — dengan **0% beban** saat dimatikan, autentikasi token 256-bit (`mantle/web_token`), dan rate limiting bawaan.
- **Modular Plugin Framework (`MantleAPI v1`):**
  14 domain sub-interfaces (`MantleAPI.h`) + wrapper C++17 RAII (`MantleAPI.hpp`), Built-in Permission Engine, Native Slash Commands + Tab Completion, dan keamanan plugin `strict` by default (`mantle trust <file.so>`).

---

## Preview Fitur (`v1.3.0`)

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

> Lihat panduan lengkap setiap opsi `mantle/config.json` di [**CONFIGURATION.md**](CONFIGURATION.md).

---

## Platform yang Didukung

| Platform / OS | Status | Catatan |
| --- | --- | --- |
| **Linux x86_64** (Debian 11/12/13, Ubuntu 20.04/22.04/24.04+, Rocky/Alma 9, Fedora, Arch) | ✅ Didukung | Universal GLIBC ≥ 2.31 (Pterodactyl, Pelican, Calagopus, Docker) |
| **Windows (`bedrock_server.exe`)** | ❌ Tidak Didukung | Gunakan **WSL2 (Ubuntu/Debian)** atau **Docker Desktop** |
| **Linux ARM64 / macOS** | ❌ Tidak Didukung | Binary resmi Mojang BDS hanya tersedia untuk x86_64 |

---

## Instalasi Cepat (Linux x64 / Pterodactyl / Calagopus)

1. Unduh paket rilis terbaru (`MantleBDS-v1.2.0-linux-x64.zip`) dari halaman [**Releases**](https://github.com/arsya-code/MantleBds/releases/latest).
2. Verifikasi keaslian file dengan `sha256sums.txt`:
   ```bash
   sha256sum -c sha256sums.txt --ignore-missing
   ```
3. Ubah nama binary asli BDS dari Mojang menjadi `bedrock_server.bin`:
   ```bash
   mv bedrock_server bedrock_server.bin
   chmod +x bedrock_server.bin
   ```
4. Ekstrak `bedrock_server` (Mantle Launcher) dan `mantle.so` ke folder root server BDS, lalu jalankan seperti biasa (`./bedrock_server`).
5. Baca [**CONFIGURATION.md**](CONFIGURATION.md) untuk penjelasan lengkap seluruh isi `mantle/config.json` serta cara setup **Web Viewer**, **Hide Seed**, **Anti-Xray**, **Anti-Dupe**, **BanList**, dan **ChunkGuard**.

---

## Plugin SDK (Untuk Developer)

Developer komunitas dapat membuat plugin native C/C++ untuk MantleBDS menggunakan SDK publik di repositori ini:
- C ABI Header: [`sdk/include/mantle/MantleAPI.h`](sdk/include/mantle/MantleAPI.h)
- C++17 RAII Wrapper: [`sdk/include/mantle/MantleAPI.hpp`](sdk/include/mantle/MantleAPI.hpp)
- Contoh Plugin: [`examples/sample_plugin/SamplePlugin.cpp`](examples/sample_plugin/SamplePlugin.cpp)
- Panduan Quick-Start: [`PLUGIN_DEV_GUIDE.md`](PLUGIN_DEV_GUIDE.md)

---

## Dukung Pengembangan (Donasi)

MantleBDS disediakan **gratis** untuk seluruh komunitas Minecraft Bedrock. Jika MantleBDS membantu menjaga server kamu tetap lancar, dukungan donasi sangat berarti untuk biaya riset, server pengujian, dan pengembangan berkelanjutan!

> **https://saweria.co/MantleBDS**

---

## Lisensi & Keamanan

MantleBDS dirilis sebagai **Proprietary Freeware** (lihat [`LICENSE`](LICENSE)).  
Selalu unduh binary resmi hanya dari [**github.com/arsya-code/MantleBds/releases**](https://github.com/arsya-code/MantleBds/releases) dan cocokkan `sha256sums.txt`.
