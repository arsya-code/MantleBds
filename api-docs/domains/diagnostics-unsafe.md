# Domain: Diagnostics & Unsafe (`MantleDiagnosticsApi`, `MantleUnsafeApi`)

Menyediakan metrik performa real-time (TPS, MSPT, zona beban, memori, statistik paket, API debugger, profiling span) serta interface low-level `unsafe` yang dilindungi kebijakan keamanan hosting.

---

## MantleDiagnosticsApi (`ctx->diagnostics`)

Akses metrik Mantle Spark, API trace debugger, profiler spans, dan pemicu `malloc_trim`.

**Total Fungsi C ABI:** `63` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3229)

### Contoh Penggunaan
```cpp
MantleStatsSnapshot st{};
if (server.diagnostics().raw()->getStats(&st)) {
    // st.tps, st.averageMspt, st.ramRssMb, st.zone
}
```

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `getStats` | `void` | `MantleStatsSnapshot* outStats` | - |
| `triggerMemoryTrim` | `bool` | `void` | - |
| `onMsptWarn` | `uint64_t` | `MantleMsptWarnCallback cb, void* userData` | - |
| `getLatestWorldJson` | `size_t` | `char* outBuf, size_t bufSize` | - |
| `setServerMotd` | `bool` | `const char* motd, const char* subMotd` | - |
| `setMaxPlayers` | `bool` | `int32_t maxPlayers` | - |
| `getPluginDataDir` | `const char*` | `const char* pluginName, char* outBuf, size_t bufSize` | - |
| `isNativePreDamageAvailable` | `bool` | `void` | - |
| `isNativePreLoginAvailable` | `bool` | `void` | - |
| `isNativeAntiDupeAvailable` | `bool` | `void` | - |
| `isApiDebugEnabled` | `bool` | `void` | API Debug & Diagnostics Helpers (appended at end, MantleAPI v1 ABI compatible) |
| `getLastApiError` | `size_t` | `char* outBuf, size_t bufSize` | - |
| `traceCustom` | `void` | `const char* pluginName, const char* tag, const char* detail` | - |
| `getApiDebugSnapshotJson` | `size_t` | `char* outBuf, size_t bufSize` | - |
| `hasCapability` | `bool` | `MantleCapability cap` | Batch 1A: Unified Capability Query, Shutdown & Server Metadata (API-U97) |
| `shutdown` | `bool` | `const char* reason` | - |
| `getBdsVersion` | `size_t` | `char* outBuf, size_t bufSize` | - |
| `getMaxPlayers` | `int32_t` | `void` | - |
| `beginProfileSpan` | `uint64_t` | `const char* pluginName, const char* spanName` | Batch 1C: Spark Profiler Span Integration (API-U96) |
| `endProfileSpan` | `double` | `uint64_t spanId` | - |
| `getTpsHistory` | `bool` | `double* out10s, double* out1m, double* out5m` | P1 Batch 1: TPS History, Safe Plugin Paths, Runtime Props & Scalar Status (API-U98, U127, U212, U337) |
| `getTickTimesNs` | `size_t` | `uint64_t* outBuf, size_t maxCount` | - |
| `getServerProperty` | `size_t` | `const char* key, char* outBuf, size_t bufSize` | - |
| `resolveSafePluginPath` | `const char*` | `const char* pluginName, const char* relPath, char* outBuf, size_t bufSize` | - |
| `ensurePluginSubDir` | `const char*` | `const char* pluginName, const char* relSubDir, char* outBuf, size_t bufSize` | - |
| `getViewDistance` | `int32_t` | `void` | - |
| `getSimulationDistance` | `int32_t` | `void` | - |
| `getServerPort` | `int32_t` | `void` | - |
| `getServerIp` | `size_t` | `char* outBuf, size_t bufSize` | - |
| `getOnlinePlayerCount` | `int32_t` | `void` | - |
| `getLoadedDimensionsCount` | `int32_t` | `void` | - |
| `isServerStopping` | `bool` | `void` | - |
| `reloadWhitelist` | `bool` | `void` | P1 Batch 2: Live Reload Helpers (API-U213) |
| `reloadPermissions` | `bool` | `void` | - |
| `reloadRecipes` | `bool` | `void` | - |
| `getLoadedEntityCountsByType` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | P1 Batch 3: Entity Counts By Type & Memory Breakdown (API-U99) |
| `getMemoryBreakdown` | `bool` | `double* outPrivateMb, double* outRssMb, double* outPeakMb, double* outSystemTotalMb` | - |
| `getAobHookStatus` | `bool` | `const char* hookName, char* outBuf, size_t bufSize` | P1 Batch 4: AOB Hook Status & Active Hook Listing (API-U279) |
| `listActiveHooks` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `getDefaultGamemode` | `int32_t` | `void` | Extended Server Config, Tick Distribution & Telemetry Diagnostics |
| `setDefaultGamemode` | `bool` | `int32_t gamemode` | - |
| `getIdleTimeout` | `int32_t` | `void` | - |
| `setIdleTimeout` | `bool` | `int32_t minutes` | - |
| `getServerMotd` | `size_t` | `char* outBuf, size_t bufSize` | - |
| `getServerSubMotd` | `size_t` | `char* outBuf, size_t bufSize` | - |
| `getServerName` | `size_t` | `char* outBuf, size_t bufSize` | - |
| `getMantleConfigSummaryJson` | `size_t` | `char* outBuf, size_t bufSize` | - |
| `reloadMantleConfig` | `bool` | `void` | - |
| `getSpawnLimits` | `bool` | `int32_t* outMonster, int32_t* outAnimal, int32_t* outWater, int32_t* outAmbient` | - |
| `getTickTimesSummary` | `bool` | `double* outMinMs, double* outP50Ms, double* outP95Ms, double* outP99Ms, double* outMaxMs` | - |
| `getWorldTimeMs` | `int64_t` | `void` | - |
| `getPluginCount` | `size_t` | `void` | - |
| `isAntiXrayEnabled` | `bool` | `void` | - |
| `getNativeMemoryRssMb` | `double` | `void` | - |
| `getLoadedChunksTotalCount` | `size_t` | `void` | - |
| `getWorldSavePendingCount` | `size_t` | `void` | - |
| `triggerAsyncWorldBackupSnapshot` | `bool` | `void` | - |
| `getWorldTimeDeltaStats` | `bool` | `double* outAvgDriftMs, double* outMaxDriftMs` | - |
| `isProfilerRunning` | `bool` | `void` | - |
| `getWorldLoadedPlayerCount` | `size_t` | `const char* dimension` | - |
| `getAobSignatureCacheStats` | `bool` | `size_t* outHits, size_t* outMisses` | - |
| `getServerStartEpochSec` | `int64_t` | `void` | - |
| `getTotalPacketsProcessed` | `uint64_t` | `void` | - |
| `hasCapabilityByName` | `bool` | `const char* capName` | Unified capability query by string name (e.g. `"native_commands"`, `"tls_openssl"`, `"websocket"`) |
| `listCapabilities` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | Daftar seluruh kapabilitas aktif pada runtime server saat ini |

