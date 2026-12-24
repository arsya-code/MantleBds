# 01. Memulai Pengembangan Plugin MantleBDS (`MantleAPI v1`)

Panduan ini mencakup siklus hidup plugin, kompilasi Linux x64, jaminan kompatibilitas ABI, aturan *thread-safety*, serta kebijakan keamanan hosting di **MantleBDS v1.4.0**.

---

## 1. Siklus Hidup Plugin (Exported Symbols)

Setiap plugin MantleBDS adalah *shared library* ELF Linux x64 (`.so`) yang diletakkan di direktori `mantle/plugins/`. `PluginLoader` memuat simbol-simbol `extern "C"` berikut melalui `dlsym`:

| Simbol | Status | Signature | Kapan Dipanggil |
|---|---|---|---|
| `Mantle_GetInfo` | **Wajib** | `const MantlePluginInfo* Mantle_GetInfo(void)` | Saat fase pemindaian & *topological sort* dependensi (`depend`/`softDepend`). Pointer yang dikembalikan harus hidup selama plugin dimuat (`static const`). |
| `Mantle_OnLoad` | **Wajib** | `bool Mantle_OnLoad(const MantleServerContext* ctx)` | Saat server mulai. Daftarkan permission, event, command, dan publish service di sini. Kembalikan `true` jika sukses, `false` untuk membatalkan pemuatan plugin. |
| `Mantle_OnPostLoad` | Opsional | `void Mantle_OnPostLoad(const MantleServerContext* ctx)` | Setelah **seluruh** plugin selesai menjalankan `Mantle_OnLoad()`. Ideal untuk mengambil service dari plugin lain via `ctx->services->getService()`. |
| `Mantle_OnUnload` | Disarankan | `void Mantle_OnUnload(void)` | Saat server shutdown bersih atau plugin di-unload. Lepaskan semua listener, task, service, database handle, dan memori dinamis (otomatis jika menggunakan RAII `Scoped*` dari `MantleAPI.hpp`). |

### Urutan Pemuatan & Dependensi (`depend` / `softDepend`)

`MantlePluginInfo` mendukung urutan pemuatan deterministik ala `plugin.yml` di Paper:
- **`depend`**: Daftar nama plugin wajib. Jika salah satu tidak ditemukan atau gagal load, plugin Anda akan dilewati dengan log error.
- **`softDepend`**: Daftar nama plugin opsional. Jika ada, plugin tersebut akan dimuat lebih dulu sebelum plugin Anda.
- Deteksi *circular dependency* dilakukan secara otomatis oleh `PluginLoader`.

---

## 2. Validasi Versi & ABI Stability

`MantleServerContext` dan seluruh 21 sub-interface dirancang agar *forward-compatible*:

```cpp
bool Mantle_OnLoad(const MantleServerContext* ctx) {
    if (!ctx || ctx->apiVersion != MANTLE_API_VERSION) {
        return false;
    }
    if (ctx->structSize < sizeof(MantleServerContext)) {
        // Beberapa sub-interface baru mungkin tidak tersedia pada runtime lebih lama
    }
    // Selalu periksa pointer sub-interface & pointer fungsi sebelum memanggil di C ABI mentah:
    if (ctx->players && ctx->players->sendMessage) {
        ctx->players->sendMessage("Steve", "Halo!");
    }
    return true;
}
```

Jika menggunakan wrapper C++17 `mantle::sdk::Server(ctx)`, pengecekan `ctx`, `apiVersion`, dan pointer sub-interface sudah ditangani secara aman di balik layar.

---

## 3. Setup Build (g++ & CMake)

### A. Kompilasi Cepat dengan `g++`
```bash
g++ -std=c++17 -O2 -shared -fPIC \
    -I/path/to/MantleBDS/sdk/include \
    MyPlugin.cpp \
    -o mantle/plugins/MyPlugin.so
```

### B. Setup `CMakeLists.txt`
```cmake
cmake_minimum_required(VERSION 3.16)
project(MyMantlePlugin LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(MyPlugin SHARED src/MyPlugin.cpp)
target_include_directories(MyPlugin PRIVATE "${CMAKE_SOURCE_DIR}/sdk/include")

# Hilangkan prefix "lib" agar output menjadi MyPlugin.so
set_target_properties(MyPlugin PROPERTIES
    PREFIX ""
    CXX_VISIBILITY_PRESET hidden
)
```

> **Tip Kompatibilitas Linux (GLIBC):** Jika plugin didistribusikan ke berbagai panel hosting (Ubuntu 20.04/22.04/24.04, Debian 11/12/13), kompilasi di container Ubuntu 20.04 / Debian 11 agar simbol GLIBC tetap kompatibel di distro yang lebih baru.

