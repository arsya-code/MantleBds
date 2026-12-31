# MantleBDS Console Commands

All MantleBDS administrative commands are executed directly in the **server console**.

## Information & Diagnostics

| Command | Description |
| :--- | :--- |
| `mantle info` | Displays MantleBDS version, BDS profile, RAM usage, allocator status, and active features |
| `mantle verify` | Self-check for BDS version compatibility, critical hooks, and internal struct offsets |
| `mantle hooks` | Lists all native hooks (`Installed`, `Skipped`, `Failed`) |
| `mantle health` | Server health report: RAM, CPU, disk, system load, and hook status |
| `mantle plugins` | Lists loaded `.mpl` plugins with version, author, and SHA-256 hash |

## Profiler & Performance Monitoring

| Command | Description |
| :--- | :--- |
| `mantle tps` | Displays TPS (`10s` / `1m` / `5m`), MSPT (`min` / `avg` / `p95` / `max`), and CPU% |
| `mantle tickmonitor [ms]` | Live console monitor for slow ticks (e.g. `mantle tickmonitor 40`) |
| `mantle profiler start` | Starts the Web Profiler and prints the URL with a 256-bit session token |
| `mantle profiler stop` | Stops the Web Profiler (0% idle overhead when stopped) |
| `mantle profiler rotate` | Generates a new Web Profiler access token (immediately invalidates the previous token) |
| `mantle profiler port <port>` | Sets the Web Profiler TCP port (`1024–65535`) directly |

## Optimization & Configuration

| Command | Description |
| :--- | :--- |
| `mantle preset <name>` | Applies a 1-click optimization preset (`default`, `smp`, `anarchy`, or `vanilla`) |
| `mantle setup [mode]` | 1-command auto-setup (`default`, `smp`, or `anarchy`): applies preset, patches `server.properties` (`snappy`, `view-distance`, `tick-distance`), & sets `web_viewer.bind_address = 0.0.0.0` |
| `mantle viewdistance <arg>` | Controls live Adaptive Dynamic View-Distance (`status`, `auto`, `on`, `off`, or `5..32`, alias `mantle vd`) |
| `mantle trim` | Forces manual heap RAM cleanup back to the OS (`mi_collect` / `malloc_trim`) |
| `mantle reload` | Hot-reloads `mantle/config/*.json` and language files without restarting |
| `mantle antixray [stats]` | Displays Native Anti-Xray status and packet obfuscation statistics |

## API Debugger (For Plugin Developers)

| Command | Description |
| :--- | :--- |
| `mantle debug status` | Shows API Debugger status and active filters |
| `mantle debug on \| off` | Enables or disables the API Debugger |
| `mantle debug trace <mode>` | Configures API call tracing (`on`, `off`, `all`, `failures`, or domain name) |
| `mantle debug events <mode>` | Configures EventBus dispatch tracing (`on`, `off`, `all`, `exclude <ev1,ev2>`) |
| `mantle debug slow <ms>` | Sets the slow API call detector threshold (`0` to disable) |
| `mantle debug stats [reset]` | Displays top API call and EventBus statistics |
| `mantle debug inspect <target>` | Runtime inspection (`api`, `events`, `services`, `commands`, `permissions`, `plugins`, `packets`) |
| `mantle debug dump [option]` | Displays error ring-buffer or saves it to JSON |

> [!TIP]
> Only enable `mantle debug on` while actively debugging plugins. Turn it off with `mantle debug off` in production to keep console output clean.
