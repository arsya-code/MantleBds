#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// --- 5 Sub-Interface Domain Baru ---

// API-16: Persistent Data (Dynamic Properties World/Player/Entity)
// @stability stable @backend pure
typedef struct MantleStorageApi {
    uint32_t structSize;
    bool (*setProperty)(MantleStorageScope scope, const char* targetId,
                        const char* key, const char* value);
    // Two-pass size query: pass (nullptr, 0) for required length; returns SIZE_MAX if key not found.
    size_t (*getProperty)(MantleStorageScope scope, const char* targetId,
                          const char* key, char* outBuf, size_t bufSize);
    bool (*removeProperty)(MantleStorageScope scope, const char* targetId,
                           const char* key);

    // Prefix Inspection & Typed Persistent Data (API-U100, API-U101)
    bool (*hasProperty)(MantleStorageScope scope, const char* targetId, const char* key);
    size_t (*listProperties)(MantleStorageScope scope, const char* targetId, const char* prefix,
                             MantleStringVisitorCallback cb, void* userData);
    size_t (*clearProperties)(MantleStorageScope scope, const char* targetId, const char* prefix);
    bool (*setInt64)(MantleStorageScope scope, const char* targetId, const char* key, int64_t value);
    bool (*getInt64)(MantleStorageScope scope, const char* targetId, const char* key, int64_t* outValue);
    bool (*setDouble)(MantleStorageScope scope, const char* targetId, const char* key, double value);
    bool (*getDouble)(MantleStorageScope scope, const char* targetId, const char* key, double* outValue);
    bool (*setBytes)(MantleStorageScope scope, const char* targetId, const char* key,
                     const uint8_t* data, size_t size);
    size_t (*getBytes)(MantleStorageScope scope, const char* targetId, const char* key,
                       uint8_t* outBuf, size_t bufSize);

    // Atomic Int64 Increment (API-U357)
    bool (*atomicIncrementInt64)(MantleStorageScope scope, const char* targetId,
                                 const char* key, int64_t delta, int64_t* outNewValue);

    // Storage Scope Export/Import, Target Listing & Property Copy
    size_t (*exportScopeJson)(MantleStorageScope scope, const char* targetId, char* outBuf, size_t bufSize);
    bool (*importScopeJson)(MantleStorageScope scope, const char* targetId, const char* jsonStr);
    size_t (*listPropertyTargets)(MantleStorageScope scope, MantleStringVisitorCallback cb, void* userData);
    size_t (*copyProperties)(MantleStorageScope scope, const char* srcTargetId, const char* dstTargetId,
                             const char* prefix);
} MantleStorageApi;

#ifdef __cplusplus
}
#endif
