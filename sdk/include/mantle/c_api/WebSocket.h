#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// Async WebSocket Client Domain (RFC 6455, ws:// & optional dlopen-OpenSSL wss://)
// @stability stable @backend pure
typedef enum MantleWsEventType {
    MANTLE_WS_OPEN   = 0,
    MANTLE_WS_TEXT   = 1,
    MANTLE_WS_BINARY = 2,
    MANTLE_WS_CLOSE  = 3,
    MANTLE_WS_ERROR  = 4
} MantleWsEventType;

typedef struct MantleWsMessage {
    uint64_t          connId;
    MantleWsEventType type;
    const uint8_t*    data;
    size_t            size;
    int32_t           closeCode;
    const char*       reason;
} MantleWsMessage;

typedef void (*MantleWsCallback)(const MantleWsMessage* msg, void* userData);

// @stability stable @backend pure (RFC 6455 ws:// + optional dlopen-OpenSSL wss://)
typedef struct MantleWebSocketApi {
    uint32_t structSize;
    uint64_t (*connectAsync)(const char* url, const char* headersJson, int32_t timeoutMs,
                             bool deliverOnMainThread, MantleWsCallback cb, void* userData);
    bool (*sendText)(uint64_t connId, const char* text, size_t len);
    bool (*sendBinary)(uint64_t connId, const uint8_t* data, size_t len);
    bool (*ping)(uint64_t connId);
    bool (*close)(uint64_t connId, int32_t closeCode, const char* reason);
    bool (*isConnected)(uint64_t connId);
    size_t (*getActiveConnectionCount)(void);
    bool (*isTlsAvailable)(void);
    // Hot-Reload Per-Plugin Cleanup
    size_t (*closePluginConnections)(const char* pluginName);
} MantleWebSocketApi;

#ifdef __cplusplus
}
#endif
