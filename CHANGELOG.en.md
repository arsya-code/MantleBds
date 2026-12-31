# MantleBDS Changelog

> [🇮🇩 Bahasa Indonesia](CHANGELOG.md) | **🇺🇸 English**

All public **MantleBDS** release updates are documented here.

## [1.4.1] - 2026-12-31

### Performance Optimization, Adaptive View-Distance & Server Management
- **Adaptive Dynamic View-Distance (Live Without Restart):**
  - Added `DynamicViewDistance` with native `ServerNetworkHandler::handleRequestChunkRadius` hook to automatically step down chunk render radius during sustained **YELLOW** (`default=7`, `smp=6`, `anarchy=5`) / **RED** (`5`) MSPT pressure (10s stabilization window) and smoothly restore on **GREEN** (20s window, mobile-friendly with zero reset spam).
  - Added live console command `mantle viewdistance <status|auto|on|off|5..32>` (alias `mantle vd`) and full `dynamic_view_distance_*` config toggles in `mantle/config/optimizer.json`.
- **Real `Spawner::tickMobSpawning` Hot-Path & Smart Mob-Spawn Throttle:**
  - Fixed `Spawner::tickMobSpawning` signature to target the real per-chunk per-tick `LevelChunk::tick -> level->getSpawner()->tick(...)` path with automatic stale `sig_cache.dat` invalidation, `mob_spawn_green_divisor`, Emergency Pause (`MSPT >= 55 ms`), and Fast Far-Mob Despawn in `chunk_guard.js`.
- **Hot-Path Lock-Free & 0-Plugin Fast-Path:**
  - Added *0-plugin fast-path* across all **26 gameplay hooks**, **18 packet hooks** (including `PlayerAuthInputPacket`), and `Mob::_hurt` / `Player::_hurt`.
  - Upgraded `PacketBridge::dispatchPacket` stats to a **lock-free atomic array** (512 slots) with zero-lock fast-path when no packet listeners are registered.
  - Optimized `TpsMonitor` (`O(1)` lock-free), `EarDistanceOptimizer` (thread-local pool cache), `EntityOptimizer` (allocation-free ring array), and `mimalloc` / `MemoryTrimmer` stall avoidance.
- **Presets, 1-Click Auto-Setup & Full Per-Feature Toggles:**
  - Refined presets to `<default|smp|anarchy|vanilla>`, added `mantle setup [default|smp|anarchy]` (auto-patches `server.properties` to `snappy` + optimal view/tick distance + `web_viewer.bind_address = 0.0.0.0`), `mantle profiler port <port>`, and exposed every throttle toggle in default `mantle/config/optimizer.json`.
- **Stability:**
  - Fixed missing 7th stack parameter (`firePosPtr`) in `FireBlock::checkBurn` hook on BDS `1.26.71`.
- **MantleAPI v1 & WorldGen Expansion (`1,512` APIs · `27` Domains · `88` Active Native Hooks):**
  - Added +189 append-only APIs (`1,323` → `1,512`, `100%` C++17 SDK parity), expanded native 0-tick sync-cancel events to **42**, added native wire packet delivery (`BossEvent`, `UpdateAbilities`, `ChunkRadiusUpdated`, multi-viewer NPC/hologram, Virtual Chest/Anvil), plus WorldGen `onQueryBiome`, `CustomBiomeSource` proxy, and Native Vanilla Beardifier pass.

## [1.4.0] - 2026-12-24

### Vanilla-Safe Performance, Bundled `mimalloc v2.1.7` & MantleAPI v1 Final
- **Bundled Microsoft `mimalloc v2.1.7` (MIT) & Dual-Allocator `MemoryTrimmer`:**
  - Ships `libmimalloc.so` (*lock-free multi-thread heap*) preloaded automatically by the launcher (`memory_trim.allocator: "auto"`) with safe `glibc` fallback.
  - Cuts RAM usage and eliminates `glibc` heap lock contention during parallel chunk generation.
- **Idle-Server Sleep Mode, Native Chat Hook & QuickJS Profiler Split:**
  - Automatically pauses periodic background tasks after 60s at 0 players; adds native `TextPacket::_read` chat hook (0 Beta APIs), `ScriptEngine::tick` QuickJS timing split, and optional Discord Webhook TPS Drop Auto-Alert.
