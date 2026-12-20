# C++17 SDK: `mantle::sdk::Server` & RAII Guards (`MantleAPI.hpp`)

`sdk/include/mantle/MantleAPI.hpp` adalah wrapper *header-only* C++17 di atas `MantleAPI.h` yang memberikan:
- **Ergonomi modern**: `std::string`, `std::vector`, `std::optional`, dan lambda C++17 (otomatis membungkus trampoline `void* userData`).
- **Keamanan memori otomatis (RAII)**: 10+ kelas `Scoped*` yang otomatis melepas listener, task, attachment, service, database, packet listener, incoming channel, virtual chest, dan chunk snapshot saat keluar dari scope atau saat `Mantle_OnUnload()`.
- **Builder fluent**: `ItemStackBuilder`, `ActionFormBuilder`, `ModalFormBuilder`, `DbParam`, `ServiceClient<T>`.

---

## Kelas Utama `mantle::sdk::Server`

Inisialisasi cukup dengan `mantle::sdk::Server g_server(ctx);` lalu periksa `g_server.valid()`. Semua 20+ manager dapat diakses lewat method seperti `g_server.players()`, `g_server.worlds()`, `g_server.events()`, `g_server.database()`, dll.

## Referensi `mantle::sdk::Server`

### `class mantle::sdk::Server`

**Public Methods (27):**
```cpp
explicit Server(const MantleServerContext* ctx = nullptr) : ctx_(ctx);
bool valid() const;
uint32_t apiVersion() const;
const char* mantleVersion() const;
Logger logger() const;
EventManager events() const;
CommandManager commands() const;
PermissionManager permissions() const;
ServiceManager services() const;
Scheduler scheduler() const;
PlayerManager players() const;
StorageManager storage() const;
PluginManager plugins() const;
TextFormatter text() const;
DebugTools debug() const;
WorldManager worlds() const;
EntityManager entities() const;
UiManager ui() const;
ScoreboardManager scoreboard() const;
MessengerManager messenger() const;
DiagnosticsManager diagnostics() const;
PacketManager packets() const;
RecipeManager recipes() const;
HttpClient http() const;
DatabaseManager database() const;
WebSocketManager websocket() const;
UnsafeManager unsafe() const;
bool hasCapability(MantleCapability cap) const;
bool hasCapability(const std::string& capName) const;
const MantleServerContext* raw() const;
```

> **100% Paritas C++17 SDK:** Seluruh **1.243 fungsi C ABI** di **22 domain** kini memiliki wrapper C++17 (termasuk ekstensi modular di `sdk/include/mantle/detail/*.hpp`, `ScopedConfig`, `ScopedWebSocket`, `WebSocketManager`, dan `UnsafeManager`). Jalankan `python3 scripts/check_sdk_parity.py --check-docs` untuk memverifikasi paritas secara otomatis.

---

## Daftar Lengkap RAII Guards & ServiceClient

### `class mantle::sdk::ScopedListener`

**Public Methods (9):**
```cpp
ScopedListener() = default;
ScopedListener(const MantleEventApi* api, uint64_t id) : api_(api), id_(id);
ScopedListener(const ScopedListener&) = delete;
ScopedListener& operator=(const ScopedListener&) = delete;
ScopedListener(ScopedListener&& other) noexcept : api_(other.api_), id_(other.id_);
ScopedListener& operator=(ScopedListener&& other) noexcept;
void reset();
uint64_t id() const;
explicit operator bool() const;
```

### `class mantle::sdk::ScopedTask`

**Public Methods (9):**
```cpp
ScopedTask() = default;
ScopedTask(const MantleSchedulerApi* api, uint64_t id) : api_(api), id_(id);
ScopedTask(const ScopedTask&) = delete;
ScopedTask& operator=(const ScopedTask&) = delete;
ScopedTask(ScopedTask&& other) noexcept : api_(other.api_), id_(other.id_);
ScopedTask& operator=(ScopedTask&& other) noexcept;
void reset();
uint64_t id() const;
explicit operator bool() const;
```

### `class mantle::sdk::ScopedAttachment`

**Public Methods (9):**
```cpp
ScopedAttachment() = default;
ScopedAttachment(const MantlePermissionApi* api, uint64_t id) : api_(api), id_(id);
ScopedAttachment(const ScopedAttachment&) = delete;
ScopedAttachment& operator=(const ScopedAttachment&) = delete;
ScopedAttachment(ScopedAttachment&& other) noexcept : api_(other.api_), id_(other.id_);
ScopedAttachment& operator=(ScopedAttachment&& other) noexcept;
void reset();
uint64_t id() const;
explicit operator bool() const;
```

