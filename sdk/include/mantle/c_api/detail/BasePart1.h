#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MANTLE_API_VERSION 1

typedef enum MantleHeightmapType {
    MANTLE_HEIGHTMAP_WORLD_SURFACE   = 0,
    MANTLE_HEIGHTMAP_OCEAN_FLOOR     = 1,
    MANTLE_HEIGHTMAP_MOTION_BLOCKING = 2
} MantleHeightmapType;

typedef enum MantleZone {
    MANTLE_ZONE_GREEN  = 0,
    MANTLE_ZONE_YELLOW = 1,
    MANTLE_ZONE_RED    = 2
} MantleZone;

typedef enum MantleEventPriority {
    MANTLE_PRIORITY_LOWEST  = 0,
    MANTLE_PRIORITY_LOW     = 1,
    MANTLE_PRIORITY_NORMAL  = 2,
    MANTLE_PRIORITY_HIGH    = 3,
    MANTLE_PRIORITY_HIGHEST = 4,
    MANTLE_PRIORITY_MONITOR = 5
} MantleEventPriority;

typedef enum MantleServicePriority {
    MANTLE_SERVICE_LOWEST  = 0,
    MANTLE_SERVICE_LOW     = 1,
    MANTLE_SERVICE_NORMAL  = 2,
    MANTLE_SERVICE_HIGH    = 3,
    MANTLE_SERVICE_HIGHEST = 4
} MantleServicePriority;

typedef enum MantleServiceEventAction {
    MANTLE_SERVICE_REGISTERED   = 0,
    MANTLE_SERVICE_UNREGISTERED = 1
} MantleServiceEventAction;

typedef enum MantlePermDefault {
    MANTLE_PERM_DEFAULT_FALSE  = 0, // Ditolak secara default (bahkan OP harus diberi eksplisit)
    MANTLE_PERM_DEFAULT_TRUE   = 1, // Diizinkan untuk semua player secara default
    MANTLE_PERM_DEFAULT_OP     = 2, // Diizinkan hanya untuk Operator (permissions.json / op)
    MANTLE_PERM_DEFAULT_NOT_OP = 3  // Diizinkan hanya untuk non-Operator secara default
} MantlePermDefault;

typedef enum MantleTriState {
    MANTLE_TRISTATE_UNDEFINED = -1, // Tidak diatur -> fallback ke provider berikutnya / default node
    MANTLE_TRISTATE_FALSE     = 0,  // Ditolak secara eksplisit
    MANTLE_TRISTATE_TRUE      = 1   // Diizinkan secara eksplisit
} MantleTriState;

typedef enum MantleCmdParamType {
    MANTLE_CMD_PARAM_ENUM            = 0,
    MANTLE_CMD_PARAM_SOFT_ENUM       = 1,
    MANTLE_CMD_PARAM_PLAYER_SELECTOR = 2,
    MANTLE_CMD_PARAM_ENTITY_SELECTOR = 3,
    MANTLE_CMD_PARAM_STRING          = 4,
    MANTLE_CMD_PARAM_INT             = 5,
    MANTLE_CMD_PARAM_FLOAT           = 6,
    MANTLE_CMD_PARAM_BOOL            = 7,
    MANTLE_CMD_PARAM_BLOCK_POS       = 8,
    MANTLE_CMD_PARAM_RAW_TEXT        = 9,
    //
    MANTLE_CMD_PARAM_VEC3            = 10,
    MANTLE_CMD_PARAM_ITEM            = 11,
    MANTLE_CMD_PARAM_BLOCK           = 12,
    MANTLE_CMD_PARAM_COMMAND         = 13,
    MANTLE_CMD_PARAM_MESSAGE         = 14
} MantleCmdParamType;

typedef enum MantleCmdPermLevel {
    MANTLE_CMD_PERM_ANY            = 0,
    MANTLE_CMD_PERM_GAME_DIRECTORS = 1,
    MANTLE_CMD_PERM_ADMIN          = 2,
    MANTLE_CMD_PERM_HOST           = 3,
    MANTLE_CMD_PERM_OWNER          = 4
} MantleCmdPermLevel;

typedef enum MantleGamemode {
    MANTLE_GAMEMODE_SURVIVAL  = 0,
    MANTLE_GAMEMODE_CREATIVE  = 1,
    MANTLE_GAMEMODE_ADVENTURE = 2,
    MANTLE_GAMEMODE_SPECTATOR = 3,
    MANTLE_GAMEMODE_UNKNOWN   = -1
} MantleGamemode;

