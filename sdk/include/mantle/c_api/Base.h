#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


// Baseline bersih MantleAPI v1 (Modular Native C ABI — 27 Domain Sub-Interfaces)
#define MANTLE_API_VERSION 1

// ============================================================================
// 1. Enums Dasar
// ============================================================================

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
    // Wave 3 Packet Vtable Hooks (P1 Native — auto-resolved passthrough)
    MANTLE_CAP_CHUNK_RADIUS_HOOK    = 19,
    MANTLE_CAP_AUTH_INPUT_HOOK      = 20,
    MANTLE_CAP_PLAYER_ACTION_HOOK   = 21,
    MANTLE_CAP_PLAYER_SKIN_HOOK     = 22,
    MANTLE_CAP_ABILITIES_HOOK       = 23,
    // Wave 4 Packet Vtable Hooks (auto-resolved passthrough, sig_cache.dat)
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

// ============================================================================
// 2. Metadata Plugin & Struct Data Umum
// ============================================================================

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

typedef struct MantleSlotItem {
    uint32_t structSize;
    int32_t  slot;
    char     itemId[64];
    int32_t  count;
    int32_t  data;
    char     nameTag[128];
    int32_t  durabilityDamage;
    bool     keepOnDeath;
    char     lockMode[32];
    size_t   loreCount;
    size_t   enchantCount;
    size_t   canPlaceOnCount;
    size_t   canDestroyCount;
    size_t   customTagLen;     // Panjang penuh customTagJson (bila > 511, gunakan getSlotItemCustomTagJson)
    size_t   nbtBase64Len;     // Panjang penuh nbtBase64 (bila > 1023, gunakan getSlotItemNbtBase64)
    char     customTagJson[512];
    char     nbtBase64[1024];
    bool     truncated;        // true jika customTagJson atau nbtBase64 terpotong dari buffer inline
    bool     empty;
} MantleSlotItem;

typedef struct MantleItemAdventureFlags {
    const char* const* canPlaceOn;
    size_t             canPlaceOnCount;
    const char* const* canDestroy;
    size_t             canDestroyCount;
} MantleItemAdventureFlags;

typedef struct MantleEffectInfo {
    char    effectId[64];
    int32_t durationTicks;
    int32_t amplifier;
} MantleEffectInfo;

typedef struct MantleBlockPos {
    int32_t x;
    int32_t y;
    int32_t z;
} MantleBlockPos;

typedef struct MantleBlockPlacement {
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* blockId;
    const char* statesJson;   // opsional NULL
    //
    const char* extraBlockId; // opsional: layer 1 / waterlogging
    const char* nbtBase64;    // opsional: block entity NBT base64
} MantleBlockPlacement;

typedef struct MantleAABB {
    double minX;
    double minY;
    double minZ;
    double maxX;
    double maxY;
    double maxZ;
} MantleAABB;

typedef struct MantleEntitySnapshot {
    int64_t           uniqueId;
    uint64_t          runtimeId;
    char              typeId[64];
    char              nameTag[128];
    char              dimension[32];
    double            x;
    double            y;
    double            z;
    float             health;
    float             maxHealth;
    //
    float             yaw;
    float             pitch;
    float             headYaw;
    double            vx;
    double            vy;
    double            vz;
    int64_t           ownerUniqueId;
    MantleSpawnReason spawnReason;
    int32_t           variant;
    int32_t           color;
    float             scale;
    float             hitboxWidth;
    float             hitboxHeight;
    bool              onGround;
    bool              isBaby;
} MantleEntitySnapshot;

typedef struct MantleActionFormButton {
    const char* text;
    const char* iconPath;
} MantleActionFormButton;

typedef enum MantleModalFieldType {
    MANTLE_MODAL_INPUT    = 0,
    MANTLE_MODAL_TOGGLE   = 1,
    MANTLE_MODAL_SLIDER   = 2,
    MANTLE_MODAL_DROPDOWN = 3,
    MANTLE_MODAL_HEADER   = 4,
    MANTLE_MODAL_LABEL    = 5,
    MANTLE_MODAL_DIVIDER  = 6
} MantleModalFieldType;

typedef struct MantleModalFormField {
    MantleModalFieldType type;
    const char*          label;
    const char*          placeholder;   // untuk INPUT
    const char*          defaultText;   // untuk INPUT
    bool                 defaultBool;   // untuk TOGGLE
    float                minVal;        // untuk SLIDER
    float                maxVal;        // untuk SLIDER
    float                stepVal;       // untuk SLIDER
    float                defaultFloat;  // untuk SLIDER
    const char* const*   options;       // untuk DROPDOWN
    size_t               optionCount;   // untuk DROPDOWN
    int32_t              defaultIndex;  // untuk DROPDOWN
} MantleModalFormField;

typedef struct MantleAntiXrayConfig {
    bool               enabled;
    int32_t            mode;
    const char* const* hiddenBlockIds;
    size_t             hiddenBlockCount;
} MantleAntiXrayConfig;

typedef struct MantleBlockRaycastHit {
    bool    hit;
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t face; // 0=down,1=up,2=north,3=south,4=west,5=east
    double  hitX;
    double  hitY;
    double  hitZ;
    double  distance;
    char    blockId[64];
} MantleBlockRaycastHit;

typedef struct MantleEntityRaycastHit {
    bool    hit;
    int64_t uniqueId;
    char    typeId[64];
    char    nameTag[128];
    double  hitX;
    double  hitY;
    double  hitZ;
    double  distance;
} MantleEntityRaycastHit;

typedef enum MantleChunkBlockLayout {
    MANTLE_CHUNK_LAYOUT_YZX = 0, // index = ((y - minY) * 16 + z) * 16 + x
    MANTLE_CHUNK_LAYOUT_XZY = 1  // index = (x * 16 + z) * height + (y - minY)
} MantleChunkBlockLayout;

typedef struct MantleChunkBlockEntity {
    uint32_t    structSize;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* id;
    const char* nbtJson; // NULL jika tidak tersedia
} MantleChunkBlockEntity;

typedef struct MantleChunkSnapshot {
    uint32_t                      structSize;
    char                          dimension[32];
    int32_t                       chunkX;
    int32_t                       chunkZ;
    int32_t                       minY;                    // mis. -64
    int32_t                       height;                  // mis. 384
    uint32_t                      layout;                  // MantleChunkBlockLayout
    uint32_t                      paletteCount;
    const char* const*            blockPalette;            // array string blockId ukuran paletteCount
    const char* const*            blockPaletteStatesJson;  // opsional: JSON states per entri palet (NULL jika kosong)
    const uint16_t*               blockIndices;            // indeks palette [16 * height * 16] sesuai field layout
    const uint16_t*               extraBlockIndices;       // opsional: layer 1 / waterlogging [16 * height * 16] (NULL jika tidak ada)
    bool                          isBiome3D;               // false = [16*16] (z*16+x), true = [16*height*16] sesuai layout
    uint32_t                      biomeIdsCount;           // jumlah elemen valid pada biomeIds
    uint32_t                      biomePaletteCount;       // jumlah entri valid pada biomePalette
    const char* const*            biomePalette;            // opsional: array string biomeId ukuran biomePaletteCount
    const uint16_t*               biomeIds;                // indeks biome berukuran biomeIdsCount
    const uint8_t*                skyLight;                // opsional: [16 * height * 16] nilai 0..15 (NULL jika tidak tersedia)
    const uint8_t*                blockLight;              // opsional: [16 * height * 16] nilai 0..15 (NULL jika tidak tersedia)
    const int16_t*                heightmap;               // opsional: [16 * 16] (z * 16 + x), tertinggi per kolom (NULL jika tidak tersedia)
    uint32_t                      blockEntityCount;
    const MantleChunkBlockEntity* blockEntities;           // opsional: array block entity ukuran blockEntityCount
    uint64_t                      capturedAtTick;
} MantleChunkSnapshot;

