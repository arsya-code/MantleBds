<p align="center">
  <img src="assets/mantle-wordmark-color.png" alt="MantleBDS Logo" width="540">
</p>

<h3 align="center">Native C++17 Runtime Optimizer, Bundled mimalloc, Built-in Live Web Profiler, Pure Native Anti-Xray &amp; Safe Plugin Framework for Minecraft Bedrock Dedicated Server (Linux x64)</h3>

<p align="center">
  <a href="README.md">🇮🇩 Bahasa Indonesia</a> &nbsp;|&nbsp; <strong>🇺🇸 English</strong>
</p>

<p align="center">
  <a href="https://github.com/arsya-code/MantleBds/releases/latest"><strong>Download Latest Release (v1.4.1)</strong></a> •
  <a href="CONFIGURATION.en.md">Configuration Guide</a> •
  <a href="PLUGIN_DEV_GUIDE.md">Plugin SDK Guide</a> •
  <a href="api-docs/">API Docs (27 Domains)</a> •
  <a href="CHANGELOG.md">Changelog</a> •
  <a href="https://github.com/arsya-code/MantleBds/issues">Report Issue</a>
</p>

---

## What is MantleBDS?

**MantleBDS** is a native C++17 `LD_PRELOAD` runtime optimizer, real-time web profiler (**Mantle Web Profiler**), server security layer (**Hide Seed**, **Pure Native Anti-Xray**, **CrashGuard**, **BanList**), and multi-language `.mpl` plugin framework for **Minecraft Bedrock Dedicated Server (Linux x64)** — running cleanly without modifying Mojang's original binary (`bedrock_server.bin`) or LevelDB world data.

### Key Features (`v1.4.1`)
- **Bundled Microsoft `mimalloc v2.1.7` (MIT) & Dual-Allocator `MemoryTrimmer`:**
  `libmimalloc.so` (~180 KB, lock-free multi-thread heap) is bundled and automatically preloaded by the launcher (`memory_trim.allocator: "auto"`), cutting RAM usage by ~20–27% and eliminating `glibc` lock contention during multi-threaded chunk generation (with safe fallback to `glibc`).
- **52 Active Native Hooks, Adaptive TPS Guard & Idle-Server Sleep Mode:**
  Maintains stable `20.00` TPS via Green/Yellow/Red zone throttling, **Proactive ECS Throttling**, **True Native Tiered Distance EAR**, **Per-Entity Collision Cap** (3D spatial grid + Round-Robin fairness), **Idle-Server Sleep Mode** (pauses periodic background work after `> 60s` with 0 players), **Adaptive ChunkGuard & Projectile Cleanup**, and **1-Click Presets** (`mantle preset <default|smp|anarchy|vanilla>`).
- **Rolling Multi-Version Hook Profiles & `mantle verify` (BDS `1.26.70.x` – `1.26.71.x` Verified):**
  Automatic AOB profile matching (`mantle/signatures.json` v2) + cross-version **Universal Auto-Calibrator** + **Signature Offset Cache** for instant restarts (`< 0.5s`).
- **Hide Seed (`fake_seed`) & 100% Pure Native C++ Anti-Xray (`anti_xray`):**
  Hides the real world seed and protects ores via **Mode 1** (*Hide Ores*) and **Mode 2** (*Fake Ores* in Overworld & Nether) with pure native C++ instant neighbor reveal (0% JS overhead, anti-ghost-block).
- **Built-in Live Web Profiler, QuickJS Split & TPS Auto-Alert:**
  Monitor TPS, MSPT, CPU, RAM, active Allocator (`[mimalloc v2.1.7]`), pure **`% QuickJS Script Engine`** vs BDS Internal breakdown, `MobSpawnSkipped`, Add-on Health Monitor, and entity/chunk hotspots directly in your browser — with **0% overhead** when stopped, 256-bit token auth, and optional Discord Webhook **TPS Drop Auto-Alert**.
- **Native Chat Hook (0 Beta APIs) & Scoreboard Telemetry:**
  Native `TextPacket::_read` hook for `onChat` & optional `log_player_chat` console logging (default `false`), plus live RTT ping & decimal TPS scoreboard sync (`mantle_ping`, `mantle_tps`, `mantle_tps_dec`).
