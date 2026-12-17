<p align="center">
  <img src="assets/mantle-wordmark-color.png" alt="MantleBDS Logo" width="540">
</p>

<h3 align="center">Native C++17 Runtime Optimizer, Built-in Live Web Profiler, Anti-Xray, Anti-Dupe & Safe Plugin Framework for Minecraft Bedrock Dedicated Server (Linux x64)</h3>

<p align="center">
  <a href="README.md">🇮🇩 Bahasa Indonesia</a> &nbsp;|&nbsp; <strong>🇺🇸 English</strong>
</p>

<p align="center">
  <a href="https://github.com/arsya-code/MantleBds/releases/latest"><strong>Download Latest Release</strong></a> •
  <a href="CONFIGURATION.en.md">Configuration Guide</a> •
  <a href="PLUGIN_DEV_GUIDE.md">Plugin SDK Guide</a> •
  <a href="CHANGELOG.en.md">Changelog</a> •
  <a href="https://github.com/arsya-code/MantleBds/issues">Report Issue</a>
</p>

---

## What is MantleBDS?

**MantleBDS** is a native (`LD_PRELOAD`) runtime optimizer, built-in real-time web profiler (**Mantle Web Profiler**), server security suite (**Hide Seed**, **Native Anti-Xray**, **Built-in Anti-Dupe**, **BanList**), and safe C/C++ plugin framework for **Minecraft Bedrock Dedicated Server (Linux x64)** — running cleanly without modifying Mojang's official binary (`bedrock_server.bin`) and without ever touching LevelDB world files.

### Key Features (`v1.3.0`)
- **Rolling Multi-Version Hook Profiles & `mantle verify` (Verified BDS `1.26.70.x` – `1.26.71.x`):**
  Automatically matches the detected BDS version against verified AOB profiles (`mantle/signatures.json` v2, rolling 3–4 latest versions + `.text`/prologue validation before detouring), backed by a **Universal Auto-Calibrator** for new BDS releases and **`mantle verify`** for live compatibility & struct-offset self-checks.
- **Adaptive TPS Guard & 28 Active Native Hooks:**
  Keeps TPS locked at `20.00` using Green/Yellow/Red Zones, **Proactive Green-Zone ECS Throttling**, **True Native Tiered Distance EAR & NoAI** (`> 40` blocks, no fake slowness effects, protecting Add-on mobs/Villagers/Bosses/Pets/NameTags), **Per-Entity Collision Cap** (3D spatial grid + Round-Robin Fairness + `bypass_collision_limit_on_player`), and **1-Click Presets** (`mantle preset <smp|ramai|anarchy|vanilla>`).
- **Modular Config Files (`mantle/config/*.json`) & Auto-Migrator:**
  Cleanly split into `mantle/config.json` (core), `optimization.json`, `anti_xray.json`, `fake_seed.json`, and `anti_dupe.json` with `config_version` + `mantle_version` — automatically preserving all user values on upgrades (renaming previous files to `*.json.old`).
- **External `.lang` Language Files & Instant Startup:**
  Console strings live in `mantle/lang/id.lang` & `mantle/lang/en.lang` (Minecraft Bedrock `.lang` format, freely editable or extendable with custom `mantle/lang/<code>.lang`, hot-reloaded via `mantle reload` / `mantle lang <code>`), plus a **Signature Offset Cache** for ultra-fast restarts (`< 0.5s`).
- **Hide Seed (`fake_seed`) & Native Anti-Xray (`anti_xray`):**
  Hides the real world seed from clients (`random` / `fixed` / `per_player_random`) and protects ores from X-ray packs via **Mode 1** (*Hide Ores*) and **Mode 2** (*Fake Ores* filling stone/deepslate/netherrack in Overworld & Nether).
- **Built-in Modular Anti-Dupe & BanList System:**
  Modular Anti-Dupe architecture (`scripts/antidupe/*.js`, 1 file per dupe type) blocks popular duplication exploits (Bundle+Redstone, Piston Container, Concurrent Container, Portal Container, Illegal Stacks) with configurable punishments (`warn`, `kick`, `tempban`, `ban`, `ban-ip`), custom `kick_message` / `ban_message`, and console ban management (`mantle ban`, `mantle tempban`, `mantle unban`, `mantle banlist`).
- **Built-in Live Web Profiler + Auto-Install World Inspector:**
  Inspect TPS, MSPT, CPU, RAM, Heap/Fragmentation, ECS/Dimension/Network breakdown, Add-on Health Monitor, and entity/chunk hotspots directly in your browser — with **0% overhead** when disabled, 256-bit token authentication (`mantle/web_token`), and built-in rate limiting.
