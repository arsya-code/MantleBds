# Dokumentasi Lengkap MantleAPI v1 (MantleBDS v1.4.1)

Selamat datang di referensi teknis lengkap untuk **MantleBDS v1.4.1 (`MantleAPI v1`)** — framework plugin native C/C++17 untuk **Minecraft Bedrock Dedicated Server (Linux x64)** yang dirancang mengikuti arsitektur modular berbasis **C ABI native**.

---

## Ringkasan Cakupan SDK (`sdk/include/mantle/`)

| Header SDK | Bahasa | Isi Utama |
|---|---|---|
| `MantleAPI.h` | C11 / C++17 (C ABI) | `MANTLE_API_VERSION = 1`, **27 domain sub-interfaces** (`1512` fungsi), **45 enum**, **205 struct data/konfigurasi/event**, dan **142 callback typedef** (dilengkapi tag `@stability` & `@backend`). |
| `MantleAPI.hpp` | C++17 (Header-Only) | Facade `mantle::sdk::Server`, **24 kelas Manager (100% paritas C ABI via `detail/*.hpp`)**, **14 RAII guard (`Scoped*`, termasuk `ScopedConfig`, `ScopedWebSocket`, & `ScopedHttpRoute`)**, dan Builder (`ItemStackBuilder`, `ActionFormBuilder`, `ModalFormBuilder`, `ServiceClient`, `DbParam`). |
| `MantleCommandBuilder.hpp` | C++17 (Header-Only) | Fluent command & subcommand builder (`CommandBuilder`, `SubcommandBuilder`, `CommandContext`, `ScopedCommand`) dengan parsing argumen bertipe otomatis. |
| `MantleNbt.hpp` | C++17 (Header-Only) | Pembacaan, pembuatan, dan serialisasi NBT binary & SNBT (`NbtTag`, `NbtCompound`, `NbtList`, `NbtTagType`, `NbtFormat`). |
| `MantleBinaryStream.hpp` | C++17 (Header-Only) | `BinaryReader` & `BinaryWriter` (VarInt, VarLong, ZigZag, String, Vec, UUID), `base64`, serta tipe dasar `BlockPos`, `Vec2`, `Vec3`, `Uuid`. |

---

## Arsitektur `MantleServerContext` (27 Modular Domains)

```mermaid
flowchart LR
    CTX["MantleServerContext (C ABI)"]
    SRV["mantle::sdk::Server (C++17 Facade - 100% Parity)"]
    CTX --> SRV

    SRV --> G1["Gameplay Core: players, worlds, entities, events"]
    SRV --> G2["Interaction & UI: commands, permissions, ui, scoreboard, text"]
    SRV --> G3["Runtime & Lifecycle: scheduler, services, plugins, packs, logger"]
    SRV --> G4["Data & Network: storage, database, http, websocket, httpServer, packets, messenger, recipes"]
    SRV --> G5["Diagnostics & Low-Level: diagnostics, unsafe, crypto, nbt, worldGen"]
```

---

## Peta Navigasi Dokumentasi

### Panduan Inti & Referensi Umum
| Dokumen | Deskripsi |
|---|---|
| [01-getting-started.md](01-getting-started.md) | Siklus hidup plugin (`Mantle_GetInfo`, `OnLoad`, `OnPostLoad`, `OnUnload`), setup CMake/g++, validasi ABI, thread-safety, dan keamanan hosting. |
| [02-types-enums-structs.md](02-types-enums-structs.md) | Referensi lengkap konstanta (`MANTLE_API_VERSION`), 43 enum, 200 struct data/konfigurasi, dan 141 typedef callback. |
| [03-events-reference.md](03-events-reference.md) | Referensi lengkap `MantleEventApi` (275 fungsi), 118 event struct, 6 level prioritas, pembatalan event, dan `EventManager`/`ScopedListener`. |
| [http-and-world-bridge.md](http-and-world-bridge.md) | Safe World Bridge (`mantle_inspector`, `scriptevent`, `[MANTLE_PLUGIN_MSG]`) dan Web Profiler REST API (`/api/metrics`, `/api/ingest`, `/api/debug`). |
| [packaging-and-validation.md](packaging-and-validation.md) | Standar bundel `.mpl` (wajib, ZIP + manifest + defaults + auto-install RP/BP), `mantle plugin inspect`, `scripts/mantle_sdk_check.py`, dan `MantlePackApi` (`ctx->packs`). |

