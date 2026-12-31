# Panduan Konfigurasi Lengkap MantleBDS (`mantle/config.json` & `mantle/config/*.json`)

> **🇮🇩 Bahasa Indonesia** | [🇺🇸 English](CONFIGURATION.en.md)

Semua pengaturan **MantleBDS** dibuat otomatis saat server pertama kali menyala dan dipisah secara modular agar rapi & mudah dikelola:

- `mantle/config.json` — Pengaturan inti (`language`, `optimizer_enabled`, `memory_trim`, `tps_guard`, `web_viewer`, `plugins`, `console_commands_enabled`)
- `mantle/config/optimization.json` — Pengaturan optimasi (`entity_optimizer`, `chunk_guard`, `idle_stroll_throttle`, `villager_optimizer`, `hopper_optimizer`, `physics_throttle`)
- `mantle/config/anti_xray.json` — Pengaturan Native Anti-Xray (`anti_xray`)
- `mantle/config/fake_seed.json` — Pengaturan Hide Seed (`fake_seed`)
- `mantle/config/api_debug.json` — Pengaturan API Debugger untuk developer Mantle & plugin (`api_debug`, default nonaktif / 0% overhead)
- `mantle/lang/id.lang` & `mantle/lang/en.lang` — File bahasa eksternal format `.lang` (`key=Value`). Bebas diedit atau tambah bahasa custom `mantle/lang/<kode>.lang`, lalu jalankan `mantle reload` tanpa restart.

> **Auto-Migrasi & Versi Config (`config_version` + `mantle_version`):** Setiap file config menyimpan `"config_version"` dan `"mantle_version"`. Saat update `mantle.so` ke versi baru dengan key baru, seluruh value lamamu otomatis dipertahankan ke file baru dan file lama otomatis di-rename menjadi `*.json.old`. Perintah konsol (`mantle lang`, `mantle guard`, `mantle antidupe`, `mantle preset`) juga otomatis menyimpan perubahan ke file config terkait.

---

## 1. Pengaturan Umum (`mantle/config.json`)

| Key | Default | Fungsi |
| --- | --- | --- |
| `config_version` | `2` | Versi skema konfigurasi internal MantleBDS (untuk auto-migrasi aman ke `*.json.old`) |
| `mantle_version` | `"1.4.1"` | Versi MantleBDS pembuat file konfigurasi |
| `language` | `"id"` | Kode bahasa file `.lang` di `mantle/lang/<kode>.lang` (`"id"`, `"en"`, atau custom). Bisa diubah langsung via `mantle lang <kode>` |
| `optimizer_enabled` | `true` | Saklar utama seluruh mesin optimasi (RAM trimmer, EAR, collision cap, idle-stroll, hopper, physics) |
| `console_commands_enabled` | `true` | Mengaktifkan perintah konsol `mantle ...` |
| `plugins_enabled` | `true` | Mengaktifkan pemuatan plugin native `.so` dari `mantle/plugins/` |
| `auto_install_inspector` | `true` | Otomatis memasang & mendaftarkan Behavior Pack `mantle_inspector` (World Inspector, ChunkGuard, Anti-Dupe, reveal Anti-Xray) tanpa menimpa pack lain |

---

## 2. Optimasi RAM (`memory_trim`)

```json
"memory_trim": {
  "enabled": true,
  "interval_sec": 300,
  "high_watermark_mb": 0,
  "tune_allocator": true
}
```

| Key | Default | Fungsi |
| --- | --- | --- |
| `enabled` | `true` | Mengaktifkan pembersihan RAM heap glibc adaptif (`malloc_trim`) di background |
| `interval_sec` | `300` | Interval pemeriksaan pembersihan RAM (dalam detik, minimal `60`s cooldown dan otomatis ditunda saat server sibuk `MSPT >= 30 ms`) |
| `high_watermark_mb` | `0` | Batas RAM darurat (MiB) untuk memicu trim lebih cepat (`0` = nonaktif) |
| `tune_allocator` | `true` | Mengoptimalkan allocator glibc (`M_ARENA_MAX=4`, `M_TRIM/MMAP_THRESHOLD=4MB`) agar RAM server tidak cepat membengkak |

