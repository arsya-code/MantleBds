# Kebijakan Kompatibilitas Versi BDS & `@minecraft/server`

MantleBDS didesain dengan arsitektur **Rolling 4-Version Window**: setiap rilis MantleBDS selalu menargetkan dukungan penuh untuk **versi BDS terbaru + 3 versi sebelumnya (maksimal 4 profil aktif)** di `signatures.json`.

## 1. Matriks Kompatibilitas Saat Ini

| MantleBDS | Mantle Inspector | BDS Profiles (`signatures.json`, maks 4) | `min_supported_bds` | `@minecraft/server` | `@minecraft/server-ui` | `min_engine_version` |
|-----------|------------------|------------------------------------------|---------------------|---------------------|------------------------|----------------------|
| `1.4.1` (current) | `1.4.1` | `1.26.71`, `1.26.70` | `1.26.70` | `1.17.0` | `1.3.0` | `[1, 21, 0]` |
| `1.4.0` | `1.4.0` | `1.26.71`, `1.26.70` | `1.26.70` | `1.17.0` | `1.3.0` | `[1, 21, 0]` |
| `1.3.0` | `1.3.0` | `1.26.71`, `1.26.70` | `1.26.70` | `1.17.0` | `1.3.0` | `[1, 21, 0]` |

> **Single Source of Truth Versi:** Acuan tunggal versi MantleBDS berada di file [`VERSION`](../VERSION). Menjalankan `./build.sh` otomatis meng-generate `core/config/MantleVersion.generated.h` (dipakai `Config.cpp` & `InspectorInstaller.h`) dan menyinkronkan `version` pada `addons/mantle_inspector/manifest.json` (+ `manifests/*.json`). Untuk menaikkan versi cukup jalankan `./build.sh --bump <X.Y.Z>`.

## 2. Perilaku `SignatureTable` di Luar Window 4 Versi

Dikelola oleh `SignatureTable::selectProfileForBdsVersion()` di `core/config/Config.cpp`:

- **`Verified`**: versi BDS cocok persis (atau prefix 3-bagian) dengan salah satu profil di `signatures.json`.
- **`UnverifiedNewer`**: versi BDS lebih baru dari profil tertinggi → AOB statis dimatikan dan beralih ke **Safe Auto-Calibrator**.
- **`UnsupportedOlder`**: versi BDS lebih lama dari `min_supported_bds` → AOB statis dimatikan dengan log peringatan agar server tetap aman tanpa crash.
- Jika `profiles.size() > kMaxSupportedBdsProfiles` (`4`), `ConfigManager::loadSignatures()` mencatat warning informatif tanpa menggagalkan startup.

## 3. Strategi Update API Mojang `@minecraft/server`

### A. Minor / Patch Update (`1.17` → `1.18`, dst.)
1. **Jangan langsung menaikkan `"version"` di `manifest.json`** ke versi terbaru jika BDS 2–3 versi di belakang belum memilikinya. Pack akan gagal dimuat di BDS versi lama.
2. Pertahankan `manifest.json` di **baseline stable terendah** yang tersedia di keempat versi BDS aktif.
3. Untuk memakai API opsional/baru tanpa mematahkan BDS lama, gunakan helper feature-detection di `addons/mantle_inspector/scripts/compat.js` (`hasMethod`, `safeCall`, `getApiTier`, `getInspectorCapabilities`) dengan konstanta `BRIDGE_PROTOCOL_VERSION` sebagai kontrak protokol JSON antara `mantle.so` ↔ `mantle_inspector`.

### B. Major Breaking Change (`1.x` → `2.0.0`)
Jika Mojang merilis breaking change major saat sebagian dari 4 versi BDS aktif masih berada di `1.x`:
1. Buat file manifest alternatif di `addons/mantle_inspector/manifests/v2.json` (UUID dan `version` pack Mantle tetap sama dengan `manifest.json`, hanya blok `dependencies` dan `min_engine_version` yang berbeda).
2. `build.sh` otomatis menyertakan seluruh file di `addons/mantle_inspector/manifests/*.json` ke dalam `core/diagnostics/InspectorAssets.h`.
3. `InspectorInstaller::ensureInstalled(bdsVersion)` tidak mengekstrak folder `manifests/` secara mentah ke server; ia hanya memilih isi `manifests/<tier>.json` untuk ditulis sebagai `behavior_packs/mantle_inspector/manifest.json` sesuai hasil `InspectorInstaller::selectManifestTier(bdsVersion)`.
4. Setelah seluruh 4 versi BDS aktif di window sudah mendukung `2.x`, jadikan isi `v2.json` sebagai `manifest.json` utama dan hapus `manifests/v2.json`.

## 4. Checklist Saat Mojang Merilis BDS Baru

1. Ekstrak & verifikasi signature AOB untuk versi BDS baru.
2. Tambahkan profil baru ke `writeDefaultSignatures()` di `core/config/Config.cpp`. Jika ada perbedaan layout struct/vtable terhadap default `core/hooks/BdsAbiOffsets.h`, tambahkan blok opsional `"offsets": { ... }` di dalam profil BDS tersebut.
3. Jika jumlah profil menjadi **5**, hapus profil tertua dan naikkan `min_supported_bds` ke profil tertua yang tersisa.
4. Periksa apakah `@minecraft/server` / `@minecraft/server-ui` mengalami minor update atau major breaking change (ikuti Bagian 3).
5. Jalankan server uji lalu cek output `mantle info` — pastikan baris `ABI Offsets` tidak menampilkan status `FAIL_SAFE`.
6. Perbarui tabel matriks di dokumen ini dan `CHANGELOG.md`.
7. Jalankan `./build.sh --test` (atau `./build.sh --bookworm --test --release` untuk rilis/VPS) — sanity check di `build.sh` otomatis memverifikasi kesamaan versi dari file `VERSION` dan batas maksimal 4 profil.

## 5. Kontrak Skema Config Modular (`mantle/config/*.json`)

Setiap file konfigurasi terpisah (`optimization.json`, `anti_xray.json`, `fake_seed.json`, `anti_dupe.json`, `api_debug.json`) dan `mantle/config.json` mengevaluasi `config_version` **masing-masing** terhadap template default-nya di `core/config/Config.cpp`. Jika hanya satu file config yang dinaikkan versi skemanya, file config lain tidak ikut di-backup ke `.old` maupun dimigrasi ulang.
