#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// Resource Pack & Behavior Pack Inspection Domain (100% Pure C++ — .mpl Companion Packs)
// @stability stable @backend pure
typedef enum MantlePluginPackStatus {
    MANTLE_PACK_STATUS_NONE            = 0,
    MANTLE_PACK_STATUS_PENDING_RESTART = 1,
    MANTLE_PACK_STATUS_ACTIVE          = 2
} MantlePluginPackStatus;

typedef struct MantlePackInfo {
    char     uuid[64];
    char     name[128];
    char     version[32];
    char     type[32];          // "resource_pack" | "behavior_pack"
    bool     activeInWorld;
    bool     managedByPlugin;
    char     ownerPlugin[64];
    //
    char     description[256];
    char     minEngineVersion[32];
    char     path[256];
    uint64_t sizeBytes;
    bool     hasScript;
    bool     isEncrypted;
    bool     isGlobal;
} MantlePackInfo;

// @stability stable @backend pure
typedef struct MantlePackApi {
    uint32_t structSize;
    size_t (*getInstalledPacks)(MantlePackInfo* outArray, size_t maxCount);
    bool (*isPackActive)(const char* uuid);
    bool (*isTexturePackRequired)(void);
    MantlePluginPackStatus (*getPluginPackStatus)(const char* pluginName);
    bool (*getPluginPackUuids)(const char* pluginName,
                               char* outRpUuid, size_t rpCap,
                               char* outBpUuid, size_t bpCap);
} MantlePackApi;

#ifdef __cplusplus
}
#endif