---

## 3. Penjaga TPS (`tps_guard`)

```json
"tps_guard": {
  "yellow_zone_mspt": 35.0,
  "red_zone_mspt": 43.0
}
```

| Key | Default | Fungsi |
| --- | --- | --- |
| `yellow_zone_mspt` | `35.0` | Ambang MSPT masuk **Zona Kuning** (mulai menurunkan beban AI & kolisi mob secara halus) |
| `red_zone_mspt` | `43.0` | Ambang MSPT masuk **Zona Merah** (throttling agresif, penundaan chunk save sementara, dan trim RAM otomatis untuk menjaga TPS tetap `20.00`) |

---

## 4. Optimasi Mob & AI (`entity_optimizer`)

```json
"entity_optimizer": {
  "ear_enabled": true,
  "ear_near_range": 16,
  "ear_near_divisor": 2,
  "ear_mid_range": 28,
  "ear_mid_divisor": 4,
  "ear_freeze_range": 40,
  "ear_far_divisor": 6,
  "ear_activation_range": 28,
  "ear_idle_skip_interval": 4,
  "idle_stroll_throttle": true,
  "idle_stroll_divisor": 3,
  "collision_cap_enabled": true,
  "max_collisions_per_tick": 2,
  "bypass_collision_limit_on_player": true,
  "villager_trading_hall_opt": true,
  "villager_trading_hall_divisor": 4,
  "stationary_mob_divisor": 4,
  "hopper_optimizer_enabled": true,
  "hopper_green_divisor": 1,
  "hopper_yellow_divisor": 3,
  "hopper_red_divisor": 6,
  "physics_throttle_enabled": true,
  "crammed_cell_threshold": 8,
  "crammed_cell_divisor": 2,
  "protect_non_vanilla_namespaces": true,
  "protect_named_entities": true,
  "ignored_namespaces": ["custom", "boss", "decor"],
  "ignored_entities": ["minecraft:ender_dragon", "minecraft:wither", "minecraft:warden"]
}
```

| Key | Default | Fungsi |
| --- | --- | --- |
| `ear_enabled` | `true` | Mengaktifkan **True Native Tiered Distance EAR & NoAI** (mengatur frekuensi AI mob sesuai jarak ke player tanpa efek slowness palsu) |
| `ear_near_range` / `ear_near_divisor` | `16` / `2` | Mob dalam jarak `<= 16` blok menjalankan AI setiap `1/2` tick (set divisor ke `1` jika ingin AI 100% penuh di dekat player) |
| `ear_mid_range` / `ear_mid_divisor` | `28` / `4` | Mob di jarak `16..28` blok menjalankan AI setiap `1/4` tick |
| `ear_freeze_range` / `ear_far_divisor` | `40` / `6` | Mob di jarak `28..40` blok menjalankan AI setiap `1/6` tick; di luar `> 40` blok masuk **True Native NoAI** (benar-benar diam) |
| `ear_activation_range` / `ear_idle_skip_interval` | `28` / `4` | Parameter cadangan aktivasi & interval idle AI |
| `idle_stroll_throttle` / `idle_stroll_divisor` | `true` / `3` | Mengurangi pathfinding jalan-jalan acak mob saat idle (`1/3` kesempatan di Zona Hijau) |
| `collision_cap_enabled` / `max_collisions_per_tick` | `true` / `2` | Membatasi dorongan kolisi per-entity per-tick di kandang padat (dengan *Round-Robin Fairness*) agar ratusan mob tidak membuat CPU melonjak |
| `bypass_collision_limit_on_player` | `true` | Player (dan mob dalam radius 1.8 blok dari player) tetap menerima dorongan kolisi penuh agar gameplay terasa natural |
| `villager_trading_hall_opt` / `villager_trading_hall_divisor` | `true` / `4` | Mengurangi beban AI trading hall villager (`DwellerSystem` & villager diam di 1×1) tanpa merusak restock atau trading |
| `stationary_mob_divisor` | `4` | Menurunkan frekuensi AI untuk mob yang diam terus-menerus di kotak 1×1 |
| `hopper_optimizer_enabled` / `hopper_*_divisor` | `true` / `1, 3, 6` | Pengaturan tick hopper adaptif (Zona Hijau `1` = 100% kecepatan vanilla, Kuning `3`, Merah `6`) |
| `physics_throttle_enabled` / `crammed_cell_*` | `true` / `8, 2` | Mengurangi kalkulasi fisika/gerakan pada sel 4×4 yang berisi mob menumpuk (`>= 8` mob per sel) |
| `protect_non_vanilla_namespaces` | `true` | Melindungi seluruh mob custom Add-on (bukan `minecraft:`) agar tidak terkena throttling |
| `protect_named_entities` | `true` | Melindungi mob yang memiliki NameTag agar tetap normal |
| `ignored_namespaces` | `["custom", ...]` | Daftar namespace tambahan yang selalu dikecualikan dari throttling |
| `ignored_entities` | `["minecraft:ender_dragon", ...]` | Daftar entity spesifik (Boss, dll.) yang selalu berjalan 100% penuh |

