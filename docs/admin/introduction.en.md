# MantleBDS Administration Overview

**MantleBDS** is a native C++17 (`LD_PRELOAD`) runtime optimizer, security layer, and plugin framework for **Minecraft Bedrock Dedicated Server (BDS)** on Linux x86_64.

MantleBDS runs directly inside Mojang’s official BDS binary without replacing the vanilla gameplay engine—keeping all redstone mechanics, mob AI, structures, worlds, and Bedrock add-ons 100% authentic.

## Key Features for Server Admins

- **Native Memory & Allocator Optimization:** Bundled **Microsoft `mimalloc v2.1.7`** (*lock-free multi-thread heap*) paired with an **Adaptive MemoryTrimmer** that automatically returns unused heap RAM to the OS during bursts and idle periods.
- **TPS Guard & Performance Advisor:** Monitors MSPT in real time (Yellow/Red Zone) and provides actionable `server.properties` recommendations directly in the console on boot.
- **Native Anti-Xray & HideSeed:** Server-side ore protection (*Hide Ores* & *Fake Ores* modes) and world seed masking directly at the network packet layer with zero add-on overhead.
- **Live Web Profiler & Diagnostics:** Real-time web profiler (TPS 10s/1m/5m, MSPT min/avg/p95/max, RAM, CPU, tick monitor) with 0% idle overhead and 256-bit rotating session tokens.
- **Stale LevelDB Lock Auto-Cleaner:** The launcher automatically cleans leftover `db/LOCK` files after unexpected crashes or power loss.
- **MantleAPI v1 (27 Domains, 1,512 Functions):** Supports native C++17 `.mpl` plugins with SHA-256 verification policies (`OPEN` / `STRICT`).
- **Zero-Config Scoreboard Sync:** Automatically syncs player TPS & ping to scoreboard objectives for display in HUD/actionbar add-ons.

## System Requirements

| Component | Minimum / Supported Specification |
| :--- | :--- |
| **Operating System** | Linux x86_64 (Ubuntu 20.04/22.04/24.04+, Debian 11/12/13, Rocky/Alma 9, Fedora, Arch) |
| **GLIBC** | `>= 2.31` (Universal Linux x64 build) |
| **Target Server** | Official Linux Minecraft Bedrock Dedicated Server (BDS) from Mojang |
| **Panel / Runtime** | Pterodactyl, Pelican, Calagopus, Docker, or Linux VPS (`systemd` / `screen` / `tmux`) |
| **Unsupported Platforms** | Windows (`bedrock_server.exe`) & Linux ARM64 |

> [!TIP]
> Always check [BDS Version Compatibility](../VERSION_COMPATIBILITY.md) to verify your BDS build is covered by MantleBDS’s active hook profiles.

## Next Steps

1. Continue to **[Installation & Updates](installation.en.md)** to deploy MantleBDS on a hosting panel or Linux VPS.
2. Read **[Configuration](configuration.en.md)** to tune `mantle/config.json`, Anti-Xray, HideSeed, and `server.properties`.
3. Explore **[Console Commands](commands.en.md)** to inspect TPS, RAM, hooks, and 1-click presets.
4. Review **[Benchmarks](../benchmarks.md)** for real-world performance data comparing MantleBDS against Vanilla BDS.
