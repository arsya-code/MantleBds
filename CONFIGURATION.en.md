# Complete MantleBDS Configuration Guide (`mantle/config.json` & `mantle/config/*.json`)

> [🇮🇩 Bahasa Indonesia](CONFIGURATION.md) | **🇺🇸 English**

All **MantleBDS** settings are automatically generated on first startup and split into modular configuration files for clean management:

- `mantle/config.json` — Core settings (`language`, `optimizer_enabled`, `memory_trim`, `tps_guard`, `web_viewer`, `plugins`, `console_commands_enabled`)
- `mantle/config/optimization.json` — Optimization settings (`entity_optimizer`, `chunk_guard`, `idle_stroll_throttle`, `villager_optimizer`, `hopper_optimizer`, `physics_throttle`)
- `mantle/config/anti_xray.json` — Native Anti-Xray settings (`anti_xray`)
- `mantle/config/fake_seed.json` — Hide Seed settings (`fake_seed`)
- `mantle/config/api_debug.json` — API Debugger settings for Mantle & plugin developers (`api_debug`, opt-in default disabled / 0% overhead)
- `mantle/lang/id.lang` & `mantle/lang/en.lang` — External `.lang` language files (`key=Value` format). Freely editable or extendable with custom `mantle/lang/<code>.lang` files, then apply live with `mantle reload`.

> **Auto-Migration & Config Versioning (`config_version` + `mantle_version`):** Every config file tracks `"config_version"` and `"mantle_version"`. When upgrading `mantle.so` to a newer version with new keys, all existing user values are automatically preserved into the new file while the previous file is safely renamed to `*.json.old`. Console commands (`mantle lang`, `mantle guard`, `mantle antidupe`, `mantle preset`) also persist changes automatically to the corresponding config file.

---

## 1. General Settings (`mantle/config.json`)

| Key | Default | Description |
| --- | --- | --- |
| `config_version` | `2` | Internal MantleBDS configuration schema version (triggers safe `*.json.old` auto-migration) |
| `mantle_version` | `"1.4.1"` | MantleBDS version that generated/migrated the config file |
| `language` | `"id"` | Language code matching `mantle/lang/<code>.lang` (`"id"`, `"en"`, or custom). Can be switched live with `mantle lang <code>` |
| `optimizer_enabled` | `true` | Master switch for all runtime optimizations (RAM trimmer, EAR, collision cap, idle-stroll, hopper, physics) |
| `console_commands_enabled` | `true` | Enables `mantle ...` console commands |
| `plugins_enabled` | `true` | Enables loading native `.so` plugins from `mantle/plugins/` |
| `auto_install_inspector` | `true` | Automatically installs & registers the `mantle_inspector` Behavior Pack (World Inspector, ChunkGuard, Anti-Dupe, Anti-Xray reveal) without overwriting other packs |

---

## 2. RAM Optimization (`memory_trim`)

```json
"memory_trim": {
  "enabled": true,
  "interval_sec": 300,
  "high_watermark_mb": 0,
  "tune_allocator": true
}
```

| Key | Default | Description |
| --- | --- | --- |
| `enabled` | `true` | Enables adaptive background glibc heap trimming (`malloc_trim`) |
| `interval_sec` | `300` | Memory trim check interval in seconds (minimum `60`s cooldown, automatically deferred when server is busy `MSPT >= 30 ms`) |
| `high_watermark_mb` | `0` | Emergency RAM threshold (MiB) to trigger earlier trimming (`0` = disabled) |
| `tune_allocator` | `true` | Tunes glibc allocator (`M_ARENA_MAX=4`, `M_TRIM/MMAP_THRESHOLD=4MB`) to prevent RSS memory bloat |

---

## 3. TPS Guard (`tps_guard`)

```json
"tps_guard": {
  "yellow_zone_mspt": 35.0,
  "red_zone_mspt": 43.0
}
```

| Key | Default | Description |
| --- | --- | --- |
| `yellow_zone_mspt` | `35.0` | MSPT threshold to enter **Yellow Zone** (gently reduces mob AI & collision load) |
| `red_zone_mspt` | `43.0` | MSPT threshold to enter **Red Zone** (aggressive throttling, temporary chunk-save deferral, and automatic RAM trim to preserve `20.00` TPS) |

---

## 4. Mob & AI Optimization (`entity_optimizer`)

