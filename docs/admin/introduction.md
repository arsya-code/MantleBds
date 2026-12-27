# Pengenalan Administrasi MantleBDS

**MantleBDS** adalah *native runtime optimizer*, pengaman server, dan *plugin framework* berbasis C++17 (`LD_PRELOAD`) untuk **Minecraft Bedrock Dedicated Server (BDS)** di Linux x86_64.

MantleBDS berjalan langsung di dalam proses binary BDS resmi Mojang tanpa mengganti engine gameplay vanilla—sehingga seluruh mekanik redstone, mob AI, struktur, world, dan add-on Bedrock tetap berjalan 100% asli.

## Fitur Utama untuk Admin Server

- **Optimasi Memori & Allocator Native:** Bundled **Microsoft `mimalloc v2.1.7`** (*lock-free multi-thread heap*) dipadukan dengan **Adaptive MemoryTrimmer** yang otomatis mengembalikan RAM heap ke OS saat beban tinggi maupun idle.
- **TPS Guard & Performance Advisor:** Memantau MSPT secara real-time (Yellow/Red Zone) dan memberi saran konfigurasi `server.properties` langsung di console saat boot.
- **Native Anti-Xray & HideSeed:** Proteksi ore *server-side* (mode *Hide Ores* & *Fake Ores*) dan penyamaran seed asli world langsung di layer paket jaringan tanpa add-on tambahan.
- **Web Profiler & Diagnostik Live:** Profiler real-time berbasis web (TPS 10s/1m/5m, MSPT min/avg/p95/max, RAM, CPU, tick monitor) yang 0% beban saat dimatikan dan dilindungi token sesi acak 256-bit.
- **Stale LevelDB Lock Auto-Cleaner:** Launcher otomatis membersihkan sisa file `db/LOCK` jika server sempat crash atau mati mendadak.
- **MantleAPI v1 (27 Domain, 1.323 Fungsi):** Mendukung plugin native `.mpl` berkecepatan C++17 dengan sistem verifikasi SHA-256 (`OPEN` / `STRICT`).
- **Zero-Config Scoreboard Sync:** Sinkronisasi TPS & Ping player ke scoreboard secara otomatis untuk ditampilkan di HUD/actionbar add-on.

## Persyaratan Sistem

| Komponen | Spesifikasi Minimum / Didukung |
| :--- | :--- |
| **Sistem Operasi** | Linux x86_64 (Ubuntu 20.04/22.04/24.04+, Debian 11/12/13, Rocky/Alma 9, Fedora, Arch) |
| **GLIBC** | `>= 2.31` (Universal Linux x64 build) |
| **Server Target** | Minecraft Bedrock Dedicated Server (BDS) Linux resmi dari Mojang |
| **Panel / Runtime** | Pterodactyl, Pelican, Calagopus, Docker, atau VPS Linux (`systemd` / `screen` / `tmux`) |
| **Arsitektur Tidak Didukung** | Windows (`bedrock_server.exe`) & Linux ARM64 |

> [!TIP]
> Selalu periksa halaman [Kompatibilitas Versi](../VERSION_COMPATIBILITY.md) untuk memastikan versi BDS yang kamu pakai sudah terverifikasi oleh profil hook MantleBDS.

## Langkah Berikutnya

1. Lanjut ke **[Instalasi](installation.md)** untuk memasang MantleBDS di Panel Hosting atau VPS Linux.
2. Pelajari **[Konfigurasi](configuration.md)** untuk mengatur `mantle/config.json`, Anti-Xray, HideSeed, dan `server.properties`.
3. Cek **[Perintah Console](commands.md)** untuk memantau TPS, RAM, hook, dan preset 1-klik.
4. Lihat **[Benchmarks](../benchmarks.md)** untuk data performa nyata MantleBDS dibandingkan Vanilla BDS & Endstone.
