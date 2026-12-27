# Safe World Bridge, ScriptEvent Protocol & Web Profiler HTTP API

Selain C ABI SDK (`MantleAPI.h`), MantleBDS menyediakan jembatan komunikasi lintas-lapisan antara **Plugin C++**, **Behavior Pack (`@minecraft/server`)**, dan **Mantle Web Profiler HTTP API** untuk integrasi monitoring eksternal atau panel hosting.

---

## Daftar Isi
1. [Arsitektur Safe World Bridge](#1-arsitektur-safe-world-bridge)
2. [Protokol Channel Internal Console](#2-protokol-channel-internal-console)
3. [Skema JSON `getLatestWorldJson()`](#3-skema-json-getlatestworldjson)
4. [Protokol `scriptevent` Bawaan & Kustom](#4-protokol-scriptevent-bawaan--kustom)
5. [Mantle Web Profiler HTTP / REST API](#5-mantle-web-profiler-http--rest-api)
   - [`GET /` & `GET /index*`](#get---get-index)
   - [`GET /api/metrics`](#get-apimetrics)
   - [`GET /api/debug`](#get-apidebug)
   - [`POST /api/ingest`](#post-apiingest)
6. [Referensi Konfigurasi Terkait (`mantle/config.json`)](#6-referensi-konfigurasi-terkait-mantleconfigjson)

---

## 1. Arsitektur Safe World Bridge

Alih-alih memanipulasi struktur memori internal BDS yang berubah di setiap rilis Mojang, MantleBDS menjembatani Plugin C++ dan dunia game melalui jalur resmi BDS:

```text
┌────────────────────┐    executeBdsCommand()     ┌──────────────────────┐
│  Plugin C++ (.so)  │ ─────────────────────────► │  ConsoleInterceptor  │
│                    │    sendScriptEvent()       │  (stdin virtual)     │
│                    │    sendPlayerMessage()     └──────────┬───────────┘
└─────────▲──────────┘                                       │ ≤ 50 ms
          │                                                  ▼
          │ EventBus                              ┌──────────────────────┐
          │ (PlayerCmd, Join/Leave,               │  Bedrock Dedicated   │
          │  WorldJson)                           │  Server (BDS)        │
          │                                       └──────────┬───────────┘
┌─────────┴──────────┐    console.warn("[MANTLE_*]")         │ scriptevent
│  ConsoleInterceptor│ ◄─────────────────────────────────────┤
│  (stdout/stderr    │    (ditelan agar console bersih)      ▼
│   interposition)   │                            ┌──────────────────────┐
└────────────────────┘                            │  Behavior Pack       │
                                                  │  (@minecraft/server) │
                                                  └──────────────────────┘
```

- **Arah Masuk ke BDS (`stdin`):** `ConsoleInterceptor` melakukan interposisi `read()`, `poll()`, dan `select()` pada `STDIN_FILENO` dengan *wakeup slice* 50 ms. Setiap perintah dari `executeBdsCommand`, `sendScriptEvent`, atau `sendPlayerMessage` langsung diteruskan ke BDS secara thread-safe.
- **Arah Keluar dari BDS (`stdout`/`stderr`):** `ConsoleInterceptor` memantau output `write`, `fwrite`, `fputs`, `puts`, `vfprintf`, `fprintf`, dan `printf` untuk menangkap pesan protokol internal tanpa mengotori log console admin.

---

## 2. Protokol Channel Internal Console

Mantle Core mengenali pola pesan berikut pada `stdout`/`stderr` BDS:

| Marker / Pola | Sumber | Ditampilkan di Console? | Aksi Mantle Core |
|---|---|---|---|
| `[MANTLE_WORLD_JSON]{...}` | `mantle_inspector` (`console.warn`) | **Tidak** (ditelan otomatis) | Disimpan ke `WebProfiler::ingestEntityJson()` (maks 64 KiB) & tersedia via `ctx->getLatestWorldJson()`. Memicu peringatan hotspot jika 1 chunk memiliki `≥ 150` entitas (cooldown 60 detik). |
| `[MANTLE_PLAYER_CMD]{...}` | `mantle_inspector` (`chatSend` event) | **Tidak** (ditelan otomatis) | Diparsing JSON `{"player","cmd","args"}` lalu dikirim ke `EventBus::tryExecutePlayerCommand()`. |
| `[MANTLE_PLAYERS_JSON]{...}` | `mantle_inspector` (v5) | **Tidak** (ditelan otomatis) | Memperbarui cache `MantlePlayerState` (`getPlayerState` / `getOnlinePlayers`) & mendeteksi perpindahan (`PlayerMove` + auto-rubberband jika dibatalkan). |
| `[MANTLE_CHAT]{...}` | `mantle_inspector` (v5) | **Tidak** (ditelan otomatis) | Memicu `EventBus::dispatchChat()` berprioritas (`LOW` → `MONITOR`). |
| `[MANTLE_PLAYER_DEATH]{...}` / `[MANTLE_PLAYER_RESPAWN]{...}` | `mantle_inspector` (v5) | **Tidak** (ditelan otomatis) | Memicu `PlayerDeath` & `PlayerRespawn` callbacks. |
| `[MANTLE_BLOCK_BREAK\|PLACE\|INTERACT]{...}` | `mantle_inspector` (v5) | **Tidak** (ditelan otomatis) | Memicu callback proteksi blok (`MantleBlockEvent`). |
| `[MANTLE_ENTITY_INTERACT\|DAMAGE]{...}` / `[MANTLE_EXPLOSION]{...}` | `mantle_inspector` (v5) | **Tidak** (ditelan otomatis) | Memicu callback interaksi entitas, damage, dan ledakan. |
| `[MANTLE_ITEM_USE]{...}` / `[MANTLE_PROJECTILE_HIT]{...}` | `mantle_inspector` (v5) | **Tidak** (ditelan otomatis) | Memicu callback penggunaan item & benturan proyektil. |
| `[MANTLE_FORM_RES]{...}` / `[MANTLE_BLOCK_RES]{...}` / `[MANTLE_INV_RES]{...}` | `mantle_inspector` (`scripts/bridge/`) | **Tidak** (ditelan otomatis) | Mengembalikan hasil asinkron untuk UI Forms fallback (hanya bila Native UI Packets `FAIL_SAFE`), `queryBlockAt`, dan `queryPlayerInventory`. |
| `[MANTLE_SCRIPT_EVENT]{...}` / `[MANTLE_RAYCAST_RES]{...}` / `[MANTLE_ENTITY_DEATH]{...}` | `mantle_inspector` (`scripts/bridge/`) | **Tidak** (ditelan otomatis) | Meneruskan event `@minecraft/server` lanjutan (lazy-gated bitmask 64-bit), hasil raycast blok/entitas, dan kematian entitas ke `EventBus::dispatchPluginMessage()`. |
| `[MANTLE_PLUGIN_MSG]{"ch":"...","d":"..."}` | **Behavior Pack kustom mana pun** (`MantleAPI v6`) | **Tidak** (ditelan otomatis) | Diparsing JSON (`ch`/`channel` dan `d`/`data`) lalu diteruskan ke `EventBus::dispatchPluginMessage()` untuk plugin yang mendaftar lewat `ctx->registerPluginMessageCallback(channel, cb, ud)` (*case-insensitive*, mendukung wildcard `"*"`). |
| `Player connected: <name>, xuid: <xuid>` | Log standar BDS | **Ya** (tetap tampil) | Memicu `EventBus::dispatchPlayerJoin(name, xuid)`. |
| `Player disconnected: <name>, xuid: <xuid>` | Log standar BDS | **Ya** (tetap tampil) | Memicu `EventBus::dispatchPlayerLeave(name, xuid)`. |

> **Prasyarat `server.properties`:** Agar `console.warn` dari Script API (`@minecraft/server`) dapat ditangkap oleh `ConsoleInterceptor`, pastikan:
> ```properties
> content-log-console-output-enabled=true
> content-log-file-enabled=false
> ```

### Channel Inbound Kustom untuk Add-on Pihak Ketiga (`[MANTLE_PLUGIN_MSG]`, v6)

Behavior Pack eksternal mana pun dapat mengirim pesan langsung ke plugin C++ MantleBDS tanpa perlu memodifikasi `mantle_inspector` maupun Mantle Core:

```js
// Di Behavior Pack (@minecraft/server):
console.warn(`[MANTLE_PLUGIN_MSG]${JSON.stringify({ ch: "economy:deposit", d: "Steve:500" })}`);
// Key "channel" & "data" juga didukung sebagai alias dari "ch" & "d".
```

Mantle Core akan menelan baris log tersebut agar console server tetap bersih, lalu meneruskannya ke seluruh plugin C++ yang mendaftar via `ctx->registerPluginMessageCallback("economy:deposit", cb, ud)` atau wildcard `"*"`.

---

## 3. Skema JSON `getLatestWorldJson()`

Data yang dikembalikan oleh `ctx->getLatestWorldJson(buf, sizeof(buf))` berasal dari `addons/mantle_inspector/scripts/main.js` (dikirim setiap 100 tick / 5 detik saat profiler aktif):

```json
{
  "ts": 1765460000000,
  "total": 412,
  "players": [
    {
      "name": "Steve",
      "dim": "Overworld",
      "x": 128,
      "y": 64,
      "z": -42
    }
  ],
  "byType": [
    { "id": "minecraft:cow", "count": 120 },
    { "id": "minecraft:villager_v2", "count": 48 }
  ],
  "hotspots": [
    {
      "dim": "Overworld",
      "x": 136,
      "y": 64,
      "z": -40,
      "count": 165,
      "top": "minecraft:cow (120)"
    }
  ]
}
```

| Field | Tipe | Deskripsi |
|---|---|---|
| `ts` | `number` | Timestamp Unix (milidetik) saat snapshot diambil. |
| `total` | `number` | Total seluruh entitas aktif di Overworld, Nether, dan The End. |
| `players` | `array` | Daftar player online beserta dimensi (`Overworld`/`Nether`/`The End`) dan koordinat blok `(x, y, z)`. |
| `byType` | `array` | Maksimal 40 tipe entitas terbanyak, diurutkan menurun berdasarkan `count`. |
| `hotspots` | `array` | Maksimal 12 chunk (16×16) terpadat, dengan titik tengah chunk `(x, y, z)`, total `count`, dan tipe dominan `top`. |

---

## 4. Protokol `scriptevent` Bawaan & Kustom

### A. ScriptEvent Bawaan `mantle_inspector` (namespace `mantle`)

| Event ID | Payload (`message`) | Fungsi |
|---|---|---|
| `mantle:profiler` | `on` \| `start` \| `off` \| `stop` | Menyalakan atau mematikan pengiriman `[MANTLE_WORLD_JSON]` setiap 5 detik (default mati / 0% beban). |
| `mantle:events` | `<uint32_bitmask>` | Mengaktifkan serialisasi console JSON `[MANTLE_*]` secara *lazy* hanya untuk event yang memiliki listener C++ terdaftar (`0` = nonaktif, 0% overhead serialisasi JSON; dikirim otomatis oleh Mantle Core pada `MantleAPI v7`). |
| `mantle:guard` | `<on\|off> [maxMobs] [maxItems] [intervalSec]` | Mengonfigurasi Per-Chunk Mob Cap & Item-Drop Guard secara live. Contoh: `on 100 100 10`. |
| `mantle:bench` | `spawn [count]` \| `clear` \| `redstone [1-6\|mega]` \| `redstone clear` | Utilitas benchmark stres mob & redstone/hopper bawaan. |

### B. Pola Hybrid Plugin C++ + Behavior Pack Kustom

Jika plugin C++ Anda membutuhkan manipulasi dunia yang lebih dalam (misal memindahkan entitas, membaca inventory, menggabungkan mob/item stack, atau efek partikel), gabungkan `ctx->sendScriptEvent()` dengan Behavior Pack `@minecraft/server`:

**Sisi Plugin C++:**
```cpp
// Kirim sinyal ke Behavior Pack dengan payload terstruktur
ctx->sendScriptEvent("myplugin:merge_mobs", "radius=6;max=32");
```

**Sisi Behavior Pack (`scripts/main.js`):**
```javascript
import { system } from "@minecraft/server";

system.afterEvents.scriptEventReceive.subscribe(
    (ev) => {
        if (ev.id === "myplugin:merge_mobs") {
            // Parse ev.message ("radius=6;max=32") dan eksekusi logika dunia
        }
    },
    { namespaces: ["myplugin"] }
);
```

---

## 5. Mantle Web Profiler HTTP / REST API

Saat **Mantle Web Profiler** aktif (melalui `mantle profiler start`, `mantle web on`, atau `"web_viewer": { "enabled": true }` di `mantle/config.json`), Mantle menjalankan server HTTP ringan di port konfigurasi (default: **`19136`**, bind `0.0.0.0`).

### `GET /` & `GET /index*`
- **Response:** `200 OK`, `text/html; charset=utf-8`
- **Deskripsi:** Menyajikan dashboard interaktif **Mantle Web Profiler** (4 tab: *Profiler*, *Entities & Mobs*, *System & Health*, *Add-ons & Plugins*) yang melakukan polling ke `/api/metrics` setiap 2 detik.

### `GET /api/metrics`
- **Response:** `200 OK`, `application/json; charset=utf-8`, `Cache-Control: no-store`
- **Deskripsi:** Mengembalikan snapshot metrik server real-time lengkap. Cocok untuk integrasi panel hosting, Grafana/Prometheus exporter, Discord bot, atau monitoring eksternal.

### `GET /api/debug`
- **Auth:** Menggunakan token autentikasi Web Profiler yang sama (`Authorization: Bearer <token>` atau `?token=<token>`).
- **Response:** `200 OK`, `application/json; charset=utf-8`, `Cache-Control: no-store`
- **Deskripsi:** Mengembalikan snapshot **Mantle API Debugger** berisi status filter aktif, matriks kapabilitas 19 domain (`capabilities`), metrik agregat per-API (`metrics`) & per-EventBus (`event_metrics`), serta hingga 120 entri trace terakhir (`recent`).

**Contoh Response JSON:**
```json
{
  "version": "2.0.0",
  "bdsProfile": "1.26-35c6d72d",
  "zone": "GREEN",
  "tps": { "s10": 20.00, "m1": 20.00, "m5": 20.00 },
  "mspt": { "min": 2.10, "avg": 5.42, "p95": 9.80, "max": 14.25 },
  "breakdown": {
    "ecsAvg": 2.85, "ecsMax": 7.10,
    "dimAvg": 1.40, "dimMax": 4.20,
    "netAvg": 0.35, "netMax": 1.15
  },
  "ram": {
    "privateMb": 412.50,
    "totalRssMb": 520.10,
    "peakMb": 545.00,
    "hostUsedMb": 4096.00,
    "hostTotalMb": 16384.00
  },
  "cpu": {
    "procPct": 18.40,
    "sysPct": 22.10,
    "load1m": 0.45,
    "cores": 6,
    "model": "AMD EPYC 7713"
  },
  "os": "Debian GNU/Linux 12 (bookworm)",
  "disk": { "usedGb": 12.40, "freeGb": 67.60, "totalGb": 80.00, "usedPct": 15.50 },
  "ticks": 12450,
  "uptimeSec": 622,
  "spikes": { "yellow": 0, "red": 0 },
  "optimizer": {
    "pushSkipped": 0,
    "goalSkipped": 0,
    "chunkSavesDeferred": 0
  },
  "vanillaPackCount": 14,
  "history": [4.90, 5.10, 5.42],
  "graph": [
    { "tps": 20.00, "mspt": 5.42, "cpuP": 18.40, "cpuS": 22.10, "ram": 412.50 }
  ],
  "hooks": [
    "Level::tick",
    "EntitySystemsManager::tickEntitySystems",
    "Dimension::tick"
  ],
  "plugins": [
    { "name": "MyPlugin", "version": "1.0.0", "author": "MantleBDS Team", "file": "MyPlugin.so" }
  ],
  "addons": [
    { "name": "Mantle World Inspector", "type": "Behavior Pack", "version": "1.0.0", "active": true }
  ],
  "entities": null
}
```
> **Catatan:** Field `history` berisi hingga 120 nilai MSPT terakhir, `graph` berisi hingga 60 titik multi-metrik terakhir, dan `entities` berisi objek JSON snapshot entitas terbaru (atau `null` jika World Inspector belum mengirim data).

### `POST /api/ingest`
- **Otorisasi:** Hanya diizinkan dari alamat **loopback (`127.0.0.1`)** ATAU menyertakan header:
  ```http
  X-Mantle-Token: mantle-inspector-v1
  ```
- **Batas Payload:** Maksimal `65536` byte (64 KiB) berupa JSON Object valid (`{...}`).
- **Deskripsi:** Endpoint alternatif untuk menyuntikkan snapshot JSON entitas/world dari script eksternal atau `@minecraft/server-net` ke `WebProfiler` dan `ctx->getLatestWorldJson()`.
- **Response:**
  - `200 OK`: `{"ok":true}`
  - `400 Bad Request`: `{"ok":false}` (body kosong atau bukan JSON Object valid)
  - `403 Forbidden`: `Forbidden` (bukan loopback dan tanpa header token)

---

## 6. Referensi Konfigurasi Terkait (`mantle/config.json`)

```json
{
  "console_commands_enabled": true,
  "plugins_enabled": true,
  "web_viewer": {
    "enabled": false,
    "port": 19136,
    "public_host": ""
  },
  "chunk_guard": {
    "enabled": true,
    "max_mobs_per_chunk": 100,
    "max_items_per_chunk": 100,
    "check_interval_sec": 10
  },
  "plugin_security": {
    "mode": "open",
    "allow_privileged_hooks": false
  }
}
```
- `web_viewer.public_host`: Kosong (`""`) berarti URL yang dicetak di console adalah `http://127.0.0.1:<port>/`; isi dengan IP publik/domain VPS agar URL yang tampil di console langsung bisa diklik.
- `plugin_security.mode`: Dapat di-override secara permanen oleh hosting provider melalui environment variable `MANTLE_PLUGIN_MODE=open|strict|off`.
