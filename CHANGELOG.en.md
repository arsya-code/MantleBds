# MantleBDS Changelog

> [🇮🇩 Bahasa Indonesia](CHANGELOG.md) | **🇺🇸 English**

All public **MantleBDS** release updates are documented here.

## [1.2.0] - 2026-12-16

### Core Performance & Optimizations
- **Per-Entity Collision Cap (`PushActorsSystem::pushActors` — 28 Active Hooks):** Caps collision pushes per entity (`max_collisions_per_tick: 2` default) with *Round-Robin Fairness* and `allow_entity_cramming_on_player: true` so dense mob farms stay smooth while player collisions remain natural.
- **Villager Trading Hall & Stationary 1×1 Mob Optimizer:** Reduces AI overhead for villager trading halls (`DwellerSystem`) and continuously stationary 1×1 mobs without breaking restocking or trading.
- **Smart Hopper & Crammed Mob Physics Throttling:** Adaptive hopper tick scaling (Green Zone `1` = 100% vanilla speed, Yellow `3`, Red `6`) plus 4×4 spatial-cell physics throttling for overcrowded mob areas (`>= 8` mobs/cell).
- **Perfected Anti-Xray Mode 1 & SubChunk LRU Cache:** Mode 1 (*Hide Ores*) now hides buried ores across full sub-chunk edges (`0..15`), Mode 2 automatically fills full fake ores, backed by a 2048-entry SubChunk LRU cache to reduce CPU overhead.
- **Signature Offset Cache (`mantle/sig_cache.dat`):** Warm restart times cut dramatically to `< 0.5s` (auto-invalidated on BDS binary updates) with accurate BDS version detection.

### Usability & Console Polish
- **Multi-Language (`id` / `en`):** Indonesian (default) & English support via `"language"` in `mantle/config.json` or `mantle lang <id|en>`, plus bilingual public repository documentation.
- **Auto-Persist Console Commands:** Changes made via `mantle lang`, `mantle guard`, `mantle antidupe`, and `mantle preset` are automatically saved to `mantle/config.json` so they persist across restarts.
- **Cleaner & Colored Console Logs:** ANSI colors for `[Mantle/WARN]` (yellow) and `[Mantle/ERROR]` (red) on stdout, plus a concise startup summary without hook-list spam.

---

## [1.1.0] - 2026-12-14

### New Features
- **Hide Seed (`fake_seed`):** Hides the real world seed from clients with `random`, `fixed` (custom seed), and `per_player_random` modes, including an automatic `client-side-chunk-generation-enabled` safety guard.
- **Native Anti-Xray (`anti_xray`):**
  - **Mode 1 (*Hide Ores*):** Hides buried ores behind solid blocks in Overworld & Nether.
  - **Mode 2 (*Fake Ores*):** Injects fake ores throughout buried stone/deepslate/netherrack in Overworld & Nether.
- **Built-in Anti-Dupe Engine (`anti_dupe`):** Protects against popular duplication exploits (Bundle+Redstone, Piston Container, Concurrent Container, Portal Container, Illegal Stacks) with configurable punishments (`warn`, `kick`, `tempban`, `ban`, `ban-ip`) plus customizable `kick_message` and `ban_message`.
- **BanList System & Console Commands:** Added `mantle ban`, `mantle tempban`, `mantle unban`, and `mantle banlist` with automatic enforcement on player rejoin.
- **Automatic Config Migration (`ConfigMigrator`):** New config keys are automatically added to `mantle/config.json` on version updates without overwriting existing settings (with automatic `mantle/config.json.bak` backup).
- **Security & Stability:** 256-bit token authentication + rate limiting on Web Profiler (`bind_address` defaults to `127.0.0.1`), `strict` plugin security mode by default (`mantle trust`), Heap/Fragmentation monitoring, `ChunkGuard` `merge_only` default + boot-time `chunk_guard.enabled` sync fix.

---