---

## 4. Aturan Thread-Safety

| Operasi | Main Server Thread | Async Worker Thread (`scheduler->runTaskAsync` / HTTP / DB callback) |
|---|---|---|
| `ctx->logger->*` | Aman | Aman |
| `ctx->scheduler->runTask*` | Aman | Aman (gunakan `runTask` untuk marshal balik ke Main Thread) |
| `ctx->storage->*`, `ctx->database->*`, `ctx->http->*` | Aman | Aman (hindari query sync DB yang berat di Main Thread!) |
| `ctx->worlds->*`, `ctx->entities->*`, `ctx->players->*` | **Aman (Wajib)** | **Jangan dipanggil langsung** — marshal dulu ke Main Thread via `scheduler->runTask` |
| `ctx->ui->*`, `ctx->scoreboard->*`, `ctx->commands->dispatch` | **Aman (Wajib)** | Marshal ke Main Thread |

> **Best Practice Database & HTTP:** Untuk `ctx->database`, aktifkan `setMainThreadCallbacks(handle, true)` agar callback query otomatis dikirim kembali di Main Thread, sehingga Anda bisa langsung memanggil `players->sendMessage()` atau `ui->showActionForm()` tanpa race condition.

---

## 5. Keamanan Hosting (`MANTLE_PLUGIN_MODE`)

MantleBDS menerapkan perlindungan *hosting-grade* secara default:

1. **Mode Plugin (`MANTLE_PLUGIN_MODE` / `config.json`):**
   - `open` — Memuat semua `.so` di `mantle/plugins/` (tetap menjalankan audit SHA-256 & izin file).
   - `strict` — Hanya memuat plugin yang hash SHA-256-nya terdaftar di `mantle/trusted_plugins.txt` atau environment variable `MANTLE_TRUSTED_PLUGINS`.
   - `off` — Menonaktifkan seluruh pemuatan plugin eksternal.
   - Environment variable `MANTLE_PLUGIN_MODE` (mis. dari Pterodactyl Egg) selalu mengalahkan `mantle/config.json`.
2. **Audit File & Simbol ELF:**
   - Menolak file symlink dan file dengan permission berbahaya (`chmod 777` / world-writable).
   - Mendeteksi simbol ELF sensitif (`system`, `popen`, `execve`, `mprotect`).
3. **Blokir `ctx->unsafe` Default:**
   - `ctx->unsafe->scanSignature` dan `ctx->unsafe->installHook` diblokir secara default (`PrivilegedHooks: BLOCKED`) agar plugin pihak ketiga tidak bisa memodifikasi memori proses BDS secara sewenang-wenang.

---

## 6. Direktori Data Plugin

Gunakan `ctx->diagnostics->getPluginDataDir("NamaPlugin", buf, sizeof(buf))` (atau `server.diagnostics().getPluginDataDir("NamaPlugin")`) untuk mendapatkan direktori penyimpanan resmi plugin di `mantle/plugins/<NamaPlugin>/` guna menyimpan konfigurasi JSON, file SQLite, atau cache lokal.

---

## 7. Manifest Eksternal (`mantle-plugin.json`), Capability Check & Dev Hot-Reload

1. **Manifest Sidecar Opsional (`<stem>.manifest.json` atau `<stem>/mantle-plugin.json`):**
   Plugin dapat menyertakan file manifest JSON di sebelah `.so` dengan field `name`, `version`, `author`, `description`, `website`, `license`, `minMantleVersion`, `apiVersion`, `depend` (mendukung semver `>=`, mis. `"CoreLib>=1.0.0"`), `softDepend`, dan `requiredCapabilities`.
2. **Deteksi Kapabilitas Runtime (`hasCapability`):**
   Gunakan `server.hasCapability(MANTLE_CAP_NATIVE_UI_PACKETS)` atau `server.hasCapability("tls_openssl")` untuk *graceful degradation* lintas versi BDS.
3. **Auto-Cleanup & Dev Hot-Reload:**
   MantleBDS melacak resource milik tiap plugin secara otomatis (`PluginOwnershipRegistry`) dan membersihkannya saat unload/disable. Saat pengembangan, Anda dapat memuat ulang plugin tanpa restart penuh BDS via console:
   ```text
   mantle plugin load MyPlugin.so
   mantle plugin reload MyPlugin
   mantle plugin unload MyPlugin
   ```
4. **Community Starter Template:**
   Lihat proyek siap-pakai di `examples/community_starter/` (lengkap dengan `CMakeLists.txt`, `mantle-plugin.json`, `src/Main.cpp`, dan GitHub Actions CI Linux x64).