- **MantleAPI v1 Final — 27 Domains (`1,323/1,323` C++17 SDK Parity):**
  - Added `MantleWorldGenApi` (#25, custom WorldGen + mega-structures), `MantleCryptoApi` (#26), `MantleNbtApi` (#27), and stable `structSize` ABI contracts across all 114 event structs.

## [1.3.0] - 2026-12-20

### Open Plugin Ecosystem (MantleAPI v1 — 24 Domains & Multi-Language)
- **Full MantleAPI v1 (24 Domains, 1,260/1,260 C++17 SDK Parity):**
  - Complete C++17 RAII SDK (`MantleAPI.hpp`, `MantleBinaryStream.hpp`, `MantleNbt.hpp`, `MantleCommandBuilder.hpp`), full `api-docs/` reference, and **Inter-Plugin Service Registry** with safe auto-cleanup prior to `dlclose()`.
  - **`.mpl` Plugin Bundle Standard & `MantlePackApi` (Domain #24):** Automatic companion `resource_pack/` & `behavior_pack/` installer, `mantle plugin inspect`, and `scripts/mantle_sdk_check.py` validator/packager CLI.
  - **Native Packet Delivery for UI Forms, Scoreboard/Sidebar & Per-Player Time/Weather:** Zero-latency packet transport via `NativePacketSender`, plus **Dynamic Custom Dimension Registry**, **HTTP Client & HTTP Server/Webhook API (Domain #23)**, **WebSocket/TLS Client**, and **Hardened SQLite/MySQL Database Engine**.
  - **Multi-Language Plugin Ecosystem (Tier 1 & Tier 2, 0% core overhead):**
    - **Rust SDK** (`sdk/rust/mantle-sdk/` + `examples/rust_starter/`) & **Zig SDK** (`sdk/zig/mantle.zig` + `examples/zig_starter/`) — 100% native `.mpl`.
    - **TypeScript / JavaScript Adapter** (`MantleJS.mpl` via QuickJS-NG + `sdk/typescript/mantle-api.d.ts` + `examples/ts_starter/`) & **Lua 5.4 Adapter** (`MantleLua.mpl` + `sdk/lua/mantle.lua` + `examples/lua_starter/`) — optional & hot-reloadable.
- **Mantle API Debugger (`mantle/config/api_debug.json`):** `mantle debug [status|on|off|trace|events|stats|inspect|dump]` + `GET /api/debug` endpoint (opt-in, 0% overhead when disabled).

### Pure Native C++ Anti-Xray, Ping/TPS Telemetry & Multi-Version Hooks
- **100% Pure Native C++ Anti-Xray Instant Reveal:** Neighbor reveals for both single-block mining and massive TNT chains (Mode 1 & Mode 2) now run entirely in native C++ (`AntiXrayShadowCache` 16,384 4-bit packed subchunks + `UpdateSubChunkBlocksPacket` & `UpdateBlockPacket` with BDS 1.26.71 ZigZag `Y` & anti-ghost-block protection), 0% JS overhead.
- **Native Ping & TPS Scoreboard Telemetry (`mantle_ping`, `mantle_tps`, `mantle_tps_dec`):** Measures true network RTT (**NetherNet STUN** + **RakNet**, 0 Beta APIs), `mantle ping` console command, and automatic vanilla scoreboard sync (including 1-decimal TPS via `mantle_tps` + `mantle_tps_dec`).
- **Rolling Multi-Version Hook Profiles (`signatures.json` v2) & `mantle verify`:** Verified profiles for **`1.26.70.x`** & **`1.26.71.x`** (50 active hooks), 5-byte near-jump fallback (`PushActorsSystem::pushActors`), `MountPathingGoal::tick` CrashGuard, and Chained Crash Backtrace Handler.
- **Modular Configs (`mantle/config/*.json`) & External `.lang` Files:** Clean split configuration (`optimization`, `anti_xray`, `fake_seed`, `api_debug`) with `*.json.old` auto-migration and hot-reloadable `mantle/lang/{id,en}.lang`.
- **Built-in Anti-Dupe Decoupled from Core:** Native `MantleAPI v1` primitives (`onItemStackRequest`, `onPlayerItemDrop`, `onPlayerItemPickup`, `onPlayerContainerOpen`) remain 100% available for external `.mpl` Anti-Dupe plugins.

### Bug Fixes
- **`MountPathingGoal::tick` CrashGuard & Core Hardening:** Eliminated `SIGSEGV` crashes on mount/jockey target despawn, hardened cross-subsystem locking/UAF safety, and added `densePagesEnd` bounds-checking in `EarDistanceOptimizer`.
- **Per-Entity Collision (`CollisionOptimizer`):** Renamed `allow_entity_cramming_on_player` → `bypass_collision_limit_on_player`, fixed Green-Zone double-skipping, upgraded spatial hashing to 3D `(bx, by, bz)`, and fixed *Round-Robin Fairness*.

---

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