```json
"entity_optimizer": {
  "ear_enabled": true,
  "ear_near_range": 16,
  "ear_near_divisor": 2,
  "ear_mid_range": 28,
  "ear_mid_divisor": 4,
  "ear_freeze_range": 40,
  "ear_far_divisor": 6,
  "ear_activation_range": 28,
  "ear_idle_skip_interval": 4,
  "idle_stroll_throttle": true,
  "idle_stroll_divisor": 3,
  "collision_cap_enabled": true,
  "max_collisions_per_tick": 2,
  "bypass_collision_limit_on_player": true,
  "villager_trading_hall_opt": true,
  "villager_trading_hall_divisor": 4,
  "stationary_mob_divisor": 4,
  "hopper_optimizer_enabled": true,
  "hopper_green_divisor": 1,
  "hopper_yellow_divisor": 3,
  "hopper_red_divisor": 6,
  "physics_throttle_enabled": true,
  "crammed_cell_threshold": 8,
  "crammed_cell_divisor": 2,
  "protect_non_vanilla_namespaces": true,
  "protect_named_entities": true,
  "ignored_namespaces": ["custom", "boss", "decor"],
  "ignored_entities": ["minecraft:ender_dragon", "minecraft:wither", "minecraft:warden"]
}
```

| Key | Default | Description |
| --- | --- | --- |
| `ear_enabled` | `true` | Enables **True Native Tiered Distance EAR & NoAI** (scales mob AI frequency by distance to nearest player without fake slowness effects) |
| `ear_near_range` / `ear_near_divisor` | `16` / `2` | Mobs within `<= 16` blocks run AI every `1/2` ticks (set divisor to `1` for 100% full AI near players) |
| `ear_mid_range` / `ear_mid_divisor` | `28` / `4` | Mobs at `16..28` blocks run AI every `1/4` ticks |
| `ear_freeze_range` / `ear_far_divisor` | `40` / `6` | Mobs at `28..40` blocks run AI every `1/6` ticks; beyond `> 40` blocks enter **True Native NoAI** (completely frozen) |
| `ear_activation_range` / `ear_idle_skip_interval` | `28` / `4` | Fallback activation range & idle AI interval |
| `idle_stroll_throttle` / `idle_stroll_divisor` | `true` / `3` | Reduces random idle wandering pathfinding (`1/3` chance in Green Zone) |
| `collision_cap_enabled` / `max_collisions_per_tick` | `true` / `2` | Caps per-entity collision pushes per tick in dense mob farms (with *Round-Robin Fairness*) so hundreds of mobs do not spike CPU |
| `bypass_collision_limit_on_player` | `true` | Players (and mobs within 1.8 blocks of a player) always receive full collision pushes for natural gameplay |
| `villager_trading_hall_opt` / `villager_trading_hall_divisor` | `true` / `4` | Reduces villager trading hall AI overhead (`DwellerSystem` & 1×1 boxed villagers) without breaking restocking or trading |
| `stationary_mob_divisor` | `4` | Lowers AI tick rate for mobs staying continuously inside a 1×1 space |
| `hopper_optimizer_enabled` / `hopper_*_divisor` | `true` / `1, 3, 6` | Adaptive hopper tick throttling (Green Zone `1` = 100% vanilla speed, Yellow `3`, Red `6`) |
| `physics_throttle_enabled` / `crammed_cell_*` | `true` / `8, 2` | Throttles physics/movement checks in overcrowded 4×4 spatial cells (`>= 8` mobs per cell) |
| `protect_non_vanilla_namespaces` | `true` | Protects all custom Add-on mobs (non-`minecraft:` namespaces) from throttling |
| `protect_named_entities` | `true` | Protects NameTagged mobs so they always run normally |
| `ignored_namespaces` | `["custom", ...]` | Additional namespaces always exempt from throttling |
| `ignored_entities` | `["minecraft:ender_dragon", ...]` | Specific entities (Bosses, etc.) that always run at 100% speed |

---

## 5. Web Viewer / Live Profiler Setup (`web_viewer`)

The Web Profiler is **disabled by default (`0%` overhead)** and binds to `127.0.0.1` for security.

```json
"web_viewer": {
  "enabled": false,
  "bind_address": "127.0.0.1",
  "port": 19136,
  "public_host": "",
  "rate_limit_per_min": 120
}
```

