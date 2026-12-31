# Domain: Scheduler, Services, Plugins & Logger

Menyediakan penjadwalan task sync/async (`MantleSchedulerApi`), pertukaran API antar-plugin via Service Registry (`MantleServiceApi`), manajemen & introspeksi plugin (`MantlePluginApi`), serta logging terstruktur (`MantleLoggerApi`).

---

## MantleSchedulerApi (`ctx->scheduler`)

Task sync berjalan di Main Server Thread per tick (20 tick = 1 detik); task async berjalan di thread pool worker.

**Total Fungsi C ABI:** `23` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 2189)

### Contoh Penggunaan
```cpp
// Jalankan task berulang tiap 20 tick (1 detik) dengan RAII ScopedTask
auto task = server.scheduler().runTaskTimer(20, 20, []() {
    // Logika periodik di Main Thread
});
```

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `runTask` | `bool` | `MantleTaskCallback cb, void* userData` | - |
| `runTaskLater` | `uint64_t` | `uint64_t delayTicks, MantleTaskCallback cb, void* userData` | - |
| `runTaskTimer` | `uint64_t` | `uint64_t delayTicks, uint64_t intervalTicks, MantleTaskCallback cb, void* userData` | - |
| `cancelTask` | `bool` | `uint64_t taskId` | - |
| `runTaskAsync` | `uint64_t` | `MantleTaskCallback cb, void* userData` | Async Worker Pool & Main-Thread Guard (API-02) |
| `isPrimaryThread` | `bool` | `void` | - |
| `runEntityTaskLater` | `uint64_t` | `int64_t entityUniqueId, uint64_t delayTicks, MantleTaskCallback cb, void* userData` | Lifecycle-Bound Scheduler (API-24) |
| `runEntityTaskTimer` | `uint64_t` | `int64_t entityUniqueId, uint64_t delayTicks, uint64_t intervalTicks, MantleTaskCallback cb, void* userData` | - |
| `runRegionTaskLater` | `uint64_t` | `const char* dimension, int32_t chunkX, int32_t chunkZ, uint64_t delayTicks, MantleTaskCallback cb, void* userData` | - |
| `runTaskLaterAsync` | `uint64_t` | `uint64_t delayTicks, MantleTaskCallback cb, void* userData` | Batch 1A: Async Timers, Plugin Cancel & Tick/Uptime Getters (API-U83, API-U84) |
| `runTaskTimerAsync` | `uint64_t` | `uint64_t delayTicks, uint64_t intervalTicks, MantleTaskCallback cb, void* userData` | - |
| `cancelPluginTasks` | `size_t` | `const char* pluginName` | - |
| `runRegionTaskTimer` | `uint64_t` | `const char* dimension, int32_t chunkX, int32_t chunkZ, uint64_t delayTicks, uint64_t intervalTicks, MantleTaskCallback cb, void* userData` | - |
| `getCurrentTick` | `uint64_t` | `void` | - |
| `getServerUptimeMs` | `uint64_t` | `void` | - |
| `runTaskTimerBounded` | `uint64_t` | `uint64_t delayTicks, uint64_t intervalTicks, uint64_t maxRuns, MantleTaskCallback cb, void* userData` | P1 Batch 2: Bounded Timer & Pos-Based Region Task (API-U276, API-U396) |
| `runRegionTaskAtPos` | `uint64_t` | `const char* dimension, int32_t x, int32_t y, int32_t z, uint64_t delayTicks, MantleTaskCallback cb, void* userData` | - |
| `isTaskQueued` | `bool` | `uint64_t taskId` | P1 Batch 4: Task Queue & Active Count Inspection (API-U125) |
| `getActiveTaskCount` | `size_t` | `const char* pluginName` | - |
| `runTaskNextTick` | `uint64_t` | `MantleTaskCallback cb, void* userData` | Next-Tick, Plugin Pending Count & Entity Sync Tasks |
| `getPendingTasksByPlugin` | `size_t` | `const char* pluginName` | - |
| `runEntityTaskAtSync` | `uint64_t` | `int64_t entityId, MantleTaskCallback cb, void* userData` | - |
| `getActiveEntityTaskCount` | `size_t` | `void` | - |