- **Modular Plugin Framework (`MantleAPI v1`):**
  14 domain sub-interfaces (`MantleAPI.h`) + C++17 RAII wrapper (`MantleAPI.hpp`), Built-in Permission Engine, Native Slash Commands + Tab Completion, and `strict` plugin security by default (`mantle trust <file.so>`).

---

## Feature Previews (`v1.3.0`)

### Hide Seed (`fake_seed`)
| Before (`enabled: false`) | After (`mode: "fixed"`, `seed: 999`) |
| :---: | :---: |
| ![Real Seed](assets/showcase/fake-seed-before.png) | ![Fake Seed](assets/showcase/fake-seed-after.png) |

### Native Anti-Xray (`anti_xray`)
| Overworld (OFF) | Overworld (Mode 1) | Overworld (Mode 2 — Fake Ores) |
| :---: | :---: | :---: |
| ![Overworld OFF](assets/showcase/antixray-overworld-off.jpg) | ![Overworld Mode 1](assets/showcase/antixray-overworld-mode1.jpg) | ![Overworld Mode 2](assets/showcase/antixray-overworld-mode2.jpg) |

| Nether (OFF) | Nether (Mode 2 — Fake Ores) |
| :---: | :---: |
| ![Nether OFF](assets/showcase/antixray-nether-off.jpg) | ![Nether Mode 2](assets/showcase/antixray-nether-mode2.jpg) |

> See the complete guide to every `mantle/config.json` option in [**CONFIGURATION.en.md**](CONFIGURATION.en.md).

---

## Supported Platforms

| Platform / OS | Status | Notes |
| --- | --- | --- |
| **Linux x86_64** (Debian 11/12/13, Ubuntu 20.04/22.04/24.04+, Rocky/Alma 9, Fedora, Arch) | ✅ Supported | Universal GLIBC ≥ 2.31 (Pterodactyl, Pelican, Calagopus, Docker) |
| **Windows (`bedrock_server.exe`)** | ❌ Not Supported | Use **WSL2 (Ubuntu/Debian)** or **Docker Desktop** |
| **Linux ARM64 / macOS** | ❌ Not Supported | Official Mojang BDS binaries are only available for x86_64 |

---

## Quick Installation (Linux x64 / Pterodactyl / Calagopus)

1. Download the latest release package (`MantleBDS-v1.2.0-linux-x64.zip`) from [**Releases**](https://github.com/arsya-code/MantleBds/releases/latest).
2. Verify binary integrity with `sha256sums.txt`:
   ```bash
   sha256sum -c sha256sums.txt --ignore-missing
   ```
3. Rename Mojang's official BDS binary to `bedrock_server.bin`:
   ```bash
   mv bedrock_server bedrock_server.bin
   chmod +x bedrock_server.bin
   ```
4. Extract `bedrock_server` (Mantle Launcher) and `mantle.so` into your BDS root directory, then start the server normally (`./bedrock_server`).
5. Switch console language to English anytime by running `mantle lang en` (or setting `"language": "en"` in `mantle/config.json`).
6. Read [**CONFIGURATION.en.md**](CONFIGURATION.en.md) for the full `mantle/config.json` reference and setup guides for **Web Viewer**, **Hide Seed**, **Anti-Xray**, **Anti-Dupe**, **BanList**, and **ChunkGuard**.

---

## Plugin SDK (For Developers)

Community developers can build native C/C++ plugins for MantleBDS using the public SDK in this repository:
- C ABI Header: [`sdk/include/mantle/MantleAPI.h`](sdk/include/mantle/MantleAPI.h)
- C++17 RAII Wrapper: [`sdk/include/mantle/MantleAPI.hpp`](sdk/include/mantle/MantleAPI.hpp)
- Sample Plugin: [`examples/sample_plugin/SamplePlugin.cpp`](examples/sample_plugin/SamplePlugin.cpp)
- Quick-Start Guide: [`PLUGIN_DEV_GUIDE.md`](PLUGIN_DEV_GUIDE.md)

---

## Support Development (Donations)

MantleBDS is provided **free** for the entire Minecraft Bedrock community. If MantleBDS helps keep your server smooth and lag-free, donations go directly toward research, test servers, and ongoing development!

> **https://saweria.co/MantleBDS**

---

## License & Security

MantleBDS is released as **Proprietary Freeware** (see [`LICENSE`](LICENSE)).  
Always download official binaries exclusively from [**github.com/arsya-code/MantleBds/releases**](https://github.com/arsya-code/MantleBds/releases) and verify `sha256sums.txt`.
