# Safe World Bridge, ScriptEvent Protocol & Web Profiler HTTP API

Selain **C ABI (`MantleAPI.h`)** dan **C++17 SDK (`MantleAPI.hpp`)**, MantleBDS menyediakan dua jalur integrasi eksternal:
1. **Safe World Bridge** — Jembatan komunikasi dua arah antara **Plugin C++ (`.so`)** dan **Behavior Pack (`@minecraft/server`)**.
2. **Mantle Web Profiler HTTP / REST API** — Endpoint JSON real-time untuk integrasi panel hosting, Discord bot, Prometheus/Grafana, dan API Debugger.

---

## 1. Arsitektur Safe World Bridge

```mermaid
flowchart LR
    P["Plugin C++ (.so)"] -->|"commands->dispatch / messenger->sendScriptEvent"| CI_IN["ConsoleInterceptor (stdin virtual)"]
    CI_IN -->|"≤ 50 ms"| BDS["Bedrock Dedicated Server"]
    BDS -->|"scriptevent"| BP["Behavior Pack (@minecraft/server)"]
    BP -->|"console.warn('[MANTLE_*]') (ditelan)"| CI_OUT["ConsoleInterceptor (stdout/stderr)"]
    CI_OUT -->|"EventBus / Messenger"| P
```

### Prasyarat `server.properties`
Agar output `console.warn` dari `@minecraft/server` tertangkap oleh `ConsoleInterceptor`, pastikan:
```properties
content-log-console-output-enabled=true
content-log-file-enabled=false
```

---

## 2. Protokol Channel Internal Console

Seluruh marker `[MANTLE_*]` ditelan otomatis oleh `ConsoleInterceptor` agar console admin tetap bersih:

| Marker | Arah / Sumber | Fungsi |
|---|---|---|
| `[MANTLE_WORLD_JSON]{...}` | `mantle_inspector` | Snapshot entitas & hotspot chunk (maks 64 KiB) ke Web Profiler & `diagnostics->getLatestWorldJson()`. |
| `[MANTLE_PLUGIN_MSG]{"ch":"...","d":"..."}` | Behavior Pack pihak ketiga mana pun | Pesan inbound ke plugin C++ yang mendaftar via `ctx->messenger->registerIncomingChannel(channel, cb, ud)` (atau wildcard `"*"`). Alias key `"channel"` & `"data"` juga didukung. |
| `[MANTLE_PLAYERS_JSON]{...}` | `mantle_inspector` | Sinkronisasi cache `MantlePlayerState` & deteksi pergerakan. |
| `[MANTLE_CHAT]{...}` / `[MANTLE_PLAYER_CMD]{...}` | `mantle_inspector` | Event chat & perintah chat (`!cmd`). |
| `[MANTLE_BLOCK_BREAK\|PLACE\|INTERACT]{...}` | `mantle_inspector` | Fallback event proteksi blok. |
| `[MANTLE_FORM_RES\|BLOCK_RES\|INV_RES\|RAYCAST_RES]{...}` | `mantle_inspector` | Respon asinkron bridge untuk fallback UI, block query, inventory, dan raycast. |
| `[MANTLE_SCRIPT_EVENT]{...}` | `mantle_inspector` | Meneruskan event `@minecraft/server` lanjutan (*lazy-gated* via bitmask 64-bit `mantle:events`). |

### Contoh Komunikasi Dua Arah Plugin C++ ↔ Behavior Pack

**Behavior Pack → Plugin C++ (`scripts/main.js`):**
```javascript
console.warn(`[MANTLE_PLUGIN_MSG]${JSON.stringify({
    ch: "economy:deposit",
    d: JSON.stringify({ player: "Steve", amount: 500 })
})}`);
```

**Plugin C++ → Behavior Pack (`MantleAPI.hpp`):**
```cpp
server.messenger().sendScriptEvent("economy:sync", "Steve:500");
```

**ScriptEvent Bawaan `mantle_inspector` (namespace `mantle`):**
| Event ID | Payload | Fungsi |
|---|---|---|
| `mantle:profiler` | `on` \| `start` \| `off` \| `stop` | Menyalakan/mematikan pengiriman `[MANTLE_WORLD_JSON]` tiap 5 detik. |
| `mantle:events` | `<uint64_bitmask>` | Mengaktifkan serialisasi JSON secara *lazy* hanya untuk event yang memiliki listener aktif (`0` = 0% overhead). |
| `mantle:guard` | `<on\|off> [maxMobs] [maxItems] [intervalSec]` | Konfigurasi live Per-Chunk Mob Cap & Item Guard. |
| `mantle:bench` | `spawn [n]` \| `clear` \| `redstone [1-6\|mega\|clear]` | Utilitas benchmark stres bawaan. |

---

## 3. Mantle Web Profiler HTTP / REST API

Saat aktif (`mantle profiler start`, `mantle web on`, atau `"web_viewer": { "enabled": true }` di `mantle/config.json`), server HTTP ringan berjalan di port konfigurasi (default **`19136`**, bind `0.0.0.0`).

### Autentikasi
Jika token autentikasi dikonfigurasi di `mantle/config.json`, sertakan melalui:
- Header: `Authorization: Bearer <token>`
- atau Query String: `?token=<token>`

### Daftar Endpoint

| Method | Path | Content-Type | Deskripsi |
|---|---|---|---|
| `GET` | `/` atau `/index*` | `text/html; charset=utf-8` | Dashboard interaktif **Mantle Spark Web Viewer** (4 tab: *Profiler*, *Entities & Mobs*, *System & Health*, *Add-ons & Plugins*). |
| `GET` | `/api/metrics` | `application/json` | Snapshot metrik server real-time (TPS `10s/1m/5m`, MSPT `min/avg/p95/max`, breakdown ECS/Dimension/Network, RAM, CPU, zona beban, plugin, dan world JSON). `Cache-Control: no-store`. |
| `GET` | `/api/debug` | `application/json` | Snapshot **Mantle API Debugger**: filter aktif, matriks kapabilitas domain (`capabilities`), metrik agregat per-API (`metrics`) & per-EventBus (`event_metrics`), serta hingga 120 entri trace terakhir (`recent`). |
| `POST` | `/api/ingest` | `application/json` | Menerima payload JSON snapshot eksternal untuk dimasukkan ke buffer metrik profiler (dilindungi token jika aktif). |

### Contoh Query `GET /api/metrics`
```bash
curl -s -H "Authorization: Bearer <TOKEN>" http://127.0.0.1:19136/api/metrics
```

---
[← Kembali ke Indeks](README.md)
