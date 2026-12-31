#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// HTTP Server & Webhook Route Domain (POSIX HTTP/1.1 router + WebProfiler integration)
// @stability stable @backend pure
typedef struct MantleHttpServerRequest {
    uint32_t       structSize;
    const char*    method;          // "GET", "POST", "PUT", "DELETE", "PATCH", etc.
    const char*    path;            // Clean path without query string (e.g. "/api/shop/webhook")
    const char*    queryString;     // Raw query string without '?' ("" if none)
    const char*    headersJson;     // Lowercase header name -> value JSON object
    const uint8_t* body;            // Raw request body bytes (null-terminated)
    size_t         bodyLen;         // Exact body length in bytes
    const char*    remoteIp;        // Client IPv4 address string
    const char*    matchedRoute;    // Registered route pattern that matched
    const char*    pathSuffix;      // Remainder after wildcard '*' ("" for exact match)
} MantleHttpServerRequest;

typedef struct MantleHttpServerResponse {
    uint32_t structSize;
    int32_t  statusCode;            // HTTP status code (default 200)
    char     contentType[128];      // Response Content-Type header
    char*    headersJsonBuf;        // Optional extra headers as JSON object
    size_t   headersJsonCap;
    uint8_t* bodyBuf;               // Pre-allocated response body buffer
    size_t   bodyCap;
    size_t   bodyLen;
} MantleHttpServerResponse;

typedef void (*MantleHttpRouteCallback)(const MantleHttpServerRequest* req,
                                        MantleHttpServerResponse* res,
                                        void* userData);
typedef void (*MantleHttpServerAsyncCallback)(const MantleHttpServerRequest* req,
                                              uint64_t responseHandle,
                                              void* userData);
typedef bool (*MantleHttpServerAuthCallback)(const MantleHttpServerRequest* req,
                                             void* userData);

// @stability stable @backend pure (POSIX HTTP/1.1 standalone & WebProfiler shared router)
typedef struct MantleHttpServerApi {
    uint32_t structSize;
    bool (*start)(const char* bindAddress, uint16_t port);
    bool (*stop)(void);
    bool (*isRunning)(void);
    uint16_t (*getPort)(void);
    uint64_t (*registerRoute)(const char* method, const char* pathPattern,
                              bool requireAuth, bool runOnMainThread,
                              MantleHttpRouteCallback cb, void* userData,
                              MantleDestroyUserDataFn destroyUserData);
    bool (*unregisterRoute)(uint64_t routeId);
    size_t (*getRegisteredRouteCount)(void);
    size_t (*listRoutes)(MantleStringVisitorCallback cb, void* userData);
    bool (*setAuthToken)(const char* token);
    bool (*setResponseText)(MantleHttpServerResponse* res, int32_t statusCode,
                            const char* contentType, const char* body);
    bool (*setResponseBytes)(MantleHttpServerResponse* res, int32_t statusCode,
                             const char* contentType, const uint8_t* data, size_t len);
    bool (*setResponseHeader)(MantleHttpServerResponse* res, const char* name, const char* value);
    // Async Responder, Per-Plugin Cleanup & Webhook Auth/HMAC
    uint64_t (*registerAsyncRoute)(const char* method, const char* pathPattern,
                                   bool requireAuth, bool runOnMainThread,
                                   MantleHttpServerAsyncCallback cb,
                                   void* userData,
                                   MantleDestroyUserDataFn destroyUserData);
    bool (*completeAsyncResponse)(uint64_t responseHandle, int32_t statusCode,
                                  const char* contentType, const uint8_t* data, size_t len,
                                  const char* headersJson);
    size_t (*unregisterPluginRoutes)(const char* pluginName);
    bool (*setAuthCallback)(MantleHttpServerAuthCallback cb, void* userData,
                            MantleDestroyUserDataFn destroyUserData);
    // Bind address & auth state inspection
    size_t (*getBindAddress)(char* outBuf, size_t bufSize);
    bool (*isAuthEnabled)(void);
} MantleHttpServerApi;

#ifdef __cplusplus
}
#endif