---

## 5. Setup Web Viewer / Live Profiler (`web_viewer`)

Web Profiler **nonaktif secara default (`0%` beban)** dan mengikat ke `127.0.0.1` demi keamanan.

```json
"web_viewer": {
  "enabled": false,
  "bind_address": "127.0.0.1",
  "port": 19136,
  "public_host": "",
  "rate_limit_per_min": 120
}
```

| Key | Default | Fungsi |
| --- | --- | --- |
| `enabled` | `false` | Jika `true`, Web Profiler otomatis aktif saat server menyala (disarankan `false`, nyalakan manual saat perlu dengan `mantle profiler start`) |
| `bind_address` | `"127.0.0.1"` | Alamat bind HTTP server (`"127.0.0.1"` hanya lokal/SSH tunnel; ubah ke `"0.0.0.0"` agar bisa dibuka dari internet via port panel/VPS) |
| `port` | `19136` | Port TCP untuk Web Viewer (sesuaikan dengan port tambahan di Pterodactyl / Calagopus / firewall VPS) |
| `public_host` | `""` | IP atau domain publik manual bila deteksi IP publik otomatis tidak sesuai |
| `rate_limit_per_min` | `120` | Batas maksimal request HTTP per menit per IP |

### Cara Membuka Web Profiler
1. Pastikan port TCP (misal `19136`) sudah dibuka di panel hosting / firewall VPS.
2. Ubah `"bind_address": "0.0.0.0"` di `mantle/config.json` lalu ketik `mantle reload` (atau restart server).
3. Ketik di konsol: `mantle profiler start`
4. Buka URL lengkap beserta `?token=...` yang tampil di konsol (token 256-bit tersimpan di `mantle/web_token`).
5. Ketik `mantle profiler stop` setelah selesai untuk mematikan Web Viewer & menyimpan laporan HTML di `mantle/reports/`.

---

## 6. Setup ChunkGuard (`chunk_guard`)

Menjaga chunk dari tumpukan mob atau item drop ekstrem.

```json
"chunk_guard": {
  "enabled": true,
  "max_mobs_per_chunk": 100,
  "max_items_per_chunk": 100,
  "check_interval_sec": 10,
  "item_cleanup_policy": "merge_only",
  "max_chunks_per_tick": 6
}
```

| Key | Default | Fungsi |
| --- | --- | --- |
| `enabled` | `true` | Mengaktifkan/mematikan ChunkGuard (`false` = benar-benar nonaktif sejak boot) |
| `max_mobs_per_chunk` | `100` | Batas mob biasa per chunk (Boss, Villager, Pet, NameTag, & mob Add-on dilindungi) |
| `max_items_per_chunk` | `100` | Ambang jumlah item drop per chunk sebelum penggabungan/pembersihan berjalan |
| `check_interval_sec` | `10` | Interval pemindaian ChunkGuard (detik) |
| `item_cleanup_policy` | `"merge_only"` | `"merge_only"` = hanya menggabungkan stack item (paling aman, tidak pernah menghapus item berharga); `"cull_excess"` = memangkas kelebihan item biasa di atas batas |
| `max_chunks_per_tick` | `6` | Batas jumlah chunk yang diproses per tick agar pemindaian tidak menimbulkan lag spike |

