# Instalasi & Update MantleBDS

Panduan memasang dan memperbarui **MantleBDS** pada Minecraft Bedrock Dedicated Server (**Linux x86_64**).

> [!IMPORTANT]
> **Stop server** terlebih dahulu dan **backup folder `worlds/`** sebelum memasang atau memperbarui MantleBDS.

## 1. Unduh Rilis Resmi

Unduh paket rilis terbaru dari halaman GitHub Releases resmi:
- **https://github.com/arsya-code/MantleBds/releases/latest**

File rilis berbentuk arsip zip (misalnya `MantleBDS-v1.4.1-linux-x64.zip`) yang berisi:
- `bedrock_server` — Mantle Launcher (~57 KB)
- `mantle.so` — Mantle Core (~8 MB)
- `libmimalloc.so` — Microsoft `mimalloc v2.1.7` (~180 KB)

> [!WARNING]
> **JANGAN langsung mengekstrak** file zip ke folder root BDS sebelum mengganti nama `bedrock_server` asli Mojang menjadi `bedrock_server.bin`! Jika langsung diekstrak, binary BDS asli Mojang (~260 MB) akan tertimpa oleh launcher.

Verifikasi integritas unduhan (opsional di VPS):

```bash
sha256sum -c sha256sums.txt --ignore-missing
```

---

## 2. Instalasi di Panel Hosting (Pterodactyl / Calagopus / Pelican)

1. Buka tab **Files** di folder root server BDS.
2. Cari file `bedrock_server` bawaan Mojang (ukuran **~250–270 MB**).
3. **Rename** file tersebut menjadi:
   ```text
   bedrock_server.bin
   ```
4. Upload lalu ekstrak `MantleBDS-v1.4.1-linux-x64.zip` ke folder root server.
5. Pastikan izin file (*Permissions*) untuk `bedrock_server`, `bedrock_server.bin`, `mantle.so`, dan `libmimalloc.so` adalah `755` (`rwxr-xr-x`).
6. Klik **Start** seperti biasa.

---

## 3. Instalasi di VPS Linux (Terminal / SSH)

Masuk ke direktori root server BDS, lalu jalankan berurutan:

```bash
# 1. Wajib rename binary asli Mojang menjadi bedrock_server.bin
mv bedrock_server bedrock_server.bin
chmod 755 bedrock_server.bin

# 2. Ekstrak paket MantleBDS ke folder root server
unzip -o MantleBDS-v1.4.1-linux-x64.zip
chmod 755 bedrock_server mantle.so libmimalloc.so

# 3. Jalankan server
./bedrock_server
```

### Struktur Folder yang Benar

```text
server-bds/
├── bedrock_server          # Mantle Launcher (~57 KB)
├── bedrock_server.bin      # Binary BDS asli Mojang (~260 MB)
├── mantle.so               # Mantle Core (~8 MB)
├── libmimalloc.so          # Microsoft mimalloc v2.1.7 (~180 KB)
├── server.properties
├── worlds/
├── behavior_packs/
└── mantle/                 # Otomatis dibuat saat pertama kali boot
```

---

## 4. Menjalankan dengan `systemd` (VPS Linux)

Untuk server VPS tanpa panel, buat service di `/etc/systemd/system/mantlebds.service`:

```ini
[Unit]
Description=MantleBDS Minecraft Bedrock Server
After=network.target

[Service]
Type=simple
User=minecraft
WorkingDirectory=/opt/mantlebds
ExecStart=/opt/mantlebds/bedrock_server
Restart=on-failure
RestartSec=10
LimitNOFILE=65536

[Install]
WantedBy=multi-user.target
```

Aktifkan dan jalankan service:

```bash
sudo systemctl daemon-reload
sudo systemctl enable --now mantlebds
sudo journalctl -u mantlebds -f
```

---

## 5. Verifikasi Boot

Jika instalasi benar, console akan menampilkan banner **MANTLE** disertai log:

```text
[Mantle Launcher] Allocator: mimalloc aktif (./libmimalloc.so).
[Mantle/INFO] Mantle Core v1.4.1 (MantleAPI v1, by ArsyaDev) berhasil dimuat ke memori BDS.
[Mantle/INFO] Allocator: mimalloc v2.1.7 aktif (multi-thread lock-free heap, auto-purge aktif).
[Mantle/INFO] Mantle Core siap: 88 hook aktif (...).
```

Jalankan `mantle info` dan `mantle verify` di console untuk memastikan semua hook dan profil versi BDS berstatus `VERIFIED`.

---

## 6. Cara Update MantleBDS

Folder `worlds/` dan `mantle/` **aman dan tidak akan tertimpa** saat update.

1. **Stop** server terlebih dahulu.
2. Pastikan `bedrock_server.bin` (~260 MB) sudah ada di folder root (jangan di-rename ulang).
3. Ekstrak paket rilis MantleBDS terbaru ke folder root server:
   ```bash
   unzip -o MantleBDS-v1.4.1-linux-x64.zip
   chmod 755 bedrock_server mantle.so libmimalloc.so
   ```
4. **Start** server kembali.