| Key | Default | Description |
| --- | --- | --- |
| `enabled` | `false` | If `true`, Web Profiler starts automatically on boot (recommended `false`, start on demand via `mantle profiler start`) |
| `bind_address` | `"127.0.0.1"` | HTTP server bind address (`"127.0.0.1"` for local/SSH tunnel only; set to `"0.0.0.0"` to access externally via panel/VPS port) |
| `port` | `19136` | TCP port for the Web Viewer (match with an open additional port on Pterodactyl / Calagopus / VPS firewall) |
| `public_host` | `""` | Manual public IP or domain if automatic public IP detection does not match your setup |
| `rate_limit_per_min` | `120` | Maximum HTTP requests per minute per IP |

### How to Open the Web Profiler
1. Ensure the TCP port (e.g., `19136`) is open in your hosting panel / VPS firewall.
2. Set `"bind_address": "0.0.0.0"` in `mantle/config.json`, then run `mantle reload` (or restart).
3. Run in console: `mantle profiler start`
4. Open the full URL including `?token=...` printed in the console (256-bit token is stored in `mantle/web_token`).
5. Run `mantle profiler stop` when done to shut down the Web Viewer and save an offline HTML report in `mantle/reports/`.

---

## 6. ChunkGuard Setup (`chunk_guard`)

Protects chunks from extreme mob or dropped-item buildup.

```json
"chunk_guard": {
  "enabled": true,
  "max_mobs_per_chunk": 100,
  "max_items_per_chunk": 100,
  "check_interval_sec": 10,
  "item_cleanup_policy": "merge_only",
  "max_chunks_per_tick": 6
}
```

| Key | Default | Description |
| --- | --- | --- |
| `enabled` | `true` | Enables/disables ChunkGuard (`false` = completely inactive from boot) |
| `max_mobs_per_chunk` | `100` | Per-chunk limit for regular mobs (Bosses, Villagers, Pets, NameTagged, & Add-on mobs are protected) |
| `max_items_per_chunk` | `100` | Dropped-item threshold per chunk before merging/cleanup runs |
| `check_interval_sec` | `10` | ChunkGuard scan interval in seconds |
| `item_cleanup_policy` | `"merge_only"` | `"merge_only"` = merges stackable items only (safest, never deletes valuable drops); `"cull_excess"` = removes excess common items above threshold |
| `max_chunks_per_tick` | `6` | Maximum chunks scanned per tick to prevent lag spikes |

---

## 7. Hide Seed Setup (`fake_seed`)

Hides the real world seed so players cannot copy it or feed it into external biome/structure finders.

```json
"fake_seed": {
  "enabled": false,
  "mode": "random",
  "seed": 0,
  "per_player_random": false
}
```

| Key | Default | Description |
| --- | --- | --- |
| `enabled` | `false` | Set to `true` to hide the real world seed |
| `mode` | `"random"` | `"random"` = new random seed each restart; `"fixed"` = uses the exact number in `seed` |
| `seed` | `0` | Custom fake seed sent to clients when `mode` is `"fixed"` (e.g., `999`) |
| `per_player_random` | `false` | If `true` (in `"random"` mode), each player receives a different random fake seed |

> **IMPORTANT (`server.properties`):** You must set `client-side-chunk-generation-enabled=false` in `server.properties` and restart. If left `true`, MantleBDS automatically pauses `fake_seed` to prevent client-side chunk mismatches.

### Hide Seed Preview
| Before (`fake_seed.enabled: false`) | After (`fake_seed.enabled: true`, `mode: "fixed"`, `seed: 999`) |
| :---: | :---: |
| ![Config Fake Seed OFF](assets/showcase/fake-seed-config-off.png) | ![Config Fake Seed ON](assets/showcase/fake-seed-config-on.png) |
| ![Real Seed](assets/showcase/fake-seed-before.png) | ![Fake Seed 999](assets/showcase/fake-seed-after.png) |

---

## 8. Native Anti-Xray Setup (`anti_xray`)

Protects ores against X-ray resource packs and clients directly at the BDS chunk packet level.

```json
"anti_xray": {
  "enabled": false,
  "mode": 1,
  "max_y_overworld": 64,
  "max_y_nether": 128,
  "update_radius": 2,
  "obfuscate_chunk_edges": false,
  "hidden_blocks": [ ... ],
  "replacement_blocks": [ ... ]
}
```

