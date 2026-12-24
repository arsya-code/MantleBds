#pragma once

#include "Logger.h"
#include "Event.h"
#include "Command.h"
#include "Permission.h"
#include "Service.h"
#include "Scheduler.h"
#include "Player.h"
#include "World.h"
#include "Entity.h"
#include "Ui.h"
#include "Scoreboard.h"
#include "Messenger.h"
#include "Diagnostics.h"
#include "Unsafe.h"
#include "Storage.h"
#include "Packet.h"
#include "Plugin.h"
#include "Recipe.h"
#include "Text.h"
#include "Http.h"
#include "Database.h"
#include "WebSocket.h"
#include "HttpServer.h"
#include "Pack.h"
#include "WorldGen.h"
#include "Crypto.h"
#include "Nbt.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// 6. Root Server Context
// ============================================================================

typedef struct MantleServerContext {
    uint32_t                    apiVersion;
    uint32_t                    structSize;
    const char*                 mantleVersion;
    const MantleLoggerApi*      logger;
    const MantleEventApi*       events;
    const MantleCommandApi*     commands;
    const MantlePermissionApi*  permissions;
    const MantleServiceApi*     services;
    const MantleSchedulerApi*   scheduler;
    const MantlePlayerApi*      players;
    const MantleWorldApi*       worlds;
    const MantleEntityApi*      entities;
    const MantleUiApi*          ui;
    const MantleScoreboardApi*  scoreboard;
    const MantleMessengerApi*   messenger;
    const MantleDiagnosticsApi* diagnostics;
    const MantleUnsafeApi*      unsafe;
    // 5 Domain Sub-Interfaces (Total 19 Modular Domains)
    const MantleStorageApi*     storage;
    const MantlePacketApi*      packets;
    const MantlePluginApi*      plugins;
    const MantleRecipeApi*      recipes;
    const MantleTextApi*        text;
    // Networking & Database Domains (Total 21 Modular Domains)
    const MantleHttpApi*        http;
    const MantleDatabaseApi*    database;
    // Realtime WebSocket Client Domain (Total 22 Modular Domains)
    const MantleWebSocketApi*   websocket;
    // HTTP Server & Webhook Route Domain (Total 23 Modular Domains)
    const MantleHttpServerApi*  httpServer;
    // Resource & Behavior Pack Inspection Domain (Total 24 Modular Domains)
    const MantlePackApi*        packs;
    // Native World Generation & Mega-Structure Domain (Total 25 Modular Domains)
    const MantleWorldGenApi*    worldGen;
    // Cryptography, Hashing, Base64, CSPRNG & UUID v4 Domain (Total 27 Modular Domains)
    const MantleCryptoApi*      crypto;
    // Bedrock Little-Endian NBT & JSON Compound Domain (Total 27 Modular Domains)
    const MantleNbtApi*         nbt;
} MantleServerContext;

// Setiap plugin eksternal (.so di mantle/plugins/) mengekspor simbol berikut:
// const MantlePluginInfo* Mantle_GetInfo(void);
// bool Mantle_OnLoad(const MantleServerContext* ctx);
// void Mantle_OnPostLoad(const MantleServerContext* ctx); // opsional
// bool Mantle_OnEnable(const MantleServerContext* ctx); // opsional
// void Mantle_OnDisable(const MantleServerContext* ctx); // opsional
// bool Mantle_OnReload(const MantleServerContext* ctx); // opsional
// void Mantle_OnUnload(const MantleServerContext* ctx); // diperbarui in-place

#ifdef __cplusplus
}
#endif
