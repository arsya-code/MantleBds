# Troubleshooting & FAQ

Quick solutions for common issues when installing or running MantleBDS.

## No Mantle Banner Appears on Server Start

**Cause:** `bedrock_server` is still Mojang’s original binary (~260 MB) instead of the Mantle Launcher (~57 KB).

**Solution:**
1. Stop the server.
2. Verify `bedrock_server.bin` is **~250–270 MB** (Mojang’s binary) and `bedrock_server` is **~50–60 KB** (Mantle Launcher).
3. If `bedrock_server` is still ~260 MB, rename it to `bedrock_server.bin` first, then extract the MantleBDS zip.
4. Set `chmod 755 bedrock_server bedrock_server.bin mantle.so libmimalloc.so`.

---

## Error `bedrock_server.bin: No such file or directory`

**Cause:** The MantleBDS zip was extracted before renaming Mojang’s binary, overwriting `bedrock_server`.

**Solution:**
1. Re-download the official Linux Bedrock Dedicated Server binary from Mojang for your target version.
2. Upload its `bedrock_server` file and name it **`bedrock_server.bin`** (permission `755`).
3. Start the server again.

---

## Error `GLIBC_2.xx not found`

**Cause:** The host OS or Docker container has GLIBC older than `2.31` (e.g. Ubuntu 18.04 or Debian 10).

**Solution:**
- Use at least **Ubuntu 20.04+** or **Debian 11 (Bullseye)+** (on Pterodactyl/Calagopus, choose a `debian_bookworm` or `ubuntu_22` Docker image).

---

## Warning `BDS not recognized` or Hooks Marked `Skipped`

**Cause:** Your BDS binary version is newer or older than the profiles supported by your current MantleBDS release.

**Solution:**
1. Run `mantle verify` in the console to check the detected BDS version and hook status.
2. Check [BDS Version Compatibility](../VERSION_COMPATIBILITY.md) and update to the latest MantleBDS release from GitHub Releases.

---

## Web Profiler Cannot Be Opened in Browser

**Common causes:**
1. `web_viewer.enabled` is `false` and `mantle profiler start` has not been run.
2. `web_viewer.port` (default `19134`) is blocked by the VPS firewall or not added as a TCP **Allocation** on your hosting panel.
3. `web_viewer.port` is set to the same port as the game server (`19132`/`19133`).

**Solution:**
- Assign a distinct TCP port, open it in your firewall/panel, run `mantle profiler start`, and open the full URL including `?token=...` printed in the console.

---

## Warning `Loading unverified plugin ... in OPEN mode`

This is **not an error**. MantleBDS defaults to `OPEN` mode so community `.mpl` plugins load immediately.
- For strict production environments, switch plugin policy to `STRICT` mode and whitelist trusted plugin SHA-256 hashes.

---

## Stale LevelDB `db/LOCK` After a Crash or Power Loss

The Mantle Launcher automatically detects and removes leftover `worlds/<name>/db/LOCK` files whenever no other `bedrock_server.bin` process is running. If a lock error persists, check that no duplicate BDS process is still alive (`ps aux | grep bedrock_server`).
