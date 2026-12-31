# MantleBDS Configuration

All MantleBDS configuration files are automatically created under `mantle/` on first boot. Most changes apply immediately without restarting via `mantle reload` in the server console.

## 1. 1-Click Optimization Presets

Quickly tune your server based on player count using built-in console presets:

| Console Command | Target Server | Characteristics |
| :--- | :--- | :--- |
| `mantle preset default` | Balanced Default (1–15 players) | Balanced vanilla fidelity & high performance |
| `mantle preset smp` | Busy SMP (15–30+ players) | More aggressive tick, mob-spawn, & Adaptive View-Distance tuning |
| `mantle preset anarchy` | Anarchy / Heavy PvP | Prioritizes TPS stability under heavy load |
| `mantle preset vanilla` | Pure Vanilla | Disables throttles & restores baseline vanilla behavior |

---

## 2. Core Configuration (`mantle/config.json`)

```json
{
  "language": "en",
  "optimizer_enabled": true,
  "console_commands_enabled": true,
  "log_player_chat": false,
  "plugins_enabled": true,
  "auto_install_inspector": true,
  "memory_trim": {
    "enabled": true,
    "allocator": "auto",
    "interval_sec": 120,
    "high_watermark_mb": 0,
    "tune_allocator": true,
    "allocator_arena_max": 4,
    "allocator_trim_threshold_kb": 512,
    "allocator_mmap_threshold_kb": 512
  },
  "tps_guard": {
    "yellow_zone_mspt": 35.0,
    "red_zone_mspt": 43.0
  },
  "scoreboard_sync": {
    "enabled": true,
    "interval_sec": 5,
    "sync_tps": true,
    "sync_ping": true,
    "tps_objective": "mantle_tps",
    "tps_dec_objective": "mantle_tps_dec",
    "ping_objective": "mantle_ping",
    "tps_scale": 1
  },
  "web_viewer": {
    "enabled": false,
    "bind_address": "0.0.0.0",
    "port": 19134,
    "public_host": "",
    "rate_limit_per_min": 120,
    "rotate_token_on_start": true
  },
  "updater": {
    "check_updates": true,
    "auto_update": false
  }
}
```

### Key Options

- **`language`:** Console and log language (`"id"` or `"en"`).
- **`log_player_chat`:** Set `true` to mirror player chat to the server console (`[Chat] <Player> message`) with zero tick cost and no Beta APIs required.
- **`memory_trim.allocator`:** Leave as `"auto"` to use bundled `libmimalloc.so` (automatically falls back to `glibc` if absent).
- **`memory_trim.interval_sec`:** Periodic heap trim interval (default `120s`; burst-purge also triggers automatically on sudden RAM spikes).
- **`tps_guard`:** MSPT thresholds for normal (`< 35ms`), yellow (`35–43ms`), and red (`> 43ms`) zones.
- **`scoreboard_sync.interval_sec`:** Recommended `5` seconds to avoid excessive scoreboard writes on large worlds.
- **`web_viewer.enabled`:** Keep `false` for **0% idle overhead**. Start on demand with `mantle profiler start` and stop with `mantle profiler stop`.

> [!WARNING]
> `web_viewer.port` (default `19134`) **must differ** from your game server port (`19132`/`19133`). On hosting panels, assign a separate TCP port Allocation for the Web Profiler.

---

## 3. Native Anti-Xray (`mantle/config/anti_xray.json`)

```json
{
  "enabled": false,
  "mode": 2,
  "max_height": 64,
  "update_radius": 2
}
```

- **`mode: 1` (Hide Ores):** Masks concealed ore blocks as stone/deepslate. Lightest CPU footprint.
- **`mode: 2` (Fake Ores):** Scatters randomized fake ores across concealed blocks so X-ray texture packs cannot distinguish real ores. Recommended for Survival/SMP servers.

> [!NOTE]
> Anti-Xray changes require a server **restart** to apply cleanly to all outgoing chunks.

---

## 4. HideSeed / Fake Seed (`mantle/config/fake_seed.json`)

```json
{
  "enabled": false,
  "mode": "random",
  "seed": 123456
}
```

- **`mode: "random"`:** Sends a randomized seed in `StartGamePacket` to prevent seed cracking.
- **`mode: "fixed"`:** Sends a fixed custom integer from the `seed` field.

---

## 5. Recommended `server.properties`

For optimal performance alongside MantleBDS (requires **restart** after editing):

```properties
# Chunk view distance (biggest driver of RAM & CPU)
# - Small server / ample specs : 8 - 10
# - Busy server (15+ players)  : 6 - 8
view-distance=8

# Simulation distance for entities & farms (Mojang default: 4)
tick-distance=4

# BDS worker thread count (DO NOT exceed your VPS vCPU count!)
# Example: 4-6 vCPU VPS -> 4 | 8+ vCPU VPS -> 6 or 8
max-threads=4

# Network packet compression (Snappy is far lighter on CPU than Zlib)
compression-algorithm=snappy
compression-threshold=256
```