### Referensi 27 Domain API (`domains/`)
| Dokumen | Domain C ABI (`MantleServerContext`) | Jumlah Fungsi | Stability / Backend | Wrapper C++17 (`MantleAPI.hpp`, 100% Paritas) |
|---|---|---:|---|---|
| [domains/players.md](domains/players.md) | `ctx->players` (`MantlePlayerApi`) | 299 | `stable` / `hybrid` | `PlayerManager`, `ItemStackBuilder` |
| [domains/worlds.md](domains/worlds.md) | `ctx->worlds` (`MantleWorldApi`) | 244 | `stable` / `hybrid` | `WorldManager`, `ScopedChunkSnapshot` |
| [domains/entities.md](domains/entities.md) | `ctx->entities` (`MantleEntityApi`) | 200 | `stable` / `hybrid` | `EntityManager` |
| [domains/commands-permissions.md](domains/commands-permissions.md) | `ctx->commands`, `ctx->permissions` | 55 | `stable` / `hybrid`, `pure` | `CommandManager`, `PermissionManager`, `ScopedAttachment` |
| [domains/ui-scoreboard-text.md](domains/ui-scoreboard-text.md) | `ctx->ui`, `ctx->scoreboard`, `ctx->text` | 107 | `stable` / `hybrid`, `pure` | `UiManager`, `ActionFormBuilder`, `ModalFormBuilder`, `ScopedVirtualChest`, `ScoreboardManager`, `TextFormatter` |
| [domains/scheduler-services-plugins.md](domains/scheduler-services-plugins.md) | `ctx->scheduler`, `ctx->services`, `ctx->plugins`, `ctx->logger` | 80 | `stable` / `pure` | `Scheduler`, `ScopedTask`, `ServiceManager`, `ScopedService`, `ServiceClient`, `PluginManager`, `ScopedConfig`, `Logger` |
| [domains/storage-database-http.md](domains/storage-database-http.md) | `ctx->storage`, `ctx->database`, `ctx->http`, `ctx->websocket`, `ctx->httpServer` | 65 | `stable` / `pure` | `StorageManager`, `DatabaseManager`, `ScopedDatabase`, `DbParam`, `HttpClient`, `WebSocketManager`, `ScopedWebSocket`, `HttpServerManager`, `ScopedHttpRoute` |
| [domains/packets-messenger-recipes.md](domains/packets-messenger-recipes.md) | `ctx->packets`, `ctx->messenger`, `ctx->recipes` | 34 | `stable` / `native`, `hybrid` | `PacketManager`, `ScopedPacketListener`, `MessengerManager`, `ScopedIncomingChannel`, `RecipeManager` |
| [domains/diagnostics-unsafe.md](domains/diagnostics-unsafe.md) | `ctx->diagnostics`, `ctx->unsafe` | 69 | `stable` / `pure`, `experimental` / `native` | `DiagnosticsManager`, `ScopedProfileSpan`, `UnsafeManager` |
| [packaging-and-validation.md](packaging-and-validation.md) | `ctx->packs` (`MantlePackApi`) | 5 | `stable` / `pure` | `PackManager`, `PackInfo` |
| [domains/worldgen.md](domains/worldgen.md) | `ctx->worldGen` (`MantleWorldGenApi`) | 40 | `stable` / `native` | `WorldGenManager`, `ScopedWorldGenerator`, `ScopedStructureTemplate` |
| [domains/crypto.md](domains/crypto.md) | `ctx->crypto` (`MantleCryptoApi`) | 15 | `stable` / `pure` | `CryptoManager` |
| [domains/nbt.md](domains/nbt.md) | `ctx->nbt` (`MantleNbtApi`) | 24 | `stable` / `pure` | `NbtManager` |

### Referensi C++17 SDK & Utilitas (`cpp-sdk/`)
| Dokumen | Header | Deskripsi |
|---|---|---|
| [cpp-sdk/server-and-raii.md](cpp-sdk/server-and-raii.md) | `MantleAPI.hpp` | `mantle::sdk::Server`, 11 RAII guards (`Scoped*`), helper structs, dan contoh plugin C++17 lengkap. |
| [cpp-sdk/command-builder.md](cpp-sdk/command-builder.md) | `MantleCommandBuilder.hpp` | Fluent command/subcommand registration, typed arguments, `CommandContext`, dan `ScopedCommand`. |
| [cpp-sdk/nbt.md](cpp-sdk/nbt.md) | `MantleNbt.hpp` | Pembuatan, parsing, dan serialisasi NBT binary & SNBT (`NbtTag`, `NbtCompound`, `NbtList`). |
| [cpp-sdk/binary-stream.md](cpp-sdk/binary-stream.md) | `MantleBinaryStream.hpp` | `BinaryReader`, `BinaryWriter`, `base64`, `BlockPos`, `Vec2`, `Vec3`, dan `Uuid`. |

---

## Quick-Start Minimal (C++17)

```cpp
#include "mantle/MantleAPI.hpp"

namespace {
mantle::sdk::Server g_server;
mantle::sdk::ScopedListener g_join;
} // namespace

extern "C" {

const MantlePluginInfo* Mantle_GetInfo(void) {
    static const MantlePluginInfo info{
        "HelloMantle", "1.0.0", "YourName",
        "Contoh plugin minimal MantleAPI v1",
        nullptr, 0, // depend
        nullptr, 0  // softDepend
    };
    return &info;
}

bool Mantle_OnLoad(const MantleServerContext* ctx) {
    g_server = mantle::sdk::Server(ctx);
    if (!g_server.valid()) return false;

    g_server.logger().info("HelloMantle", "Plugin berhasil dimuat!");
    g_join = g_server.events().onPlayerJoin([](const MantlePlayerJoinEvent* ev) {
        if (ev && ev->playerName) {
            g_server.players().sendMessage(ev->playerName, "§aSelamat datang di server!");
        }
    });
    return true;
}

void Mantle_OnPostLoad(const MantleServerContext* /*ctx*/) {
    // Dipanggil setelah seluruh plugin selesai Mantle_OnLoad()
}

void Mantle_OnUnload(void) {
    g_join.reset();
    g_server = mantle::sdk::Server();
}

} // extern "C"
```