### `class mantle::sdk::ScopedService`

**Public Methods (8):**
```cpp
ScopedService() = default;
ScopedService(const ScopedService&) = delete;
ScopedService& operator=(const ScopedService&) = delete;
ScopedService(ScopedService&& other) noexcept : mgr_(other.mgr_), name_(std::move(other.name_)), table_(other.table_);
ScopedService& operator=(ScopedService&& other) noexcept;
bool publish(ServiceManager mgr, const std::string& name, uint32_t version, const T* apiTable, MantleServicePriority priority = MANTLE_SERVICE_NORMAL, uint32_t minCompatibleVersion = 0, const std::string& description =;
void reset();
bool active() const;
```

### `class mantle::sdk::ServiceClient`

**Public Methods (12):**
```cpp
ServiceClient() = default;
ServiceClient(const ServiceClient&) = delete;
ServiceClient& operator=(const ServiceClient&) = delete;
ServiceClient(ServiceClient&&) = delete;
ServiceClient& operator=(ServiceClient&&) = delete;
bool bind(ServiceManager mgr, const std::string& serviceName, uint32_t minVersion = 1);
void refresh();
void reset();
const T* get() const;
bool valid() const;
explicit operator bool() const;
const T* operator->() const;
```

### `class mantle::sdk::ScopedProfileSpan`
> RAII Guard untuk Spark Profile Span (API-U96 / API-U108)

**Public Methods (4):**
```cpp
ScopedProfileSpan(const MantleDiagnosticsApi* api, const std::string& pluginName, const std::string& spanName) : api_(api);
ScopedProfileSpan(const ScopedProfileSpan&) = delete;
ScopedProfileSpan& operator=(const ScopedProfileSpan&) = delete;
double finish();
```

### `class mantle::sdk::ScopedChunkSnapshot`
> RAII Guard untuk thread-safe MantleChunkSnapshot

**Public Methods (10):**
```cpp
ScopedChunkSnapshot() = default;
ScopedChunkSnapshot(const MantleWorldApi* api, const MantleChunkSnapshot* snapshot) : api_(api), snapshot_(snapshot);
ScopedChunkSnapshot(const ScopedChunkSnapshot&) = delete;
ScopedChunkSnapshot& operator=(const ScopedChunkSnapshot&) = delete;
ScopedChunkSnapshot(ScopedChunkSnapshot&& other) noexcept : api_(other.api_), snapshot_(other.snapshot_);
ScopedChunkSnapshot& operator=(ScopedChunkSnapshot&& other) noexcept;
void reset();
const MantleChunkSnapshot* get() const;
const MantleChunkSnapshot* operator->() const;
explicit operator bool() const;
```

### `class mantle::sdk::ScopedPacketListener`
> RAII Handle untuk Packet Listener (mendukung C callback maupun C++17 lambda)

**Public Methods (9):**
```cpp
ScopedPacketListener() = default;
ScopedPacketListener(const MantlePacketApi* api, uint64_t id, std::unique_ptr<Callback> ownedCb = nullptr) : api_(api), id_(id), ownedCb_(std::move(ownedCb));
ScopedPacketListener(const ScopedPacketListener&) = delete;
ScopedPacketListener& operator=(const ScopedPacketListener&) = delete;
ScopedPacketListener(ScopedPacketListener&& other) noexcept : api_(other.api_), id_(other.id_), ownedCb_(std::move(other.ownedCb_));
ScopedPacketListener& operator=(ScopedPacketListener&& other) noexcept;
void reset();
uint64_t id() const;
explicit operator bool() const;
```

### `class mantle::sdk::ScopedIncomingChannel`
> RAII Handle untuk Incoming Messenger Channel (BP/Cross-Plugin -> Plugin)

**Public Methods (9):**
```cpp
ScopedIncomingChannel() = default;
ScopedIncomingChannel(const MantleMessengerApi* api, uint64_t id, std::unique_ptr<Callback> ownedCb = nullptr) : api_(api), id_(id), ownedCb_(std::move(ownedCb));
ScopedIncomingChannel(const ScopedIncomingChannel&) = delete;
ScopedIncomingChannel& operator=(const ScopedIncomingChannel&) = delete;
ScopedIncomingChannel(ScopedIncomingChannel&& other) noexcept : api_(other.api_), id_(other.id_), ownedCb_(std::move(other.ownedCb_));
ScopedIncomingChannel& operator=(ScopedIncomingChannel&& other) noexcept;
void reset();
uint64_t id() const;
explicit operator bool() const;
```

### `class mantle::sdk::ScopedVirtualChest`
> RAII Handle untuk Virtual Chest / Virtual Container GUI