| Key | Default | Description |
| --- | --- | --- |
| `enabled` | `false` | Set to `true` to enable Native Anti-Xray |
| `mode` | `1` | **`1` (*Hide Ores*)**: hides buried ores behind solid blocks; **`2` (*Fake Ores*)**: replaces buried stone/deepslate/netherrack with fake ores in Overworld & Nether **(recommended)** |
| `max_y_overworld` | `64` | Maximum Y height in the Overworld processed by Anti-Xray |
| `max_y_nether` | `128` | Maximum Y height in the Nether processed by Anti-Xray |
| `update_radius` | `2` | Block radius automatically revealed when a player breaks or opens adjacent blocks |
| `obfuscate_chunk_edges` | `false` | Whether to also obfuscate blocks along chunk borders in Mode 2 (`false` is lighter with fewer visual glitches) |
| `hidden_blocks` | *(ore list)* | Ore block IDs to hide (Mode 1) or inject as fake ores (Mode 2) |
| `replacement_blocks` | *(stone/dirt/netherrack list)* | Solid block IDs used as replacements (Mode 1) or fake-ore injection targets (Mode 2) |

> **Tip (`server.properties`):** Set `client-side-chunk-generation-enabled=false` in `server.properties` so all newly generated chunks are processed by server-side Anti-Xray.

### Native Anti-Xray Preview (Overworld & Nether)

**Overworld:**
| Anti-Xray OFF | Mode 1 (*Hide Ores*) | Mode 2 (*Fake Ores*) |
| :---: | :---: | :---: |
| ![Overworld OFF](assets/showcase/antixray-overworld-off.jpg) | ![Overworld Mode 1](assets/showcase/antixray-overworld-mode1.jpg) | ![Overworld Mode 2](assets/showcase/antixray-overworld-mode2.jpg) |

**Nether:**
| Anti-Xray OFF | Mode 2 (*Fake Ores* — Ancient Debris & Nether Ores) |
| :---: | :---: |
| ![Nether OFF](assets/showcase/antixray-nether-off.jpg) | ![Nether Mode 2](assets/showcase/antixray-nether-mode2.jpg) |

---

## 9. Ping & TPS Scoreboard Sync (`scoreboard_sync` in `mantle/config.json`)

```json
"scoreboard_sync": {
  "enabled": true,
  "interval_sec": 2,
  "ping_objective": "mantle_ping",
  "tps_objective": "mantle_tps",
  "tps_dec_objective": "mantle_tps_dec",
  "sync_ping": true,
  "sync_tps": true,
  "tps_scale": 1
}
```

| Key | Default | Description |
| --- | --- | --- |
| `enabled` | `true` | Sync native per-player ping (NetherNet STUN / RakNet) & C++ TPS to vanilla scoreboards |
| `interval_sec` | `2` | Scoreboard sync interval in seconds (0% overhead when server is empty) |
| `ping_objective` | `"mantle_ping"` | Scoreboard objective name for per-player ping (ms) |
| `tps_objective` | `"mantle_tps"` | Scoreboard objective name for integer TPS (`0–20`, or `0–200` when `tps_scale: 10`) |
| `tps_dec_objective` | `"mantle_tps_dec"` | Companion objective for 1-decimal TPS digit (`0–9`, e.g. `19.6` = `mantle_tps: 19` + `mantle_tps_dec: 6`) |
| `sync_ping` | `true` | Sync per-player ping |
| `sync_tps` | `true` | Sync server TPS |
| `tps_scale` | `1` | `1` = integer `0–20` (+ `mantle_tps_dec`), `10` = tenths `0–200` |

---

## 10. BanList System (Console)

Ban entries are stored in `mantle/bans.json` and automatically enforced whenever a banned player attempts to rejoin.

| Console Command | Description |
| --- | --- |
| `mantle banlist` | List all banned players/IPs (permanent status or remaining `tempban` duration & reason) |
| `mantle ban <name> [reason]` | Permanently ban a player and kick them immediately |
| `mantle tempban <name> <seconds> [reason]` | Temporarily ban a player (auto-expires when duration ends) |
| `mantle unban <name\|xuid\|ip>` | Remove a player, XUID, or IP from the BanList |

---

## 11. Plugin Security (`plugin_security`) & Auto-Updater (`updater`)

```json
"plugin_security": {
  "mode": "strict",
  "allow_privileged_hooks": false
},
"updater": {
  "check_updates": true,
  "auto_update": false
}
```