typedef struct MantleWorldBorder {
    double centerX;
    double centerZ;
    double size;            // diameter penuh (radius = size / 2), <= 0 = nonaktif
    double damageBuffer;    // jarak luar border sebelum mulai kena damage
    double damageAmount;    // damage per blok per detik di luar buffer
    double warningDistance; // jarak peringatan visual/partikel
    bool   enabled;
} MantleWorldBorder;

typedef struct MantleRecipeIngredient {
    char        key;           // untuk shaped recipe (mis. 'D', 'S'); abaikan di shapeless
    const char* itemId;        // mis. "minecraft:diamond"
    int32_t     data;          // -1 = any data
    int32_t     count;
    //
    const char* itemTag;       // opsional: item tag (mis. "minecraft:planks")
    const char* customTagJson; // opsional: JSON metadata kustom
    const char* nbtBase64;     // opsional: raw NBT base64
} MantleRecipeIngredient;

typedef struct MantleShapedRecipe {
    const char*                   recipeId;
    const char*                   pattern[3]; // hingga 3 baris (boleh NULL jika < 3)
    size_t                        patternRows;
    const MantleRecipeIngredient* ingredients;
    size_t                        ingredientCount;
    MantleItemStack               result;
    const char*                   tag; // default "crafting_table"
} MantleShapedRecipe;

typedef struct MantleShapelessRecipe {
    const char*                   recipeId;
    const MantleRecipeIngredient* ingredients;
    size_t                        ingredientCount;
    MantleItemStack               result;
    const char*                   tag; // default "crafting_table"
} MantleShapelessRecipe;

typedef struct MantleFurnaceRecipe {
    const char*     recipeId;
    const char*     inputItemId;
    int32_t         inputData;
    MantleItemStack result;
    const char*     tag;           // "furnace" | "blast_furnace" | "smoker" | "campfire"
    //
    float           xp;            // XP per item smelted (0 = default vanilla)
    int32_t         cookTimeTicks; // durasi masak dalam tick (0 = default vanilla)
} MantleFurnaceRecipe;

// ============================================================================
// 3. Struct Event Seragam
// ============================================================================

typedef struct MantleTickEvent {
    uint32_t    structSize;
    uint64_t tickCount;
    double   lastMspt;
} MantleTickEvent;

typedef struct MantlePlayerJoinEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int64_t     uniqueId;
    uint64_t    runtimeId;
    //
    const char* ipAddress;
    int32_t     deviceOS;
    bool        firstJoin;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* modifiedJoinMessage;
    bool        joinMessageModified;
} MantlePlayerJoinEvent;

typedef struct MantlePlayerQuitEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int64_t     uniqueId;
    //
    const char* quitReason; // "disconnect" | "timeout" | "kick"
    const char* dimension;
    double      x;
    double      y;
    double      z;
    uint64_t    runtimeId;
    const char* modifiedQuitMessage;
    bool        quitMessageModified;
} MantlePlayerQuitEvent;

typedef struct MantlePlayerRespawnEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int64_t     uniqueId;
    char        respawnDimension[32];
    double      respawnX;
    double      respawnY;
    double      respawnZ;
    uint8_t     locationModified;
} MantlePlayerRespawnEvent;

typedef struct MantlePlayerPreLoginEvent {
    uint32_t    structSize;
    const char*     playerName;
    const char*     xuid;
    const char*     ipAddress;
    int32_t         deviceOS;
    const char*     clientVersion;
    bool            cancelled;
    char            kickReason[256];
    const char*     uuid;
    const char*     deviceId;
    //
    int32_t         protocolVersion;
    const char*     serverAddress;
    bool            isAuthenticated;
    const char*     languageCode;
    MantleInputMode inputMode;
    int32_t         uiProfile;
    const char*     playFabId;
} MantlePlayerPreLoginEvent;

typedef struct MantleChatEvent {
    uint32_t    structSize;
    const char* senderName;
    const char* senderXuid;
    const char* message;
    const char* modifiedMessage;    // NULL jika tidak dimodifikasi; mutasi lewat setMessage()
    bool        messageModified;
    bool        cancelled;
    const char* const* recipients;  // daftar gamertag penerima jika recipientsModified == true (tanpa batas 64)
    size_t      recipientCount;
    bool        recipientsModified;
    void*       _internal;          // opaque host state untuk backing storage dinamis
    bool        (*setMessage)(struct MantleChatEvent* ev, const char* newMessage);
    bool        (*setRecipients)(struct MantleChatEvent* ev, const char* const* names, size_t count);
    bool        (*clearRecipients)(struct MantleChatEvent* ev);
} MantleChatEvent;

typedef struct MantlePlayerDeathEvent {
    uint32_t        structSize;
    const char*     playerName;
    const char*     xuid;
    int64_t         uniqueId;
    const char*     dimension;
    double          x;
    double          y;
    double          z;
    const char*     cause;
    const char*     killerName;
    uint8_t         keepInventory;
    uint8_t         keepXp;
    char            modifiedDeathMessage[256];
    uint8_t         deathMessageModified;
    MantleSlotItem* drops;
    size_t          dropCount;
    size_t          maxDrops;
    int32_t         droppedExp;
} MantlePlayerDeathEvent;

typedef struct MantlePlayerMoveEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      fromX;
    double      fromY;
    double      fromZ;
    double      toX;
    double      toY;
    double      toZ;
    bool        cancelled;
    int64_t     uniqueId;
    //
    float       fromYaw;
    float       fromPitch;
    float       toYaw;
    float       toPitch;
    bool        onGround;
} MantlePlayerMoveEvent;

typedef struct MantleDimensionChangeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* fromDimension;
    const char* toDimension;
    double      toX;
    double      toY;
    double      toZ;
    bool        cancelled;
    int64_t     uniqueId;
} MantleDimensionChangeEvent;

typedef struct MantleCommandPreprocessEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    bool        isConsole;
    const char* rawCommand;
    bool        cancelled;
} MantleCommandPreprocessEvent;

typedef struct MantleBlockEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* blockId;
    const char* itemId;
    bool        cancelled;
    //
    int32_t     face;          // -1 = unknown, 0..5 = Bedrock block face
    float       hitX;
    float       hitY;
    float       hitZ;
    const char* statesJson;    // NULL jika tidak tersedia
    int32_t     hand;          // 0 = mainhand, 1 = offhand
    int32_t     expToDrop;
    bool        dropItems;
    int64_t     playerUniqueId;
} MantleBlockEvent;

typedef struct MantlePistonMoveEvent {
    uint32_t              structSize;
    const char*           dimension;
    int32_t               pistonX;
    int32_t               pistonY;
    int32_t               pistonZ;
    int32_t               direction; // 0=down,1=up,2=north,3=south,4=west,5=east
    uint8_t               isExtending;
    uint8_t               isSticky;
    const MantleBlockPos* movedBlocks;
    size_t                movedBlockCount;
    bool                  cancelled;
} MantlePistonMoveEvent;

typedef struct MantleExplosionEvent {
    uint32_t        structSize;
    const char*     sourceTypeId;
    const char*     dimension;
    double          x;
    double          y;
    double          z;
    int32_t         impactedBlockCount;
    bool            cancelled;
    //
    float           radius;
    uint8_t         causesFire;
    uint8_t         breaksBlocks;
    int64_t         sourceEntityUniqueId;
    float           yield;
    MantleBlockPos* blocks;
    size_t          blockCount;
    size_t          maxBlocks;
} MantleExplosionEvent;