typedef enum MantleDeviceOS {
    MANTLE_OS_UNKNOWN     = 0,
    MANTLE_OS_ANDROID     = 1,
    MANTLE_OS_IOS         = 2,
    MANTLE_OS_OSX         = 3,
    MANTLE_OS_FIREOS      = 4,
    MANTLE_OS_GEARVR      = 5,
    MANTLE_OS_HOLOLENS    = 6,
    MANTLE_OS_WIN10       = 7,
    MANTLE_OS_WIN32       = 8,
    MANTLE_OS_DEDICATED   = 9,
    MANTLE_OS_TVOS        = 10,
    MANTLE_OS_PLAYSTATION = 11,
    MANTLE_OS_NINTENDO    = 12,
    MANTLE_OS_XBOX        = 13,
    MANTLE_OS_WINPHONE    = 14
} MantleDeviceOS;

typedef enum MantleBossBarColor {
    MANTLE_BOSSBAR_PINK           = 0,
    MANTLE_BOSSBAR_BLUE           = 1,
    MANTLE_BOSSBAR_RED            = 2,
    MANTLE_BOSSBAR_GREEN          = 3,
    MANTLE_BOSSBAR_YELLOW         = 4,
    MANTLE_BOSSBAR_PURPLE         = 5,
    MANTLE_BOSSBAR_REBECCA_PURPLE = 6,
    MANTLE_BOSSBAR_WHITE          = 7
} MantleBossBarColor;

typedef enum MantleInventorySlotType {
    MANTLE_INV_HOTBAR     = 0,
    MANTLE_INV_INVENTORY  = 1,
    MANTLE_INV_ARMOR      = 2,
    MANTLE_INV_OFFHAND        = 3,
    MANTLE_INV_ENDERCHEST     = 4,
    //
    MANTLE_INV_CRAFTING_GRID  = 5,
    MANTLE_INV_CURSOR         = 6,
    MANTLE_INV_OPEN_CONTAINER = 7
} MantleInventorySlotType;

typedef enum MantleEquipmentSlot {
    MANTLE_EQUIP_MAINHAND = 0,
    MANTLE_EQUIP_OFFHAND  = 1,
    MANTLE_EQUIP_HEAD     = 2,
    MANTLE_EQUIP_CHEST    = 3,
    MANTLE_EQUIP_LEGS     = 4,
    MANTLE_EQUIP_FEET     = 5,
    //: wolf armor, horse armor, harness
    MANTLE_EQUIP_BODY     = 6
} MantleEquipmentSlot;

typedef enum MantleStorageScope {
    MANTLE_STORAGE_WORLD  = 0,
    MANTLE_STORAGE_PLAYER = 1,
    MANTLE_STORAGE_ENTITY = 2
} MantleStorageScope;

typedef enum MantleSpawnReason {
    MANTLE_SPAWN_UNKNOWN   = 0,
    MANTLE_SPAWN_NATURAL   = 1,
    MANTLE_SPAWN_SPAWNER   = 2,
    MANTLE_SPAWN_BREEDING  = 3,
    MANTLE_SPAWN_EGG       = 4,
    MANTLE_SPAWN_RAID      = 5,
    MANTLE_SPAWN_COMMAND   = 6,
    MANTLE_SPAWN_CUSTOM    = 7,
    MANTLE_SPAWN_STRUCTURE      = 8,
    MANTLE_SPAWN_LIGHTNING      = 9,
    //
    MANTLE_SPAWN_CHUNK_GEN      = 10,
    MANTLE_SPAWN_DISPENSER      = 11,
    MANTLE_SPAWN_BUILD_IRONGOLEM = 12,
    MANTLE_SPAWN_BUILD_SNOWMAN  = 13,
    MANTLE_SPAWN_BUILD_WITHER   = 14,
    MANTLE_SPAWN_CURED          = 15,
    MANTLE_SPAWN_SLIME_SPLIT    = 16,
    MANTLE_SPAWN_BUCKET         = 17,
    MANTLE_SPAWN_TRIAL_SPAWNER  = 18,
    MANTLE_SPAWN_EXPLOSION      = 19,
    MANTLE_SPAWN_TRANSFORMATION = 20
} MantleSpawnReason;

typedef enum MantleInputPermBit {
    MANTLE_INPUT_CAMERA       = (1u << 0),
    MANTLE_INPUT_MOVEMENT     = (1u << 1),
    MANTLE_INPUT_LATERAL_MOVE = (1u << 2),
    MANTLE_INPUT_JUMP         = (1u << 3),
    MANTLE_INPUT_SNEAK        = (1u << 4),
    MANTLE_INPUT_DISMOUNT     = (1u << 5),
    MANTLE_INPUT_MOUNT        = (1u << 6)
} MantleInputPermBit;

