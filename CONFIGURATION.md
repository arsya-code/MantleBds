# Panduan Konfigurasi MantleBDS (`mantle/config.json`)

Semua pengaturan utama **MantleBDS** tersimpan di file `mantle/config.json` yang dibuat otomatis saat server pertama kali dijalankan.

> **Auto-Migrasi Config (`ConfigMigrator`):** Setiap kali kamu memperbarui `mantle.so` ke versi terbaru, MantleBDS otomatis menambahkan opsi-opsi baru ke `mantle/config.json` **tanpa menghapus atau menimpa settingan lamamu** (backup otomatis disimpan di `mantle/config.json.bak`).

---

## 1. Setup Web Viewer / Live Profiler (`web_viewer`)

Web Profiler bawaan **nonaktif secara default (`0%` beban)** dan hanya mengikat ke `127.0.0.1` demi keamanan.

```json
"web_viewer": {
  "enabled": false,
  "bind_address": "127.0.0.1",
  "port": 19136,
  "public_host": "",
  "rate_limit_per_min": 120,
  "auto_install_inspector": true
}
```

### Cara Mengakses Web Profiler dari Browser (VPS / Pterodactyl / Calagopus)
1. Buka port tambahan di panel hosting / firewall VPS kamu (contoh: `19136` TCP).
2. Ubah `"bind_address": "0.0.0.0"` di `mantle/config.json` (jika ingin mengakses langsung dari internet) dan sesuaikan `"port"` dengan alokasi port panelmu.
   - *(Opsional)* Jika IP publik tidak terdeteksi otomatis, isi `"public_host": "IP_ATAU_DOMAIN_KAMU"`.
   - *(Lebih aman)* Biarkan `"bind_address": "127.0.0.1"` lalu akses via SSH Tunnel (`ssh -L 19136:127.0.0.1:19136 user@vps`).
3. Jalankan `mantle reload` atau restart server, lalu ketik di konsol:
   ```text
   mantle profiler start
   ```
4. Salin URL lengkap beserta `?token=...` yang muncul di konsol ke browser. Token acak 256-bit tersimpan aman di `mantle/web_token` (`chmod 600`).
5. Setelah selesai memantau, ketik `mantle profiler stop` untuk mematikan Web Viewer & menyimpan laporan HTML ke `mantle/reports/`.

---

## 2. Setup Hide Seed (`fake_seed`)

Menyembunyikan seed asli world agar player tidak bisa memakai pencari struktur/biome (Chunkbase, dll.).

```json
"fake_seed": {
  "enabled": false,
  "mode": "random",
  "seed": 0,
  "per_player_random": false
}
```

- **`enabled`**: Ubah ke `true` untuk mengaktifkan.
- **`mode`**:
  - `"random"` — menghasilkan seed palsu acak setiap server menyala.
  - `"fixed"` — menggunakan angka seed dari field `"seed"` (contoh: `"seed": 999`).
- **`per_player_random`**: Jika `true` (pada mode `"random"`), setiap player yang login mendapat seed palsu berbeda.
- **Kontrol cepat via konsol:** `mantle fakeseed on`, `mantle fakeseed off`, `mantle fakeseed set <angka>`, `mantle fakeseed random`.

> **PENTING (`server.properties`):** Pastikan `client-side-chunk-generation-enabled=false` di `server.properties` lalu restart server. Jika bernilai `true`, MantleBDS otomatis menahan `fake_seed` demi mencegah bug terrain/chunk mismatch di client.

---

## 3. Setup Native Anti-Xray (`anti_xray`)

Melindungi ore dari resource pack / client X-ray langsung di level paket chunk BDS.

```json
"anti_xray": {
  "enabled": false,
  "mode": 1,
  "max_y_overworld": 64,
  "max_y_nether": 128,
  "update_radius": 2,
  "fake_ore_density": 1.0,
  "obfuscate_chunk_edges": false
}
```

- **`enabled`**: Ubah ke `true` untuk mengaktifkan.
- **`mode`**:
  - **`1` (*Hide Ores*)**: Menyembunyikan ore yang tertutup blok padat agar tampak seperti batu/deepslate biasa. *(Catatan: Mode 1 saat ini masih terus disempurnakan di rilis mendatang.)*
  - **`2` (*Fake Ores*)**: Mengisi blok padat di bawah tanah (Overworld & Nether) dengan ore palsu secara penuh sehingga pengguna X-ray tidak dapat membedakan ore asli dan palsu. **Direkomendasikan untuk proteksi maksimal.**
- **`max_y_overworld` / `max_y_nether`**: Batas ketinggian Y maksimal yang diproses Anti-Xray.
- **`update_radius`**: Radius blok yang langsung di-reveal otomatis saat player menghancurkan/membuka blok di dekat ore.
- **`fake_ore_density`**: Kepadatan ore palsu pada Mode 2 (`0.1` – `1.0`).
- **Kontrol cepat via konsol:** `mantle antixray on`, `mantle antixray off`, `mantle antixray mode 1`, `mantle antixray mode 2`, `mantle antixray stats`.

> **Saran (`server.properties`):** Set `client-side-chunk-generation-enabled=false` di `server.properties` agar chunk baru selalu melewati Anti-Xray server sebelum dikirim ke client.

---

## 4. Setup Built-in Anti-Dupe (`anti_dupe`)

Mencegah metode duplikasi item umum di Bedrock Edition (nonaktif secara default agar `0%` overhead bila tidak dipakai).