---

## MantleServiceApi (`ctx->services`)

Daftarkan layanan lintas plugin dengan prioritas (`MantleServicePriority`) dan berlangganan event register/unregister agar terhindar dari dangling pointer.

**Total Fungsi C ABI:** `10` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 2171)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `registerService` | `bool` | `const MantleServiceDescriptor* desc` | Ownership, ABI Negotiation, Inspection, Lifecycle Events |
| `unregisterService` | `bool` | `const char* serviceName, const void* apiTable` | - |
| `getService` | `const void*` | `const char* serviceName, uint32_t* outVersion` | - |
| `getServiceChecked` | `const void*` | `const char* serviceName, uint32_t minVersion, uint32_t minStructSize, MantleServiceInfo* outInfo` | - |
| `hasService` | `bool` | `const char* serviceName, uint32_t minVersion` | - |
| `getServiceProviders` | `size_t` | `const char* serviceName, MantleServiceInfo* outArray, size_t maxCount` | - |
| `listServices` | `size_t` | `MantleServiceInfo* outArray, size_t maxCount` | - |
| `onServiceEvent` | `uint64_t` | `const char* serviceNameFilter, MantleServiceEventCallback cb, void* userData` | - |
| `unregisterServiceEvent` | `bool` | `uint64_t listenerId` | - |

---

## MantlePluginApi (`ctx->plugins`)

Inspeksi daftar plugin terpasang, direktori data plugin, dan kontrol status plugin.