## [1.0.0] - 2026-12-14 (Public Debut Release)

Initial public release of **MantleBDS v1.0.0** and the **Modular Plugin SDK `MantleAPI v1`** for Minecraft Bedrock Dedicated Server (Linux x64, Universal GLIBC ≥ 2.30).

### Runtime Optimizer & Performance
- **25 Active Native Hooks & 18+ Auto-Resolvers:** Cross-update safe interception for `Level::tick`, `Dimension::tick`, `EntitySystemsManager`, `LevelChunkSaveManager`, `NetworkSystem`, plus 12+ ECS AI/sensor/navigation/hopper/liquid systems.
- **True Native Tiered Distance EAR & NoAI:** Distance-based mob AI throttling (near / mid / far) up to **True Native NoAI** beyond `ear_freeze_range: 40`, with no fake slowness effects, fully configurable in `mantle/config.json`.
- **Adaptive TPS Guard & Proactive Green-Zone Throttling:** Keeps TPS stable at `20.00` with Green/Yellow/Red Zones, Tick Staggering, Smart Idle-Stroll Throttling, and full protection for Add-on mobs, Villagers, Bosses, Pets, and NameTagged mobs.
- **1-Click Performance Presets:** Console command `mantle preset <smp|ramai|anarchy|vanilla>` to switch optimization profiles instantly.
- **Smart Memory Trimmer & Item/XP Guard:** Allocator tuning & periodic adaptive `malloc_trim`, plus stackable item merging and extreme XP-orb protection in dense chunks.

### Live Web Profiler & Diagnostics
- **Built-in Live Web Profiler:** Real-time TPS/MSPT/CPU/RAM graphs, ECS/Dimension/Network breakdown, Active Native Hooks list, Custom Add-ons (including world-local packs), and automatic public IP detection — with 0% overhead when disabled.
- **Script & Add-on Health Monitor:** Tracks `[Scripting]` errors & warnings per 60 seconds in real time to flag laggy add-ons (`HIGH LAG RISK` / `ERROR` / `SPAM WARN`).
- **Auto-Spike Forensics & Hang Watchdog:** Automatic lag-spike alerts (`>= 75 ms`) with breakdown, hang dumps if a tick freezes `>= 20s`, **Startup Performance Advisor**, and per-start log files (`mantle/logs/mantle-YYYY-MM-DD_HH-MM-SS.log`).
- **Auto-Install World Inspector:** Companion Behavior Pack installed and registered automatically without overwriting existing entries in `world_behavior_packs.json`.

### Modular Plugin Framework (`MantleAPI v1`)
- **14 Domain Sub-Interfaces (`MantleAPI.h`) + C++17 RAII Wrapper (`MantleAPI.hpp`):** `logger`, `events`, `commands`, `permissions`, `services`, `scheduler`, `players`, `worlds`, `entities`, `ui`, `scoreboard`, `messenger`, `diagnostics`, and `unsafe`.
- **Built-in Permission Engine:** Supports `registerPermission` (`TRUE`/`FALSE`/`OP`/`NOT_OP`), `hasPermission`, wildcard `PermissionAttachment`, automatic BDS `permissions.json` loading, command permission integration, and *External Provider Hook*.
- **Native Slash Commands, Events & Safe World Bridge:** Native tab-completion, `Silent Command Execution`, 6-level priority `EventBus` (`LOWEST`..`MONITOR`), `Plugin Dependency Ordering` (`depend`/`softDepend`), `Service Registry`, `Main-Thread Scheduler`, `Chunk State Query`, `Sync Block R/W`, `Pre-Login`, `Fake Seed`, `Anti-Xray`, `Anti-Dupe`, and Native UI Forms.
- **Hosting & Distribution Security:** Safe API by default, ELF symbol audit, **SHA-256** verification (`MANTLE_PLUGIN_MODE=open|strict|off`), and optional **SHA-256 Verified Auto-Updater** in the launcher.