---

## 7. Setup Hide Seed (`fake_seed`)

Menyembunyikan seed asli world agar tidak bisa disalin player atau dimasukkan ke pencari struktur/biome.

```json
"fake_seed": {
  "enabled": false,
  "mode": "random",
  "seed": 0,
  "per_player_random": false
}
```

| Key | Default | Fungsi |
| --- | --- | --- |
| `enabled` | `false` | Ubah ke `true` untuk menyembunyikan seed asli world |
| `mode` | `"random"` | `"random"` = seed acak setiap start; `"fixed"` = memakai angka pasti dari field `seed` |
| `seed` | `0` | Angka seed palsu yang ditampilkan ke client saat `mode` bernilai `"fixed"` (contoh: `999`) |
| `per_player_random` | `false` | Jika `true` (pada mode `"random"`), setiap player menerima seed palsu yang berbeda-beda |

> **PENTING (`server.properties`):** Wajib set `client-side-chunk-generation-enabled=false` di `server.properties` lalu restart server. Jika masih `true`, MantleBDS otomatis menahan `fake_seed` demi mencegah chunk mismatch di client.

### Preview Hide Seed
| Sebelum (`fake_seed.enabled: false`) | Sesudah (`fake_seed.enabled: true`, `mode: "fixed"`, `seed: 999`) |
| :---: | :---: |
| ![Config Fake Seed OFF](assets/showcase/fake-seed-config-off.png) | ![Config Fake Seed ON](assets/showcase/fake-seed-config-on.png) |
| ![Seed Asli](assets/showcase/fake-seed-before.png) | ![Seed Palsu 999](assets/showcase/fake-seed-after.png) |

---

## 8. Setup Native Anti-Xray (`anti_xray`)

Melindungi ore dari resource pack / client X-ray langsung di level paket chunk BDS.

```json
"anti_xray": {
  "enabled": false,
  "mode": 1,
  "max_y_overworld": 64,
  "max_y_nether": 128,
  "update_radius": 2,
  "obfuscate_chunk_edges": false,
  "hidden_blocks": [ ... ],
  "replacement_blocks": [ ... ]
}
```

| Key | Default | Fungsi |
| --- | --- | --- |
| `enabled` | `false` | Ubah ke `true` untuk mengaktifkan Native Anti-Xray |
| `mode` | `1` | **`1` (*Hide Ores*)**: menyembunyikan sebagian ore tersembunyi *(masih tahap penyempurnaan di rilis berikutnya)*; **`2` (*Fake Ores*)**: memenuhi dinding batu/deepslate/netherrack dengan fake ore di Overworld & Nether **(rekomendasi)** |
| `max_y_overworld` | `64` | Ketinggian Y maksimal di Overworld yang diproses Anti-Xray |
| `max_y_nether` | `128` | Ketinggian Y maksimal di Nether yang diproses Anti-Xray |
| `update_radius` | `2` | Radius blok yang langsung di-reveal otomatis saat player menghancurkan/membuka blok di sekitar ore |
| `obfuscate_chunk_edges` | `false` | Apakah ikut mengaburkan blok di tepi batas chunk pada Mode 2 (`false` lebih ringan & minim glitch visual) |
| `hidden_blocks` | *(daftar ore)* | Daftar ID blok ore yang disembunyikan (Mode 1) atau dijadikan ore palsu (Mode 2) |
| `replacement_blocks` | *(daftar batu/tanah/netherrack)* | Daftar ID blok padat yang digunakan sebagai pengganti (Mode 1) atau target penyisipan ore palsu (Mode 2) |

> **Saran (`server.properties`):** Set `client-side-chunk-generation-enabled=false` di `server.properties` agar semua chunk baru diproses oleh Anti-Xray server.

