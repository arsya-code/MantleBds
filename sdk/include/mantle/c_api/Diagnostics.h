#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// @stability stable @backend pure
typedef struct MantleDiagnosticsApi {
    uint32_t structSize;
    void (*getStats)(MantleStatsSnapshot* outStats);
    bool (*triggerMemoryTrim)(void);
    uint64_t (*onMsptWarn)(MantleMsptWarnCallback cb, void* userData);
    size_t (*getLatestWorldJson)(char* outBuf, size_t bufSize);
    bool (*setServerMotd)(const char* motd, const char* subMotd);
    bool (*setMaxPlayers)(int32_t maxPlayers);
    const char* (*getPluginDataDir)(const char* pluginName, char* outBuf, size_t bufSize);
    bool (*isNativePreDamageAvailable)(void);
    bool (*isNativePreLoginAvailable)(void);
    bool (*isNativeAntiDupeAvailable)(void);
    // API Debug & Diagnostics Helpers (appended at end, MantleAPI v1 ABI compatible)
    bool (*isApiDebugEnabled)(void);
    size_t (*getLastApiError)(char* outBuf, size_t bufSize);
    void (*traceCustom)(const char* pluginName, const char* tag, const char* detail);
    size_t (*getApiDebugSnapshotJson)(char* outBuf, size_t bufSize);

    // Unified Capability Query, Shutdown & Server Metadata (API-U97)
    bool (*hasCapability)(MantleCapability cap);
    bool (*shutdown)(const char* reason);
    size_t (*getBdsVersion)(char* outBuf, size_t bufSize);
    int32_t (*getMaxPlayers)(void);

    // Spark Profiler Span Integration (API-U96)
    uint64_t (*beginProfileSpan)(const char* pluginName, const char* spanName);
    double (*endProfileSpan)(uint64_t spanId);

    // TPS History, Safe Plugin Paths, Runtime Props & Scalar Status (API-U98, U127, U212, U337)
    bool (*getTpsHistory)(double* out10s, double* out1m, double* out5m);
    size_t (*getTickTimesNs)(uint64_t* outBuf, size_t maxCount);
    size_t (*getServerProperty)(const char* key, char* outBuf, size_t bufSize);
    const char* (*resolveSafePluginPath)(const char* pluginName, const char* relPath, char* outBuf, size_t bufSize);
    const char* (*ensurePluginSubDir)(const char* pluginName, const char* relSubDir, char* outBuf, size_t bufSize);
    int32_t (*getViewDistance)(void);
    int32_t (*getSimulationDistance)(void);
    int32_t (*getServerPort)(void);
    size_t (*getServerIp)(char* outBuf, size_t bufSize);
    int32_t (*getOnlinePlayerCount)(void);
    int32_t (*getLoadedDimensionsCount)(void);
    bool (*isServerStopping)(void);

    // Live Reload Helpers (API-U213)
    bool (*reloadWhitelist)(void);
    bool (*reloadPermissions)(void);
    bool (*reloadRecipes)(void);

    // Entity Counts By Type & Memory Breakdown (API-U99)
    size_t (*getLoadedEntityCountsByType)(MantleStringVisitorCallback cb, void* userData);
    bool (*getMemoryBreakdown)(double* outPrivateMb, double* outRssMb, double* outPeakMb, double* outSystemTotalMb);

    // AOB Hook Status & Active Hook Listing (API-U279)
    bool (*getAobHookStatus)(const char* hookName, char* outBuf, size_t bufSize);
    size_t (*listActiveHooks)(MantleStringVisitorCallback cb, void* userData);

    // Extended Server Config, Tick Distribution & Telemetry Diagnostics
    int32_t (*getDefaultGamemode)(void);
    bool (*setDefaultGamemode)(int32_t gamemode);
    int32_t (*getIdleTimeout)(void);
    bool (*setIdleTimeout)(int32_t minutes);
    size_t (*getServerMotd)(char* outBuf, size_t bufSize);
    size_t (*getServerSubMotd)(char* outBuf, size_t bufSize);
    size_t (*getServerName)(char* outBuf, size_t bufSize);
    size_t (*getMantleConfigSummaryJson)(char* outBuf, size_t bufSize);
    bool (*reloadMantleConfig)(void);
    bool (*getSpawnLimits)(int32_t* outMonster, int32_t* outAnimal, int32_t* outWater, int32_t* outAmbient);
    bool (*getTickTimesSummary)(double* outMinMs, double* outP50Ms, double* outP95Ms, double* outP99Ms, double* outMaxMs);
    int64_t (*getWorldTimeMs)(void);
    size_t (*getPluginCount)(void);
    bool (*isAntiXrayEnabled)(void);
    double (*getNativeMemoryRssMb)(void);
    size_t (*getLoadedChunksTotalCount)(void);
    size_t (*getWorldSavePendingCount)(void);
    bool (*triggerAsyncWorldBackupSnapshot)(void);
    bool (*getWorldTimeDeltaStats)(double* outAvgDriftMs, double* outMaxDriftMs);
    bool (*isProfilerRunning)(void);
    size_t (*getWorldLoadedPlayerCount)(const char* dimension);
    bool (*getAobSignatureCacheStats)(size_t* outHits, size_t* outMisses);
    int64_t (*getServerStartEpochSec)(void);
    uint64_t (*getTotalPacketsProcessed)(void);

    // Unified Runtime Capability Inspection
    // @stability stable @backend pure
    bool (*hasCapabilityByName)(const char* capName);
    size_t (*listCapabilities)(MantleStringVisitorCallback cb, void* userData);
    // Symmetry Fix: unregisterMsptWarn pasangan dari onMsptWarn
    bool (*unregisterMsptWarn)(uint64_t listenerId);
    //: two-pass JSON info build & versi API
    size_t (*getMantleBuildInfo)(char* outBuf, size_t bufSize);
} MantleDiagnosticsApi;

#ifdef __cplusplus
}
#endif