typedef struct MantleEntityInteractEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* targetTypeId;
    const char* targetName;
    const char* itemId;
    bool        cancelled;
    int64_t     targetUniqueId;
    uint64_t    targetRuntimeId;
} MantleEntityInteractEvent;

typedef enum MantleDamageCause {
    MANTLE_DAMAGE_UNKNOWN         = 0,
    MANTLE_DAMAGE_CONTACT         = 1,
    MANTLE_DAMAGE_ENTITY_ATTACK   = 2,
    MANTLE_DAMAGE_PROJECTILE      = 3,
    MANTLE_DAMAGE_SUFFOCATION     = 4,
    MANTLE_DAMAGE_FALL            = 5,
    MANTLE_DAMAGE_FIRE            = 6,
    MANTLE_DAMAGE_LAVA            = 7,
    MANTLE_DAMAGE_DROWNING        = 8,
    MANTLE_DAMAGE_EXPLOSION       = 9,
    MANTLE_DAMAGE_VOID            = 10,
    MANTLE_DAMAGE_MAGIC           = 11,
    MANTLE_DAMAGE_STARVATION      = 12,
    MANTLE_DAMAGE_LIGHTNING       = 13,
    MANTLE_DAMAGE_CUSTOM          = 99
} MantleDamageCause;

typedef struct MantleEntityDamageEvent {
    uint32_t    structSize;
    const char*       victimTypeId;
    const char*       victimName;
    const char*       victimXuid;
    const char*       attackerTypeId;
    const char*       attackerName;
    const char*       attackerXuid;
    const char*       dimension;
    double            x;
    double            y;
    double            z;
    float             damage; // dapat dimodifikasi oleh listener sebelum damage diterapkan
    const char*       cause;
    bool              cancelled;
    int64_t           victimUniqueId;
    uint64_t          victimRuntimeId;
    int64_t           attackerUniqueId;
    uint64_t          attackerRuntimeId;
    //
    float             finalDamage;
    MantleDamageCause damageCause;
    int64_t           projectileUniqueId;
    int32_t           sourceBlockX;
    int32_t           sourceBlockY;
    int32_t           sourceBlockZ;
    bool              isCritical;
    float             knockbackX;
    float             knockbackY;
    float             knockbackZ;
} MantleEntityDamageEvent;

typedef struct MantleEntityDeathEvent {
    uint32_t    structSize;
    int64_t     uniqueId;
    uint64_t    runtimeId;
    const char* entityTypeId;
    const char* entityName;
    const char* killerTypeId;
    const char* killerName;
    const char* killerXuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* cause;
} MantleEntityDeathEvent;

typedef struct MantleItemUseEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* itemId;
    bool        cancelled;
    //
    int32_t     hand;          // 0 = mainhand, 1 = offhand
    int32_t     slot;
    int32_t     itemData;
    const char* customTagJson;
    const char* nbtBase64;
} MantleItemUseEvent;

typedef struct MantleItemStackRequestEvent {
    uint32_t    structSize;
    const char*        playerName;
    const char*        xuid;
    int32_t            actionType;
    const char*        itemId;
    int32_t            count;
    int32_t            srcContainerId;
    int32_t            srcSlot;
    int32_t            dstContainerId;
    int32_t            dstSlot;
    bool               cancelled;
    //
    int32_t            requestId;
    int32_t            itemData;
    const char*        customTagJson;
    const char*        nbtBase64;
    const char* const* filterStrings;
    size_t             filterStringCount;
    uint32_t           batchIndex;
    uint32_t           batchCount;
} MantleItemStackRequestEvent;

typedef struct MantleItemTransferEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* itemId;
    int32_t     count;
    bool        cancelled;
    //
    int32_t     hand;
    int32_t     slot;
    int32_t     itemData;
    const char* customTagJson;
    const char* nbtBase64;
    int64_t     entityUniqueId;
} MantleItemTransferEvent;

typedef struct MantleContainerOpenEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* containerType;
    const char* targetId;
    bool        isEntityContainer;
    bool        cancelled;
} MantleContainerOpenEvent;

typedef struct MantleProjectileHitEvent {
    uint32_t    structSize;
    const char* projectileTypeId;
    const char* shooterName;
    const char* shooterXuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* hitBlockId;
    const char* hitEntityTypeId;
    const char* hitEntityName;
    int64_t     projectileUniqueId;
    int64_t     hitEntityUniqueId;
} MantleProjectileHitEvent;

typedef struct MantleProjectileLaunchEvent {
    uint32_t    structSize;
    int64_t     projectileUniqueId;
    const char* projectileTypeId;
    int64_t     shooterUniqueId;
    const char* shooterName;
    const char* shooterXuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    bool        cancelled;
} MantleProjectileLaunchEvent;

typedef struct MantleEntityEffectEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* entityTypeId;
    const char* playerName;
    const char* effectId;
    int32_t     durationTicks;
    int32_t     amplifier;
    bool        cancelled;
} MantleEntityEffectEvent;

typedef struct MantleLiquidFlowEvent {
    uint32_t    structSize;
    const char* dimension;
    int32_t     fromX, fromY, fromZ;
    int32_t     toX, toY, toZ;
    const char* liquidBlockId;
    bool        cancelled;
} MantleLiquidFlowEvent;

typedef struct MantleHopperTransferEvent {
    uint32_t    structSize;
    const char* dimension;
    int32_t     srcX, srcY, srcZ;
    int32_t     dstX, dstY, dstZ;
    const char* itemId;
    int32_t     count;
    bool        cancelled;
} MantleHopperTransferEvent;

typedef struct MantleEntityGriefEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* entityTypeId;
    const char* dimension;
    int32_t     x, y, z;
    const char* blockId;
    bool        cancelled;
} MantleEntityGriefEvent;

typedef struct MantleBlockChangeEvent {
    uint32_t    structSize;
    const char* dimension;
    int32_t     x, y, z;
    const char* oldBlockId;
    const char* newBlockId;
    int32_t     sourceX, sourceY, sourceZ;
    bool        cancelled;
} MantleBlockChangeEvent;

typedef struct MantleFarmlandTrampleEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* entityTypeId;
    const char* playerName;
    const char* dimension;
    int32_t     x, y, z;
    bool        cancelled;
} MantleFarmlandTrampleEvent;

typedef struct MantleSignChangeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x, y, z;
    bool        backSide;
    const char* oldText;
    const char* newText;
    char        modifiedText[512];
    bool        textModified;
    bool        cancelled;
} MantleSignChangeEvent;

typedef struct MantleHeldSlotChangeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int32_t     previousSlot;
    int32_t     newSlot;
    bool        cancelled;
} MantleHeldSlotChangeEvent;

typedef struct MantleGamemodeChangeEvent {
    uint32_t    structSize;
    const char*    playerName;
    const char*    xuid;
    MantleGamemode oldGamemode;
    MantleGamemode newGamemode;
    bool           cancelled;
} MantleGamemodeChangeEvent;

typedef struct MantleCraftEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* recipeId;
    const char* resultItemId;
    int32_t     resultCount;
    bool        cancelled;
} MantleCraftEvent;

typedef struct MantleAnvilUseEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* baseItemId;
    const char* materialItemId;
    const char* resultItemId;
    const char* renameText;
    int32_t     xpCost;
    bool        cancelled;
} MantleAnvilUseEvent;

