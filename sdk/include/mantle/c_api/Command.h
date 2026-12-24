#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// @stability stable @backend hybrid (NativeCommandBridge + console/chat)
typedef struct MantleCommandApi {
    uint32_t structSize;
    bool (*isNativeBridgeAvailable)(void);
    bool (*registerNative)(const char* name, const char* description,
                           MantleCmdPermLevel permLevel, const char* alias);
    bool (*registerEnum)(const char* enumName, const char* const* values, size_t count);
    bool (*updateSoftEnum)(const char* enumName, const char* const* values, size_t count);
    bool (*registerOverload)(const char* cmdName, const MantleCmdParam* params, size_t paramCount,
                             MantleNativeCommandHandler handler, void* userData);
    bool (*setNativePermission)(const char* cmdName, const char* permission, const char* denyMessage);
    bool (*registerConsole)(const char* cmdName, const char* description,
                            MantleConsoleCommandHandler handler, void* userData);
    bool (*registerChatCommand)(const char* cmdName, const char* description,
                                MantleChatCommandHandler handler, void* userData);
    bool (*setChatCommandPermission)(const char* cmdName, const char* permission, const char* denyMessage);
    bool (*dispatchCommand)(const char* command, bool silent);

    // Command Lifecycle & Output Capture (API-U79, API-U318)
    bool (*unregisterNative)(const char* cmdName);
    bool (*unregisterChatCommand)(const char* cmdName);
    bool (*syncCommandsToPlayer)(const char* playerName);
    size_t (*executeCommandWithOutput)(const char* command, char* outBuf, size_t bufSize);

    // Execute Command As Player (API-U80)
    bool (*dispatchCommandAsPlayer)(const char* playerName, const char* command);

    // Command Registry Inspection & Cooldown (API-U81, API-U258)
    size_t (*getRegisteredCommands)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getCommandInfo)(const char* cmdName, char* outBuf, size_t bufSize);
    bool (*setCommandCooldown)(const char* cmdName, int32_t cooldownSec, const char* bypassPerm);

    // Command Aliases, Description, Plugin Cleanup & Dynamic Tab Complete (API-U210, API-U432)
    bool (*setCommandAliases)(const char* cmdName, const char* const* aliases, size_t count);
    bool (*setCommandDescription)(const char* cmdName, const char* description);
    size_t (*unregisterPluginCommands)(const char* pluginName);
    bool (*registerDynamicTabComplete)(const char* cmdName, MantleDynamicTabCompleteCallback cb, void* userData);

    // Command Deny Message & Chat Prefix
    bool (*setCommandPermissionMessage)(const char* cmdName, const char* denyMessage);
    bool (*setChatCommandPrefix)(char prefixChar);
    char (*getChatCommandPrefix)(void);
} MantleCommandApi;

#ifdef __cplusplus
}
#endif
