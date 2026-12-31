#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// @stability stable @backend pure
typedef struct MantlePermissionApi {
    uint32_t structSize;
    bool (*registerPermission)(const MantlePermissionDef* def);
    bool (*unregisterPermission)(const char* node);
    bool (*hasPermission)(const char* nameOrXuid, const char* permission);
    MantleTriState (*getPermissionValue)(const char* nameOrXuid, const char* permission);
    bool (*isOp)(const char* nameOrXuid);
    bool (*setOp)(const char* nameOrXuid, bool isOp);
    uint64_t (*addAttachment)(const char* nameOrXuid, const char* pluginName);
    bool (*setAttachmentPermission)(uint64_t attachmentId, const char* permission, bool value);
    bool (*unsetAttachmentPermission)(uint64_t attachmentId, const char* permission);
    bool (*removeAttachment)(uint64_t attachmentId);
    bool (*registerProvider)(const MantlePermissionProvider* provider);
    bool (*unregisterProvider)(const char* providerName);

    // Batch Checks, Effective/Registered Inspection & Attachment Lifecycle
    bool (*hasAnyPermission)(const char* nameOrXuid, const char* const* perms, size_t count);
    bool (*hasAllPermissions)(const char* nameOrXuid, const char* const* perms, size_t count);
    size_t (*getEffectivePermissions)(const char* nameOrXuid, MantleStringVisitorCallback cb, void* userData);
    bool (*recalculatePermissions)(const char* nameOrXuid);
    size_t (*getRegisteredPermissions)(MantleStringVisitorCallback cb, void* userData);
    size_t (*clearPluginAttachments)(const char* pluginName);
    size_t (*getActiveAttachmentCount)(void);

    // Permission Definition Inspection, Batch Register, Groups & Wildcard Checks
    bool (*getPermissionDef)(const char* node, MantlePermissionDef* outDef);
    size_t (*registerPermissionsBatch)(const MantlePermissionDef* defs, size_t count);
    size_t (*getPlayerGroupsOrProviders)(const char* nameOrXuid, MantleStringVisitorCallback cb, void* userData);
    bool (*hasWildcardPermission)(const char* nameOrXuid, const char* node);
    bool (*hasPermissionInContext)(const char* nameOrXuid, const char* permission,
                                   const MantlePermissionContext* ctx);
    bool (*registerContextualProvider)(const MantleContextualPermissionProvider* provider);
} MantlePermissionApi;

#ifdef __cplusplus
}
#endif