typedef struct MantleChunkEvent {
    uint32_t    structSize;
    const char* dimension;
    int32_t     chunkX;
    int32_t     chunkZ;
    bool        newlyGenerated;
} MantleChunkEvent;

typedef struct MantleCustomEvent {
    uint32_t    structSize;
    const char* eventName;
    uint32_t    eventTypeId;
    const char* sourcePlugin;
    void*       payload;
    size_t      payloadSize;
    bool        cancelled;
} MantleCustomEvent;

typedef struct MantlePlayerArmorChangeEvent {
    uint32_t    structSize;
    const char*         playerName;
    const char*         xuid;
    MantleEquipmentSlot slot;
    const char*         oldItemId;
    const char*         newItemId;
    bool                cancelled;
} MantlePlayerArmorChangeEvent;

typedef struct MantlePlayerToggleEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    bool        newState;
    bool        cancelled;
} MantlePlayerToggleEvent;

typedef struct MantlePlayerAttackEntityEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int64_t     targetUniqueId;
    const char* targetTypeId;
    const char* targetName;
    const char* itemId;
    bool        cancelled;
} MantlePlayerAttackEntityEvent;

typedef struct MantlePlayerBucketEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x, y, z;
    const char* bucketItemId;
    const char* blockId;
    bool        cancelled;
} MantlePlayerBucketEvent;

typedef struct MantlePlayerPortalEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* fromDimension;
    const char* toDimension;
    double      x, y, z;
    bool        cancelled;
} MantlePlayerPortalEvent;

typedef struct MantleBlockRedstoneEvent {
    uint32_t    structSize;
    const char* dimension;
    int32_t     x, y, z;
    const char* blockId;
    int32_t     oldPower;
    int32_t     newPower;
} MantleBlockRedstoneEvent;

typedef struct MantleStructureGrowEvent {
    uint32_t    structSize;
    const char* dimension;
    int32_t     x, y, z;
    const char* species;
    const char* playerName; // NULL jika natural
    bool        cancelled;
} MantleStructureGrowEvent;

typedef struct MantleEntityTargetEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* entityTypeId;
    int64_t     targetUniqueId;
    const char* targetTypeId;
    const char* targetPlayerName;
    bool        cancelled;
} MantleEntityTargetEvent;

typedef struct MantlePlayerFishEvent {
    uint32_t    structSize;
    const char*     playerName;
    const char*     xuid;
    MantleFishState state;
    const char*     caughtItemId;
    int64_t         caughtEntityUniqueId;
    bool            cancelled;
} MantlePlayerFishEvent;

typedef struct MantlePlayerBedEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     bedX, bedY, bedZ;
    bool        cancelled;
} MantlePlayerBedEvent;

typedef struct MantleResourcePackStatusEvent {
    uint32_t    structSize;
    const char*              playerName;
    const char*              xuid;
    MantleResourcePackStatus status;
} MantleResourcePackStatusEvent;

typedef struct MantleEntityTeleportEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* entityTypeId;
    const char* fromDimension;
    double      fromX, fromY, fromZ;
    const char* toDimension;
    double      toX, toY, toZ;
    bool        cancelled;
} MantleEntityTeleportEvent;

typedef struct MantleEntityMountEvent {
    uint32_t    structSize;
    int64_t     riderUniqueId;
    const char* riderTypeId;
    const char* riderPlayerName;
    int64_t     vehicleUniqueId;
    const char* vehicleTypeId;
    uint8_t     isMounting;
    bool        cancelled;
} MantleEntityMountEvent;

typedef struct MantlePlayerTradeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int64_t     villagerUniqueId;
    const char* buyItemId;
    int32_t     buyCount;
    const char* sellItemId;
    int32_t     sellCount;
    bool        cancelled;
    //
    const char* buyItem2Id;
    int32_t     buyCount2;
    int32_t     xpReward;
    int32_t     uses;
    int32_t     maxUses;
} MantlePlayerTradeEvent;

typedef struct MantleVillagerReplenishEvent {
    uint32_t    structSize;
    int64_t villagerUniqueId;
    int32_t recipeIndex;
    bool    cancelled;
} MantleVillagerReplenishEvent;

typedef struct MantlePacketEvent {
    uint32_t    structSize;
    int32_t        packetId;
    const char*    playerName;
    const char*    xuid;
    const uint8_t* payload;
    size_t         payloadSize;
    bool           isOutgoing;
    bool           cancelled;
    //
    uint8_t*       mutablePayload;    // NULL jika read-only
    size_t         mutablePayloadCap; // kapasitas mutablePayload
    uint8_t        subClientId;
    const char*    ipAddress;         // NULL jika tidak tersedia
    bool           payloadModified;   // set true jika plugin mengubah mutablePayload
} MantlePacketEvent;

typedef struct MantleVirtualChestClickEvent {
    uint32_t    structSize;
    uint64_t       chestId;
    const char*    playerName;
    const char*    xuid;
    int32_t        slot;
    int32_t        actionType;
    MantleSlotItem clickedItem;
    bool           cancelled; // default true untuk menu GUI
} MantleVirtualChestClickEvent;

// --- & 1B Event Structs ---

typedef struct MantlePlayerKickEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* reason;
    char        modifiedReason[256];
    bool        reasonModified;
    bool        cancelled;
} MantlePlayerKickEvent;

typedef struct MantlePlayerChunkChangeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     fromChunkX;
    int32_t     fromChunkZ;
    int32_t     toChunkX;
    int32_t     toChunkZ;
    int64_t     uniqueId;
} MantlePlayerChunkChangeEvent;

typedef struct MantleInventoryClickEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int32_t     actionType;
    const char* itemId;
    int32_t     count;
    int32_t     srcContainerId;
    int32_t     srcSlot;
    int32_t     dstContainerId;
    int32_t     dstSlot;
    bool        isDrag;
    bool        cancelled;
} MantleInventoryClickEvent;

typedef struct MantleInventoryCreativeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* itemId;
    int32_t     count;
    int32_t     dstSlot;
    bool        cancelled;
} MantleInventoryCreativeEvent;

typedef struct MantlePlayerArmSwingEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int32_t     actionId;
    uint64_t    entityRuntimeId;
    bool        cancelled;
} MantlePlayerArmSwingEvent;

typedef struct MantlePlayerClientLoadedEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    uint64_t    runtimeId;
} MantlePlayerClientLoadedEvent;

typedef struct MantlePlayerCommandSendEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* commandName;
    bool        hidden; // set true untuk menyembunyikan command ini dari AvailableCommandsPacket
} MantlePlayerCommandSendEvent;

// --- Event Structs (Bridge @minecraft/server P0) ---

typedef struct MantleWeatherChangeEvent {
    uint32_t    structSize;
    const char* dimension;
    const char* oldWeather;
    const char* newWeather;
} MantleWeatherChangeEvent;

typedef struct MantleEntitySpawnEvent {
    uint32_t    structSize;
    int64_t     uniqueId;
    uint64_t    runtimeId;
    const char* typeId;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    uint8_t     isMob;
    uint8_t     isNatural;
    int32_t     spawnReason; // MantleSpawnReason
    bool        cancelled;
} MantleEntitySpawnEvent;

typedef struct MantleEntityRemoveEvent {
    uint32_t    structSize;
    int64_t     uniqueId;
    const char* typeId;
    const char* dimension;
} MantleEntityRemoveEvent;

// ============================================================================
// Structured Event Structs for Existing MantleCapability Hooks
// ============================================================================
typedef struct MantleChunkRadiusChangeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int32_t     requestedRadius;
    int32_t     currentRadius;
    bool        cancelled;
} MantleChunkRadiusChangeEvent;

