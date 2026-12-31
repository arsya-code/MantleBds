# Konfigurasi MantleBDS

Seluruh file konfigurasi MantleBDS otomatis dibuat di folder `mantle/` saat pertama kali server menyala. Sebagian besar perubahan dapat diterapkan langsung tanpa restart menggunakan perintah `mantle reload` di console.

## 1. Preset Optimasi 1-Klik

Cara tercepat menyesuaikan konfigurasi dengan jumlah pemain adalah menggunakan preset bawaan di console:

| Perintah Console | Target Server | Karakteristik |
| :--- | :--- | :--- |
| `mantle preset default` | Default Seimbang (1–15 player) | Seimbang antara kualitas vanilla dan performa tinggi |
| `mantle preset smp` | SMP Ramai (15–30+ player) | Optimasi tick, mob-spawn, & Adaptive View-Distance lebih agresif |
| `mantle preset anarchy` | Anarchy / PvP Padat | Prioritas stabilitas TPS di bawah beban tinggi |
| `mantle preset vanilla` | Vanilla Murni | Menonaktifkan throttle & mengembalikan pengaturan ke bawaan |

---

## 2. Konfigurasi Inti (`mantle/config.json`)

```json
{
  "language": "id",
  "optimizer_enabled": true,
  "console_commands_enabled": true,
  "log_player_chat": false,
  "plugins_enabled": true,
  "auto_install_inspector": true,
  "memory_trim": {
    "enabled": true,
    "allocator": "auto",
    "interval_sec": 120,
    "high_watermark_mb": 0,
    "tune_allocator": true,
    "allocator_arena_max": 4,
    "allocator_trim_threshold_kb": 512,
    "allocator_mmap_threshold_kb": 512
  },
  "tps_guard": {
    "yellow_zone_mspt": 35.0,
    "red_zone_mspt": 43.0
  },
  "scoreboard_sync": {
    "enabled": true,
    "interval_sec": 5,
    "sync_tps": true,
    "sync_ping": true,
    "tps_objective": "mantle_tps",
    "tps_dec_objective": "mantle_tps_dec",
    "ping_objective": "mantle_ping",
    "tps_scale": 1
  },
  "web_viewer": {
    "enabled": false,
    "bind_address": "0.0.0.0",
    "port": 19134,
    "public_host": "",
    "rate_limit_per_min": 120,
    "rotate_token_on_start": true
  },
  "updater": {
    "check_updates": true,
    "auto_update": false
  }
}
```

### Penjelasan Opsi Utama

- **`language`:** Bahasa output log & console (`"id"` atau `"en"`).
- **`log_player_chat`:** Set `true` agar chat pemain tampil di console server (`[Chat] <Player> pesan`) tanpa membebani tick dan tanpa perlu mengaktifkan Beta APIs.
- **`memory_trim.allocator`:** Biarkan `"auto"` agar launcher memakai bundled `libmimalloc.so` (fallback otomatis ke `glibc` jika file tidak ada).
- **`memory_trim.interval_sec`:** Interval pemeriksaan pembersihan RAM heap (default `120` detik; burst-purge tetap berjalan otomatis saat terjadi lonjakan RAM).
- **`tps_guard`:** Ambang batas MSPT untuk status normal (`< 35ms`), kuning (`35–43ms`), dan merah (`> 43ms`).
- **`scoreboard_sync.interval_sec`:** Disarankan `5` detik agar tidak membebani I/O scoreboard pada world besar.
- **`web_viewer.enabled`:** Biarkan `false` agar **0% overhead** saat tidak dipakai. Aktifkan sementara lewat console menggunakan `mantle profiler start` dan matikan dengan `mantle profiler stop`.

> [!WARNING]
> Port `web_viewer.port` (default `19134`) **wajib berbeda** dari port game server (`19132`/`19133`). Jika memakai panel hosting, tambahkan Allocation port tersendiri untuk Web Profiler.

---

## 3. Native Anti-Xray (`mantle/config/anti_xray.json`)

```json
{
  "enabled": false,
  "mode": 2,
  "max_height": 64,
  "update_radius": 2
}
```

- **`mode: 1` (Hide Ores):** Menyembunyikan blok ore yang tertutup penuh di balik batu/deepslate. Paling ringan di CPU.
- **`mode: 2` (Fake Ores):** Menyebar ore palsu di blok tertutup sehingga X-ray texture pack tidak bisa membedakan ore asli. Direkomendasikan untuk server Survival/SMP.

> [!NOTE]
> Perubahan konfigurasi Anti-Xray memerlukan **restart** server agar berlaku penuh pada seluruh chunk yang dikirim ke client.

---

## 4. HideSeed / Fake Seed (`mantle/config/fake_seed.json`)

```json
{
  "enabled": false,
  "mode": "random",
  "seed": 123456
}
```

- **`mode: "random"`:** Mengirim seed acak baru di paket `StartGamePacket` sehingga pemain tidak dapat melacak struktur/bioma memakai seed cracker.
- **`mode: "fixed"`:** Mengirim angka tetap dari field `seed`.

---

## 5. Rekomendasi `server.properties`

Untuk hasil performa optimal bersama MantleBDS, sesuaikan opsi berikut di `server.properties` (perlu **restart** setelah diubah):

```properties
# Jarak pandang chunk (pengaruh terbesar ke RAM & CPU)
# - Server kecil / spek lega : 8 - 10
# - Server ramai (15+ player): 6 - 8
view-distance=8

# Jarak simulasi entity/farm (default Mojang: 4)
tick-distance=4

# Jumlah worker thread BDS (JANGAN melebihi jumlah vCPU VPS!)
# Contoh: VPS 4-6 vCPU -> isi 4 | VPS 8+ vCPU -> isi 6 atau 8
max-threads=4

# Kompresi paket jaringan (Snappy jauh lebih hemat CPU dibanding Zlib)
compression-algorithm=snappy
compression-threshold=256
```
