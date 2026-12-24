#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// Async HTTP/1.1 Client Domain
// @stability stable @backend pure (HTTP/1.1 + optional dlopen-OpenSSL HTTPS)
typedef struct MantleHttpApi {
    uint32_t structSize;
    uint64_t (*requestAsync)(const char* method, const char* url, const char* headersJson,
                             const char* body, int32_t timeoutMs,
                             MantleHttpResponseCallback cb, void* userData,
                             MantleDestroyUserDataFn destroyUserData);
    size_t (*getPendingRequestCount)(void);
    bool (*cancelRequest)(uint64_t requestId);
    // Hot-Reload Per-Plugin Cleanup
    size_t (*cancelPluginRequests)(const char* pluginName);
    //
    bool (*isTlsAvailable)(void);
} MantleHttpApi;

#ifdef __cplusplus
}
#endif