typedef struct MantlePlayerAuthInputEvent {
    uint32_t        structSize;
    const char*     playerName;
    const char*     xuid;
    double          x;
    double          y;
    double          z;
    float           yaw;
    float           pitch;
    float           moveVecX;
    float           moveVecZ;
    uint64_t        inputFlags;
    MantleInputMode inputMode;
    uint64_t        tick;
    bool            cancelled;
} MantlePlayerAuthInputEvent;

typedef struct MantlePlayerActionEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int32_t     actionType;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    int32_t     face;
    bool        cancelled;
} MantlePlayerActionEvent;

typedef struct MantlePlayerSkinChangeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* skinId;
    bool        isPersona;
    bool        isTrusted;
    bool        cancelled;
} MantlePlayerSkinChangeEvent;

typedef struct MantlePlayerAbilitiesChangeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int64_t     targetUniqueId;
    uint32_t    abilityFlags;
    float       walkSpeed;
    float       flySpeed;
    bool        cancelled;
} MantlePlayerAbilitiesChangeEvent;

typedef struct MantleBlockActorDataEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* nbtBase64;
    bool        cancelled;
} MantleBlockActorDataEvent;

typedef void (*MantleChunkRadiusChangeCallback)(MantleChunkRadiusChangeEvent* ev, void* userData);
typedef void (*MantlePlayerAuthInputCallback)(MantlePlayerAuthInputEvent* ev, void* userData);
typedef void (*MantlePlayerActionCallback)(MantlePlayerActionEvent* ev, void* userData);
typedef void (*MantlePlayerSkinChangeCallback)(MantlePlayerSkinChangeEvent* ev, void* userData);
typedef void (*MantlePlayerAbilitiesChangeCallback)(MantlePlayerAbilitiesChangeEvent* ev, void* userData);
typedef void (*MantleBlockActorDataCallback)(MantleBlockActorDataEvent* ev, void* userData);

typedef struct MantleEntityKnockbackEvent {
    uint32_t    structSize;
    int64_t     victimUniqueId;
    const char* victimTypeId;
    const char* victimName;
    int64_t     attackerUniqueId;
    const char* attackerTypeId;
    float       dx;
    float       dy;
    float       dz;
    bool        cancelled;
} MantleEntityKnockbackEvent;

// --- Event Structs (Final 13 P0 Native Events) ---

typedef struct MantleLootGenerateEvent {
    uint32_t    structSize;
    const char*     lootTableId;
    const char*     dimension;
    double          x, y, z;
    MantleSlotItem* items;
    size_t          itemCount;
    size_t          maxItems;
    bool            cancelled;
} MantleLootGenerateEvent;

typedef struct MantlePlayerLoginEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* ipAddress;
    int64_t     uniqueId;
    uint64_t    runtimeId;
    bool        cancelled;
    char        kickReason[256];
} MantlePlayerLoginEvent;

typedef struct MantlePlayerTeleportEvent {
    uint32_t    structSize;
    const char*         playerName;
    const char*         xuid;
    const char*         fromDimension;
    double              fromX, fromY, fromZ;
    char                toDimension[32];
    double              toX, toY, toZ;
    float               toYaw, toPitch;
    MantleTeleportCause cause;
    bool                cancelled;
} MantlePlayerTeleportEvent;

typedef struct MantleEntityPlaceEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* entityTypeId;
    const char* dimension;
    double      x, y, z;
    bool        cancelled;
} MantleEntityPlaceEvent;

typedef struct MantleHangingEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* hangingTypeId; // "minecraft:painting" / "minecraft:item_frame"
    const char* dimension;
    int32_t     x, y, z;
    int32_t     face;
    bool        cancelled;
} MantleHangingEvent;

typedef struct MantleArmorStandManipulateEvent {
    uint32_t    structSize;
    const char*         playerName;
    const char*         xuid;
    int64_t             armorStandUniqueId;
    MantleEquipmentSlot slot;
    const char*         playerItemId;
    const char*         armorStandItemId;
    bool                cancelled;
} MantleArmorStandManipulateEvent;

typedef struct MantleEntityShootBowEvent {
    uint32_t    structSize;
    int64_t     shooterUniqueId;
    const char* shooterTypeId;
    const char* shooterName;
    const char* bowItemId;
    const char* projectileTypeId;
    float       force;
    bool        cancelled;
} MantleEntityShootBowEvent;

typedef struct MantleItemSpawnEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* itemId;
    int32_t     count;
    const char* dimension;
    double      x, y, z;
    bool        cancelled;
} MantleItemSpawnEvent;

typedef struct MantleSpawnerSpawnEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* entityTypeId;
    const char* dimension;
    int32_t     spawnerX, spawnerY, spawnerZ;
    double      spawnX, spawnY, spawnZ;
    bool        cancelled;
} MantleSpawnerSpawnEvent;

typedef struct MantleItemFrameChangeEvent {
    uint32_t    structSize;
    const char*           playerName;
    const char*           xuid;
    const char*           dimension;
    int32_t               x, y, z;
    const char*           itemId;
    MantleItemFrameAction action;
    bool                  cancelled;
} MantleItemFrameChangeEvent;

typedef struct MantleExplosionPrimeEvent {
    uint32_t    structSize;
    const char* sourceTypeId;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    float       radius;
    uint8_t     causesFire;
    bool        cancelled;
} MantleExplosionPrimeEvent;

typedef struct MantlePlayerChunkEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     chunkX;
    int32_t     chunkZ;
} MantlePlayerChunkEvent;

typedef struct MantleDeathDropsEvent {
    uint32_t    structSize;
    int64_t         entityUniqueId;
    const char*     entityTypeId;
    const char*     playerName; // NULL jika bukan player
    const char*     dimension;
    double          x, y, z;
    MantleSlotItem* drops;
    size_t          dropCount;
    size_t          maxDrops;
    int32_t         droppedExp;
} MantleDeathDropsEvent;

// ============================================================================
// 4. Typedef Callback
// ============================================================================

typedef void (*MantleTickCallback)(const MantleTickEvent* ev, void* userData);
typedef void (*MantleLifecycleCallback)(void* userData);
typedef void (*MantleMsptWarnCallback)(double mspt, MantleZone zone, void* userData);
typedef void (*MantleTaskCallback)(void* userData);
typedef void (*MantleDestroyUserDataFn)(void* userData);

typedef void (*MantleConsoleCommandHandler)(const char* args, void* userData);
typedef void (*MantleChatCommandHandler)(const char* playerName, const char* args, void* userData);
typedef void (*MantleNativeCommandHandler)(const MantleNativeCmdContext* cmdCtx, void* userData);