**Total Fungsi C ABI:** `37` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3388)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `getPluginInfo` | `bool` | `const char* pluginName, MantleLoadedPluginInfo* outInfo` | - |
| `isPluginEnabled` | `bool` | `const char* pluginName` | - |
| `getLoadedPlugins` | `size_t` | `MantleLoadedPluginInfo* outArray, size_t maxCount` | - |
| `loadPluginConfig` | `uint64_t` | `const char* pluginName, const char* fileName` | - |
| `saveDefaultConfig` | `bool` | `const char* pluginName, const char* fileName, const char* defaultContent` | - |
| `savePluginConfig` | `bool` | `uint64_t configHandle` | - |
| `closePluginConfig` | `void` | `uint64_t configHandle` | - |
| `getConfigString` | `bool` | `uint64_t configHandle, const char* keyPath, const char* defaultVal, char* outBuf, size_t bufSize` | - |
| `getConfigInt` | `int64_t` | `uint64_t configHandle, const char* keyPath, int64_t defaultVal` | - |
| `getConfigDouble` | `double` | `uint64_t configHandle, const char* keyPath, double defaultVal` | - |
| `getConfigBool` | `bool` | `uint64_t configHandle, const char* keyPath, bool defaultVal` | - |
| `setConfigString` | `bool` | `uint64_t configHandle, const char* keyPath, const char* value` | - |
| `setConfigInt` | `bool` | `uint64_t configHandle, const char* keyPath, int64_t value` | - |
| `setConfigDouble` | `bool` | `uint64_t configHandle, const char* keyPath, double value` | - |
| `setConfigBool` | `bool` | `uint64_t configHandle, const char* keyPath, bool value` | - |
| `hasConfigKey` | `bool` | `uint64_t configHandle, const char* keyPath` | Batch 1A: Advanced Config Helpers (API-U102, API-U130) |
| `getConfigStringList` | `size_t` | `uint64_t configHandle, const char* keyPath, MantleStringVisitorCallback cb, void* userData` | - |
| `setConfigStringList` | `bool` | `uint64_t configHandle, const char* keyPath, const char* const* items, size_t count` | - |
| `reloadPluginConfig` | `bool` | `uint64_t configHandle` | - |
| `getConfigKeys` | `size_t` | `uint64_t configHandle, const char* sectionPath, MantleStringVisitorCallback cb, void* userData` | - |
| `removeConfigKey` | `bool` | `uint64_t configHandle, const char* keyPath` | - |
| `getConfigStringDefault` | `size_t` | `uint64_t configHandle, const char* keyPath, const char* defaultVal, char* outBuf, size_t bufSize` | P1 Batch 2: Config String Default & JSON Section Read/Write (API-U375) |
| `getConfigSectionJson` | `size_t` | `uint64_t configHandle, const char* sectionPath, char* outBuf, size_t bufSize` | - |
| `setConfigSectionJson` | `bool` | `uint64_t configHandle, const char* sectionPath, const char* jsonStr` | - |
| `disablePlugin` | `bool` | `const char* pluginName` | P1 Batch 5: Runtime Plugin Disable & Metrics (API-U103) |
| `getPluginMetrics` | `bool` | `const char* pluginName, uint64_t* outCpuUs, size_t* outTaskCount, size_t* outListenerCount` | - |
| `checkPluginVersion` | `bool` | `const char* pluginName, const char* minSemver` | Plugin Version Checks, Dependency Graph & Safe Data File Helpers |
| `getPluginDependencies` | `size_t` | `const char* pluginName, MantleStringVisitorCallback cb, void* userData` | - |
| `getPluginSoftDependencies` | `size_t` | `const char* pluginName, MantleStringVisitorCallback cb, void* userData` | - |
| `getPluginDescription` | `size_t` | `const char* pluginName, char* outBuf, size_t bufSize` | - |
| `getPluginLoadOrder` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `listPluginDataFiles` | `size_t` | `const char* pluginName, const char* relSubDir, MantleStringVisitorCallback cb, void* userData` | - |
| `getPluginConfigFilePath` | `const char*` | `const char* pluginName, const char* fileName, char* outBuf, size_t bufSize` | - |
| `loadPlugin` | `bool` | `const char* filename` | Dev Hot-Reload: muat file `.so` secara dinamis (`@stability experimental`) |
| `unloadPlugin` | `bool` | `const char* pluginName` | Unload plugin dengan auto-cleanup seluruh resource milik plugin (`PluginOwnershipRegistry`) |
| `reloadPlugin` | `bool` | `const char* pluginName` | Unload + load ulang plugin (setara `mantle plugin reload <nama>`) |
| `getOwnedResourceCount` | `size_t` | `const char* pluginName` | Jumlah resource aktif (listener/task/command/DB/WS/config) milik plugin |

---

## MantleLoggerApi (`ctx->logger`)

Thread-safe logger yang menulis ke console server dan file log `mantle/logs/mantle-*.log`.

**Total Fungsi C ABI:** `4` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 1655)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `info` | `void` | `const char* pluginName, const char* message` | - |
| `warn` | `void` | `const char* pluginName, const char* message` | - |
| `error` | `void` | `const char* pluginName, const char* message` | - |
| `debug` | `void` | `const char* pluginName, const char* message` | - |

---

## Wrapper C++17 (`MantleAPI.hpp`)

### `class mantle::sdk::Scheduler`

