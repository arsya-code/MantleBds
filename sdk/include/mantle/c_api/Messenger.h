#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// @stability stable @backend hybrid (bridge scriptevent + pure cross-plugin)
typedef struct MantleMessengerApi {
    uint32_t structSize;
    bool (*sendScriptEvent)(const char* eventId, const char* message);
    uint64_t (*registerIncomingChannel)(const char* channel, MantlePluginMessageCallback cb, void* userData);
    bool (*unregisterIncomingChannel)(uint64_t registrationId);

    // Cross-Plugin Lightweight Messaging (API-U95)
    bool (*sendCrossPluginMessage)(const char* targetPlugin, const char* channel,
                                   const char* payload, size_t size);

    // Messaging Channel Inspection
    size_t (*listRegisteredChannels)(MantleStringVisitorCallback cb, void* userData);
    bool (*isChannelRegistered)(const char* channel);
    // Hot-Reload Per-Plugin Cleanup
    size_t (*clearPluginChannels)(const char* pluginName);
} MantleMessengerApi;

#ifdef __cplusplus
}
#endif
