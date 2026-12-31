# Perintah Console MantleBDS

Seluruh perintah MantleBDS dijalankan langsung dari **console server** (bukan dari chat dalam game, kecuali plugin menambahkan slash command sendiri).

## Informasi & Diagnostik

| Perintah | Deskripsi |
| :--- | :--- |
| `mantle info` | Menampilkan versi MantleBDS, profil BDS, penggunaan RAM, status allocator, dan fitur aktif |
| `mantle verify` | Self-check kompatibilitas versi BDS, ketersediaan hook kritis, dan validasi offset internal |
| `mantle hooks` | Menampilkan daftar lengkap seluruh native hook (`Installed`, `Skipped`, `Failed`) |
| `mantle health` | Laporan kesehatan server: RAM, CPU, disk, system load, dan status hook |
| `mantle plugins` | Menampilkan daftar plugin `.mpl` aktif beserta versi, pembuat, dan hash SHA-256 |

## Profiler & Pemantauan Performa

| Perintah | Deskripsi |
| :--- | :--- |
| `mantle tps` | Menampilkan TPS (`10s` / `1m` / `5m`), MSPT (`min` / `avg` / `p95` / `max`), dan persentase CPU |
| `mantle tickmonitor [ms]` | Memantau tick lambat secara live di console (contoh: `mantle tickmonitor 40`) |
| `mantle profiler start` | Menyalakan Web Profiler dan mencetak URL beserta token sesi 256-bit |
| `mantle profiler stop` | Mematikan Web Profiler (0% beban saat mati) |
| `mantle profiler rotate` | Membuat token akses Web Profiler baru (token lama langsung hangus) |
| `mantle profiler port <port>` | Mengatur port TCP Web Profiler (`1024–65535`) secara langsung |

## Optimasi & Konfigurasi

| Perintah | Deskripsi |
| :--- | :--- |
| `mantle preset <nama>` | Menerapkan preset optimasi 1-klik (`default`, `smp`, `anarchy`, atau `vanilla`) |
| `mantle setup [mode]` | Auto-setup 1 perintah (`default`, `smp`, atau `anarchy`): terapkan preset, patch `server.properties` (`snappy`, `view-distance`, `tick-distance`), & set `web_viewer.bind_address = 0.0.0.0` |
| `mantle viewdistance <arg>` | Kontrol Adaptive Dynamic View-Distance secara live (`status`, `auto`, `on`, `off`, atau `5..32`, alias `mantle vd`) |
| `mantle trim` | Memaksa pembersihan RAM heap ke OS secara manual (`mi_collect` / `malloc_trim`) |
| `mantle reload` | Memuat ulang `mantle/config/*.json` dan file bahasa tanpa perlu restart |
| `mantle antixray [stats]` | Menampilkan status dan statistik paket Native Anti-Xray |

## API Debugger (Untuk Developer Plugin)

| Perintah | Deskripsi |
| :--- | :--- |
| `mantle debug status` | Melihat status dan filter API Debugger |
| `mantle debug on \| off` | Mengaktifkan atau mematikan API Debugger |
| `mantle debug trace <mode>` | Mengatur tracing panggilan API (`on`, `off`, `all`, `failures`, atau nama domain) |
| `mantle debug events <mode>` | Mengatur tracing dispatch EventBus (`on`, `off`, `all`, `exclude <ev1,ev2>`) |
| `mantle debug slow <ms>` | Menyalakan detektor panggilan API lambat (isi `0` untuk mematikan) |
| `mantle debug stats [reset]` | Menampilkan statistik panggilan API dan EventBus terbanyak |
| `mantle debug inspect <target>` | Inspeksi runtime (`api`, `events`, `services`, `commands`, `permissions`, `plugins`, `packets`) |
| `mantle debug dump [opsi]` | Menampilkan ring-buffer error atau menyimpannya ke file JSON |

> [!TIP]
> Gunakan `mantle debug on` hanya saat sedang men-debug plugin. Matikan kembali dengan `mantle debug off` di server produksi agar console tetap bersih.