---

## MantleUnsafeApi (`ctx->unsafe`)

> **Peringatan Keamanan:** Fungsi di `ctx->unsafe` **diblokir secara default** (`PrivilegedHooks: BLOCKED`) demi keamanan server hosting. Hanya aktif bila administrator secara eksplisit mengizinkannya di konfigurasi server.

**Total Fungsi C ABI:** `2` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3311)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `scanSignature` | `void*` | `const char* aobPattern` | Diblokir secara default oleh Safe API (allow_privileged_hooks: false) |
| `installHook` | `bool` | `void* target, void* detour, void** originalOut` | - |

---

## Wrapper C++17 (`MantleAPI.hpp`)

### `class mantle::sdk::DiagnosticsManager`

**Public Methods (25):**
```cpp
explicit DiagnosticsManager(const MantleDiagnosticsApi* api = nullptr) : api_(api);
MantleStatsSnapshot getStats() const;
bool triggerMemoryTrim() const;
std::string latestWorldJson() const;
bool setServerMotd(const std::string& motd, const std::string& subMotd = "") const;
bool setMaxPlayers(int32_t maxPlayers) const;
int32_t maxPlayers() const;
std::string getPluginDataDir(const std::string& pluginName) const;
std::string resolveSafePluginPath(const std::string& pluginName, const std::string& relPath) const;
std::string ensurePluginSubDir(const std::string& pluginName, const std::string& relSubDir) const;
bool hasCapability(MantleCapability cap) const;
bool hasCapabilityByName(const std::string& capName) const;
std::vector<std::string> listCapabilities() const;
bool shutdown(const std::string& reason = "") const;
std::string bdsVersion() const;
ScopedProfileSpan profileSpan(const std::string& pluginName, const std::string& spanName) const;
std::optional<TpsHistory> tpsHistory() const;
std::optional<std::string> serverProperty(const std::string& key) const;
int32_t onlinePlayerCount() const;
bool isServerStopping() const;
std::optional<MemoryBreakdown> memoryBreakdown() const;
std::vector<std::string> listActiveHooks() const;
bool isProfilerRunning() const;
bool isAntiXrayEnabled() const;
const MantleDiagnosticsApi* raw() const;
const MantleDiagnosticsApi* operator->() const;
explicit operator bool() const;
```

