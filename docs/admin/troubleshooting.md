# Troubleshooting & FAQ

Panduan cepat mengatasi kendala umum saat memasang atau menjalankan MantleBDS.

## Server Tidak Memunculkan Banner Mantle saat Start

**Penyebab:** Binary `bedrock_server` masih menggunakan binary asli Mojang (~260 MB), bukan Mantle Launcher (~57 KB).

**Solusi:**
1. Stop server.
2. Pastikan ukuran file `bedrock_server.bin` sekitar **250–270 MB** (binary asli Mojang) dan `bedrock_server` sekitar **50–60 KB** (Mantle Launcher).
3. Jika `bedrock_server` masih ~260 MB, rename dulu menjadi `bedrock_server.bin`, lalu ekstrak ulang zip MantleBDS.
4. Pastikan permission `755` (`chmod 755 bedrock_server bedrock_server.bin mantle.so libmimalloc.so`).

---

## Error `bedrock_server.bin: No such file or directory`

**Penyebab:** Zip MantleBDS diekstrak sebelum binary asli Mojang di-rename, sehingga `bedrock_server` asli tertimpa.

**Solusi:**
1. Unduh ulang binary Bedrock Dedicated Server Linux resmi dari Mojang untuk versi yang sesuai.
2. Upload file `bedrock_server` dari arsip Mojang tersebut dan beri nama **`bedrock_server.bin`** (permission `755`).
3. Start server kembali.

---

## Error `GLIBC_2.xx not found`

**Penyebab:** Sistem operasi Linux di host/container terlalu lama (GLIBC di bawah `2.31`, misalnya Ubuntu 18.04 atau Debian 10).

**Solusi:**
- Gunakan OS/image Docker minimal **Ubuntu 20.04+** atau **Debian 11 (Bullseye)+** (di Pterodactyl/Calagopus, pilih Docker image berbasis `debian_bookworm` atau `ubuntu_22`).

---

## Peringatan `BDS tidak dikenali` atau Beberapa Hook `Skipped`

**Penyebab:** Versi BDS yang dipakai lebih baru atau lebih lama dari profil yang didukung oleh rilis MantleBDS saat ini.

**Solusi:**
1. Jalankan `mantle verify` di console untuk melihat versi BDS yang terdeteksi dan status hook.
2. Cek [Kompatibilitas Versi](../VERSION_COMPATIBILITY.md) dan pastikan kamu memakai rilis MantleBDS terbaru dari GitHub Releases.

---

## Web Profiler Tidak Bisa Dibuka di Browser

**Penyebab umum:**
1. `web_viewer.enabled` masih `false` dan belum dinyalakan dengan `mantle profiler start`.
2. Port `web_viewer.port` (default `19134`) belum dibuka di firewall VPS atau belum ditambahkan sebagai **Allocation** di panel hosting.
3. Port `web_viewer.port` diisi sama dengan port game server (`19132`/`19133`).

**Solusi:**
- Gunakan port berbeda dari port game server, buka port TCP tersebut di firewall/panel, lalu jalankan `mantle profiler start` dan buka URL lengkap beserta `?token=...` yang tampil di console.

---

## Peringatan `Memuat plugin tidak terverifikasi ... dalam mode OPEN`

Ini **bukan error**. Secara default MantleBDS berjalan dalam mode `OPEN` agar plugin komunitas (`.mpl`) bisa langsung dimuat.
- Untuk server produksi dengan keamanan ketat, kamu dapat mengganti kebijakan plugin ke mode `STRICT` dan mendaftarkan hash SHA-256 plugin terpercaya di konfigurasi plugin.

---

## Stale LevelDB `db/LOCK` Setelah Crash / Mati Lampu

Mantle Launcher secara otomatis mendeteksi dan membersihkan file `worlds/<nama>/db/LOCK` yang tertinggal apabila tidak ada proses `bedrock_server.bin` lain yang sedang berjalan. Jika muncul pesan lock gagal dibuka, pastikan tidak ada proses server ganda yang masih hidup di background (`ps aux | grep bedrock_server`).