typedef void (*MantlePlayerJoinCallback)(const MantlePlayerJoinEvent* ev, void* userData);
typedef void (*MantlePlayerQuitCallback)(const MantlePlayerQuitEvent* ev, void* userData);
typedef void (*MantlePlayerRespawnCallback)(MantlePlayerRespawnEvent* ev, void* userData);
typedef void (*MantlePlayerPreLoginCallback)(MantlePlayerPreLoginEvent* ev, void* userData);
typedef void (*MantleChatCallback)(MantleChatEvent* ev, void* userData);
typedef void (*MantlePlayerDeathCallback)(MantlePlayerDeathEvent* ev, void* userData);
typedef void (*MantlePlayerMoveCallback)(MantlePlayerMoveEvent* ev, void* userData);
typedef void (*MantleDimensionChangeCallback)(MantleDimensionChangeEvent* ev, void* userData);
typedef void (*MantleCommandPreprocessCallback)(MantleCommandPreprocessEvent* ev, void* userData);
typedef void (*MantleBlockEventCallback)(MantleBlockEvent* ev, void* userData);
typedef void (*MantlePistonMoveCallback)(MantlePistonMoveEvent* ev, void* userData);
typedef void (*MantleExplosionCallback)(MantleExplosionEvent* ev, void* userData);
typedef void (*MantleEntityInteractCallback)(MantleEntityInteractEvent* ev, void* userData);
typedef void (*MantleEntityDamageCallback)(MantleEntityDamageEvent* ev, void* userData);
typedef void (*MantleEntityDeathCallback)(const MantleEntityDeathEvent* ev, void* userData);
typedef void (*MantleItemUseCallback)(MantleItemUseEvent* ev, void* userData);
typedef void (*MantleItemStackRequestCallback)(MantleItemStackRequestEvent* ev, void* userData);
typedef void (*MantleItemTransferCallback)(MantleItemTransferEvent* ev, void* userData);
typedef void (*MantleContainerOpenCallback)(MantleContainerOpenEvent* ev, void* userData);
typedef void (*MantleProjectileHitCallback)(const MantleProjectileHitEvent* ev, void* userData);
typedef void (*MantleProjectileLaunchCallback)(MantleProjectileLaunchEvent* ev, void* userData);
typedef void (*MantleEntityEffectCallback)(MantleEntityEffectEvent* ev, void* userData);
typedef void (*MantleLiquidFlowCallback)(MantleLiquidFlowEvent* ev, void* userData);
typedef void (*MantleHopperTransferCallback)(MantleHopperTransferEvent* ev, void* userData);
typedef void (*MantleEntityGriefCallback)(MantleEntityGriefEvent* ev, void* userData);
typedef void (*MantleBlockChangeCallback)(MantleBlockChangeEvent* ev, void* userData);
typedef void (*MantleFarmlandTrampleCallback)(MantleFarmlandTrampleEvent* ev, void* userData);
typedef void (*MantleSignChangeCallback)(MantleSignChangeEvent* ev, void* userData);
typedef void (*MantleHeldSlotChangeCallback)(MantleHeldSlotChangeEvent* ev, void* userData);
typedef void (*MantleGamemodeChangeCallback)(MantleGamemodeChangeEvent* ev, void* userData);
typedef void (*MantleCraftCallback)(MantleCraftEvent* ev, void* userData);
typedef void (*MantleAnvilUseCallback)(MantleAnvilUseEvent* ev, void* userData);
typedef void (*MantleChunkCallback)(const MantleChunkEvent* ev, void* userData);
typedef void (*MantleCustomEventCallback)(MantleCustomEvent* ev, void* userData);
typedef void (*MantlePlayerArmorChangeCallback)(MantlePlayerArmorChangeEvent* ev, void* userData);
typedef void (*MantlePlayerToggleCallback)(MantlePlayerToggleEvent* ev, void* userData);
typedef void (*MantlePlayerAttackEntityCallback)(MantlePlayerAttackEntityEvent* ev, void* userData);
typedef void (*MantlePlayerBucketCallback)(MantlePlayerBucketEvent* ev, void* userData);
typedef void (*MantlePlayerPortalCallback)(MantlePlayerPortalEvent* ev, void* userData);
typedef void (*MantleBlockRedstoneCallback)(const MantleBlockRedstoneEvent* ev, void* userData);
typedef void (*MantleStructureGrowCallback)(MantleStructureGrowEvent* ev, void* userData);
typedef void (*MantleEntityTargetCallback)(MantleEntityTargetEvent* ev, void* userData);
typedef void (*MantlePlayerFishCallback)(MantlePlayerFishEvent* ev, void* userData);
typedef void (*MantlePlayerBedCallback)(MantlePlayerBedEvent* ev, void* userData);
typedef void (*MantleResourcePackStatusCallback)(const MantleResourcePackStatusEvent* ev, void* userData);
typedef void (*MantleEntityTeleportCallback)(MantleEntityTeleportEvent* ev, void* userData);
typedef void (*MantleEntityMountCallback)(MantleEntityMountEvent* ev, void* userData);
typedef void (*MantlePlayerTradeCallback)(MantlePlayerTradeEvent* ev, void* userData);
typedef void (*MantleVillagerReplenishCallback)(MantleVillagerReplenishEvent* ev, void* userData);
typedef void (*MantlePacketCallback)(MantlePacketEvent* ev, void* userData);
typedef void (*MantleVirtualChestClickCallback)(MantleVirtualChestClickEvent* ev, void* userData);
typedef void (*MantleVirtualChestCloseCallback)(uint64_t chestId, const char* playerName, void* userData);

typedef void (*MantleBlockQueryCallback)(const char* dimension, int32_t x, int32_t y, int32_t z,
                                         const char* blockId, void* userData);
typedef void (*MantleFormResponseCallback)(const char* playerName, bool cancelled,
                                           MantleFormCloseReason closeReason,
                                           int32_t selection, const char* responseJson,
                                           void* userData);
typedef void (*MantleInventoryQueryCallback)(const char* playerName, const char* itemsJson, void* userData);
typedef void (*MantleEntitiesQueryCallback)(const char* entitiesJson, void* userData);
typedef void (*MantleScoreQueryCallback)(const char* objective, const char* target,
                                         bool found, int32_t score, void* userData);
typedef void (*MantlePluginMessageCallback)(const char* channel, const char* senderPlugin,
                                            const uint8_t* payload, size_t size, void* userData);
typedef void (*MantleStringVisitorCallback)(const char* value, void* userData);
typedef void (*MantlePlayerKickCallback)(MantlePlayerKickEvent* ev, void* userData);
typedef void (*MantlePlayerChunkChangeCallback)(const MantlePlayerChunkChangeEvent* ev, void* userData);
typedef void (*MantleInventoryClickCallback)(MantleInventoryClickEvent* ev, void* userData);
typedef void (*MantleInventoryCreativeCallback)(MantleInventoryCreativeEvent* ev, void* userData);
typedef void (*MantlePlayerArmSwingCallback)(MantlePlayerArmSwingEvent* ev, void* userData);
typedef void (*MantlePlayerClientLoadedCallback)(const MantlePlayerClientLoadedEvent* ev, void* userData);
typedef void (*MantlePlayerCommandSendCallback)(MantlePlayerCommandSendEvent* ev, void* userData);
typedef void (*MantleWeatherChangeCallback)(const MantleWeatherChangeEvent* ev, void* userData);
typedef void (*MantleEntitySpawnCallback)(MantleEntitySpawnEvent* ev, void* userData);
typedef void (*MantleEntityRemoveCallback)(const MantleEntityRemoveEvent* ev, void* userData);
typedef void (*MantleScoreEntryVisitorCallback)(const char* target, int32_t score, void* userData);
typedef void (*MantleEntityKnockbackCallback)(MantleEntityKnockbackEvent* ev, void* userData);
typedef void (*MantleLootGenerateCallback)(MantleLootGenerateEvent* ev, void* userData);
typedef void (*MantlePlayerLoginCallback)(MantlePlayerLoginEvent* ev, void* userData);
typedef void (*MantlePlayerTeleportCallback)(MantlePlayerTeleportEvent* ev, void* userData);
typedef void (*MantleEntityPlaceCallback)(MantleEntityPlaceEvent* ev, void* userData);
typedef void (*MantleHangingCallback)(MantleHangingEvent* ev, void* userData);
typedef void (*MantleArmorStandManipulateCallback)(MantleArmorStandManipulateEvent* ev, void* userData);
typedef void (*MantleEntityShootBowCallback)(MantleEntityShootBowEvent* ev, void* userData);
typedef void (*MantleItemSpawnCallback)(MantleItemSpawnEvent* ev, void* userData);
typedef void (*MantleSpawnerSpawnCallback)(MantleSpawnerSpawnEvent* ev, void* userData);
typedef void (*MantleItemFrameChangeCallback)(MantleItemFrameChangeEvent* ev, void* userData);
typedef void (*MantleExplosionPrimeCallback)(MantleExplosionPrimeEvent* ev, void* userData);
typedef void (*MantlePlayerChunkCallback)(const MantlePlayerChunkEvent* ev, void* userData);
typedef void (*MantleDeathDropsCallback)(MantleDeathDropsEvent* ev, void* userData);