| Key | Default | Description |
| --- | --- | --- |
| `plugin_security.mode` | `"strict"` | `"strict"` = only loads `.so` plugins explicitly approved via `mantle trust <file.so>`; `"open"` = loads all `.so` with ELF & SHA-256 audit; `"off"` = disables external plugins (lockable by hosts via `MANTLE_PLUGIN_MODE`) |
| `plugin_security.allow_privileged_hooks` | `false` | When `false`, plugins cannot call raw `scanSignature` / `installHook` directly on BDS memory |
| `updater.check_updates` | `true` | Checks GitHub for new release notifications on startup |
| `updater.auto_update` | `false` | If `true`, launcher automatically downloads & SHA-256-verifies the latest update (lockable via `MANTLE_AUTO_UPDATE=off`) |

---

## 12. Console Command Summary (`mantle`)

- `mantle help` — List all MantleBDS commands
- `mantle lang <id|en>` — Switch console & log language (Indonesian / English, auto-saved to `config.json`)
- `mantle tps` / `mantle health` / `mantle stats` / `mantle profile` — Real-time performance diagnostics
- `mantle profiler start|stop` / `mantle web [on|off]` — Control Live Web Profiler
- `mantle preset <default|smp|anarchy|vanilla>` — Apply 1-click optimization preset (auto-saved)
- `mantle guard [on|off]` — Control Per-Chunk Mob & Item Guard (auto-saved)
- `mantle fakeseed [status]` — Check Hide Seed status (edit `mantle/config.json` & restart)
- `mantle antixray [stats]` — Check Native Anti-Xray status & stats (edit `mantle/config.json` & restart)
- `mantle antidupe [status|on|off|stats|action <warn|kick|tempban|ban|ban-ip>]` — Control Anti-Dupe (auto-saved)
- `mantle banlist` / `mantle ban` / `mantle tempban` / `mantle unban` — BanList management
- `mantle plugins` / `mantle trust <file.so>` / `mantle hooks` — Plugin & native hook management
- `mantle debug [status|on|off|trace|events|slow|stats|inspect|dump]` — API Debugger (19-domain API tracing, EventBus tracing, slow-call detector, capability matrix & ring-buffer dump)
- `mantle trim` / `mantle reload` — Manually trim heap RAM / reload `config.json`

---

## 13. API Debugger (`mantle/config/api_debug.json`)

**Opt-in** diagnostic toolkit for Mantle plugin and core developers (*0% overhead* when `enabled: false`).

```json
{
  "config_version": 2,
  "mantle_version": "1.4.1",
  "api_debug": {
    "enabled": false,
    "sync_logger_debug": true,
    "log_to_console": true,
    "log_to_file": false,
    "trace_api_calls": true,
    "trace_events": false,
    "failures_only": false,
    "slow_call_threshold_ms": 2.0,
    "ring_buffer_size": 512,
    "include_domains": [],
    "exclude_events": ["onTick"]
  }
}
```

| Key | Default | Description |
| --- | --- | --- |
| `enabled` | `false` | Master toggle for API Debugger (live toggle via `mantle debug on\|off`) |
| `sync_logger_debug` | `true` | Automatically enables `Logger::debug` & `ctx->logger->debug(...)` when API Debugger is active |
| `log_to_console` | `true` | Prints live `[API-DEBUG]` traces to the server console |
| `log_to_file` | `false` | Writes traces to `mantle/logs/api-debug-<timestamp>.log` (5 MB auto-rotation) |
| `trace_api_calls` | `true` | Traces calls across all 19 API domain sub-interfaces |
| `trace_events` | `false` | Traces EventBus dispatches (event name, listener count, cancelled state, duration) |
| `failures_only` | `false` | Only prints failed API calls or calls exceeding `slow_call_threshold_ms` |
| `slow_call_threshold_ms` | `2.0` | Slow-call warning threshold in milliseconds (`0` = disabled) |
| `ring_buffer_size` | `512` | In-memory ring-buffer capacity (`64..4096`) for `mantle debug dump` and `GET /api/debug` |
| `include_domains` | `[]` | Domain allowlist (empty = all 19 domains; e.g. `["players", "worlds", "ui"]`) |
| `exclude_events` | `["onTick"]` | Event names skipped when `trace_events: true` to avoid tick spam |