**Public Methods (23):**
```cpp
explicit Scheduler(const MantleSchedulerApi* api = nullptr) : api_(api);
bool runTask(MantleTaskCallback cb, void* userData = nullptr) const;
uint64_t runTaskLater(uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr) const;
uint64_t runTaskTimer(uint64_t delayTicks, uint64_t intervalTicks, MantleTaskCallback cb, void* userData = nullptr) const;
bool cancelTask(uint64_t taskId) const;
uint64_t runTaskAsync(MantleTaskCallback cb, void* userData = nullptr) const;
bool runTask(std::function<void()> fn) const;
uint64_t runTaskAsync(std::function<void()> fn) const;
bool isPrimaryThread() const;
ScopedTask runEntityTaskLater(int64_t entityUniqueId, uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr) const;
ScopedTask runEntityTaskTimer(int64_t entityUniqueId, uint64_t delayTicks, uint64_t intervalTicks, MantleTaskCallback cb, void* userData = nullptr) const;
ScopedTask runRegionTaskLater(const std::string& dimension, int32_t chunkX, int32_t chunkZ, uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr) const;
ScopedTask runTaskLaterAsync(uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr) const;
ScopedTask runTaskTimerAsync(uint64_t delayTicks, uint64_t intervalTicks, MantleTaskCallback cb, void* userData = nullptr) const;
size_t cancelPluginTasks(const std::string& pluginName) const;
ScopedTask runRegionTaskTimer(const std::string& dimension, int32_t chunkX, int32_t chunkZ, uint64_t delayTicks, uint64_t intervalTicks, MantleTaskCallback cb, void* userData = nullptr) const;
uint64_t currentTick() const;
uint64_t serverUptimeMs() const;
ScopedTask runTaskTimerBounded(uint64_t delayTicks, uint64_t intervalTicks, uint64_t maxRuns, MantleTaskCallback cb, void* userData = nullptr) const;
ScopedTask runRegionTaskAtPos(const std::string& dimension, int32_t x, int32_t y, int32_t z, uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr) const;
bool isTaskQueued(uint64_t taskId) const;
size_t getActiveTaskCount(const std::string& pluginName = "") const;
const MantleSchedulerApi* raw() const;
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

### `class mantle::sdk::ServiceManager`

**Public Methods (12):**
```cpp
explicit ServiceManager(const MantleServiceApi* api = nullptr) : api_(api);
bool registerService(const std::string& name, uint32_t version, const T* apiTable, MantleServicePriority priority = MANTLE_SERVICE_NORMAL, uint32_t minCompatibleVersion = 0, const std::string& description = {}, const std::string& ownerPlugin = {}) const;
bool unregisterService(const std::string& name, const void* apiTable) const;
const T* getService(const std::string& name, uint32_t* outVersion = nullptr) const;
const T* getServiceChecked(const std::string& name, uint32_t minVersion = 1, MantleServiceInfo* outInfo = nullptr) const;
bool hasService(const std::string& name, uint32_t minVersion = 0) const;
std::vector<MantleServiceInfo> getServiceProviders(const std::string& name, size_t maxCount = 32) const;
std::vector<MantleServiceInfo> listServices(size_t maxCount = 128) const;
uint64_t onServiceEvent(const std::string& serviceNameFilter, MantleServiceEventCallback cb, void* userData = nullptr) const;
bool unregisterServiceEvent(uint64_t listenerId) const;
const MantleServiceApi* raw() const;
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

### `class mantle::sdk::PluginManager`

**Public Methods (16):**
```cpp
explicit PluginManager(const MantlePluginApi* api = nullptr) : api_(api);
bool isPluginEnabled(const std::string& name) const;
uint64_t loadConfig(const std::string& pluginName, const std::string& fileName = "config.json") const;
bool saveDefaultConfig(const std::string& pluginName, const std::string& fileName, const std::string& defaultContent) const;
bool hasConfigKey(uint64_t handle, const std::string& keyPath) const;
std::vector<std::string> getConfigStringList(uint64_t handle, const std::string& keyPath) const;
bool setConfigStringList(uint64_t handle, const std::string& keyPath, const std::vector<std::string>& items) const;
bool reloadConfig(uint64_t handle) const;
std::vector<std::string> getConfigKeys(uint64_t handle, const std::string& sectionPath = "") const;
bool removeConfigKey(uint64_t handle, const std::string& keyPath) const;
std::string getConfigStringDefault(uint64_t handle, const std::string& keyPath, const std::string& defaultVal) const;
std::string getConfigSectionJson(uint64_t handle, const std::string& sectionPath = "") const;
bool setConfigSectionJson(uint64_t handle, const std::string& sectionPath, const std::string& jsonStr) const;
bool disablePlugin(const std::string& pluginName) const;
bool getPluginMetrics(const std::string& pluginName, uint64_t& outCpuUs, size_t& outTaskCount, size_t& outListenerCount) const;
bool loadPlugin(const std::string& filename) const;
bool unloadPlugin(const std::string& pluginName) const;
bool reloadPlugin(const std::string& pluginName) const;
size_t getOwnedResourceCount(const std::string& pluginName) const;
ScopedConfig openConfig(const std::string& pluginName, const std::string& fileName = "config.json") const;
const MantlePluginApi* raw() const;
```