**Public Methods (12):**
```cpp
ScopedVirtualChest() = default;
ScopedVirtualChest(const MantleUiApi* api, uint64_t chestId, std::unique_ptr<CallbackState> state = nullptr) : api_(api), chestId_(chestId), state_(std::move(state));
ScopedVirtualChest(const ScopedVirtualChest&) = delete;
ScopedVirtualChest& operator=(const ScopedVirtualChest&) = delete;
ScopedVirtualChest(ScopedVirtualChest&& other) noexcept : api_(other.api_), chestId_(other.chestId_), state_(std::move(other.state_));
ScopedVirtualChest& operator=(ScopedVirtualChest&& other) noexcept;
bool updateSlot(int32_t slot, const MantleItemStack* item) const;
bool updateSlot(int32_t slot, const ItemStackBuilder& builder) const;
bool clearSlot(int32_t slot) const;
void close();
uint64_t id() const;
explicit operator bool() const;
```

### `class mantle::sdk::ScopedDatabase`
> RAII Handle untuk SQLite3 / MySQL Database Connection

**Public Methods (27):**
```cpp
ScopedDatabase() = default;
ScopedDatabase(const MantleDatabaseApi* api, uint64_t handle) : api_(api), handle_(handle);
ScopedDatabase(const ScopedDatabase&) = delete;
ScopedDatabase& operator=(const ScopedDatabase&) = delete;
ScopedDatabase(ScopedDatabase&& other) noexcept : api_(other.api_), handle_(other.handle_);
ScopedDatabase& operator=(ScopedDatabase&& other) noexcept;
bool execAsync(const std::string& sql, MantleDbExecCallback cb = nullptr, void* userData = nullptr) const;
bool execAsync(const std::string& sql, std::function<void(const DbExecResult&)> cb) const;
bool queryAsync(const std::string& sql, MantleDbQueryCallback cb, void* userData = nullptr) const;
bool queryAsync(const std::string& sql, std::function<void(const DbQueryResult&)> cb) const;
bool execParamsAsync(const std::string& sql, const std::vector<DbParam>& params, std::function<void(const DbExecResult&)> cb = nullptr) const;
std::function<void(const DbExecResult&)> cb = nullptr) const;
bool queryParamsAsync(const std::string& sql, const std::vector<DbParam>& params, std::function<void(const DbQueryResult&)> cb) const;
std::function<void(const DbQueryResult&)> cb) const;
bool runTransactionAsync(const std::vector<DbStatement>& statements, std::function<void(const DbExecResult&)> cb = nullptr) const;
std::function<void(const DbExecResult&)> cb = nullptr) const;
bool migrateAsync(int32_t targetVersion, const std::string& migrationSql, std::function<void(const DbExecResult&)> cb = nullptr) const;
std::function<void(const DbExecResult&)> cb = nullptr) const;
bool setMainThreadCallbacks(bool deliverOnMainThread) const;
bool checkpoint() const;
size_t pendingQueryCount() const;
bool isOpen() const;
std::string lastError() const;
void close();
uint64_t release() noexcept;
uint64_t handle() const;
explicit operator bool() const;
```

---

## Contoh Plugin C++17 End-to-End (`StarterKitPlugin.cpp`)

Contoh berikut menggabungkan `mantle::sdk::Server`, `ScopedListener`, `ScopedTask`, `ScopedDatabase`, `ActionFormBuilder`, dan `ItemStackBuilder` dalam satu plugin modern tanpa kebocoran resource saat unload:

