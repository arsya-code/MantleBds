#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// API-17: Network Packet Hook (Safe Filtered Packet API)
// @stability stable @backend native
typedef struct MantlePacketApi {
    uint32_t structSize;
    // packetId = -1 berarti wildcard (mendengarkan seluruh packet ID).
    uint64_t (*onPacketReceive)(int32_t packetId, MantlePacketCallback cb,
                                MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPacketSend)(int32_t packetId, MantlePacketCallback cb,
                             MantleEventPriority priority, bool ignoreCancelled, void* userData);
    bool (*unregister)(uint64_t listenerId);

    // Packet Listener Inspection (API-U418)
    size_t (*getRegisteredPacketListenerCount)(int32_t packetId);
    size_t (*clearPluginPacketListeners)(const char* pluginName);

    // Raw Packet Send/Broadcast (API-U104 — 100% Packet P1 Done!)
    bool (*sendRawPacket)(const char* playerName, int32_t packetId, const uint8_t* payload, size_t size);
    bool (*broadcastRawPacket)(int32_t packetId, const uint8_t* payload, size_t size);

    // Network Flush & Per-Packet Statistics
    bool (*flushPlayerNetwork)(const char* playerName);
    bool (*getPacketStats)(int32_t packetId, uint64_t* outInbound, uint64_t* outOutbound);
} MantlePacketApi;

#ifdef __cplusplus
}
#endif