### Preview Native Anti-Xray (Overworld & Nether)

**Overworld:**
| Anti-Xray OFF | Mode 1 (*Hide Ores* — tahap penyempurnaan) | Mode 2 (*Fake Ores*) |
| :---: | :---: | :---: |
| ![Overworld OFF](assets/showcase/antixray-overworld-off.jpg) | ![Overworld Mode 1](assets/showcase/antixray-overworld-mode1.jpg) | ![Overworld Mode 2](assets/showcase/antixray-overworld-mode2.jpg) |

**Nether:**
| Anti-Xray OFF | Mode 2 (*Fake Ores* — Ancient Debris & Nether Ores) |
| :---: | :---: |
| ![Nether OFF](assets/showcase/antixray-nether-off.jpg) | ![Nether Mode 2](assets/showcase/antixray-nether-mode2.jpg) |

---

## 9. Sinkronisasi Scoreboard Ping & TPS (`scoreboard_sync` di `mantle/config.json`)

```json
"scoreboard_sync": {
  "enabled": true,
  "interval_sec": 2,
  "ping_objective": "mantle_ping",
  "tps_objective": "mantle_tps",
  "tps_dec_objective": "mantle_tps_dec",
  "sync_ping": true,
  "sync_tps": true,
  "tps_scale": 1
}
```

| Key | Default | Fungsi |
| --- | --- | --- |
| `enabled` | `true` | Aktifkan sinkronisasi ping asli (NetherNet STUN / RakNet) & TPS C++ ke scoreboard |
| `interval_sec` | `2` | Interval pembaruan scoreboard dalam detik (0 beban saat server kosong) |
| `ping_objective` | `"mantle_ping"` | Nama objective scoreboard untuk ping per-player (ms) |
| `tps_objective` | `"mantle_tps"` | Nama objective scoreboard untuk angka bulat TPS (`0–20`, atau `0–200` bila `tps_scale: 10`) |
| `tps_dec_objective` | `"mantle_tps_dec"` | Nama objective pendamping untuk 1 angka di belakang koma TPS (`0–9`, misal `19.6` = `mantle_tps: 19` + `mantle_tps_dec: 6`) |
| `sync_ping` | `true` | Sinkronkan ping per-player |
| `sync_tps` | `true` | Sinkronkan TPS server |
| `tps_scale` | `1` | `1` = bulat `0–20` (+ `mantle_tps_dec`), `10` = persepuluh `0–200` |

---

## 10. Sistem BanList (Konsol)

Data ban tersimpan di `mantle/bans.json` dan ditegakkan otomatis saat player mencoba masuk kembali.

| Perintah Konsol | Fungsi |
| --- | --- |
| `mantle banlist` | Lihat semua player/IP yang sedang di-ban (status permanen / sisa durasi `tempban` & alasan) |
| `mantle ban <nama> [alasan]` | Ban permanen player dan langsung mengeluarkannya dari server |
| `mantle tempban <nama> <detik> [alasan]` | Ban sementara player (otomatis ter-unban ketika waktu habis) |
| `mantle unban <nama\|xuid\|ip>` | Cabut ban player, XUID, atau IP dari BanList |

---

## 11. Keamanan Plugin (`plugin_security`) & Auto-Updater (`updater`)

```json
"plugin_security": {
  "mode": "strict",
  "allow_privileged_hooks": false
},
"updater": {
  "check_updates": true,
  "auto_update": false
}
```

| Key | Default | Fungsi |
| --- | --- | --- |
| `plugin_security.mode` | `"strict"` | `"strict"` = hanya memuat plugin `.so` yang sudah di-approve lewat `mantle trust <file.so>`; `"open"` = muat semua `.so` dengan audit ELF & SHA-256; `"off"` = matikan plugin eksternal (bisa dikunci hosting via `MANTLE_PLUGIN_MODE`) |
| `plugin_security.allow_privileged_hooks` | `false` | Jika `false`, plugin tidak diizinkan memanggil raw `scanSignature` / `installHook` langsung ke memori BDS |
| `updater.check_updates` | `true` | Mengecek notifikasi rilis baru di GitHub saat startup |
| `updater.auto_update` | `false` | Jika `true`, launcher otomatis mengunduh & memverifikasi SHA-256 update terbaru (bisa dikunci via `MANTLE_AUTO_UPDATE=off`) |

