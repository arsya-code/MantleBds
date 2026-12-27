# Pusat Dokumentasi MantleBDS

Selamat datang di pusat dokumentasi resmi **MantleBDS** (`MantleAPI v1`, **27 domain / 1.323 fungsi**).

## Administrasi Server

| Dokumen | Deskripsi |
| :--- | :--- |
| **[Pengenalan Administrasi](admin/introduction.md)** | Gambaran umum MantleBDS, fitur utama untuk pemilik server, dan persyaratan sistem Linux x64. |
| **[Instalasi & Update](admin/installation.md)** | Panduan pemasangan di Pterodactyl/Calagopus/Pelican, VPS Linux (`systemd`), dan cara update aman. |
| **[Konfigurasi](admin/configuration.md)** | Referensi `mantle/config.json`, Anti-Xray, HideSeed, preset 1-klik, dan rekomendasi `server.properties`. |
| **[Perintah Console](admin/commands.md)** | Daftar lengkap perintah `mantle info`, `tps`, `health`, `hooks`, `profiler`, `preset`, `trim`, `reload`, dan `debug`. |
| **[Troubleshooting & FAQ](admin/troubleshooting.md)** | Solusi cepat kendala umum (binary rename, GLIBC, Web Profiler, mode `OPEN`/`STRICT`, stale LevelDB LOCK). |
| **[Benchmarks](benchmarks.md)** | Data pengujian performa nyata MantleBDS vs Vanilla BDS vs Endstone (50-bot RTP & Elytra 30 menit). |

## Developer Plugin & API Reference

| Dokumen | Deskripsi |
| :--- | :--- |
| **[Referensi Lengkap 27 Domain (`../api-docs/README.md`)](../api-docs/README.md)** | Dokumentasi modular lengkap seluruh 27 domain `MantleAPI v1`, C++17 RAII SDK, event reference, dan packaging. |
| **[Referensi API Ringkas (`API_REFERENCE.md`)](API_REFERENCE.md)** | Dokumentasi C ABI SDK (`sdk/include/mantle/MantleAPI.h`), siklus hidup plugin (`OnLoad`, `OnPostLoad`, `OnUnload`, `OnReload`, `OnServerStopping`), dan konvensi thread safety. |
| **[Panduan Developer Plugin (`PLUGIN_DEVELOPMENT.md`)](PLUGIN_DEVELOPMENT.md)** | Panduan lengkap dari nol hingga produksi: CMake/GCC/Docker, Service Registry, Native UI Forms, WorldGen, packaging `.mpl`, dan keamanan hosting. |
| **[World Bridge & Web Profiler HTTP API (`WORLD_BRIDGE_AND_HTTP_API.md`)](WORLD_BRIDGE_AND_HTTP_API.md)** | Arsitektur jembatan C++ ↔ Behavior Pack (`@minecraft/server`), `scriptevent`, dan endpoint REST Web Profiler. |
| **[Kompatibilitas Versi BDS (`VERSION_COMPATIBILITY.md`)](VERSION_COMPATIBILITY.md)** | Daftar versi Bedrock Dedicated Server yang didukung dan kebijakan Rolling 4-Version. |
| **[Panduan Ringkas (`../PLUGIN_DEV_GUIDE.md`)](../PLUGIN_DEV_GUIDE.md)** | Ringkasan cepat (*quick-start*) membuat plugin MantleBDS dalam 1 halaman. |
