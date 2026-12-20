# MantleBDS Community Plugin Starter Template

Template resmi untuk membangun plugin native C++17 untuk **MantleBDS (`MantleAPI v1`)**.

## Struktur Proyek
- `CMakeLists.txt` — Konfigurasi build out-of-tree (`-std=c++17 -fPIC -shared`).
- `src/Main.cpp` — Contoh plugin modern menggunakan `MantleAPI.hpp` (`ScopedConfig`, `ScopedListener`, `CommandBuilder`, `hasCapability`).
- `mantle-plugin.json` — Manifest sidecar opsional (copy sebagai `MantleStarterPlugin.manifest.json` di sebelah `.so`).
- `.github/workflows/build.yml` — Workflow CI Linux x64 GLIBC-kompatibel (`gcc:12-bookworm`) yang otomatis membuat `.so` dan checksum `.sha256`.

## Cara Build Lokal (Linux x64 / Docker)
```bash
cmake -S . -B build -DMANTLE_SDK_DIR=/path/to/MantleBDS/sdk/include
cmake --build build --parallel
```

## Instalasi ke Server MantleBDS (Wajib Bundel `.mpl`)

MantleBDS hanya memuat plugin dalam format bundel standar **`.mpl`** (arsip ZIP berisi `mantle-plugin.json`, `bin/linux-x64.so`, serta opsional `defaults/`, `resource_pack/`, dan `behavior_pack/`).

1. Kemas `.so` + `mantle-plugin.json` (+ opsional `defaults/`, `resource_pack/`, `behavior_pack/`) menjadi 1 file `.mpl` sekaligus validasi ABI/GLIBC/ELF:
   ```bash
   python3 /path/to/MantleBDS/scripts/mantle_sdk_check.py \
       --pack build/MantleStarterPlugin.so \
       --manifest mantle-plugin.json \
       -o dist/MantleStarterPlugin-1.0.0.mpl
   ```
2. Salin `MantleStarterPlugin-1.0.0.mpl` ke folder `mantle/plugins/` di server BDS.
3. Inspeksi pra-muat, beri trust (mode `strict`), lalu muat tanpa restart:
   ```text
   mantle plugin inspect MantleStarterPlugin-1.0.0.mpl
   mantle trust MantleStarterPlugin-1.0.0.mpl
   mantle plugin load MantleStarterPlugin-1.0.0.mpl
   ```
   Untuk reload setelah rebuild:
   ```text
   mantle plugin reload MantleStarterPlugin
   ```