typedef enum MantleResourcePackStatus {
    MANTLE_RP_STATUS_NONE      = 0,
    MANTLE_RP_STATUS_REFUSED   = 1,
    MANTLE_RP_STATUS_SEND_PACK = 2,
    MANTLE_RP_STATUS_HAVE_ALL  = 3,
    MANTLE_RP_STATUS_COMPLETED = 4
} MantleResourcePackStatus;

typedef enum MantleFishState {
    MANTLE_FISH_CAST     = 0,
    MANTLE_FISH_CAUGHT   = 1,
    MANTLE_FISH_BITE     = 2,
    MANTLE_FISH_REEL_IN  = 3,
    MANTLE_FISH_FAILED   = 4
} MantleFishState;

typedef enum MantleCapability {
    MANTLE_CAP_NATIVE_BLOCK_ACCESS  = 1,
    MANTLE_CAP_NATIVE_CHUNK_QUERY   = 2,
    MANTLE_CAP_NATIVE_PRE_DAMAGE    = 3,
    MANTLE_CAP_NATIVE_PRE_LOGIN     = 4,
    MANTLE_CAP_NATIVE_ANTI_DUPE     = 5,
    MANTLE_CAP_NATIVE_COMMANDS      = 6,
    MANTLE_CAP_NATIVE_UI_PACKETS    = 7,
    MANTLE_CAP_FAKE_SEED            = 8,
    MANTLE_CAP_ANTI_XRAY            = 9,
    MANTLE_CAP_PACKET_VTABLE_HOOKS  = 10,
    MANTLE_CAP_ITEM_STACK_REQUEST   = 11,
    MANTLE_CAP_ANIMATE_HOOK         = 12,
    MANTLE_CAP_CLIENT_LOADED_HOOK   = 13,
    MANTLE_CAP_COMMAND_SEND_FILTER  = 14,
    MANTLE_CAP_CONTAINER_CLOSE_HOOK = 15,
    MANTLE_CAP_LOGIN_PACKET_HOOK    = 16,
    MANTLE_CAP_INV_TX_HOOK          = 17,
    MANTLE_CAP_CHUNK_VIEW_HOOK      = 18,
    // Packet Vtable Hooks (auto-resolved passthrough)
    MANTLE_CAP_CHUNK_RADIUS_HOOK    = 19,
    MANTLE_CAP_AUTH_INPUT_HOOK      = 20,
    MANTLE_CAP_PLAYER_ACTION_HOOK   = 21,
    MANTLE_CAP_PLAYER_SKIN_HOOK     = 22,
    MANTLE_CAP_ABILITIES_HOOK       = 23,
    // Additional Packet Vtable Hooks (auto-resolved passthrough, sig_cache.dat)
    MANTLE_CAP_MOVE_PLAYER_HOOK     = 24,
    MANTLE_CAP_ACTOR_EVENT_HOOK     = 25,
    MANTLE_CAP_LEVEL_EVENT_HOOK     = 26,
    MANTLE_CAP_MOB_EFFECT_HOOK      = 27,
    MANTLE_CAP_BLOCK_ACTOR_DATA_HOOK = 28,
    MANTLE_CAP_MODAL_FORM_RESP_HOOK  = 29,
    // Community Ecosystem & Runtime Feature Capabilities
    MANTLE_CAP_NATIVE_SCOREBOARD     = 30,
    MANTLE_CAP_BRIDGE_INSPECTOR      = 31,
    MANTLE_CAP_SQLITE                = 32,
    MANTLE_CAP_MYSQL                 = 33,
    MANTLE_CAP_TLS_OPENSSL           = 34,
    MANTLE_CAP_WEBSOCKET             = 35,
    MANTLE_CAP_HOT_RELOAD            = 36,
    MANTLE_CAP_HTTP_SERVER           = 37,
    MANTLE_CAP_PACKS                 = 38,
    // Native World Generation & Structure Engine Capabilities (Domain #25)
    MANTLE_CAP_WORLDGEN_TERRAIN      = 39,
    MANTLE_CAP_WORLDGEN_BIOMES       = 40,
    MANTLE_CAP_WORLDGEN_STRUCTURES   = 41,
    MANTLE_CAP_NATIVE_BLOCK_WRITE    = 42,
    //
    MANTLE_CAP_NATIVE_PLAYER_ENV     = 43,
    MANTLE_CAP_NATIVE_CONTAINER_WRITE = 44,
    MANTLE_CAP_NATIVE_ENTITY_ACCESS  = 45,
    MANTLE_CAP_NATIVE_RECIPES        = 46,
    MANTLE_CAP_NATIVE_MAPS           = 47,
    MANTLE_CAP_NATIVE_NBT_IO         = 48,
    MANTLE_CAP_CUSTOM_DIMENSIONS     = 49,
    MANTLE_CAP_PROFILER              = 50,
    //: Pure C++ Cryptography & Encoding Domain (#27)
    MANTLE_CAP_CRYPTO                = 51
} MantleCapability;