---

## 12. Ringkasan Perintah Konsol `mantle`

- `mantle help` — Daftar semua perintah MantleBDS
- `mantle lang <id|en>` — Ganti bahasa log & konsol (Indonesia / English, tersimpan otomatis ke `config.json`)
- `mantle tps` / `mantle health` / `mantle stats` / `mantle profile` — Pantau performa real-time
- `mantle profiler start|stop` / `mantle web [on|off]` — Kontrol Live Web Profiler
- `mantle preset <default|smp|anarchy|vanilla>` — Terapkan preset optimasi 1-klik
- `mantle guard [on|off]` — Kontrol Per-Chunk Mob & Item Guard
- `mantle fakeseed [status]` — Cek status Hide Seed (ubah di `mantle/config.json` lalu restart)
- `mantle antixray [stats]` — Cek status & statistik Native Anti-Xray (ubah di `mantle/config.json` lalu restart)
- `mantle antidupe [status|on|off|stats|action <warn|kick|tempban|ban|ban-ip>]` — Kontrol Anti-Dupe
- `mantle banlist` / `mantle ban` / `mantle tempban` / `mantle unban` — Manajemen BanList
- `mantle plugins` / `mantle trust <file.so>` / `mantle hooks` — Manajemen plugin & hook
- `mantle debug [status|on|off|trace|events|slow|stats|inspect|dump]` — API Debugger (tracing 19 domain API, EventBus, slow-call detector, matriks kapabilitas & dump ring-buffer)
- `mantle trim` / `mantle reload` — Bersihkan RAM heap / muat ulang `config.json`

---

## 13. API Debugger (`mantle/config/api_debug.json`)

Fitur **opt-in** untuk developer plugin Mantle dan developer core MantleBDS (*0% overhead* saat `enabled: false`).

```json
{
  "config_version": 2,
  "mantle_version": "1.4.1",
  "api_debug": {
    "enabled": false,
    "sync_logger_debug": true,
    "log_to_console": true,
    "log_to_file": false,
    "trace_api_calls": true,
    "trace_events": false,
    "failures_only": false,
    "slow_call_threshold_ms": 2.0,
    "ring_buffer_size": 512,
    "include_domains": [],
    "exclude_events": ["onTick"]
  }
}
```

| Key | Default | Fungsi |
| --- | --- | --- |
| `enabled` | `false` | Saklar utama API Debugger (bisa diubah live via `mantle debug on\|off`) |
| `sync_logger_debug` | `true` | Otomatis menyalakan `Logger::debug` & `ctx->logger->debug(...)` saat API Debugger aktif |
| `log_to_console` | `true` | Menampilkan trace `[API-DEBUG]` secara live di konsol server |
| `log_to_file` | `false` | Menulis trace ke file khusus `mantle/logs/api-debug-<timestamp>.log` (auto-rotasi 5 MB) |
| `trace_api_calls` | `true` | Melacak panggilan API pada seluruh 19 domain sub-interface |
| `trace_events` | `false` | Melacak dispatch EventBus (nama event, jumlah listener, status cancel, durasi) |
| `failures_only` | `false` | Hanya mencetak panggilan API yang gagal atau melewati `slow_call_threshold_ms` |
| `slow_call_threshold_ms` | `2.0` | Ambang deteksi panggilan lambat dalam milidetik (`0` = nonaktif) |
| `ring_buffer_size` | `512` | Kapasitas ring-buffer in-memory (`64..4096`) untuk `mantle debug dump` dan `GET /api/debug` |
| `include_domains` | `[]` | Daftar domain yang dilacak (kosong = seluruh 19 domain; mis. `["players", "worlds", "ui"]`) |
| `exclude_events` | `["onTick"]` | Daftar event yang dilewati saat `trace_events: true` agar konsol tidak spam |