// Final Core C++ Pure Event Structs & Callbacks (API-U66, U252, U371, U409, U410)
typedef struct MantlePluginStateChangeEvent {
    uint32_t    structSize;
    const char* pluginName;
    const char* state; // "enable" | "disable" | "reload"
} MantlePluginStateChangeEvent;

typedef struct MantlePlayerPostRespawnEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
} MantlePlayerPostRespawnEvent;

typedef struct MantleServerCommandEvent {
    uint32_t    structSize;
    const char* command;
    char        modifiedCommand[512];
    bool        commandModified;
    bool        cancelled;
} MantleServerCommandEvent;

typedef struct MantleServerLoadEvent {
    uint32_t    structSize;
    const char* loadType; // "STARTUP" | "RELOAD"
} MantleServerLoadEvent;

typedef struct MantlePlayerLevelChangeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int32_t     oldLevel;
    int32_t     newLevel;
} MantlePlayerLevelChangeEvent;

typedef void (*MantlePluginStateChangeCallback)(const MantlePluginStateChangeEvent* ev, void* userData);
typedef void (*MantlePlayerPostRespawnCallback)(const MantlePlayerPostRespawnEvent* ev, void* userData);
typedef void (*MantleServerCommandCallback)(MantleServerCommandEvent* ev, void* userData);
typedef void (*MantleServerLoadCallback)(const MantleServerLoadEvent* ev, void* userData);
typedef void (*MantlePlayerLevelChangeCallback)(const MantlePlayerLevelChangeEvent* ev, void* userData);
typedef void (*MantleDynamicTabCompleteCallback)(const char* cmdName, const char* senderName,
                                                 const char* args, MantleStringVisitorCallback outCb,
                                                 void* outUserData, void* userData);

typedef struct MantleServerListPingEvent {
    uint32_t structSize;
    char     motd[256];
    int32_t  onlineCount;
    int32_t  maxPlayers;
    uint8_t  modified;
} MantleServerListPingEvent;

typedef void (*MantleServerListPingCallback)(MantleServerListPingEvent* ev, void* userData);

// ============================================================================
// Strongly-Typed Domain Event Structs (ABI-Safe, structSize-prefixed)
// ============================================================================

// Domain 1: Block & World
typedef struct MantleBlockStateChangeEvent {
    uint32_t    structSize;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* blockId;
    const char* newBlockId;
    int64_t     actorUniqueId;
    const char* actorName;
    int32_t     direction;
    int32_t     stateLevel;
    bool        cancelled;
} MantleBlockStateChangeEvent;

typedef struct MantleFurnaceEvent {
    uint32_t    structSize;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* sourceItemId;
    const char* resultItemId;
    const char* fuelItemId;
    int32_t     burnTimeTicks;
    int32_t     cookTimeTicks;
    int32_t     extractedCount;
    int32_t     expAwarded;
    int64_t     actorUniqueId;
    bool        cancelled;
} MantleFurnaceEvent;

typedef struct MantlePortalEvent {
    uint32_t    structSize;
    const char* dimension;
    const char* targetDimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    int64_t     entityUniqueId;
    const char* actorName;
    int32_t     portalType;
    bool        cancelled;
} MantlePortalEvent;

typedef struct MantleBlockBreakDropsEvent {
    uint32_t    structSize;
    int64_t     playerUniqueId;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* blockId;
    const char* toolItemId;
    int32_t     expToDrop;
    uint8_t     dropItems;
} MantleBlockBreakDropsEvent;

// Domain 2: Player Action & Lifecycle
typedef struct MantlePlayerEntityActionEvent {
    uint32_t    structSize;
    int64_t     playerUniqueId;
    const char* playerName;
    const char* xuid;
    int64_t     targetEntityId;
    const char* targetEntityType;
    const char* dimension;
    double      hitX;
    double      hitY;
    double      hitZ;
    const char* itemId;
    int32_t     hand;
    bool        cancelled;
} MantlePlayerEntityActionEvent;

typedef struct MantlePlayerItemActionEvent {
    uint32_t    structSize;
    int64_t     playerUniqueId;
    const char* playerName;
    const char* xuid;
    const char* itemId;
    const char* offhandItemId;
    int32_t     slot;
    int32_t     oldSlot;
    int32_t     newSlot;
    int32_t     durabilityDelta;
    int32_t     repairAmount;
    int32_t     useDurationTicks;
    bool        cancelled;
} MantlePlayerItemActionEvent;

typedef struct MantlePlayerBlockActionEvent {
    uint32_t    structSize;
    int64_t     playerUniqueId;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* blockId;
    const char* itemId;
    int32_t     pageNumber;
    const char* bookTitle;
    uint8_t     isSigning;
    bool        cancelled;
} MantlePlayerBlockActionEvent;

typedef struct MantlePlayerStateEvent {
    uint32_t    structSize;
    int64_t     playerUniqueId;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    float       yaw;
    float       pitch;
    float       velX;
    float       velY;
    float       velZ;
    int32_t     oldValue;
    int32_t     newValue;
    int32_t     expDelta;
    int32_t     foodLevel;
    float       saturation;
    int32_t     inputMode;
    uint32_t    buttonFlags;
    const char* emoteId;
    const char* locale;
    const char* statisticId;
    bool        cancelled;
} MantlePlayerStateEvent;

typedef struct MantleChatDecorateEvent {
    uint32_t    structSize;
    int64_t     playerUniqueId;
    const char* playerName;
    const char* xuid;
    const char* rawMessage;
    const char* formattedMessage;
    bool        cancelled;
} MantleChatDecorateEvent;

typedef struct MantleInventoryCloseEvent {
    uint32_t    structSize;
    int64_t     playerUniqueId;
    const char* playerName;
    const char* xuid;
    const char* containerType;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
} MantleInventoryCloseEvent;

// Domain 3: Inventory, Crafting & Trading
typedef struct MantleCraftingStationEvent {
    uint32_t    structSize;
    int64_t     playerUniqueId;
    const char* playerName;
    const char* xuid;
    const char* stationType;
    const char* recipeId;
    const char* inputItemId;
    const char* secondaryItemId;
    const char* outputItemId;
    int32_t     outputCount;
    int32_t     xpCost;
    const char* patternId;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    bool        cancelled;
} MantleCraftingStationEvent;

typedef struct MantleEntityTradeEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* entityType;
    int64_t     actorUniqueId;
    const char* inputItemId;
    const char* outputItemId;
    int32_t     outputCount;
    int32_t     careerId;
    int32_t     professionId;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    bool        cancelled;
} MantleEntityTradeEvent;

// Domain 4: Entity, Mob & Combat
typedef struct MantleEntityLifecycleActionEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* entityType;
    int64_t     targetEntityId;
    const char* ownerName;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    int32_t     splitCount;
    int32_t     woolColor;
    uint8_t     isSleeping;
    int32_t     dragonPhase;
    int32_t     angerLevel;
    int32_t     airTicks;
    int32_t     poseId;
    bool        cancelled;
} MantleEntityLifecycleActionEvent;