typedef enum MantleFormCloseReason {
    MANTLE_FORM_CLOSE_NONE         = 0,
    MANTLE_FORM_CLOSE_USER_CLOSED  = 1,
    MANTLE_FORM_CLOSE_USER_BUSY    = 2,
    MANTLE_FORM_CLOSE_DISCONNECTED = 3
} MantleFormCloseReason;

typedef enum MantlePluginLifecycleStatus {
    MANTLE_PLUGIN_STATUS_LOADED   = 0,
    MANTLE_PLUGIN_STATUS_ENABLED  = 1,
    MANTLE_PLUGIN_STATUS_DISABLED = 2,
    MANTLE_PLUGIN_STATUS_FAILED   = 3
} MantlePluginLifecycleStatus;

typedef enum MantleInputMode {
    MANTLE_INPUT_MODE_UNKNOWN           = 0,
    MANTLE_INPUT_MODE_KEYBOARD_MOUSE    = 1,
    MANTLE_INPUT_MODE_TOUCH             = 2,
    MANTLE_INPUT_MODE_GAMEPAD           = 3,
    MANTLE_INPUT_MODE_MOTION_CONTROLLER = 4
} MantleInputMode;

typedef enum MantleHudElementBit {
    MANTLE_HUD_PAPER_DOLL     = (1u << 0),
    MANTLE_HUD_ARMOR          = (1u << 1),
    MANTLE_HUD_TOOLTIPS       = (1u << 2),
    MANTLE_HUD_TOUCH_CONTROLS = (1u << 3),
    MANTLE_HUD_CROSSHAIR      = (1u << 4),
    MANTLE_HUD_HOTBAR         = (1u << 5),
    MANTLE_HUD_HEALTH         = (1u << 6),
    MANTLE_HUD_PROGRESS_BAR   = (1u << 7),
    MANTLE_HUD_HUNGER         = (1u << 8),
    MANTLE_HUD_AIR_BUBBLES    = (1u << 9),
    MANTLE_HUD_HORSE_HEALTH   = (1u << 10),
    MANTLE_HUD_STATUS_EFFECTS = (1u << 11),
    MANTLE_HUD_ITEM_TEXT      = (1u << 12)
} MantleHudElementBit;

typedef enum MantleTeleportCause {
    MANTLE_TP_UNKNOWN      = 0,
    MANTLE_TP_PLUGIN       = 1,
    MANTLE_TP_COMMAND      = 2,
    MANTLE_TP_ENDER_PEARL  = 3,
    MANTLE_TP_NETHER_PORTAL = 4,
    MANTLE_TP_END_PORTAL   = 5,
    MANTLE_TP_CHORUS_FRUIT = 6
} MantleTeleportCause;

typedef enum MantleItemFrameAction {
    MANTLE_FRAME_PLACE  = 0,
    MANTLE_FRAME_REMOVE = 1,
    MANTLE_FRAME_ROTATE = 2
} MantleItemFrameAction;

typedef struct MantlePluginInfo {
    const char*        name;
    const char*        version;
    const char*        author;
    const char*        description;
    const char* const* depend;
    size_t             dependCount;
    const char* const* softDepend;
    size_t             softDependCount;
    //
    uint32_t           apiVersion;
    const char*        minMantleVersion;
    const char* const* loadBefore;
    size_t             loadBeforeCount;
    const char* const* provides;
    size_t             providesCount;
    const char*        license;
    const char*        website;
    bool               reloadable;
} MantlePluginInfo;

typedef struct MantleLoadedPluginInfo {
    char                        name[64];
    char                        version[32];
    char                        author[64];
    char                        filename[128];
    char                        sha256[65];
    bool                        enabled;
    //
    MantlePluginLifecycleStatus status;
    uint32_t                    apiVersion;
    char                        lastError[256];
} MantleLoadedPluginInfo;

