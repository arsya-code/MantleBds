# Standar Packaging Komunitas (`.mpl`), Companion RP/BP & `MantlePackApi`

MantleBDS mewajibkan seluruh plugin komunitas dikemas dalam format bundel standar **`.mpl`** di folder `mantle/plugins/`. File `.so` mentah ditolak secara otomatis oleh `PluginLoader` demi konsistensi metadata, keamanan pre-flight, dan dukungan aset Resource Pack / Behavior Pack.

---

## 1. Struktur Standar Bundel `.mpl`

```text
MyPlugin-1.0.0.mpl  (arsip ZIP STORE atau DEFLATE)
├── mantle-plugin.json          # WAJIB — metadata, apiVersion, depend, requiredCapabilities
├── bin/
│   └── linux-x64.so            # WAJIB — binary plugin native ELF64 x86_64
├── defaults/                   # OPSIONAL — auto-copy ke mantle/plugins/<Name>/ jika belum ada
│   ├── config.json
│   └── lang/
│       ├── id_ID.json
│       └── en_US.json
├── resource_pack/              # OPSIONAL — Resource Pack pendamping (wajib punya manifest.json)
│   ├── manifest.json
│   ├── textures/
│   └── sounds/
└── behavior_pack/              # OPSIONAL — Behavior Pack pendamping (wajib punya manifest.json)
    ├── manifest.json
    ├── items/
    └── blocks/
```

### Auto-Install & Auto-Cleanup Companion Packs (`mantle/managed_packs.json`)
- Saat `.mpl` menyertakan `resource_pack/` dan/atau `behavior_pack/`:
  1. Mantle mengekstraknya ke `resource_packs/mantle_pkg_<nama>/` dan `behavior_packs/mantle_pkg_<nama>/`.
  2. UUID & versi dari `manifest.json` didaftarkan secara aman (*append/update* UUID tersebut saja, tidak pernah menimpa pack lain milik admin) ke `worlds/<level-name>/world_resource_packs.json` dan `world_behavior_packs.json`.
  3. Tercatat di `mantle/managed_packs.json`. Saat `.mpl` dihapus dari `mantle/plugins/`, Mantle otomatis membersihkan direktori `mantle_pkg_*` dan entry UUID-nya di `world_*_packs.json`.
  4. Bila pack baru dipasang atau diperbarui, console mencatat peringatan: *"Pack baru/diperbarui dari '<Name>' terpasang — restart server 1x agar client Bedrock mengunduh aset."*
- **Keamanan:** Hash SHA-256 diverifikasi terhadap 1 file `.mpl` utuh (mode `strict`). Path traversal (`..`, path absolut, backslash), symlink di dalam ZIP, dan ukuran entry > 64 MiB otomatis ditolak.

---

## 2. Inspeksi Pra-Muat di Console Server (`mantle plugin inspect`)

Admin server dapat mengaudit file `.mpl` secara **read-only (tanpa `dlopen`)** sebelum menjalankan `mantle trust`:

```text
mantle plugin inspect MyPlugin-1.0.0.mpl
mantle trust MyPlugin-1.0.0.mpl
mantle plugin load MyPlugin-1.0.0.mpl
```

Output `mantle plugin inspect` menampilkan:
- **Format, Size, SHA-256, & Trust Status**
- **Bundle Check:** jumlah entry ZIP, binary, `defaults/`, `resource_pack=YES|NO`, serta `behavior_pack=YES (data-only)` atau `YES [WARN: contains scripts/*.js]` (transparan bila BP membawa skrip JS)
- **Manifest Check:** nama, versi, author, `apiVersion`, `minMantleVersion`
- **ELF Binary & GLIBC Max:** validasi `ELF64 x86_64`, entrypoint `Mantle_OnLoad`/`Mantle_GetInfo`/`Mantle_OnUnload`, versi `GLIBC_2.XX` maksimum, serta audit simbol sensitif
- **Live Capabilities Matrix:** status `[OK]` / `[MISSING]` untuk setiap `requiredCapabilities`
- **Verdict:** `READY TO LOAD`, `READY AFTER TRUST`, atau `BLOCKED`

---

## 3. CLI Validator & Packager untuk Developer (`scripts/mantle_sdk_check.py`)

```bash
# Kemas .so + mantle-plugin.json (+ opsional defaults/, resource_pack/, behavior_pack/) ke .mpl:
python3 scripts/mantle_sdk_check.py \
    --pack build/MyPlugin.so \
    --manifest mantle-plugin.json \
    --defaults defaults/ \
    --resource-pack resource_pack/ \
    --behavior-pack behavior_pack/ \
    --max-glibc 2.36 \
    -o dist/MyPlugin-1.0.0.mpl

# Validasi .mpl yang sudah jadi (tersedia flag --json untuk CI/marketplace):
python3 scripts/mantle_sdk_check.py dist/MyPlugin-1.0.0.mpl --max-glibc 2.36
```

---

## 4. Domain #24: `ctx->packs` (`MantlePackApi`)

**Stability:** `stable` | **Backend:** `pure` (100% pure C++, 0 hook BDS) | **Capability:** `MANTLE_CAP_PACKS` (`"packs"`)

### C ABI (`MantlePackApi` — 5 fungsi)

| Fungsi | Deskripsi |
|---|---|
| `getInstalledPacks(outArray, maxCount)` | Mengembalikan daftar `MantlePackInfo` seluruh Resource Pack & Behavior Pack yang terpasang (beserta status `activeInWorld`, `managedByPlugin`, `ownerPlugin`). |
| `isPackActive(uuid)` | Mengecek apakah UUID pack tertentu aktif di `world_resource_packs.json` / `world_behavior_packs.json`. |
| `isTexturePackRequired()` | Membaca `texturepack-required` dari `server.properties` (berguna agar plugin dapat memperingatkan admin bila client belum dipaksa mengunduh Resource Pack). |
| `getPluginPackStatus(pluginName)` | Mengembalikan `MantlePluginPackStatus`: `MANTLE_PACK_STATUS_NONE`, `MANTLE_PACK_STATUS_PENDING_RESTART`, atau `MANTLE_PACK_STATUS_ACTIVE`. |
| `getPluginPackUuids(pluginName, outRpUuid, rpCap, outBpUuid, bpCap)` | Mengambil UUID Resource Pack dan/atau Behavior Pack terkelola milik plugin. |

### C++17 Wrapper (`PackManager` — `server.packs()`)

```cpp
auto packs = g_server.packs();
if (packs.pluginPackStatus("MyShop") == MANTLE_PACK_STATUS_PENDING_RESTART) {
    g_server.logger().warn("MyShop", "Aset Resource Pack baru terpasang — silakan restart server 1x.");
}
if (!packs.isTexturePackRequired()) {
    g_server.logger().warn("MyShop", "Set texturepack-required=true di server.properties agar ikon custom tampil!");
}
auto [rpUuid, bpUuid] = packs.pluginPackUuids("MyShop");
if (!rpUuid.empty() && packs.isPackActive(rpUuid)) {
    g_server.logger().info("MyShop", "Resource Pack MyShop aktif!");
}
```

---

[← Kembali ke Indeks](README.md)
