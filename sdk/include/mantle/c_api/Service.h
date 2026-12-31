#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct MantleServiceDescriptor {
    uint32_t              structSize;           // sizeof(MantleServiceDescriptor)
    const char*           serviceName;          // mis. "mantle.placeholders" / "luckperms.api"
    const char*           ownerPlugin;          // opsional (auto-detect dari PluginLoader jika NULL)
    const char*           description;          // opsional
    uint32_t              serviceVersion;       // versi ABI saat ini (mis. 2)
    uint32_t              minCompatibleVersion; // versi minimum yang masih kompatibel ABI (0 = sama dengan serviceVersion)
    uint32_t              apiStructSize;        // sizeof(MyPluginApiStruct), 0 jika tidak dicek
    const void*           apiTable;             // pointer ke struct vtable C ABI
    MantleServicePriority priority;
} MantleServiceDescriptor;

typedef struct MantleServiceInfo {
    char                  serviceName[128];
    char                  ownerPlugin[64];
    char                  description[128];
    uint32_t              serviceVersion;
    uint32_t              minCompatibleVersion;
    uint32_t              apiStructSize;
    MantleServicePriority priority;
    bool                  isPrimary;
} MantleServiceInfo;

typedef struct MantleServiceEvent {
    uint32_t structSize;
    MantleServiceEventAction action;
    const char*              serviceName;
    const char*              ownerPlugin;
    uint32_t                 serviceVersion;
    uint32_t                 apiStructSize;
    MantleServicePriority    priority;
    const void*              apiTable;
} MantleServiceEvent;

typedef void (*MantleServiceEventCallback)(const MantleServiceEvent* ev, void* userData);

// @stability stable @backend pure
typedef struct MantleServiceApi {
    uint32_t structSize;
    bool (*registerService)(const MantleServiceDescriptor* desc);
    bool (*unregisterService)(const char* serviceName, const void* apiTable);
    const void* (*getService)(const char* serviceName, uint32_t* outVersion);

    // Ownership, ABI Negotiation, Inspection, Lifecycle Events
    const void* (*getServiceChecked)(const char* serviceName, uint32_t minVersion,
                                     uint32_t minStructSize, MantleServiceInfo* outInfo);
    bool (*hasService)(const char* serviceName, uint32_t minVersion);
    size_t (*getServiceProviders)(const char* serviceName, MantleServiceInfo* outArray, size_t maxCount);
    size_t (*listServices)(MantleServiceInfo* outArray, size_t maxCount);
    uint64_t (*onServiceEvent)(const char* serviceNameFilter, MantleServiceEventCallback cb, void* userData);
    bool (*unregisterServiceEvent)(uint64_t listenerId);
    // Refcounted Lease Guard & Hot-Reload Per-Plugin Cleanup
    const void* (*acquireService)(const char* serviceName, uint32_t minVersion, uint32_t minStructSize,
                                  uint64_t* outLeaseId, MantleServiceInfo* outInfo);
    bool (*releaseService)(uint64_t leaseId);
    size_t (*unregisterPluginServices)(const char* pluginName);
    size_t (*getServiceLeaseCount)(const char* serviceName);
} MantleServiceApi;

#ifdef __cplusplus
}
#endif
