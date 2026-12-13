<p align="center">
  <img src="assets/mantle-wordmark-color.png" alt="MantleBDS Logo" width="540">
</p>

<h3 align="center">Native C++17 Runtime Optimizer, Built-in Live Web Profiler & Safe Plugin Framework for Minecraft Bedrock Dedicated Server (Linux x64)</h3>

<p align="center">
  <a href="https://github.com/arsya-code/MantleBds/releases/latest"><strong>Download Latest Release</strong></a> •
  <a href="PLUGIN_DEV_GUIDE.md">Plugin SDK Guide</a> •
  <a href="CHANGELOG.md">Changelog</a> •
  <a href="https://github.com/arsya-code/MantleBds/issues">Report Issue</a>
</p>

---

## Apa itu MantleBDS?

**MantleBDS** adalah runtime optimizer native (`LD_PRELOAD`), web profiler real-time bawaan (**Mantle Web Profiler**), dan framework plugin C/C++ aman untuk **Minecraft Bedrock Dedicated Server (Linux x64)** — berjalan tanpa memodifikasi binary asli Mojang (`bedrock_server.bin`) dan tanpa menyentuh data world LevelDB.

### Fitur Utama (`v1.0.0`)
- **Adaptive TPS Guard & 25 Native Hooks (18+ Auto-Resolvers):**
  Menjaga TPS tetap stabil di `20.00` saat beban entitas tinggi dengan sistem Zona Hijau/Kuning/Merah, **Proactive Green-Zone ECS Throttling**, **Tick Staggering**, **Smart Idle-Stroll Throttling**, dan **1-Click Presets** (`mantle preset <smp|ramai|anarchy|vanilla>`).
- **True Native Tiered Distance EAR & NoAI:**
  Mengatur frekuensi AI mob secara bertingkat berdasarkan jarak nyata ke player terdekat (dekat / sedang / jauh) hingga **True Native NoAI** di jarak beku (`> 40` blok) langsung di engine BDS — tanpa efek *slowness* palsu, serta tetap melindungi Add-on, Villager, Boss, Pet, dan mob ber-NameTag.
- **Smart Memory Trimmer & Stability Guard:**
  Mencegah pembengkakan RAM glibc lewat *allocator tuning* & auto `malloc_trim`, dilengkapi **Auto-Spike Forensics** (`>= 75 ms`), **Server Hang Watchdog** (`>= 20s` dump otomatis), **Startup Performance Advisor**, dan **Per-Start Timestamped Logs**.
- **Built-in Live Web Profiler + Auto-Install World Inspector:**
  Pantau TPS, MSPT, CPU, RAM, breakdown ECS/Dimension/Network, daftar Custom Add-ons (termasuk pack di dalam folder world), **Script & Add-on Health Monitor**, serta hotspot entity/chunk langsung dari browser — dengan **0% beban** saat profiler dimatikan dan deteksi IP publik otomatis.
- **Modular Plugin Framework (`MantleAPI v1`):**
  14 domain sub-interfaces (`MantleAPI.h`) + wrapper C++17 RAII (`MantleAPI.hpp`), Built-in Permission Engine (kompatibel `permissions.json` & provider eksternal), Native Slash Commands + Tab Completion, Silent Command Execution, Service Registry, Scheduler, dan Safe API by default (verifikasi SHA-256, audit simbol ELF, env lock `MANTLE_PLUGIN_MODE`).
- **SHA-256 Verified Auto-Updater:**
  Opsional di `mantle/config.json` (`"auto_update": true`) dengan verifikasi checksum resmi `sha256sums.txt` sebelum menerapkan pembaruan.

---

## Platform yang Didukung

| Platform / OS | Status | Catatan |
| --- | --- | --- |
| **Linux x86_64** (Debian 11/12/13, Ubuntu 20.04/22.04/24.04+, Rocky/Alma 9, Fedora, Arch) | ✅ Didukung | Universal GLIBC ≥ 2.30 (Pterodactyl, Pelican, Calagopus, Docker) |
| **Windows (`bedrock_server.exe`)** | ❌ Tidak Didukung | Gunakan **WSL2 (Ubuntu/Debian)** atau **Docker Desktop** |
| **Linux ARM64 / macOS** | ❌ Tidak Didukung | Binary resmi Mojang BDS hanya tersedia untuk x86_64 |

---

## Instalasi Cepat (Linux x64 / Pterodactyl / Calagopus)

1. Unduh paket rilis terbaru (`MantleBDS-v1.0.0-linux-x64.zip`) dari halaman [**Releases**](https://github.com/arsya-code/MantleBds/releases/latest).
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
5. *(Opsional)* Untuk mengaktifkan auto-update otomatis, ubah `"auto_update": true` di `mantle/config.json` (atau kunci dengan `MANTLE_AUTO_UPDATE=off` untuk lingkungan hosting).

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
