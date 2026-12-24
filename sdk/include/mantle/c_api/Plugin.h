#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// API-28: Plugin Inspection & Built-in JSON/YAML Config Helper
// @stability stable @backend pure
typedef struct MantlePluginApi {
    uint32_t structSize;
    bool (*getPluginInfo)(const char* pluginName, MantleLoadedPluginInfo* outInfo);
    bool (*isPluginEnabled)(const char* pluginName);
    size_t (*getLoadedPlugins)(MantleLoadedPluginInfo* outArray, size_t maxCount);

    uint64_t (*loadPluginConfig)(const char* pluginName, const char* fileName);
    bool (*saveDefaultConfig)(const char* pluginName, const char* fileName, const char* defaultContent);
    bool (*savePluginConfig)(uint64_t configHandle);
    void (*closePluginConfig)(uint64_t configHandle);

    bool (*getConfigString)(uint64_t configHandle, const char* keyPath,
                            const char* defaultVal, char* outBuf, size_t bufSize);
    int64_t (*getConfigInt)(uint64_t configHandle, const char* keyPath, int64_t defaultVal);
    double (*getConfigDouble)(uint64_t configHandle, const char* keyPath, double defaultVal);
    bool (*getConfigBool)(uint64_t configHandle, const char* keyPath, bool defaultVal);

    bool (*setConfigString)(uint64_t configHandle, const char* keyPath, const char* value);
    bool (*setConfigInt)(uint64_t configHandle, const char* keyPath, int64_t value);
    bool (*setConfigDouble)(uint64_t configHandle, const char* keyPath, double value);
    bool (*setConfigBool)(uint64_t configHandle, const char* keyPath, bool value);

    // Advanced Config Helpers (API-U102, API-U130)
    bool (*hasConfigKey)(uint64_t configHandle, const char* keyPath);
    size_t (*getConfigStringList)(uint64_t configHandle, const char* keyPath,
                                  MantleStringVisitorCallback cb, void* userData);
    bool (*setConfigStringList)(uint64_t configHandle, const char* keyPath,
                                const char* const* items, size_t count);
    bool (*reloadPluginConfig)(uint64_t configHandle);
    size_t (*getConfigKeys)(uint64_t configHandle, const char* sectionPath,
                            MantleStringVisitorCallback cb, void* userData);
    bool (*removeConfigKey)(uint64_t configHandle, const char* keyPath);

    // Config String Default & JSON Section Read/Write (API-U375)
    size_t (*getConfigStringDefault)(uint64_t configHandle, const char* keyPath,
                                     const char* defaultVal, char* outBuf, size_t bufSize);
    size_t (*getConfigSectionJson)(uint64_t configHandle, const char* sectionPath,
                                   char* outBuf, size_t bufSize);
    bool (*setConfigSectionJson)(uint64_t configHandle, const char* sectionPath,
                                 const char* jsonStr);

    // Runtime Plugin Disable & Metrics (API-U103)
    bool (*disablePlugin)(const char* pluginName);
    bool (*getPluginMetrics)(const char* pluginName, uint64_t* outCpuUs,
                             size_t* outTaskCount, size_t* outListenerCount);

    // Plugin Version Checks, Dependency Graph & Safe Data File Helpers
    bool (*checkPluginVersion)(const char* pluginName, const char* minSemver);
    size_t (*getPluginDependencies)(const char* pluginName, MantleStringVisitorCallback cb, void* userData);
    size_t (*getPluginSoftDependencies)(const char* pluginName, MantleStringVisitorCallback cb, void* userData);
    size_t (*getPluginDescription)(const char* pluginName, char* outBuf, size_t bufSize);
    size_t (*getPluginLoadOrder)(MantleStringVisitorCallback cb, void* userData);
    size_t (*listPluginDataFiles)(const char* pluginName, const char* relSubDir,
                                  MantleStringVisitorCallback cb, void* userData);
    const char* (*getPluginConfigFilePath)(const char* pluginName, const char* fileName,
                                           char* outBuf, size_t bufSize);

    // Per-Plugin Ownership & Dev Hot-Reload Lifecycle
    // @stability experimental @backend pure
    bool (*loadPlugin)(const char* filename);
    bool (*unloadPlugin)(const char* pluginName);
    bool (*reloadPlugin)(const char* pluginName);
    size_t (*getOwnedResourceCount)(const char* pluginName);
    //: pasangan simetris dari disablePlugin
    bool (*enablePlugin)(const char* pluginName);
} MantlePluginApi;

#ifdef __cplusplus
}
#endif
