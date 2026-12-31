# Installation & Updating MantleBDS

Complete guide to installing and updating **MantleBDS** on Minecraft Bedrock Dedicated Server (**Linux x86_64**).

> [!IMPORTANT]
> **Stop your server** first and **back up your `worlds/` folder** before installing or updating MantleBDS.

## 1. Download the Official Release

Download the latest release archive from GitHub Releases:
- **https://github.com/arsya-code/MantleBds/releases/latest**

Each release zip (e.g. `MantleBDS-v1.4.1-linux-x64.zip`) contains:
- `bedrock_server` — Mantle Launcher (~57 KB)
- `mantle.so` — Mantle Core (~8 MB)
- `libmimalloc.so` — Microsoft `mimalloc v2.1.7` (~180 KB)

> [!WARNING]
> **DO NOT extract** the zip directly into your BDS root directory before renaming Mojang’s original `bedrock_server` (~260 MB) to `bedrock_server.bin`, or the original Mojang binary will be overwritten!

Optional SHA-256 verification on VPS:

```bash
sha256sum -c sha256sums.txt --ignore-missing
```

---

## 2. Hosting Panel Installation (Pterodactyl / Calagopus / Pelican)

1. Open the **Files** tab in your BDS root directory.
2. Locate Mojang’s original `bedrock_server` binary (**~250–270 MB**).
3. **Rename** it to:
   ```text
   bedrock_server.bin
   ```
4. Upload and extract `MantleBDS-v1.4.1-linux-x64.zip` into the server root directory.
5. Set file permissions to `755` (`rwxr-xr-x`) for `bedrock_server`, `bedrock_server.bin`, `mantle.so`, and `libmimalloc.so`.
6. Click **Start** as usual.

---

## 3. Linux VPS Installation (Terminal / SSH)

Inside your BDS root folder, run:

```bash
# 1. Rename Mojang's original binary to bedrock_server.bin FIRST
mv bedrock_server bedrock_server.bin
chmod 755 bedrock_server.bin

# 2. Extract the MantleBDS release archive
unzip -o MantleBDS-v1.4.1-linux-x64.zip
chmod 755 bedrock_server mantle.so libmimalloc.so

# 3. Start the server
./bedrock_server
```

### Expected Directory Layout

```text
server-bds/
├── bedrock_server          # Mantle Launcher (~57 KB)
├── bedrock_server.bin      # Official Mojang BDS binary (~260 MB)
├── mantle.so               # Mantle Core (~8 MB)
├── libmimalloc.so          # Microsoft mimalloc v2.1.7 (~180 KB)
├── server.properties
├── worlds/
├── behavior_packs/
└── mantle/                 # Auto-generated on first boot
```

---

## 4. Running with `systemd` (Linux VPS)

Create `/etc/systemd/system/mantlebds.service`:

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

Enable and start the service:

```bash
sudo systemctl daemon-reload
sudo systemctl enable --now mantlebds
sudo journalctl -u mantlebds -f
```

---

## 5. Verifying Boot

On a successful start, the console displays the **MANTLE** banner followed by:

```text
[Mantle Launcher] Allocator: mimalloc aktif (./libmimalloc.so).
[Mantle/INFO] Mantle Core v1.4.1 (MantleAPI v1, by ArsyaDev) berhasil dimuat ke memori BDS.
[Mantle/INFO] Allocator: mimalloc v2.1.7 aktif (multi-thread lock-free heap, auto-purge aktif).
[Mantle/INFO] Mantle Core siap: 88 hook aktif (...).
```

Run `mantle info` and `mantle verify` in the console to confirm all hooks and your BDS version profile report `VERIFIED`.

---

## 6. Updating MantleBDS

Your `worlds/` and `mantle/` directories **will never be overwritten** during an update.

1. **Stop** your server.
2. Confirm `bedrock_server.bin` (~260 MB) already exists in the root directory (do not rename it again).
3. Extract the new MantleBDS zip into the server root:
   ```bash
   unzip -o MantleBDS-v1.4.1-linux-x64.zip
   chmod 755 bedrock_server mantle.so libmimalloc.so
   ```
4. **Start** your server.