> **100% Paritas C++17:** Seluruh fungsi config (`getConfig*`, `setConfig*`, `savePluginConfig`, `closePluginConfig`) serta inspeksi metadata/dependensi juga tersedia di `PluginManager` (via `detail/PluginManagerExt.hpp`) dan `ScopedConfig` (RAII).

### `class mantle::sdk::Logger`

**Public Methods (6):**
```cpp
explicit Logger(const MantleLoggerApi* api = nullptr) : api_(api);
void info(const std::string& plugin, const std::string& msg) const;
void warn(const std::string& plugin, const std::string& msg) const;
void error(const std::string& plugin, const std::string& msg) const;
void debug(const std::string& plugin, const std::string& msg) const;
const MantleLoggerApi* raw() const;
```

---

[← Kembali ke Indeks](../README.md)
### Cleanup Per-Plugin & Refcounted Lease Guard
- `unregisterPluginListeners(pluginName)`: melepas seluruh listener milik plugin (`ctx->events`).
- `onChunkRadiusChange(cb, priority, ignoreCancelled, userData)`: event terstruktur perubahan chunk radius pemain (`MantleChunkRadiusChangeEvent`).
- `onPlayerAuthInput(cb, priority, ignoreCancelled, userData)`: event terstruktur input otoritatif pemain (`MantlePlayerAuthInputEvent`).
- `onPlayerAction(cb, priority, ignoreCancelled, userData)`: event terstruktur aksi pemain (`MantlePlayerActionEvent`).
- `onPlayerSkinChange(cb, priority, ignoreCancelled, userData)`: event terstruktur perubahan skin (`MantlePlayerSkinChangeEvent`).
- `onPlayerAbilitiesChange(cb, priority, ignoreCancelled, userData)`: event terstruktur perubahan abilities (`MantlePlayerAbilitiesChangeEvent`).
- `onBlockActorData(cb, priority, ignoreCancelled, userData)`: event terstruktur update data block actor (`MantleBlockActorDataEvent`).
- `isEventSyncCancellable(eventName)`: mengembalikan `true` hanya bila hook native synchronous cancel (Paper-style `ev->cancelled = true` sebelum aksi dieksekusi BDS) benar-benar aktif di runtime untuk event tersebut (`"block_break"`, `"block_place"`, `"player_interact_with_block"`, `"entity_interact"`, `"player_item_use"`, `"player_attack_entity"`, `"player_chat"`, `"entity_damage"`, `"player_command_preprocess"`).
- `acquireService(serviceName, minVersion, minStructSize, outLeaseId, outInfo)`: memperoleh pointer service dengan lease refcount aman hot-reload (`ctx->services`).
- `releaseService(leaseId)`: melepas lease service (`ctx->services`).
- `unregisterPluginServices(pluginName)`: melepas seluruh service milik plugin (`ctx->services`).
- `getServiceLeaseCount(serviceName)`: mengembalikan jumlah lease aktif saat ini untuk service tertentu (atau total semua lease jika `serviceName` null/kosong, `ctx->services`).
- `enablePlugin(pluginName)`: mengaktifkan kembali plugin (`ctx->plugins`, pasangan `disablePlugin`).