typedef struct MantleItemEntityEvent {
    uint32_t    structSize;
    int64_t     itemEntityId;
    int64_t     targetEntityId;
    const char* itemId;
    int32_t     itemCount;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    bool        cancelled;
} MantleItemEntityEvent;

typedef struct MantleEntityBlockInteractionEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* entityType;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* blockId;
    const char* newBlockId;
    bool        cancelled;
} MantleEntityBlockInteractionEvent;

typedef struct MantleEntityCombatEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* entityType;
    int64_t     sourceEntityId;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* blockId;
    float       damageAmount;
    float       oldHealth;
    float       newHealth;
    int32_t     burnDurationTicks;
    uint8_t     isDeflected;
    bool        cancelled;
} MantleEntityCombatEvent;

typedef struct MantleEntityEffectStateEvent {
    uint32_t    structSize;
    int64_t     entityUniqueId;
    const char* entityType;
    int32_t     effectId;
    int32_t     durationTicks;
    int32_t     amplifier;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    float       radius;
    int32_t     expAmount;
    bool        cancelled;
} MantleEntityEffectStateEvent;

// Domain 5: Redstone & Piston
typedef struct MantleRedstoneMechanismEvent {
    uint32_t    structSize;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* blockId;
    const char* itemId;
    int32_t     direction;
    int32_t     signalStrength;
    uint8_t     isActivated;
    int64_t     actorUniqueId;
    int64_t     targetEntityId;
    bool        cancelled;
} MantleRedstoneMechanismEvent;

// Domain 6: Explosion & Environment
typedef struct MantleEnvironmentEvent {
    uint32_t    structSize;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    int64_t     entityUniqueId;
    uint8_t     isThundering;
    int32_t     thunderDurationTicks;
    int32_t     raidWave;
    int32_t     raidStatus;
    bool        cancelled;
} MantleEnvironmentEvent;

// Domain 7: Vehicle & Mount
typedef struct MantleVehicleEvent {
    uint32_t    structSize;
    int64_t     vehicleUniqueId;
    const char* vehicleType;
    int64_t     attackerUniqueId;
    const char* dimension;
    double      fromX;
    double      fromY;
    double      fromZ;
    double      toX;
    double      toY;
    double      toZ;
    float       damage;
    bool        cancelled;
} MantleVehicleEvent;

// Domain 8: Server & Chunk Lifecycle
typedef struct MantleWorldLifecycleEvent {
    uint32_t    structSize;
    const char* worldName;
    const char* dimension;
    int32_t     chunkX;
    int32_t     chunkZ;
    uint64_t    tickCount;
} MantleWorldLifecycleEvent;

typedef void (*MantleBlockStateChangeCallback)(MantleBlockStateChangeEvent* ev, void* userData);
typedef void (*MantleFurnaceCallback)(MantleFurnaceEvent* ev, void* userData);
typedef void (*MantlePortalCallback)(MantlePortalEvent* ev, void* userData);
typedef void (*MantleBlockBreakDropsCallback)(MantleBlockBreakDropsEvent* ev, void* userData);
typedef void (*MantlePlayerEntityActionCallback)(MantlePlayerEntityActionEvent* ev, void* userData);
typedef void (*MantlePlayerItemActionCallback)(MantlePlayerItemActionEvent* ev, void* userData);
typedef void (*MantlePlayerBlockActionCallback)(MantlePlayerBlockActionEvent* ev, void* userData);
typedef void (*MantlePlayerStateCallback)(MantlePlayerStateEvent* ev, void* userData);
typedef void (*MantleChatDecorateCallback)(MantleChatDecorateEvent* ev, void* userData);
typedef void (*MantleInventoryCloseCallback)(MantleInventoryCloseEvent* ev, void* userData);
typedef void (*MantleCraftingStationCallback)(MantleCraftingStationEvent* ev, void* userData);
typedef void (*MantleEntityTradeCallback)(MantleEntityTradeEvent* ev, void* userData);
typedef void (*MantleEntityLifecycleActionCallback)(MantleEntityLifecycleActionEvent* ev, void* userData);
typedef void (*MantleItemEntityCallback)(MantleItemEntityEvent* ev, void* userData);
typedef void (*MantleEntityBlockInteractionCallback)(MantleEntityBlockInteractionEvent* ev, void* userData);
typedef void (*MantleEntityCombatCallback)(MantleEntityCombatEvent* ev, void* userData);
typedef void (*MantleEntityEffectStateCallback)(MantleEntityEffectStateEvent* ev, void* userData);
typedef void (*MantleRedstoneMechanismCallback)(MantleRedstoneMechanismEvent* ev, void* userData);
typedef void (*MantleEnvironmentCallback)(MantleEnvironmentEvent* ev, void* userData);
typedef void (*MantleVehicleCallback)(MantleVehicleEvent* ev, void* userData);
typedef void (*MantleWorldLifecycleCallback)(MantleWorldLifecycleEvent* ev, void* userData);

typedef struct MantleHttpResponse {
    uint64_t    requestId;
    int32_t     statusCode;
    const char* headersJson;
    const char* body;
    size_t      bodySize;
    const char* error;
    bool        ok;
} MantleHttpResponse;

typedef void (*MantleHttpResponseCallback)(const MantleHttpResponse* resp, void* userData);

typedef struct MantleDbExecResult {
    bool        ok;
    int64_t     rowsAffected;
    int64_t     lastInsertId;
    const char* error;
} MantleDbExecResult;

typedef struct MantleDbQueryResult {
    bool        ok;
    const char* rowsJson;
    size_t      rowCount;
    const char* error;
} MantleDbQueryResult;

typedef void (*MantleDbExecCallback)(const MantleDbExecResult* res, void* userData);
typedef void (*MantleDbQueryCallback)(const MantleDbQueryResult* res, void* userData);

typedef enum MantleDbParamType {
    MANTLE_DB_PARAM_NULL   = 0,
    MANTLE_DB_PARAM_INT64  = 1,
    MANTLE_DB_PARAM_DOUBLE = 2,
    MANTLE_DB_PARAM_TEXT   = 3,
    MANTLE_DB_PARAM_BLOB   = 4
} MantleDbParamType;

typedef struct MantleDbParam {
    MantleDbParamType type;
    int64_t           intVal;
    double            doubleVal;
    const char*       textVal;
    const uint8_t*    blobVal;
    size_t            blobSize;
} MantleDbParam;

typedef struct MantleDbStatement {
    const char*          sql;
    const MantleDbParam* params;
    size_t               paramCount;
} MantleDbStatement;

typedef struct MantleMysqlConfig {
    const char* host;
    uint16_t    port;                // default 3306 jika 0
    const char* user;
    const char* password;
    const char* database;
    uint32_t    poolSize;            // default 4, max 16
    uint32_t    timeoutSec;          // default 5
    //
    bool        useTls;
    const char* caCertPath;          // NULL jika sistem CA default
    bool        verifyCert;
    const char* charset;             // NULL = default "utf8mb4"
    uint32_t    connectTimeoutSec;   // 0 = pakai timeoutSec
    uint32_t    readTimeoutSec;      // 0 = pakai timeoutSec
    bool        deliverOnMainThread;
} MantleMysqlConfig;

// ============================================================================
// 5. 27 Modular Domain Sub-Interfaces
// ============================================================================

// @stability stable @backend pure

#ifdef __cplusplus
}
#endif