```json
"anti_dupe": {
  "enabled": false,
  "block_bundle_redstone": true,
  "block_piston_container": true,
  "block_concurrent_container": true,
  "block_portal_container": true,
  "block_illegal_stacks": true,
  "action": "warn",
  "tempban_duration_sec": 3600,
  "kick_message": "Terdeteksi percobaan duplikasi item ({type}).",
  "ban_message": "Akun Anda di-ban karena percobaan duplikasi item ({type})."
}
```

- **Proteksi yang tersedia:**
  - `block_bundle_redstone`: Memblokir celah duplikasi Bundle + Dropper/Hopper Redstone Clock.
  - `block_piston_container`: Memblokir piston yang mendorong container berisi Bundle (shulker/furnace normal tetap aman).
  - `block_concurrent_container`: Mencegah dua player mengeksploitasi container yang sama secara bersamaan.
  - `block_portal_container`: Mencegah eksploitasi container di dekat portal.
  - `block_illegal_stacks`: Membersihkan item dengan jumlah stack tidak wajar.
- **Pilihan `action` (hukuman saat terdeteksi):**
  - `"warn"` — blokir aksi & catat ke `mantle/logs/antidupe.log` (default aman).
  - `"kick"` — blokir + kick player menggunakan `kick_message`.
  - `"tempban"` — blokir + ban sementara selama `tempban_duration_sec` detik (minimal `60`) + kick menggunakan `ban_message`.
  - `"ban"` — blokir + ban permanen + kick menggunakan `ban_message`.
  - `"ban-ip"` — blokir + ban IP & ban akun + kick menggunakan `ban_message`.
- **Placeholder pesan (`kick_message` & `ban_message`):** `{player}`, `{type}`, `{detail}`.
- **Kontrol cepat via konsol:** `mantle antidupe on|off|status`, `mantle antidupe action <warn|kick|tempban|ban|ban-ip>`.

---

## 5. Manajemen BanList (Konsol)

Data ban tersimpan permanen di `mantle/bans.json` dan ditegakkan otomatis setiap kali player mencoba login kembali.

| Perintah Konsol | Fungsi |
| --- | --- |
| `mantle banlist` | Menampilkan semua player/IP yang sedang di-ban beserta sisa durasi `tempban` & alasan |
| `mantle ban <nama> [alasan]` | Ban permanen player dan langsung mengeluarkannya dari server |
| `mantle tempban <nama> <detik> [alasan]` | Ban sementara player (otomatis bebas setelah durasi berakhir) |
| `mantle unban <nama\|xuid\|ip>` | Mencabut ban player/XUID/IP dari BanList |

---

## 6. Setup ChunkGuard (`chunk_guard`)

Menjaga chunk agar tidak membeku akibat peternakan mob ekstrem atau tumpukan item drop.

```json
"chunk_guard": {
  "enabled": true,
  "max_mobs_per_chunk": 100,
  "max_items_per_chunk": 100,
  "interval_sec": 10,
  "item_policy": "merge_only",
  "max_chunks_per_tick": 6
}
```

- **`item_policy`**:
  - `"merge_only"` *(default aman)* — hanya menggabungkan item stackable tanpa menghapus item berharga/non-stackable.
  - `"cull_excess"` *(opt-in)* — memangkas kelebihan item biasa di atas batas `max_items_per_chunk` sambil tetap melindungi item berharga.
- **`max_chunks_per_tick`**: Batas chunk yang dipindai per tick agar tidak menyebabkan spike.
- Jika `"enabled": false`, ChunkGuard tidak akan dijalankan sama sekali sejak startup.

---

## 7. Keamanan Plugin (`plugins`)

```json
"plugins": {
  "enabled": true,
  "security_mode": "strict",
  "allow_privileged_hooks": false
}
```

- **`security_mode`**:
  - `"strict"` *(default aman)* — hanya memuat plugin `.so` yang sudah disetujui hash SHA-256-nya lewat perintah `mantle trust <NamaPlugin.so>`.
  - `"open"` — memuat semua `.so` di `mantle/plugins/` sambil tetap mencatat audit simbol ELF & SHA-256.
  - `"off"` — menonaktifkan pemuatan plugin eksternal.
- Pengelola hosting dapat mengunci mode ini melalui environment variable `MANTLE_PLUGIN_MODE=strict|open|off`.

---

## 8. Ringkasan Perintah Konsol `mantle`

- `mantle help` — Daftar semua perintah MantleBDS
- `mantle tps` / `mantle health` / `mantle stats` / `mantle profile` — Pantau performa real-time
- `mantle profiler start|stop` / `mantle web [on|off]` — Kontrol Live Web Profiler
- `mantle preset <smp|ramai|anarchy|vanilla>` — Terapkan preset optimasi 1-klik
- `mantle guard [on|off]` — Kontrol Per-Chunk Mob & Item Guard
- `mantle fakeseed [status|on|off|set <seed>|random]` — Kontrol Hide Seed
- `mantle antixray [status|on|off|mode <1|2>|stats]` — Kontrol Native Anti-Xray
- `mantle antidupe [status|on|off|stats|action <warn|kick|tempban|ban|ban-ip>]` — Kontrol Anti-Dupe
- `mantle banlist` / `mantle ban` / `mantle tempban` / `mantle unban` — Manajemen BanList
- `mantle plugins` / `mantle trust <file.so>` / `mantle hooks` — Manajemen plugin & hook
- `mantle trim` / `mantle reload` — Bersihkan RAM heap / muat ulang `config.json`