- **Modular Plugin Framework (`MantleAPI v1` — 27 Domains, 1,512 APIs):**
  Supports **C, C++17, Rust, Zig** (native `.mpl`) plus optional **TypeScript/JS** (`MantleJS.mpl`) & **Lua** (`MantleLua.mpl`) adapters, including **Native WorldGen & Mega-Structure API** (`.schem`/`.litematic`/`.nbt`/`.mcstructure`), **Companion RP/BP Auto-Installer (`MantlePackApi`)**, `MantleCryptoApi`, `MantleNbtApi`, and standardized `structSize` ABI evolution.

---

## Supported Platforms

| Platform / OS | Status | Notes |
| --- | --- | --- |
| **Linux x86_64** (Debian 11/12/13, Ubuntu 20.04/22.04/24.04+, Rocky/Alma 9, Fedora, Arch) | ✅ Supported | Universal GLIBC ≥ 2.31 (Pterodactyl, Pelican, Calagopus, Docker) |
| **Windows (`bedrock_server.exe`)** | ❌ Not Supported | Use **WSL2 (Ubuntu/Debian)** or **Docker Desktop** |
| **Linux ARM64 / macOS** | ❌ Not Supported | Official Mojang BDS Linux binary is x86_64 only |

---

## Fresh Installation (Hosting Panels & Linux VPS)

> **WARNING:** **DO NOT extract** the zip before renaming Mojang's original `bedrock_server` (~260 MB) to `bedrock_server.bin`, or the original Mojang binary will be overwritten!

### Option A — Hosting Panel (Pterodactyl / Calagopus / Pelican)
1. **Stop** your server first (backing up `worlds/` is recommended).
2. Open **Files** in the BDS root directory.
3. Locate Mojang's original `bedrock_server` (~250–270 MB) and **rename it FIRST** to:
   ```text
   bedrock_server.bin
   ```
4. Download `MantleBDS-v1.4.1-linux-x64.zip` from [**Releases**](https://github.com/arsya-code/MantleBds/releases/latest), then **Upload & Extract** it into the server root.
5. Ensure `bedrock_server`, `bedrock_server.bin`, `mantle.so`, and `libmimalloc.so` have `755` permissions.
6. Click **Start** — verify the **MANTLE** banner and `Allocator: mimalloc v2.1.7 aktif` appear in console.

### Option B — Linux VPS / SSH
```bash
# 1. Rename Mojang's original binary FIRST
mv bedrock_server bedrock_server.bin
chmod +x bedrock_server.bin

# 2. Extract v1.4.1 release (bedrock_server, mantle.so, libmimalloc.so)
unzip -o MantleBDS-v1.4.1-linux-x64.zip
chmod +x bedrock_server mantle.so libmimalloc.so

# 3. (Optional) Verify SHA-256 checksums
sha256sum -c sha256sums.txt --ignore-missing
```

### Upgrading from `v1.3.0` → `v1.4.1` (Hosting Panels & VPS)
Because `v1.4.1` introduces a new launcher (`bedrock_server`) + **`libmimalloc.so`**:
1. **Stop** your server *(make sure `bedrock_server.bin` is already present — **do not rename again**)*.
2. Upload & extract **`MantleBDS-v1.4.1-linux-x64.zip`** directly into the server root (`worlds/` and `mantle/config.json` are untouched).
3. Ensure `bedrock_server`, `mantle.so`, and `libmimalloc.so` have `755` permissions, then **Start**.

---

## Plugin SDK (For Developers)

- C ABI Headers: [`sdk/include/mantle/MantleAPI.h`](sdk/include/mantle/MantleAPI.h) (`sdk/include/mantle/c_api/*.h`)
- C++17 RAII Wrapper: [`sdk/include/mantle/MantleAPI.hpp`](sdk/include/mantle/MantleAPI.hpp)
- Multi-Language SDKs: [`sdk/rust/mantle-sdk/`](sdk/rust/mantle-sdk/), [`sdk/zig/mantle.zig`](sdk/zig/mantle.zig), [`sdk/typescript/`](sdk/typescript/), [`sdk/lua/`](sdk/lua/)
- Full API Reference: [`api-docs/`](api-docs/)
- Quick-Start Guide: [`PLUGIN_DEV_GUIDE.md`](PLUGIN_DEV_GUIDE.md)

---

## License & Security

MantleBDS is released as **Proprietary Freeware** (see [`LICENSE`](LICENSE)).  
Always download official binaries only from [**github.com/arsya-code/MantleBds/releases**](https://github.com/arsya-code/MantleBds/releases) and verify `sha256sums.txt`.