typedef struct MantleStatsSnapshot {
    double     currentMspt;
    double     averageMspt;
    double     tps;
    double     ramRssMb;
    uint64_t   totalTicks;
    uint64_t   aiCallsTotal;
    uint64_t   aiCallsSkipped;
    uint64_t   collisionsSkipped;
    MantleZone zone;
    //
    double     packetsPerSec;
    double     bytesPerSec;
    uint32_t   activeEntities;
    uint32_t   loadedChunks;
    uint32_t   onlinePlayers;
    double     cpuUsagePercent;
} MantleStatsSnapshot;

typedef struct MantleCmdParam {
    const char*        name;
    MantleCmdParamType type;
    const char*        enumName;
    bool               optional;
} MantleCmdParam;

typedef struct MantleNativeCmdContext {
    const char*        senderName;
    const char*        senderXuid;
    bool               isConsole;
    const char*        rawCommand;
    const char* const* argv;
    size_t             argc;
    //
    const char*        dimension;
    double             x;
    double             y;
    double             z;
    float              yaw;
    float              pitch;
    int64_t            entityUniqueId;
    void               (*reply)(const struct MantleNativeCmdContext* ctx, const char* message);
    void               (*sendSuccess)(const struct MantleNativeCmdContext* ctx, const char* message);
    void               (*sendError)(const struct MantleNativeCmdContext* ctx, const char* message);
    const char*        parsedArgsJson; // opsional: argumen ter-parse bertipe
} MantleNativeCmdContext;

typedef struct MantlePermChild {
    const char* node;
    bool        value;
} MantlePermChild;

typedef struct MantlePermissionDef {
    const char*            node;
    const char*            description;
    MantlePermDefault      defaultVal;
    const MantlePermChild* children;
    size_t                 childCount;
} MantlePermissionDef;

typedef struct MantlePermissionProvider {
    const char* providerName;
    int32_t     priority;
    MantleTriState (*checkPermission)(const char* nameOrXuid, const char* xuid,
                                      const char* permission, void* userData);
    MantleTriState (*isOperator)(const char* nameOrXuid, const char* xuid, void* userData);
    void (*onPermissionRegistered)(const MantlePermissionDef* def, void* userData);
    void* userData;
} MantlePermissionProvider;

typedef struct MantlePlayerState {
    char           name[64];
    char           xuid[32];
    char           dimension[32];
    double         x;
    double         y;
    double         z;
    float          yaw;
    float          pitch;
    float          health;
    float          maxHealth;
    MantleGamemode gamemode;
    char           heldItemId[64];
    bool           online;
    int64_t        uniqueId;
    uint64_t       runtimeId;
    //
    char           uuid[40];
    char           displayName[128];
    bool           isOp;
    int32_t        selectedSlot;
    float          food;
    float          saturation;
    int32_t        xpLevel;
    float          xpProgress;
    int32_t        pingMs;
    int32_t        heldItemData;
    int32_t        heldItemCount;
} MantlePlayerState;

typedef struct MantlePlayerNetworkInfo {
    char            name[64];
    char            xuid[32];
    char            ipAddress[64];
    int32_t         deviceOS;
    int32_t         pingMs;
    int32_t         avgPingMs;
    bool            online;
    char            uuid[40];
    char            deviceId[64];
    //
    uint16_t        port;
    char            clientVersion[32];
    char            locale[16];
    MantleInputMode inputMode;
    int32_t         memoryTier;
    int32_t         uiProfile;
    char            playFabId[64];
    char            serverAddress[128];
} MantlePlayerNetworkInfo;

typedef struct MantlePlayerMovementFlags {
    bool onGround;
    bool sprinting;
    bool sneaking;
    bool gliding;
    bool swimming;
    bool flying;
    bool inWater;
    bool online;
} MantlePlayerMovementFlags;

typedef struct MantleItemEnchantment {
    const char* id;
    int32_t     level;
} MantleItemEnchantment;

typedef struct MantleItemStack {
    const char*                  itemId;
    int32_t                      count;
    int32_t                      data;
    const char*                  nameTag;
    const char* const*           loreLines;
    size_t                       loreCount;
    const MantleItemEnchantment* enchants;
    size_t                       enchantCount;
    int32_t                      durabilityDamage;
    bool                         keepOnDeath;
    const char*                  lockMode;
    const char*                  customTagJson; // opsional: JSON metadata kustom item
    const char*                  nbtBase64;     // opsional: raw NBT terenkode base64
} MantleItemStack;

#ifdef __cplusplus
}
#endif