```cpp
#include "mantle/MantleAPI.hpp"
#include "mantle/MantleCommandBuilder.hpp"

#include <string>

namespace {

mantle::sdk::Server g_server;
mantle::sdk::ScopedListener g_joinListener;
mantle::sdk::ScopedTask g_announceTask;
mantle::sdk::ScopedCommand g_kitCommand;
mantle::sdk::ScopedDatabase g_db;

} // namespace

extern "C" {

const MantlePluginInfo* Mantle_GetInfo(void) {
    static const MantlePluginInfo info{
        "StarterKit", "1.0.0", "YourName",
        "Contoh plugin C++17 end-to-end dengan RAII guards",
        nullptr, 0,
        nullptr, 0
    };
    return &info;
}

bool Mantle_OnLoad(const MantleServerContext* ctx) {
    g_server = mantle::sdk::Server(ctx);
    if (!g_server.valid()) return false;

    // 1) Buka SQLite di direktori data plugin & pastikan callback berjalan di Main Thread
    std::string dataDir = g_server.plugins().dataDir("StarterKit");
    g_db = g_server.database().openSqlite(dataDir + "/kits.db");
    if (g_db.valid()) {
        g_db.setMainThreadCallbacks(true);
        g_db.execAsync("CREATE TABLE IF NOT EXISTS claimed (xuid TEXT PRIMARY KEY)");
    }

    // 2) Permission + Native Command via CommandBuilder
    g_server.permissions().registerPermission("starterkit.claim", "Klaim starter kit", MANTLE_PERM_DEFAULT_TRUE);
    g_kitCommand = mantle::sdk::CommandBuilder("kit", "Buka menu Starter Kit")
        .permission("starterkit.claim")
        .playerOnly()
        .executes([](const mantle::sdk::CommandContext& c) {
            mantle::sdk::ActionFormBuilder form("Starter Kit", "Pilih paket awal:");
            form.button("Warrior Kit", "textures/items/iron_sword")
                .button("Builder Kit", "textures/items/iron_pickaxe");
            std::string player = c.senderName();
            g_server.ui().showActionForm(player, form, [player](const mantle::sdk::FormResponse& res) {
                if (res.cancelled) return;
                if (res.selectedIndex == 0) {
                    g_server.players().giveItem(
                        player,
                        mantle::sdk::ItemStackBuilder("minecraft:iron_sword", 1)
                            .name("§bPedang Pemula")
                            .addEnchant("unbreaking", 3));
                    g_server.players().sendMessage(player, "§aWarrior Kit diterima!");
                }
            });
        })
        .registerTo(g_server);

    // 3) Event Listener (RAII)
    g_joinListener = g_server.events().onPlayerJoin([](const MantlePlayerJoinEvent* ev) {
        if (ev && ev->playerName) {
            g_server.players().sendMessage(ev->playerName, "§eKetik §a/kit §euntuk mengambil paket pemula!");
        }
    });

    // 4) Repeating Task tiap 5 menit (6000 ticks)
    g_announceTask = g_server.scheduler().runTaskTimer(6000, 6000, []() {
        g_server.players().sendMessage("", "§7[Tip] Gunakan §a/kit §7untuk melihat menu Starter Kit.");
    });

    g_server.logger().info("StarterKit", "Plugin C++17 berhasil dimuat.");
    return true;
}

void Mantle_OnUnload(void) {
    // Seluruh RAII guard otomatis melepas listener, task, command, dan database
    g_announceTask.reset();
    g_joinListener.reset();
    g_kitCommand.reset();
    g_db.reset();
    g_server = mantle::sdk::Server();
}

} // extern "C"
```

---

## Daftar Lengkap Manager & Helper Structs di `MantleAPI.hpp`

| Kelas / Struct | Lokasi Dokumentasi Detail |
|---|---|
| `PlayerManager`, `ItemStackBuilder` | [domains/players.md](../domains/players.md) |
| `WorldManager`, `ScopedChunkSnapshot`, `BlockStateResult`, `WorldTimeInfo`, `LightLevelInfo` | [domains/worlds.md](../domains/worlds.md) |
| `EntityManager`, `Vec3d`, `Vec3f` | [domains/entities.md](../domains/entities.md) |
| `EventManager`, `ScopedListener` | [03-events-reference.md](../03-events-reference.md) |
| `CommandManager`, `PermissionManager`, `ScopedAttachment` | [domains/commands-permissions.md](../domains/commands-permissions.md) |
| `UiManager`, `ActionFormBuilder`, `ModalFormBuilder`, `ScopedVirtualChest`, `FormResponse`, `ScoreboardManager`, `ScoreEntry`, `TeamInfo`, `TextFormatter` | [domains/ui-scoreboard-text.md](../domains/ui-scoreboard-text.md) |
| `Scheduler`, `ScopedTask`, `ServiceManager`, `ScopedService`, `ServiceClient`, `PluginManager`, `Logger` | [domains/scheduler-services-plugins.md](../domains/scheduler-services-plugins.md) |
| `StorageManager`, `DatabaseManager`, `ScopedDatabase`, `DbParam`, `DbStatement`, `DbExecResult`, `DbQueryResult`, `HttpClient`, `HttpResponse` | [domains/storage-database-http.md](../domains/storage-database-http.md) |
| `PacketManager`, `ScopedPacketListener`, `MessengerManager`, `ScopedIncomingChannel`, `RecipeManager` | [domains/packets-messenger-recipes.md](../domains/packets-messenger-recipes.md) |
| `DiagnosticsManager`, `DebugTools`, `ScopedProfileSpan`, `TpsHistory`, `MemoryBreakdown`, `PacketStats` | [domains/diagnostics-unsafe.md](../domains/diagnostics-unsafe.md) |

---
[← Kembali ke Indeks](../README.md)