### `class mantle::sdk::DebugTools`

**Public Methods (30):**
```cpp
explicit DebugTools(const MantleDiagnosticsApi* api = nullptr) : api_(api);
bool isEnabled() const;
std::string lastError() const;
void trace(const std::string& pluginName, const std::string& tag, const std::string& detail =;
std::string snapshotJson() const;
bool hasCapability(MantleCapability cap) const;
bool hasCapabilityByName(const std::string& capName) const;
std::vector<std::string> listCapabilities() const;
bool shutdown(const std::string& reason = "") const;
std::string bdsVersion() const;
int32_t maxPlayers() const;
uint64_t beginProfileSpan(const std::string& pluginName, const std::string& spanName) const;
double endProfileSpan(uint64_t spanId) const;
bool getTpsHistory(double& out10s, double& out1m, double& out5m) const;
std::vector<uint64_t> getTickTimesNs(size_t maxCount = 120) const;
std::string getServerProperty(const std::string& key) const;
std::string resolveSafePluginPath(const std::string& pluginName, const std::string& relPath) const;
std::string ensurePluginSubDir(const std::string& pluginName, const std::string& relSubDir) const;
int32_t viewDistance() const;
int32_t simulationDistance() const;
int32_t serverPort() const;
std::string serverIp() const;
int32_t onlinePlayerCount() const;
int32_t loadedDimensionsCount() const;
bool isServerStopping() const;
bool reloadWhitelist() const;
bool reloadPermissions() const;
bool reloadRecipes() const;
bool getMemoryBreakdown(double& outPrivateMb, double& outRssMb, double& outPeakMb, double& outSystemTotalMb) const;
std::string getAobHookStatus(const std::string& hookName) const;
std::vector<std::string> listActiveHooks() const;
const MantleDiagnosticsApi* raw() const;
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

### `struct mantle::sdk::TpsHistory`

**Public Fields:**
```cpp
double tps10s = 0.0;
double tps1m = 0.0;
double tps5m = 0.0;
```

### `struct mantle::sdk::MemoryBreakdown`

**Public Fields:**
```cpp
double privateMb = 0.0;
double rssMb = 0.0;
double peakMb = 0.0;
double systemTotalMb = 0.0;
```

### `struct mantle::sdk::PacketStats`

**Public Fields:**
```cpp
uint64_t inbound = 0;
uint64_t outbound = 0;
```

---

[← Kembali ke Indeks](../README.md)