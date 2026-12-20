#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Baseline bersih MantleAPI v1 (Modular Native C ABI — 21 Domain Sub-Interfaces)
#define MANTLE_API_VERSION 1

// ============================================================================
// 1. Enums Dasar
// ============================================================================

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
    MANTLE_CMD_PARAM_RAW_TEXT        = 9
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
    MANTLE_INV_OFFHAND    = 3,
    MANTLE_INV_ENDERCHEST = 4
} MantleInventorySlotType;

typedef enum MantleEquipmentSlot {
    MANTLE_EQUIP_MAINHAND = 0,
    MANTLE_EQUIP_OFFHAND  = 1,
    MANTLE_EQUIP_HEAD     = 2,
    MANTLE_EQUIP_CHEST    = 3,
    MANTLE_EQUIP_LEGS     = 4,
    MANTLE_EQUIP_FEET     = 5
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
    MANTLE_SPAWN_STRUCTURE = 8,
    MANTLE_SPAWN_LIGHTNING = 9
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
    // Community Ecosystem & Runtime Feature Capabilities (Append-Only)
    MANTLE_CAP_NATIVE_SCOREBOARD     = 30,
    MANTLE_CAP_BRIDGE_INSPECTOR      = 31,
    MANTLE_CAP_SQLITE                = 32,
    MANTLE_CAP_MYSQL                 = 33,
    MANTLE_CAP_TLS_OPENSSL           = 34,
    MANTLE_CAP_WEBSOCKET             = 35,
    MANTLE_CAP_HOT_RELOAD            = 36,
    MANTLE_CAP_HTTP_SERVER           = 37,
    MANTLE_CAP_PACKS                 = 38
} MantleCapability;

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
} MantlePluginInfo;

typedef struct MantleLoadedPluginInfo {
    char name[64];
    char version[32];
    char author[64];
    char filename[128];
    char sha256[65];
    bool enabled;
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
} MantlePlayerState;

typedef struct MantlePlayerNetworkInfo {
    char    name[64];
    char    xuid[32];
    char    ipAddress[64];
    int32_t deviceOS;
    int32_t pingMs;
    int32_t avgPingMs;
    bool    online;
    char    uuid[40];
    char    deviceId[64];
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
    int32_t slot;
    char    itemId[64];
    int32_t count;
    int32_t data;
    char    nameTag[128];
    int32_t durabilityDamage;
    char    customTagJson[512];
    char    nbtBase64[1024];
    bool    empty;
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
    const char* statesJson; // opsional NULL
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
    int64_t  uniqueId;
    uint64_t runtimeId;
    char     typeId[64];
    char     nameTag[128];
    char     dimension[32];
    double   x;
    double   y;
    double   z;
    float    health;
    float    maxHealth;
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

typedef struct MantleChunkSnapshot {
    char            dimension[32];
    int32_t         chunkX;
    int32_t         chunkZ;
    int32_t         minY;         // mis. -64
    int32_t         height;       // mis. 384
    uint32_t        paletteCount;
    const char* const* blockPalette; // array string blockId ukuran paletteCount
    const uint16_t* blockIndices;    // indeks palette [16 * height * 16] (y-major atau x,z,y)
    const uint16_t* biomeIds;        // biome id [16 * 16] atau [16 * height * 16]
    uint64_t        capturedAtTick;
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
    char        key;    // untuk shaped recipe (mis. 'D', 'S'); abaikan di shapeless
    const char* itemId; // mis. "minecraft:diamond"
    int32_t     data;   // -1 = any data
    int32_t     count;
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
    const char*     tag; // "furnace" | "blast_furnace" | "smoker" | "campfire"
} MantleFurnaceRecipe;

// ============================================================================
// 3. Struct Event Seragam
// ============================================================================

typedef struct MantleTickEvent {
    uint64_t tickCount;
    double   lastMspt;
} MantleTickEvent;

typedef struct MantlePlayerJoinEvent {
    const char* playerName;
    const char* xuid;
    int64_t     uniqueId;
    uint64_t    runtimeId;
} MantlePlayerJoinEvent;

typedef struct MantlePlayerQuitEvent {
    const char* playerName;
    const char* xuid;
    int64_t     uniqueId;
} MantlePlayerQuitEvent;

typedef struct MantlePlayerRespawnEvent {
    const char* playerName;
    const char* xuid;
    int64_t     uniqueId;
} MantlePlayerRespawnEvent;

typedef struct MantlePlayerPreLoginEvent {
    const char* playerName;
    const char* xuid;
    const char* ipAddress;
    int32_t     deviceOS;
    const char* clientVersion;
    bool        cancelled;
    char        kickReason[256];
    const char* uuid;
    const char* deviceId;
} MantlePlayerPreLoginEvent;

typedef struct MantleChatEvent {
    const char* senderName;
    const char* senderXuid;
    const char* message;
    char        modifiedMessage[512];
    bool        messageModified;
    bool        cancelled;
    char        recipients[64][64]; // daftar gamertag penerima jika recipientsModified == true
    size_t      recipientCount;
    bool        recipientsModified;
} MantleChatEvent;

typedef struct MantlePlayerDeathEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* cause;
    const char* killerName;
    int64_t     uniqueId;
} MantlePlayerDeathEvent;

typedef struct MantlePlayerMoveEvent {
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
} MantlePlayerMoveEvent;

typedef struct MantleDimensionChangeEvent {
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
    const char* playerName;
    const char* xuid;
    bool        isConsole;
    const char* rawCommand;
    bool        cancelled;
} MantleCommandPreprocessEvent;

typedef struct MantleBlockEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* blockId;
    const char* itemId;
    bool        cancelled;
} MantleBlockEvent;

typedef struct MantlePistonMoveEvent {
    const char* dimension;
    int32_t     pistonX;
    int32_t     pistonY;
    int32_t     pistonZ;
    int32_t     attachedBlockCount;
    bool        isExpanding;
    bool        cancelled;
} MantlePistonMoveEvent;

typedef struct MantleExplosionEvent {
    const char* sourceTypeId;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    int32_t     impactedBlockCount;
    bool        cancelled;
} MantleExplosionEvent;

typedef struct MantleEntityInteractEvent {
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

typedef struct MantleEntityDamageEvent {
    const char* victimTypeId;
    const char* victimName;
    const char* victimXuid;
    const char* attackerTypeId;
    const char* attackerName;
    const char* attackerXuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    float       damage; // dapat dimodifikasi oleh listener sebelum damage diterapkan
    const char* cause;
    bool        cancelled;
    int64_t     victimUniqueId;
    uint64_t    victimRuntimeId;
    int64_t     attackerUniqueId;
    uint64_t    attackerRuntimeId;
} MantleEntityDamageEvent;

typedef struct MantleEntityDeathEvent {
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

typedef struct MantleMobSpawnEvent {
    const char*       entityTypeId;
    const char*       dimension;
    double            x;
    double            y;
    double            z;
    bool              isNatural;
    bool              cancelled;
    int64_t           uniqueId;
    uint64_t          runtimeId;
    MantleSpawnReason spawnReason;
} MantleMobSpawnEvent;

typedef struct MantleItemUseEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* itemId;
    bool        cancelled;
} MantleItemUseEvent;

typedef struct MantleItemStackRequestEvent {
    const char* playerName;
    const char* xuid;
    int32_t     actionType;
    const char* itemId;
    int32_t     count;
    int32_t     srcContainerId;
    int32_t     srcSlot;
    int32_t     dstContainerId;
    int32_t     dstSlot;
    bool        cancelled;
} MantleItemStackRequestEvent;

typedef struct MantleItemTransferEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* itemId;
    int32_t     count;
    bool        cancelled;
} MantleItemTransferEvent;

typedef struct MantleContainerOpenEvent {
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
    int64_t     entityUniqueId;
    const char* entityTypeId;
    const char* playerName;
    const char* effectId;
    int32_t     durationTicks;
    int32_t     amplifier;
    bool        cancelled;
} MantleEntityEffectEvent;

typedef struct MantleLiquidFlowEvent {
    const char* dimension;
    int32_t     fromX, fromY, fromZ;
    int32_t     toX, toY, toZ;
    const char* liquidBlockId;
    bool        cancelled;
} MantleLiquidFlowEvent;

typedef struct MantleHopperTransferEvent {
    const char* dimension;
    int32_t     srcX, srcY, srcZ;
    int32_t     dstX, dstY, dstZ;
    const char* itemId;
    int32_t     count;
    bool        cancelled;
} MantleHopperTransferEvent;

typedef struct MantleEntityGriefEvent {
    int64_t     entityUniqueId;
    const char* entityTypeId;
    const char* dimension;
    int32_t     x, y, z;
    const char* blockId;
    bool        cancelled;
} MantleEntityGriefEvent;

typedef struct MantleBlockChangeEvent {
    const char* dimension;
    int32_t     x, y, z;
    const char* oldBlockId;
    const char* newBlockId;
    int32_t     sourceX, sourceY, sourceZ;
    bool        cancelled;
} MantleBlockChangeEvent;

typedef struct MantleFarmlandTrampleEvent {
    int64_t     entityUniqueId;
    const char* entityTypeId;
    const char* playerName;
    const char* dimension;
    int32_t     x, y, z;
    bool        cancelled;
} MantleFarmlandTrampleEvent;

typedef struct MantleSignChangeEvent {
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
    const char* playerName;
    const char* xuid;
    int32_t     previousSlot;
    int32_t     newSlot;
    bool        cancelled;
} MantleHeldSlotChangeEvent;

typedef struct MantleGamemodeChangeEvent {
    const char*    playerName;
    const char*    xuid;
    MantleGamemode oldGamemode;
    MantleGamemode newGamemode;
    bool           cancelled;
} MantleGamemodeChangeEvent;

typedef struct MantleCraftEvent {
    const char* playerName;
    const char* xuid;
    const char* recipeId;
    const char* resultItemId;
    int32_t     resultCount;
    bool        cancelled;
} MantleCraftEvent;

typedef struct MantleAnvilUseEvent {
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
    const char* dimension;
    int32_t     chunkX;
    int32_t     chunkZ;
    bool        newlyGenerated;
} MantleChunkEvent;

typedef struct MantleCustomEvent {
    const char* eventName;
    uint32_t    eventTypeId;
    const char* sourcePlugin;
    void*       payload;
    size_t      payloadSize;
    bool        cancelled;
} MantleCustomEvent;

typedef struct MantlePlayerArmorChangeEvent {
    const char*         playerName;
    const char*         xuid;
    MantleEquipmentSlot slot;
    const char*         oldItemId;
    const char*         newItemId;
    bool                cancelled;
} MantlePlayerArmorChangeEvent;

typedef struct MantlePlayerToggleEvent {
    const char* playerName;
    const char* xuid;
    bool        newState;
    bool        cancelled;
} MantlePlayerToggleEvent;

typedef struct MantlePlayerAttackEntityEvent {
    const char* playerName;
    const char* xuid;
    int64_t     targetUniqueId;
    const char* targetTypeId;
    const char* targetName;
    const char* itemId;
    bool        cancelled;
} MantlePlayerAttackEntityEvent;

typedef struct MantlePlayerBucketEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x, y, z;
    const char* bucketItemId;
    const char* blockId;
    bool        cancelled;
} MantlePlayerBucketEvent;

typedef struct MantlePlayerPortalEvent {
    const char* playerName;
    const char* xuid;
    const char* fromDimension;
    const char* toDimension;
    double      x, y, z;
    bool        cancelled;
} MantlePlayerPortalEvent;

typedef struct MantleBlockRedstoneEvent {
    const char* dimension;
    int32_t     x, y, z;
    const char* blockId;
    int32_t     oldPower;
    int32_t     newPower;
} MantleBlockRedstoneEvent;

typedef struct MantleStructureGrowEvent {
    const char* dimension;
    int32_t     x, y, z;
    const char* species;
    const char* playerName; // NULL jika natural
    bool        cancelled;
} MantleStructureGrowEvent;

typedef struct MantleEntityTargetEvent {
    int64_t     entityUniqueId;
    const char* entityTypeId;
    int64_t     targetUniqueId;
    const char* targetTypeId;
    const char* targetPlayerName;
    bool        cancelled;
} MantleEntityTargetEvent;

typedef struct MantlePlayerFishEvent {
    const char*     playerName;
    const char*     xuid;
    MantleFishState state;
    const char*     caughtItemId;
    int64_t         caughtEntityUniqueId;
    bool            cancelled;
} MantlePlayerFishEvent;

typedef struct MantlePlayerBedEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     bedX, bedY, bedZ;
    bool        cancelled;
} MantlePlayerBedEvent;

typedef struct MantleResourcePackStatusEvent {
    const char*              playerName;
    const char*              xuid;
    MantleResourcePackStatus status;
} MantleResourcePackStatusEvent;

typedef struct MantleEntityTeleportEvent {
    int64_t     entityUniqueId;
    const char* entityTypeId;
    const char* fromDimension;
    double      fromX, fromY, fromZ;
    const char* toDimension;
    double      toX, toY, toZ;
    bool        cancelled;
} MantleEntityTeleportEvent;

typedef struct MantleEntityMountEvent {
    int64_t     riderUniqueId;
    const char* riderTypeId;
    const char* riderPlayerName;
    int64_t     vehicleUniqueId;
    const char* vehicleTypeId;
    bool        cancelled;
} MantleEntityMountEvent;

typedef struct MantlePlayerTradeEvent {
    const char* playerName;
    const char* xuid;
    int64_t     villagerUniqueId;
    const char* buyItemId;
    int32_t     buyCount;
    const char* sellItemId;
    int32_t     sellCount;
    bool        cancelled;
} MantlePlayerTradeEvent;

typedef struct MantleVillagerReplenishEvent {
    int64_t villagerUniqueId;
    int32_t recipeIndex;
    bool    cancelled;
} MantleVillagerReplenishEvent;

typedef struct MantlePacketEvent {
    int32_t        packetId;
    const char*    playerName;
    const char*    xuid;
    const uint8_t* payload;
    size_t         payloadSize;
    bool           isOutgoing;
    bool           cancelled;
} MantlePacketEvent;

typedef struct MantleVirtualChestClickEvent {
    uint64_t       chestId;
    const char*    playerName;
    const char*    xuid;
    int32_t        slot;
    int32_t        actionType;
    MantleSlotItem clickedItem;
    bool           cancelled; // default true untuk menu GUI
} MantleVirtualChestClickEvent;

// --- Batch 1A & 1B Event Structs (Append-Only MantleAPI v1) ---

typedef struct MantlePlayerKickEvent {
    const char* playerName;
    const char* xuid;
    const char* reason;
    char        modifiedReason[256];
    bool        reasonModified;
    bool        cancelled;
} MantlePlayerKickEvent;

typedef struct MantlePlayerChunkChangeEvent {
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
    const char* playerName;
    const char* xuid;
    const char* itemId;
    int32_t     count;
    int32_t     dstSlot;
    bool        cancelled;
} MantleInventoryCreativeEvent;

typedef struct MantlePlayerArmSwingEvent {
    const char* playerName;
    const char* xuid;
    int32_t     actionId;
    uint64_t    entityRuntimeId;
    bool        cancelled;
} MantlePlayerArmSwingEvent;

typedef struct MantlePlayerClientLoadedEvent {
    const char* playerName;
    const char* xuid;
    uint64_t    runtimeId;
} MantlePlayerClientLoadedEvent;

typedef struct MantlePlayerCommandSendEvent {
    const char* playerName;
    const char* xuid;
    const char* commandName;
    bool        hidden; // set true untuk menyembunyikan command ini dari AvailableCommandsPacket
} MantlePlayerCommandSendEvent;

// --- Batch 2 Event Structs (Bridge @minecraft/server P0) ---

typedef struct MantleWeatherChangeEvent {
    const char* dimension;
    const char* oldWeather;
    const char* newWeather;
} MantleWeatherChangeEvent;

typedef struct MantleEntitySpawnEvent {
    int64_t     uniqueId;
    const char* typeId;
    const char* dimension;
    double      x;
    double      y;
    double      z;
} MantleEntitySpawnEvent;

typedef struct MantleEntityRemoveEvent {
    int64_t     uniqueId;
    const char* typeId;
    const char* dimension;
} MantleEntityRemoveEvent;

typedef struct MantleExplosionBlocksEvent {
    const char*     sourceTypeId;
    const char*     dimension;
    double          x;
    double          y;
    double          z;
    MantleBlockPos* blocks;
    size_t          blockCount;
    bool            cancelled;
} MantleExplosionBlocksEvent;

// --- Batch 3A Event Structs (Hybrid P0 Mutable Death/Respawn & Knockback) ---

typedef struct MantlePlayerDeathMutableEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* cause;
    const char* killerName;
    bool        keepInventory;
    bool        keepXp;
    char        modifiedDeathMessage[256];
    bool        deathMessageModified;
} MantlePlayerDeathMutableEvent;

typedef struct MantlePlayerRespawnMutableEvent {
    const char* playerName;
    const char* xuid;
    char        respawnDimension[32];
    double      respawnX;
    double      respawnY;
    double      respawnZ;
    bool        locationModified;
} MantlePlayerRespawnMutableEvent;

typedef struct MantleEntityKnockbackEvent {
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

// --- Batch 3B Event Structs (Final 13 P0 Native Events) ---

typedef struct MantleLootGenerateEvent {
    const char*     lootTableId;
    const char*     dimension;
    double          x, y, z;
    MantleSlotItem* items;
    size_t          itemCount;
    size_t          maxItems;
    bool            cancelled;
} MantleLootGenerateEvent;

typedef struct MantlePlayerLoginEvent {
    const char* playerName;
    const char* xuid;
    const char* ipAddress;
    int64_t     uniqueId;
    uint64_t    runtimeId;
    bool        cancelled;
    char        kickReason[256];
} MantlePlayerLoginEvent;

typedef struct MantlePlayerTeleportEvent {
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
    const char* playerName;
    const char* xuid;
    const char* entityTypeId;
    const char* dimension;
    double      x, y, z;
    bool        cancelled;
} MantleEntityPlaceEvent;

typedef struct MantleHangingEvent {
    const char* playerName;
    const char* xuid;
    const char* hangingTypeId; // "minecraft:painting" / "minecraft:item_frame"
    const char* dimension;
    int32_t     x, y, z;
    int32_t     face;
    bool        cancelled;
} MantleHangingEvent;

typedef struct MantleArmorStandManipulateEvent {
    const char*         playerName;
    const char*         xuid;
    int64_t             armorStandUniqueId;
    MantleEquipmentSlot slot;
    const char*         playerItemId;
    const char*         armorStandItemId;
    bool                cancelled;
} MantleArmorStandManipulateEvent;

typedef struct MantleBlockPistonEvent {
    const char*           dimension;
    int32_t               pistonX, pistonY, pistonZ;
    int32_t               direction; // 0=down,1=up,2=north,3=south,4=west,5=east
    const MantleBlockPos* movedBlocks;
    size_t                movedBlockCount;
    bool                  isSticky;
    bool                  cancelled;
} MantleBlockPistonEvent;

typedef struct MantleEntityShootBowEvent {
    int64_t     shooterUniqueId;
    const char* shooterTypeId;
    const char* shooterName;
    const char* bowItemId;
    const char* projectileTypeId;
    float       force;
    bool        cancelled;
} MantleEntityShootBowEvent;

typedef struct MantleItemSpawnEvent {
    int64_t     entityUniqueId;
    const char* itemId;
    int32_t     count;
    const char* dimension;
    double      x, y, z;
    bool        cancelled;
} MantleItemSpawnEvent;

typedef struct MantleSpawnerSpawnEvent {
    int64_t     entityUniqueId;
    const char* entityTypeId;
    const char* dimension;
    int32_t     spawnerX, spawnerY, spawnerZ;
    double      spawnX, spawnY, spawnZ;
    bool        cancelled;
} MantleSpawnerSpawnEvent;

typedef struct MantleItemFrameChangeEvent {
    const char*           playerName;
    const char*           xuid;
    const char*           dimension;
    int32_t               x, y, z;
    const char*           itemId;
    MantleItemFrameAction action;
    bool                  cancelled;
} MantleItemFrameChangeEvent;

typedef struct MantleExplosionPrimeEvent {
    const char* sourceTypeId;
    const char* dimension;
    double      x, y, z;
    float       radius;
    bool        causesFire;
    bool        cancelled;
} MantleExplosionPrimeEvent;

typedef struct MantlePlayerChunkEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     chunkX;
    int32_t     chunkZ;
} MantlePlayerChunkEvent;

typedef struct MantleDeathDropsEvent {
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

typedef void (*MantleConsoleCommandHandler)(const char* args, void* userData);
typedef void (*MantleChatCommandHandler)(const char* playerName, const char* args, void* userData);
typedef void (*MantleNativeCommandHandler)(const MantleNativeCmdContext* cmdCtx, void* userData);

typedef void (*MantlePlayerJoinCallback)(const MantlePlayerJoinEvent* ev, void* userData);
typedef void (*MantlePlayerQuitCallback)(const MantlePlayerQuitEvent* ev, void* userData);
typedef void (*MantlePlayerRespawnCallback)(const MantlePlayerRespawnEvent* ev, void* userData);
typedef void (*MantlePlayerPreLoginCallback)(MantlePlayerPreLoginEvent* ev, void* userData);
typedef void (*MantleChatCallback)(MantleChatEvent* ev, void* userData);
typedef void (*MantlePlayerDeathCallback)(const MantlePlayerDeathEvent* ev, void* userData);
typedef void (*MantlePlayerMoveCallback)(MantlePlayerMoveEvent* ev, void* userData);
typedef void (*MantleDimensionChangeCallback)(MantleDimensionChangeEvent* ev, void* userData);
typedef void (*MantleCommandPreprocessCallback)(MantleCommandPreprocessEvent* ev, void* userData);
typedef void (*MantleBlockEventCallback)(MantleBlockEvent* ev, void* userData);
typedef void (*MantlePistonMoveCallback)(MantlePistonMoveEvent* ev, void* userData);
typedef void (*MantleExplosionCallback)(MantleExplosionEvent* ev, void* userData);
typedef void (*MantleEntityInteractCallback)(MantleEntityInteractEvent* ev, void* userData);
typedef void (*MantleEntityDamageCallback)(MantleEntityDamageEvent* ev, void* userData);
typedef void (*MantleEntityDeathCallback)(const MantleEntityDeathEvent* ev, void* userData);
typedef void (*MantleMobSpawnCallback)(MantleMobSpawnEvent* ev, void* userData);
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
typedef void (*MantleFormResponseCallback)(const char* playerName, bool cancelled, int32_t selection,
                                           const char* responseJson, void* userData);
typedef void (*MantleInventoryQueryCallback)(const char* playerName, const char* itemsJson, void* userData);
typedef void (*MantleEntitiesQueryCallback)(const char* entitiesJson, void* userData);
typedef void (*MantleScoreQueryCallback)(const char* objective, const char* target,
                                         bool found, int32_t score, void* userData);
typedef void (*MantlePluginMessageCallback)(const char* channel, const char* payload, void* userData);
typedef void (*MantleStringVisitorCallback)(const char* value, void* userData);
typedef void (*MantlePlayerKickCallback)(MantlePlayerKickEvent* ev, void* userData);
typedef void (*MantlePlayerChunkChangeCallback)(const MantlePlayerChunkChangeEvent* ev, void* userData);
typedef void (*MantleInventoryClickCallback)(MantleInventoryClickEvent* ev, void* userData);
typedef void (*MantleInventoryCreativeCallback)(MantleInventoryCreativeEvent* ev, void* userData);
typedef void (*MantlePlayerArmSwingCallback)(MantlePlayerArmSwingEvent* ev, void* userData);
typedef void (*MantlePlayerClientLoadedCallback)(const MantlePlayerClientLoadedEvent* ev, void* userData);
typedef void (*MantlePlayerCommandSendCallback)(MantlePlayerCommandSendEvent* ev, void* userData);
typedef void (*MantleWeatherChangeCallback)(const MantleWeatherChangeEvent* ev, void* userData);
typedef void (*MantleEntitySpawnCallback)(const MantleEntitySpawnEvent* ev, void* userData);
typedef void (*MantleEntityRemoveCallback)(const MantleEntityRemoveEvent* ev, void* userData);
typedef void (*MantleExplosionBlocksCallback)(MantleExplosionBlocksEvent* ev, void* userData);
typedef void (*MantleScoreEntryVisitorCallback)(const char* target, int32_t score, void* userData);
typedef void (*MantlePlayerDeathMutableCallback)(MantlePlayerDeathMutableEvent* ev, void* userData);
typedef void (*MantlePlayerRespawnMutableCallback)(MantlePlayerRespawnMutableEvent* ev, void* userData);
typedef void (*MantleEntityKnockbackCallback)(MantleEntityKnockbackEvent* ev, void* userData);
typedef void (*MantleLootGenerateCallback)(MantleLootGenerateEvent* ev, void* userData);
typedef void (*MantlePlayerLoginCallback)(MantlePlayerLoginEvent* ev, void* userData);
typedef void (*MantlePlayerTeleportCallback)(MantlePlayerTeleportEvent* ev, void* userData);
typedef void (*MantleEntityPlaceCallback)(MantleEntityPlaceEvent* ev, void* userData);
typedef void (*MantleHangingCallback)(MantleHangingEvent* ev, void* userData);
typedef void (*MantleArmorStandManipulateCallback)(MantleArmorStandManipulateEvent* ev, void* userData);
typedef void (*MantleBlockPistonCallback)(MantleBlockPistonEvent* ev, void* userData);
typedef void (*MantleEntityShootBowCallback)(MantleEntityShootBowEvent* ev, void* userData);
typedef void (*MantleItemSpawnCallback)(MantleItemSpawnEvent* ev, void* userData);
typedef void (*MantleSpawnerSpawnCallback)(MantleSpawnerSpawnEvent* ev, void* userData);
typedef void (*MantleItemFrameChangeCallback)(MantleItemFrameChangeEvent* ev, void* userData);
typedef void (*MantleExplosionPrimeCallback)(MantleExplosionPrimeEvent* ev, void* userData);
typedef void (*MantlePlayerChunkCallback)(const MantlePlayerChunkEvent* ev, void* userData);
typedef void (*MantleDeathDropsCallback)(MantleDeathDropsEvent* ev, void* userData);

// P1 Batch 5: Final Core C++ Pure Event Structs & Callbacks (API-U66, U252, U371, U409, U410)
typedef struct MantlePluginStateChangeEvent {
    const char* pluginName;
    const char* state; // "enable" | "disable" | "reload"
} MantlePluginStateChangeEvent;

typedef struct MantlePlayerPostRespawnEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
} MantlePlayerPostRespawnEvent;

typedef struct MantleServerCommandEvent {
    const char* command;
    char        modifiedCommand[512];
    bool        commandModified;
    bool        cancelled;
} MantleServerCommandEvent;

typedef struct MantleServerLoadEvent {
    const char* loadType; // "STARTUP" | "RELOAD"
} MantleServerLoadEvent;

typedef struct MantlePlayerLevelChangeEvent {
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

// P1 Native Batch 5: MantleEventApi Native Events (39 items — 100% P1 Native Complete!)
typedef struct MantleServerListPingEvent {
    char    motd[256];
    int32_t onlineCount;
    int32_t maxPlayers;
    bool    modified;
} MantleServerListPingEvent;

typedef struct MantleP1NativeEvent {
    const char* actorName;
    const char* xuid;
    const char* dimension;
    int64_t     entityId;
    int64_t     targetEntityId;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    double      hitX;
    double      hitY;
    double      hitZ;
    float       floatValue;
    int32_t     intValue;
    const char* stringValue;
    const char* payloadJson;
    bool        cancelled;
} MantleP1NativeEvent;

typedef void (*MantleServerListPingCallback)(MantleServerListPingEvent* ev, void* userData);
typedef void (*MantleP1NativeEventCallback)(MantleP1NativeEvent* ev, void* userData);

// Extended Gameplay Event, HTTP & Database Helper Types
typedef struct MantleGameplayEvent {
    const char* actorName;
    const char* xuid;
    const char* dimension;
    int64_t     entityId;
    int64_t     targetEntityId;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    double      hitX;
    double      hitY;
    double      hitZ;
    float       floatValue;
    int32_t     intValue;
    int32_t     secondaryInt;
    const char* stringValue;
    const char* secondaryString;
    const char* payloadJson;
    bool        flag;
    bool        cancelled;
} MantleGameplayEvent;

typedef void (*MantleGameplayEventCallback)(MantleGameplayEvent* ev, void* userData);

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
    uint16_t    port;       // default 3306 jika 0
    const char* user;
    const char* password;
    const char* database;
    uint32_t    poolSize;   // default 4, max 16
    uint32_t    timeoutSec; // default 5
} MantleMysqlConfig;

// ============================================================================
// 5. 21 Modular Domain Sub-Interfaces
// ============================================================================

// @stability stable  @backend pure
typedef struct MantleLoggerApi {
    uint32_t structSize;
    void (*info)(const char* pluginName, const char* message);
    void (*warn)(const char* pluginName, const char* message);
    void (*error)(const char* pluginName, const char* message);
    void (*debug)(const char* pluginName, const char* message);
} MantleLoggerApi;

// @stability stable  @backend hybrid (native hooks + bridge)
typedef struct MantleEventApi {
    uint32_t structSize;

    // Unregister listener by listenerId
    bool (*unregister)(uint64_t listenerId);

    // Server Lifecycle
    uint64_t (*onTick)(MantleTickCallback cb, void* userData);
    uint64_t (*onConfigReload)(MantleLifecycleCallback cb, void* userData);
    uint64_t (*onServerStopping)(MantleLifecycleCallback cb, void* userData);

    // Player Events (Core)
    uint64_t (*onPlayerPreLogin)(MantlePlayerPreLoginCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerJoin)(MantlePlayerJoinCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerQuit)(MantlePlayerQuitCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerRespawn)(MantlePlayerRespawnCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerDeath)(MantlePlayerDeathCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerChat)(MantleChatCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerMove)(MantlePlayerMoveCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerDimensionChange)(MantleDimensionChangeCallback cb, MantleEventPriority priority,
                                        bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerCommandPreprocess)(MantleCommandPreprocessCallback cb, MantleEventPriority priority,
                                          bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemUse)(MantleItemUseCallback cb, MantleEventPriority priority,
                                bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemDrop)(MantleItemTransferCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemPickup)(MantleItemTransferCallback cb, MantleEventPriority priority,
                                   bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerContainerOpen)(MantleContainerOpenCallback cb, MantleEventPriority priority,
                                      bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemStackRequest)(MantleItemStackRequestCallback cb, MantleEventPriority priority,
                                         bool ignoreCancelled, void* userData);

    // Block & World Events (Core)
    uint64_t (*onBlockBreak)(MantleBlockEventCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onBlockPlace)(MantleBlockEventCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onBlockInteract)(MantleBlockEventCallback cb, MantleEventPriority priority,
                                bool ignoreCancelled, void* userData);
    uint64_t (*onPistonMove)(MantlePistonMoveCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onExplosion)(MantleExplosionCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);

    // Entity Events (Core)
    uint64_t (*onEntityInteract)(MantleEntityInteractCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onEntityDamage)(MantleEntityDamageCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);
    uint64_t (*onMobSpawn)(MantleMobSpawnCallback cb, MantleEventPriority priority,
                           bool ignoreCancelled, void* userData);
    uint64_t (*onProjectileHit)(MantleProjectileHitCallback cb, MantleEventPriority priority, void* userData);

    // Server Lifecycle & Chunk Events (API-10)
    uint64_t (*onServerStarted)(MantleLifecycleCallback cb, void* userData);
    uint64_t (*onChunkLoad)(MantleChunkCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onChunkUnload)(MantleChunkCallback cb, MantleEventPriority priority, void* userData);

    // Entity & Combat Events (API-08)
    uint64_t (*onEntityDeath)(MantleEntityDeathCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onProjectileLaunch)(MantleProjectileLaunchCallback cb, MantleEventPriority priority,
                                   bool ignoreCancelled, void* userData);
    uint64_t (*onEntityEffectAdd)(MantleEntityEffectCallback cb, MantleEventPriority priority,
                                  bool ignoreCancelled, void* userData);

    // Protection & Anti-Grief Events (API-09)
    uint64_t (*onLiquidFlow)(MantleLiquidFlowCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onHopperTransfer)(MantleHopperTransferCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onEntityGrief)(MantleEntityGriefCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onFireSpread)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onBlockBurn)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);
    uint64_t (*onFarmlandTrample)(MantleFarmlandTrampleCallback cb, MantleEventPriority priority,
                                  bool ignoreCancelled, void* userData);
    uint64_t (*onSignChange)(MantleSignChangeCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);

    // Player Lifecycle & Anti-Dupe Events (API-10)
    uint64_t (*onPlayerConsumeItem)(MantleItemUseCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerChangeHeldSlot)(MantleHeldSlotChangeCallback cb, MantleEventPriority priority,
                                       bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerGamemodeChange)(MantleGamemodeChangeCallback cb, MantleEventPriority priority,
                                       bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerCraft)(MantleCraftCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onAnvilUse)(MantleAnvilUseCallback cb, MantleEventPriority priority,
                           bool ignoreCancelled, void* userData);

    // Custom Event Bus (API-20)
    uint32_t (*registerCustomEvent)(const char* eventName);
    bool (*fireCustomEvent)(const char* eventName, MantleCustomEvent* ev);
    uint64_t (*onCustomEvent)(const char* eventName, MantleCustomEventCallback cb,
                              MantleEventPriority priority, bool ignoreCancelled, void* userData);

    // Player Granular Events (API-26)
    uint64_t (*onPlayerArmorChange)(MantlePlayerArmorChangeCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerToggleSprint)(MantlePlayerToggleCallback cb, MantleEventPriority priority,
                                     bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerToggleSneak)(MantlePlayerToggleCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerToggleGlide)(MantlePlayerToggleCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerToggleSwim)(MantlePlayerToggleCallback cb, MantleEventPriority priority,
                                   bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerToggleFlight)(MantlePlayerToggleCallback cb, MantleEventPriority priority,
                                     bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerAttackEntity)(MantlePlayerAttackEntityCallback cb, MantleEventPriority priority,
                                     bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerBucketFill)(MantlePlayerBucketCallback cb, MantleEventPriority priority,
                                   bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerBucketEmpty)(MantlePlayerBucketCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerPortal)(MantlePlayerPortalCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);

    // World & Redstone Events (API-27)
    uint64_t (*onBlockRedstone)(MantleBlockRedstoneCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onBlockGrow)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);
    uint64_t (*onBlockForm)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);
    uint64_t (*onBlockFade)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);
    uint64_t (*onLeavesDecay)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onStructureGrow)(MantleStructureGrowCallback cb, MantleEventPriority priority,
                                bool ignoreCancelled, void* userData);
    uint64_t (*onEntityTarget)(MantleEntityTargetCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);

    // Gameplay & ResourcePack Events (API-32)
    uint64_t (*onPlayerFish)(MantlePlayerFishCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerBedEnter)(MantlePlayerBedCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerBedLeave)(MantlePlayerBedCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerResourcePackStatus)(MantleResourcePackStatusCallback cb,
                                           MantleEventPriority priority, void* userData);
    uint64_t (*onEntityTeleport)(MantleEntityTeleportCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onEntityMount)(MantleEntityMountCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onEntityDismount)(MantleEntityMountCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerTrade)(MantlePlayerTradeCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onVillagerReplenishTrade)(MantleVillagerReplenishCallback cb, MantleEventPriority priority,
                                         bool ignoreCancelled, void* userData);

    // Batch 1A & 1B: Core & Native Packet Vtable Events (Append-Only)
    uint64_t (*onPlayerKick)(MantlePlayerKickCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onServerTickEnd)(MantleTickCallback cb, void* userData);
    uint64_t (*onPlayerChunkChange)(MantlePlayerChunkChangeCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onInventoryClick)(MantleInventoryClickCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onInventoryDrag)(MantleInventoryClickCallback cb, MantleEventPriority priority,
                                bool ignoreCancelled, void* userData);
    uint64_t (*onInventoryCreative)(MantleInventoryCreativeCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerArmSwing)(MantlePlayerArmSwingCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerClientLoadedWorld)(MantlePlayerClientLoadedCallback cb, MantleEventPriority priority,
                                          void* userData);
    uint64_t (*onPlayerCommandSend)(MantlePlayerCommandSendCallback cb, MantleEventPriority priority,
                                    void* userData);

    // Batch 2: Bridge @minecraft/server P0 Events (API-U67, API-U139)
    uint64_t (*onWeatherChange)(MantleWeatherChangeCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntitySpawn)(MantleEntitySpawnCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityRemoveFromWorld)(MantleEntityRemoveCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onExplosionBlocks)(MantleExplosionBlocksCallback cb, MantleEventPriority priority,
                                  bool ignoreCancelled, void* userData);

    // Batch 3A: Mutable Death/Respawn & Knockback Events (API-U62, U63, U73)
    uint64_t (*onPlayerDeathMutable)(MantlePlayerDeathMutableCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerRespawnMutable)(MantlePlayerRespawnMutableCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityKnockbackByEntity)(MantleEntityKnockbackCallback cb, MantleEventPriority priority,
                                          bool ignoreCancelled, void* userData);

    // Batch 3B: Final 13 P0 Native Events (API-U184, U204..U206, U227, U232, U251, U269, U292, U310, U368, U389, U390)
    uint64_t (*onLootGenerate)(MantleLootGenerateCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerLogin)(MantlePlayerLoginCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerTeleport)(MantlePlayerTeleportCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onEntityPlace)(MantleEntityPlaceCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onHangingBreak)(MantleHangingCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);
    uint64_t (*onHangingPlace)(MantleHangingCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerArmorStandManipulate)(MantleArmorStandManipulateCallback cb, MantleEventPriority priority,
                                             bool ignoreCancelled, void* userData);
    uint64_t (*onBlockPistonExtend)(MantleBlockPistonCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onBlockPistonRetract)(MantleBlockPistonCallback cb, MantleEventPriority priority,
                                     bool ignoreCancelled, void* userData);
    uint64_t (*onEntityShootBow)(MantleEntityShootBowCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onItemSpawn)(MantleItemSpawnCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);
    uint64_t (*onSpawnerSpawn)(MantleSpawnerSpawnCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemFrameChange)(MantleItemFrameChangeCallback cb, MantleEventPriority priority,
                                        bool ignoreCancelled, void* userData);
    uint64_t (*onExplosionPrime)(MantleExplosionPrimeCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerChunkLoad)(MantlePlayerChunkCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerChunkUnload)(MantlePlayerChunkCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerDeathDrops)(MantleDeathDropsCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityDeathDrops)(MantleDeathDropsCallback cb, MantleEventPriority priority, void* userData);

    // P1 Batch 5: Final Core C++ Pure Events (API-U66, U252, U371, U409, U410)
    uint64_t (*onPluginStateChange)(MantlePluginStateChangeCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerPostRespawn)(MantlePlayerPostRespawnCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onServerCommand)(MantleServerCommandCallback cb, MantleEventPriority priority,
                                bool ignoreCancelled, void* userData);
    uint64_t (*onServerLoad)(MantleServerLoadCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerLevelChange)(MantlePlayerLevelChangeCallback cb, MantleEventPriority priority, void* userData);

    // P1 Native Batch 5: All 39 Remaining MantleEventApi Native Events (100% P1 Native Done!)
    // (API-U74, U156, U158..U165, U170, U175, U178, U185, U207, U208, U228, U229, U253..U255,
    //  U270..U272, U289..U291, U312, U314, U317, U330, U332, U351, U352, U391, U412, U427, U443, U463)
    uint64_t (*onServerListPing)(MantleServerListPingCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onFurnaceSmelt)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onFurnaceBurn)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityTame)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityBreed)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityTransform)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onItemDespawn)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onItemMerge)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityResurrect)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockDispense)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockIgnite)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockFertilize)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerTrackEntity)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerUntrackEntity)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityPortalEnter)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPortalCreate)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onChunkPopulate)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onWorldSave)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityChangeBlock)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPrepareItemCraft)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPrepareAnvil)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onRedstoneCircuitEvaluate)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityCombust)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityDamageByBlock)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVehicleCreate)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVehicleDamage)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVehicleDestroy)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerLeashEntity)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerUnleashEntity)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerInteractEntityAt)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerBucketEntity)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerTakeLecternBook)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerHarvestBlock)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockSpread)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockExplode)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityExplode)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockMultiPlace)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityEffectRemove)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityEffectExpire)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerSwapHandItems)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerOpenSign)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerVelocity)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerPickupExperience)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityPickupItem)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerInventorySlotChange)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityBreakDoor)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerFailMove)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVehicleEnter)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVehicleExit)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onThunderChange)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onLightningStrike)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerEditBook)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemMend)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPotionSplash)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onLingeringPotionSplash)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockDamageStart)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockDamageAbort)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerSetSpawn)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerShieldDisable)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);

    // P1 Final Batch (Hybrid U69 + Bridge U68, U71, U72, U75, U76, U78, U118, U119, U121, U138)
    uint64_t (*onPlayerExpChange)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerFoodLevelChange)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onInventoryClose)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerButtonInput)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerJump)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerStopUsingItem)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityRegainHealth)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityHealthChanged)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerItemDamage)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemBreak)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerInteractWithBlock)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerBreakBlockDrops)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onButtonPush)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onLeverAction)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPressurePlatePush)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onTripWireTrip)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityHitBlock)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityHitEntity)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerSpawn)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onItemStartUse)(MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onItemCompleteUse)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onItemReleaseUse)(MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData);

    // Extended Gameplay, World & Interaction Events
    uint64_t (*onPlayerEmote)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerInputModeChange)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onTargetBlockHit)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPressurePlatePop)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onBrewEvent)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEnchantItem)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerRiptide)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerShearEntity)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerElytraBoost)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onSlimeSplit)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onSheepDyeWool)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityEnterLoveMode)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockCook)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onSpongeAbsorb)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onCauldronLevelChange)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onNotePlay)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onRaidFinish)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityDropItem)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityEnterBlock)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityAirChange)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityPoseChange)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onTrialSpawnerSpawn)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVaultDisplayItem)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVillagerAcquireTrade)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVillagerCareerChange)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onCreeperPower)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityCombustByEntity)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityCombustByBlock)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onWorldLoad)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerMapInitialize)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onBlockShearEntity)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityJump)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onRaidTrigger)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEnderDragonChangePhase)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onAsyncChatDecorate)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockPhysics)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onFurnaceStartSmelt)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBrewingStart)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPiglinBarter)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onSheepRegrowWool)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBatToggleSleep)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerRecipeDiscover)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVehicleMove)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerBedFailEnter)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPrepareSmithing)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onGrindstoneUse)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onStonecutterUse)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityInsideBlock)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerStatisticIncrement)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerLecternPageChange)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntitySpellCast)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBellRing)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onComposterFill)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onWorldUnload)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerPickItem)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onSculkBloom)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onCopperOxidize)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onCopperWax)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onDimensionTickPost)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerRotate)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerEggThrow)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onExpBottleSplash)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerLocaleChange)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onFurnaceExtract)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onAreaEffectCloudApply)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockReceiveGameEvent)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onWardenAngerChange)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityEffectModify)(MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPistonPushEntity)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerSignBook)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onProjectileDeflect)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityLoadCrossbow)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerShearBlock)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockDispenseArmor)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerLoomPatternSelect)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityKnockback)(MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
} MantleEventApi;

// @stability stable  @backend hybrid (NativeCommandBridge + console/chat)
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

    // Batch 1A: Command Lifecycle & Output Capture (API-U79, API-U318)
    bool (*unregisterNative)(const char* cmdName);
    bool (*unregisterChatCommand)(const char* cmdName);
    bool (*syncCommandsToPlayer)(const char* playerName);
    size_t (*executeCommandWithOutput)(const char* command, char* outBuf, size_t bufSize);

    // Batch 2: Execute Command As Player (API-U80)
    bool (*dispatchCommandAsPlayer)(const char* playerName, const char* command);

    // P1 Batch 4: Command Registry Inspection & Cooldown (API-U81, API-U258)
    size_t (*getRegisteredCommands)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getCommandInfo)(const char* cmdName, char* outBuf, size_t bufSize);
    bool (*setCommandCooldown)(const char* cmdName, int32_t cooldownSec, const char* bypassPerm);

    // P1 Batch 5: Command Aliases, Description, Plugin Cleanup & Dynamic Tab Complete (API-U210, API-U432)
    bool (*setCommandAliases)(const char* cmdName, const char* const* aliases, size_t count);
    bool (*setCommandDescription)(const char* cmdName, const char* description);
    size_t (*unregisterPluginCommands)(const char* pluginName);
    bool (*registerDynamicTabComplete)(const char* cmdName, MantleDynamicTabCompleteCallback cb, void* userData);

    // Command Deny Message & Chat Prefix
    bool (*setCommandPermissionMessage)(const char* cmdName, const char* denyMessage);
    bool (*setChatCommandPrefix)(char prefixChar);
    char (*getChatCommandPrefix)(void);
} MantleCommandApi;

// @stability stable  @backend pure
typedef struct MantlePermissionApi {
    uint32_t structSize;
    bool (*registerPermission)(const MantlePermissionDef* def);
    bool (*unregisterPermission)(const char* node);
    bool (*hasPermission)(const char* nameOrXuid, const char* permission);
    MantleTriState (*getPermissionValue)(const char* nameOrXuid, const char* permission);
    bool (*isOp)(const char* nameOrXuid);
    bool (*setOp)(const char* nameOrXuid, bool isOp);
    uint64_t (*addAttachment)(const char* nameOrXuid, const char* pluginName);
    bool (*setAttachmentPermission)(uint64_t attachmentId, const char* permission, bool value);
    bool (*unsetAttachmentPermission)(uint64_t attachmentId, const char* permission);
    bool (*removeAttachment)(uint64_t attachmentId);
    bool (*registerProvider)(const MantlePermissionProvider* provider);
    bool (*unregisterProvider)(const char* providerName);

    // P1 Batch 1: Batch Checks, Effective/Registered Inspection & Attachment Lifecycle (API-U82, U124, U373)
    bool (*hasAnyPermission)(const char* nameOrXuid, const char* const* perms, size_t count);
    bool (*hasAllPermissions)(const char* nameOrXuid, const char* const* perms, size_t count);
    size_t (*getEffectivePermissions)(const char* nameOrXuid, MantleStringVisitorCallback cb, void* userData);
    bool (*recalculatePermissions)(const char* nameOrXuid);
    size_t (*getRegisteredPermissions)(MantleStringVisitorCallback cb, void* userData);
    size_t (*clearPluginAttachments)(const char* pluginName);
    size_t (*getActiveAttachmentCount)(void);

    // Permission Definition Inspection, Batch Register, Groups & Wildcard Checks
    bool (*getPermissionDef)(const char* node, MantlePermissionDef* outDef);
    size_t (*registerPermissionsBatch)(const MantlePermissionDef* defs, size_t count);
    size_t (*getPlayerGroupsOrProviders)(const char* nameOrXuid, MantleStringVisitorCallback cb, void* userData);
    bool (*hasWildcardPermission)(const char* nameOrXuid, const char* node);
} MantlePermissionApi;

typedef struct MantleServiceDescriptor {
    uint32_t              structSize;           // sizeof(MantleServiceDescriptor)
    const char*           serviceName;          // mis. "mantle.placeholders" / "luckperms.api"
    const char*           ownerPlugin;          // opsional (auto-detect dari PluginLoader jika NULL)
    const char*           description;          // opsional
    uint32_t              serviceVersion;       // versi ABI saat ini (mis. 2)
    uint32_t              minCompatibleVersion; // versi minimum yang masih kompatibel ABI (0 = sama dengan serviceVersion)
    uint32_t              apiStructSize;        // sizeof(MyPluginApiStruct), 0 jika tidak dicek
    const void*           apiTable;             // pointer ke struct vtable C ABI
    MantleServicePriority priority;
} MantleServiceDescriptor;

typedef struct MantleServiceInfo {
    char                  serviceName[128];
    char                  ownerPlugin[64];
    char                  description[128];
    uint32_t              serviceVersion;
    uint32_t              minCompatibleVersion;
    uint32_t              apiStructSize;
    MantleServicePriority priority;
    bool                  isPrimary;
} MantleServiceInfo;

typedef struct MantleServiceEvent {
    MantleServiceEventAction action;
    const char*              serviceName;
    const char*              ownerPlugin;
    uint32_t                 serviceVersion;
    uint32_t                 apiStructSize;
    MantleServicePriority    priority;
    const void*              apiTable;
} MantleServiceEvent;

typedef void (*MantleServiceEventCallback)(const MantleServiceEvent* ev, void* userData);

// @stability stable  @backend pure
typedef struct MantleServiceApi {
    uint32_t structSize;
    bool (*registerService)(const char* serviceName, uint32_t serviceVersion,
                            const void* apiTable, MantleServicePriority priority);
    bool (*unregisterService)(const char* serviceName, const void* apiTable);
    const void* (*getService)(const char* serviceName, uint32_t* outVersion);

    // Paper-grade Service Registry Extensions (Ownership, ABI Negotiation, Inspection, Lifecycle Events)
    bool (*registerServiceEx)(const MantleServiceDescriptor* desc);
    const void* (*getServiceChecked)(const char* serviceName, uint32_t minVersion,
                                     uint32_t minStructSize, MantleServiceInfo* outInfo);
    bool (*hasService)(const char* serviceName, uint32_t minVersion);
    size_t (*getServiceProviders)(const char* serviceName, MantleServiceInfo* outArray, size_t maxCount);
    size_t (*listServices)(MantleServiceInfo* outArray, size_t maxCount);
    uint64_t (*onServiceEvent)(const char* serviceNameFilter, MantleServiceEventCallback cb, void* userData);
    bool (*unregisterServiceEvent)(uint64_t listenerId);
} MantleServiceApi;

// @stability stable  @backend pure
typedef struct MantleSchedulerApi {
    uint32_t structSize;
    bool (*runTask)(MantleTaskCallback cb, void* userData);
    uint64_t (*runTaskLater)(uint64_t delayTicks, MantleTaskCallback cb, void* userData);
    uint64_t (*runTaskTimer)(uint64_t delayTicks, uint64_t intervalTicks,
                             MantleTaskCallback cb, void* userData);
    bool (*cancelTask)(uint64_t taskId);

    // Async Worker Pool & Main-Thread Guard (API-02)
    uint64_t (*runTaskAsync)(MantleTaskCallback cb, void* userData);
    bool (*isPrimaryThread)(void);

    // Lifecycle-Bound Scheduler (API-24)
    uint64_t (*runEntityTaskLater)(int64_t entityUniqueId, uint64_t delayTicks,
                                   MantleTaskCallback cb, void* userData);
    uint64_t (*runEntityTaskTimer)(int64_t entityUniqueId, uint64_t delayTicks, uint64_t intervalTicks,
                                   MantleTaskCallback cb, void* userData);
    uint64_t (*runRegionTaskLater)(const char* dimension, int32_t chunkX, int32_t chunkZ,
                                   uint64_t delayTicks, MantleTaskCallback cb, void* userData);

    // Batch 1A: Async Timers, Plugin Cancel & Tick/Uptime Getters (API-U83, API-U84)
    uint64_t (*runTaskLaterAsync)(uint64_t delayTicks, MantleTaskCallback cb, void* userData);
    uint64_t (*runTaskTimerAsync)(uint64_t delayTicks, uint64_t intervalTicks,
                                  MantleTaskCallback cb, void* userData);
    size_t (*cancelPluginTasks)(const char* pluginName);
    uint64_t (*runRegionTaskTimer)(const char* dimension, int32_t chunkX, int32_t chunkZ,
                                   uint64_t delayTicks, uint64_t intervalTicks,
                                   MantleTaskCallback cb, void* userData);
    uint64_t (*getCurrentTick)(void);
    uint64_t (*getServerUptimeMs)(void);

    // P1 Batch 2: Bounded Timer & Pos-Based Region Task (API-U276, API-U396)
    uint64_t (*runTaskTimerBounded)(uint64_t delayTicks, uint64_t intervalTicks, uint64_t maxRuns,
                                    MantleTaskCallback cb, void* userData);
    uint64_t (*runRegionTaskAtPos)(const char* dimension, int32_t x, int32_t y, int32_t z,
                                   uint64_t delayTicks, MantleTaskCallback cb, void* userData);

    // P1 Batch 4: Task Queue & Active Count Inspection (API-U125)
    bool (*isTaskQueued)(uint64_t taskId);
    size_t (*getActiveTaskCount)(const char* pluginName);

    // Next-Tick, Plugin Pending Count & Entity Sync Tasks
    uint64_t (*runTaskNextTick)(MantleTaskCallback cb, void* userData);
    size_t (*getPendingTasksByPlugin)(const char* pluginName);
    uint64_t (*runEntityTaskAtSync)(int64_t entityId, MantleTaskCallback cb, void* userData);
    size_t (*getActiveEntityTaskCount)(void);
} MantleSchedulerApi;

// @stability stable  @backend hybrid (native + bridge)
typedef struct MantlePlayerApi {
    uint32_t structSize;

    // Inspection
    bool (*getState)(const char* nameOrXuid, MantlePlayerState* outState);
    bool (*getNetworkInfo)(const char* nameOrXuid, MantlePlayerNetworkInfo* outInfo);
    bool (*getMovementFlags)(const char* nameOrXuid, MantlePlayerMovementFlags* outFlags);
    size_t (*getOnlinePlayers)(MantlePlayerState* outArray, size_t maxCount);

    // Messaging
    bool (*sendMessage)(const char* playerName, const char* message);
    bool (*sendActionBar)(const char* playerName, const char* message);
    bool (*sendTitle)(const char* playerName, const char* title, const char* subtitle,
                      int fadeInTicks, int stayTicks, int fadeOutTicks);
    bool (*sendToast)(const char* playerName, const char* title, const char* body);

    // Actions & State Control
    bool (*teleport)(const char* playerName, const char* dimension,
                     double x, double y, double z, float yaw, float pitch);
    bool (*kick)(const char* playerName, const char* reason);
    bool (*transfer)(const char* playerName, const char* host, uint16_t port);
    bool (*setGamemode)(const char* playerName, MantleGamemode gamemode);
    bool (*setHealth)(const char* playerName, float health);
    bool (*setHunger)(const char* playerName, int32_t food, float saturation);
    bool (*setFlight)(const char* playerName, bool allowFlight, bool isFlying);
    bool (*setNameTag)(const char* playerName, const char* nameTag);
    bool (*addEffect)(const char* playerName, const char* effectId, int32_t durationSec,
                      int32_t amplifier, bool showParticles);
    bool (*clearEffects)(const char* playerName);
    bool (*addXp)(const char* playerName, int32_t amount, bool isLevels);
    bool (*applyKnockback)(const char* playerName, float dirX, float dirZ,
                           float horizontalStrength, float verticalStrength);
    bool (*playSound)(const char* playerName, const char* soundId, float volume, float pitch);

    // Inventory & Unified ItemStack
    bool (*queryInventory)(const char* playerName, MantleInventoryQueryCallback cb, void* userData);
    bool (*giveItem)(const char* playerName, const MantleItemStack* item);
    bool (*clearItem)(const char* playerName, const char* itemId, int32_t maxCount);

    // Per-Slot Inventory & Sync (API-03, API-18)
    bool (*getHeldItem)(const char* playerName, MantleSlotItem* outItem);
    bool (*getSlotItem)(const char* playerName, MantleInventorySlotType container,
                        int32_t slot, MantleSlotItem* outItem);
    bool (*setSlotItem)(const char* playerName, MantleInventorySlotType container,
                        int32_t slot, const MantleItemStack* item);
    bool (*clearInventory)(const char* playerName, bool includeArmor, bool includeOffhand);
    bool (*syncInventory)(const char* playerName);
    size_t (*queryInventorySync)(const char* playerName, MantleSlotItem* outArray, size_t maxCount);

    // Advanced Player Control (API-11)
    bool (*setImmobile)(const char* playerName, bool immobile);
    bool (*setScale)(const char* playerName, float scale);
    bool (*setInvisible)(const char* playerName, bool invisible);
    bool (*hidePlayerFrom)(const char* targetPlayer, const char* viewerPlayer, bool hidden);
    bool (*setMaxHealth)(const char* playerName, float maxHealth);
    bool (*setRespawnPos)(const char* playerName, const char* dimension,
                          double x, double y, double z);
    bool (*broadcastMessage)(const char* message);

    // Offline Player Lookup (API-12)
    bool (*getXuidByName)(const char* playerName, char* outXuid, size_t bufSize);
    bool (*getNameByXuid)(const char* xuid, char* outName, size_t bufSize);

    // Server Primitives: BanList, Whitelist, Cooldown, Per-Player Env & Input Lock (API-33)
    bool (*banPlayer)(const char* nameOrXuid, const char* reason,
                      int64_t expiresAtEpochSec, const char* source);
    bool (*banIp)(const char* ipAddress, const char* reason,
                  int64_t expiresAtEpochSec, const char* source);
    bool (*unbanPlayer)(const char* nameOrXuidOrIp);
    bool (*isBanned)(const char* nameOrXuidOrIp, char* outReason, size_t bufSize);
    bool (*setWhitelistEnabled)(bool enabled);
    bool (*isWhitelistEnabled)(void);
    bool (*setWhitelisted)(const char* playerName, const char* xuid, bool whitelisted);
    bool (*isWhitelisted)(const char* nameOrXuid);
    bool (*setItemCooldown)(const char* playerName, const char* category, int32_t ticks);
    int32_t (*getItemCooldown)(const char* playerName, const char* category);
    bool (*setPlayerTime)(const char* playerName, int32_t timeTicks, bool relative);
    bool (*resetPlayerTime)(const char* playerName);
    bool (*setPlayerWeather)(const char* playerName, const char* weather);
    bool (*resetPlayerWeather)(const char* playerName);
    bool (*setInputPermissions)(const char* playerName, uint32_t permissionMask, bool enabled);

    // Batch 1A: Broadcast Permission, Combat Invulnerability & Collidable (API-U11, U20, U301, U344)
    size_t (*broadcastPermission)(const char* message, const char* permission);
    bool (*setNoDamageTicks)(const char* playerName, int32_t ticks);
    int32_t (*getNoDamageTicks)(const char* playerName);
    bool (*setPlayerCollidable)(const char* playerName, bool collidable);
    bool (*isPlayerCollidable)(const char* playerName);
    bool (*setPlayerInvulnerable)(const char* playerName, bool invulnerable);
    bool (*isPlayerInvulnerable)(const char* playerName);

    // Batch 1C: Item Base64 Serialization & Safe Shop/Quest Inventory Helpers (API-U15, API-U401)
    size_t (*serializeItemToBase64)(const MantleItemStack* item, char* outBuf, size_t bufSize);
    bool (*deserializeItemFromBase64)(const char* base64, MantleSlotItem* outItem);
    bool (*giveOrDropItem)(const char* playerName, const MantleItemStack* item);
    int32_t (*takeItem)(const char* playerName, const char* itemId, int32_t count, const char* optionalCustomTag);

    // Batch 2: Bridge @minecraft/server P0 Player APIs (API-U01..U04, U06, U07, U09, U16, U136)
    bool (*getHunger)(const char* playerName, int32_t* outFood, float* outSaturation);
    bool (*getXp)(const char* playerName, int32_t* outLevel, float* outProgress, int32_t* outTotalXp);
    bool (*setXp)(const char* playerName, int32_t level, float progress);
    bool (*removeEffect)(const char* playerName, const char* effectId);
    bool (*hasEffect)(const char* playerName, const char* effectId);
    int32_t (*getSelectedSlot)(const char* playerName);
    bool (*setSelectedSlot)(const char* playerName, int32_t slot);
    MantleInputMode (*getClientInputMode)(const char* playerName);
    int32_t (*getClientMemoryTier)(const char* playerName);
    bool (*getTargetBlockExact)(const char* playerName, double maxDistance, bool includeFluids,
                                MantleBlockRaycastHit* outHit);
    bool (*getTargetEntity)(const char* playerName, double maxDistance, MantleEntityRaycastHit* outHit);
    bool (*addItem)(const char* playerName, const MantleItemStack* item, int32_t* outOverflow);
    int32_t (*getEmptySlotCount)(const char* playerName);
    bool (*containsItem)(const char* playerName, const char* itemId, int32_t minCount);
    bool (*giveItemWithFlags)(const char* playerName, const MantleItemStack* item,
                              const MantleItemAdventureFlags* flags);
    bool (*getEquippedItem)(const char* playerName, MantleEquipmentSlot slot, MantleSlotItem* outItem);
    bool (*setEquippedItem)(const char* playerName, MantleEquipmentSlot slot, const MantleItemStack* item);

    // Batch 3A: Atomic Inventory/Armor, CloseContainer, MultiBlockChange & Pickup Toggle (API-U19, U261, U301, U376, U377)
    size_t (*getInventoryContents)(const char* playerName, MantleSlotItem* out36, size_t maxCount);
    bool (*setInventoryContents)(const char* playerName, const MantleItemStack* items, size_t count);
    size_t (*getArmorContents)(const char* playerName, MantleSlotItem* out4);
    bool (*setArmorContents)(const char* playerName, const MantleItemStack* armor4);
    bool (*closeContainer)(const char* playerName);
    bool (*sendMultiBlockChange)(const char* viewerPlayer, const MantleBlockPlacement* placements, size_t count);
    bool (*setPlayerCanPickupItems)(const char* playerName, bool canPickup);
    bool (*isPlayerCanPickupItems)(const char* playerName);

    // P1 Batch 1: Broadcast Helpers & Ban/Whitelist/Operator Inspection (API-U12, API-U14)
    bool (*broadcastActionBar)(const char* message);
    bool (*broadcastTitle)(const char* title, const char* subtitle,
                           int fadeInTicks, int stayTicks, int fadeOutTicks);
    bool (*broadcastSound)(const char* soundId, float volume, float pitch);
    size_t (*getBanList)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getWhitelist)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getOperators)(MantleStringVisitorCallback cb, void* userData);

    // P1 Batch 2: DisplayName, PlayerTime, TitleTimings, KickAsync, Cooldowns, LastIp, Facing & CountItem
    // (API-U17, API-U195, API-U283, API-U362, API-U402)
    bool (*setDisplayName)(const char* playerName, const char* displayName);
    size_t (*getDisplayName)(const char* playerName, char* outBuf, size_t bufSize);
    bool (*getPlayerTime)(const char* playerName, int32_t* outTimeTicks, bool* outRelative);
    bool (*resetTitle)(const char* playerName);
    bool (*kickAsync)(const char* playerName, const char* reason);
    bool (*sendTitleTimings)(const char* playerName, int fadeInTicks, int stayTicks, int fadeOutTicks);
    size_t (*resetAllItemCooldowns)(const char* playerName);
    bool (*getLastKnownIp)(const char* nameOrXuid, char* outBuf, size_t bufSize);
    int32_t (*countItem)(const char* playerName, const char* itemId, const char* customTagJson);
    size_t (*getPlayerFacing)(const char* playerName, char* outBuf, size_t bufSize);

    // P1 Batch 3: Activity, Combat Stats, Inventory Space, Session, LastSeen & Hand Shortcuts
    // (API-U123, API-U264, API-U424, API-U451)
    uint64_t (*getPlayerLastActivityTick)(const char* playerName);
    bool (*getPlayerCombatStats)(const char* nameOrXuid, int32_t* outKills, int32_t* outDeaths, int32_t* outMobKills);
    bool (*hasInventorySpaceFor)(const char* playerName, const MantleItemStack* item);
    uint64_t (*getSessionDurationSec)(const char* playerName);
    int64_t (*getLastSeenEpoch)(const char* nameOrXuid);
    bool (*getMainHandItem)(const char* playerName, MantleSlotItem* outItem);
    bool (*getOffhandItem)(const char* playerName, MantleSlotItem* outItem);

    // P1 Batch 4: Offline Player Info & Playtime (API-U13)
    bool (*getOfflinePlayerInfo)(const char* nameOrXuid, int64_t* outFirstPlayedEpoch,
                                 int64_t* outLastPlayedEpoch, uint64_t* outTotalPlaytimeTicks);
    uint64_t (*getPlaytimeTicks)(const char* nameOrXuid);

    // P1 Native Batch 1: Player Network, Movement, Visibility, Abilities & Spoof Helpers
    // (API-U18, U21, U22, U24, U25, U168, U181, U182, U236, U237, U239, U262, U281, U379)
    size_t (*getLocale)(const char* playerName, char* outBuf, size_t bufSize);
    bool (*setViewDistance)(const char* playerName, int32_t chunkRadius);
    bool (*setWalkSpeed)(const char* playerName, float speed);
    bool (*setFlySpeed)(const char* playerName, float speed);
    bool (*hideEntityFrom)(int64_t entityUniqueId, const char* viewerPlayer, bool hidden);
    bool (*resendChunksInRadius)(const char* playerName, int32_t chunkRadius);
    bool (*getNetworkTelemetry)(const char* playerName, float* outPacketLoss, float* outJitterMs, int32_t* outAvgPingMs);
    bool (*setAbilityFlags)(const char* playerName, uint32_t abilityMask, bool value);
    bool (*getAbilityFlags)(const char* playerName, uint32_t* outAbilityMask);
    bool (*setItemCooldownNative)(const char* playerName, const char* category, int32_t ticks);
    int32_t (*getItemCooldownNative)(const char* playerName, const char* category);
    bool (*setPlayerListed)(const char* targetPlayer, const char* viewerPlayer, bool listed);
    bool (*getAllowFlight)(const char* playerName);
    float (*getWalkSpeed)(const char* playerName);
    float (*getFlySpeed)(const char* playerName);
    size_t (*getClientVersion)(const char* playerName, char* outBuf, size_t bufSize);
    int32_t (*getExpToLevel)(const char* playerName);
    bool (*giveExpLevels)(const char* playerName, int32_t levels);
    bool (*playSoundAtToPlayer)(const char* playerName, const char* soundId,
                                double x, double y, double z, float volume, float pitch);
    bool (*sendFakeExperience)(const char* playerName, int32_t fakeLevel, float fakeProgress);
    bool (*sendFakeHealth)(const char* playerName, float fakeHealth, float fakeMaxHealth);
    int32_t (*getCommandPermissionLevel)(const char* playerName);
    bool (*setCommandPermissionLevel)(const char* playerName, int32_t level);

    // P1 Native Batch 2: Remaining 13 MantlePlayerApi Native Controls (100% MantlePlayerApi P1 Done!)
    // (API-U166, U189, U191, U192, U193, U214, U238, U304, U321, U323, U361, U425, U439)
    size_t (*getSkinData)(const char* playerName, char* outBuf, size_t bufSize);
    bool (*setSkinData)(const char* playerName, const char* skinJson);
    bool (*resetSkin)(const char* playerName);
    bool (*sendEquipmentChange)(const char* viewerPlayer, int64_t entityUniqueId,
                                MantleEquipmentSlot slot, const MantleItemStack* fakeItem);
    bool (*sendSignChange)(const char* viewerPlayer, int32_t x, int32_t y, int32_t z,
                           bool backSide, const char* text);
    bool (*attackEntity)(const char* playerName, int64_t targetUniqueId);
    bool (*breakBlockAsPlayer)(const char* playerName, const char* dimension, int32_t x, int32_t y, int32_t z);
    float (*getExhaustion)(const char* playerName);
    bool (*setExhaustion)(const char* playerName, float exhaustion);
    bool (*setFoodLevel)(const char* playerName, int32_t foodLevel);
    bool (*setSaturation)(const char* playerName, float saturation);
    bool (*dropPlayerItem)(const char* playerName, bool dropAll);
    bool (*openEnderChest)(const char* playerName);
    int32_t (*getOpenContainerType)(const char* playerName);
    bool (*getCursorItem)(const char* playerName, MantleSlotItem* outItem);
    bool (*setCursorItem)(const char* playerName, const MantleItemStack* item);
    bool (*updateInventorySlot)(const char* playerName, int32_t slot, const MantleItemStack* item);
    bool (*getExtendedMovementFlags)(const char* playerName, bool* outInLava, bool* outInRain,
                                     bool* outInPowderSnow, bool* outIsClimbing);
    bool (*getLastDeathLocation)(const char* nameOrXuid, char* outDim, size_t dimSize,
                                 double* outX, double* outY, double* outZ);
    bool (*setLastDeathLocation)(const char* nameOrXuid, const char* dimension, double x, double y, double z);
    bool (*getCurrentInputVector)(const char* playerName, float* outMoveX, float* outMoveZ,
                                  bool* outJump, bool* outSneak);
    bool (*isInVehicle)(const char* playerName);
    int64_t (*getVehicleId)(const char* playerName);
    bool (*ejectFromVehicle)(const char* playerName);
    bool (*sendPlayerParticle)(const char* playerName, const char* particleId,
                               double x, double y, double z, const char* molangVarsJson);
    bool (*setRespawnPositionEx)(const char* playerName, const char* dimension,
                                 double x, double y, double z, bool forced, bool isRespawnAnchor);

    // P1 Final Batch (Hybrid U26 + Bridge U05, U08, U10, U112, U135, U194)
    float (*getAbsorption)(const char* playerName);
    bool (*setAbsorption)(const char* playerName, float absorption);
    int32_t (*getRemainingAir)(const char* playerName);
    bool (*setRemainingAir)(const char* playerName, int32_t airTicks);
    float (*getFallDistance)(const char* playerName);
    bool (*setFallDistance)(const char* playerName, float fallDistance);
    bool (*getRespawnPos)(const char* playerName, char* outDim, size_t dimSize, double* outX, double* outY, double* outZ);
    bool (*stopSound)(const char* playerName, const char* soundId);
    bool (*stopAllSounds)(const char* playerName);
    bool (*swapInventorySlots)(const char* playerName, int32_t slotA, int32_t slotB);
    bool (*isOnFire)(const char* playerName);
    bool (*isEmoting)(const char* playerName);
    bool (*resetLevel)(const char* playerName);
    int32_t (*getTotalXp)(const char* playerName);
    bool (*healPlayer)(const char* playerName, float amount);
    bool (*resetPlayerHealth)(const char* playerName);
    bool (*isBlocking)(const char* playerName);
    bool (*isUsingItem)(const char* playerName);
    bool (*getItemInUse)(const char* playerName, MantleSlotItem* outItem);

    // Extended Player Controls, Animations, Immunity & Telemetry
    bool (*setCompassTarget)(const char* playerName, int32_t x, int32_t y, int32_t z);
    bool (*setSleepingIgnored)(const char* playerName, bool ignored);
    bool (*playMusic)(const char* playerName, const char* trackId, float volume, float fadeSec, bool loop);
    bool (*queueMusic)(const char* playerName, const char* trackId, float volume, float fadeSec, bool loop);
    bool (*stopMusic)(const char* playerName);
    bool (*sleep)(const char* playerName, int32_t x, int32_t y, int32_t z, bool force);
    bool (*wakeup)(const char* playerName, bool setSpawn);
    bool (*sendBlockDamage)(const char* viewerName, int32_t x, int32_t y, int32_t z, float progress);
    bool (*setSprinting)(const char* playerName, bool sprinting);
    bool (*setSneaking)(const char* playerName, bool sneaking);
    bool (*sendHurtAnimation)(const char* playerName, float yaw);
    bool (*playPickupAnimation)(const char* viewerName, int64_t itemEntityId, int64_t collectorId);
    bool (*setFreezeTicks)(const char* playerName, int32_t ticks);
    int32_t (*getFreezeTicks)(const char* playerName);
    bool (*setPortalCooldown)(const char* playerName, int32_t ticks);
    int32_t (*getPortalCooldown)(const char* playerName);
    bool (*swingMainHand)(const char* playerName);
    bool (*isPlayerSleeping)(const char* playerName);
    bool (*getBedLocation)(const char* playerName, char* outDim, size_t dimSize, int32_t* outX, int32_t* outY, int32_t* outZ);
    bool (*setPlayerVisualFire)(const char* playerName, bool visualFire);
    float (*getPlayerEyeHeight)(const char* playerName);
    bool (*showElderGuardian)(const char* playerName, bool silent);
    bool (*showWinScreen)(const char* playerName);
    bool (*playTotemEffect)(const char* playerName);
    bool (*setPlayerFireImmune)(const char* playerName, bool immune);
    int32_t (*getHeldItemCooldown)(const char* playerName);
    bool (*setCameraTargetEntity)(const char* playerName, int64_t targetEntityId);
    bool (*clearCameraTarget)(const char* playerName);
    int32_t (*getPlayerClientPort)(const char* playerName);
    float (*getEffectiveAttackDamage)(const char* playerName);
    int32_t (*getTimeSinceRest)(const char* playerName);
    bool (*resetTimeSinceRest)(const char* playerName);
    int32_t (*getPlayerRemainingAir)(const char* playerName);
    bool (*setPlayerMaxAir)(const char* playerName, int32_t maxAirTicks);
    size_t (*getPlayerPingHistory)(const char* playerName, int32_t* outSamples, size_t maxCount);
    double (*getPingJitterMs)(const char* playerName);
    bool (*giveEffectsBatch)(const char* playerName, const char* const* effectIds, const int32_t* durationsSec,
                             const int32_t* amplifiers, size_t count);
    bool (*setPlayerFreezeImmune)(const char* playerName, bool immune);
    bool (*setPlayerRegenMultiplier)(const char* playerName, float multiplier);
    // Per-Player Environment (Native Packet Delivery) & Full-Metadata Slot Restore
    bool (*getPlayerWeather)(const char* playerName, char* outWeather, size_t bufSize);
    bool (*isPerPlayerEnvironmentAvailable)(void);
    bool (*setSlotItemJson)(const char* playerName, MantleInventorySlotType container, int32_t slot,
                            const char* itemMetaJson);
} MantlePlayerApi;

// @stability stable  @backend hybrid (native + bridge)
typedef struct MantleWorldApi {
    uint32_t structSize;

    // Block Access (Native Sync + Async Fallback)
    bool (*isNativeBlockAccessAvailable)(void);
    bool (*getBlockSync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                         char* outBlockId, size_t outBufSize);
    bool (*setBlockSync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                         const char* blockId);
    int32_t (*fillBlocksSync)(const char* dimension,
                              int32_t minX, int32_t minY, int32_t minZ,
                              int32_t maxX, int32_t maxY, int32_t maxZ,
                              const char* blockId);
    bool (*queryBlockAsync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                            MantleBlockQueryCallback cb, void* userData);

    // Chunk State Inspection
    bool (*isNativeChunkQueryAvailable)(void);
    bool (*isChunkLoaded)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    bool (*areChunksLoaded)(const char* dimension,
                            int32_t minChunkX, int32_t minChunkZ,
                            int32_t maxChunkX, int32_t maxChunkZ);

    // Environment & Visuals
    bool (*setTime)(int32_t timeTicks);
    bool (*setWeather)(const char* weather, int32_t durationSec);
    bool (*spawnParticle)(const char* dimension, const char* particleId, double x, double y, double z);

    // World Packet Features (Fake Seed & Anti-Xray)
    bool (*isFakeSeedAvailable)(void);
    bool (*setFakeSeed)(bool enabled, int64_t fakeSeed);
    bool (*getFakeSeed)(bool* outEnabled, int64_t* outFakeSeed);
    bool (*isAntiXrayAvailable)(void);
    bool (*setAntiXrayConfig)(const MantleAntiXrayConfig* config);

    // Container & Block Entity (API-05)
    bool (*getContainerItem)(const char* dimension, int32_t x, int32_t y, int32_t z,
                             int32_t slot, MantleSlotItem* outItem);
    bool (*setContainerItem)(const char* dimension, int32_t x, int32_t y, int32_t z,
                             int32_t slot, const MantleItemStack* item);
    bool (*getSignText)(const char* dimension, int32_t x, int32_t y, int32_t z,
                        bool backSide, char* outBuf, size_t bufSize);
    bool (*setSignText)(const char* dimension, int32_t x, int32_t y, int32_t z,
                        bool backSide, const char* text);

    // Block State Permutation, Surface & Gamerules (API-06)
    bool (*getBlockStateSync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                              char* outBlockId, size_t blockIdSize,
                              char* outStatesJson, size_t statesSize);
    bool (*setBlockStateSync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                              const char* blockId, const char* statesJson);
    bool (*getHighestBlockY)(const char* dimension, int32_t x, int32_t z, int32_t* outY);
    bool (*setGamerule)(const char* ruleName, const char* value);
    bool (*getGamerule)(const char* ruleName, char* outValue, size_t bufSize);

    // World Actions, TickingArea & Structures (API-07)
    int64_t (*dropItem)(const char* dimension, double x, double y, double z,
                        const MantleItemStack* item);
    bool (*createExplosion)(const char* dimension, double x, double y, double z,
                            float radius, bool causesFire, bool breaksBlocks);
    bool (*playSoundAt)(const char* dimension, const char* soundId,
                        double x, double y, double z, float volume, float pitch);
    bool (*addTickingArea)(const char* dimension, const char* name,
                           int32_t minX, int32_t minZ, int32_t maxX, int32_t maxZ);
    bool (*removeTickingArea)(const char* name);
    bool (*saveStructure)(const char* name, const char* dimension,
                          int32_t minX, int32_t minY, int32_t minZ,
                          int32_t maxX, int32_t maxY, int32_t maxZ, bool includeEntities);
    bool (*loadStructure)(const char* name, const char* dimension,
                          int32_t x, int32_t y, int32_t z,
                          int32_t rotationDeg, bool mirrorX, bool includeEntities);

    // Client-Side Packet Visuals (API-15)
    bool (*sendFakeBlock)(const char* playerName, int32_t x, int32_t y, int32_t z,
                          const char* blockId, const char* statesJson);
    bool (*clearFakeBlocks)(const char* playerName);
    int64_t (*spawnFakeEntity)(const char* playerName, const char* entityTypeId,
                               double x, double y, double z, float yaw, float pitch,
                               const char* nameTag);
    bool (*updateFakeEntity)(const char* playerName, int64_t fakeEntityId,
                             double x, double y, double z, float yaw, float pitch,
                             const char* nameTag);
    bool (*removeFakeEntity)(const char* playerName, int64_t fakeEntityId);

    // Raycast & Thread-Safe ChunkSnapshot (API-21, API-22)
    bool (*raycastBlock)(const char* dimension,
                         double ox, double oy, double oz,
                         double dx, double dy, double dz,
                         double maxDistance, bool includeFluids,
                         MantleBlockRaycastHit* outHit);
    bool (*raycastEntity)(const char* dimension,
                          double ox, double oy, double oz,
                          double dx, double dy, double dz,
                          double maxDistance, int64_t ignoreEntityId,
                          MantleEntityRaycastHit* outHit);
    const MantleChunkSnapshot* (*getChunkSnapshot)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    void (*freeChunkSnapshot)(const MantleChunkSnapshot* snapshot);

    // World Environment, Light & WorldBorder (API-30)
    bool (*getBiomeAt)(const char* dimension, int32_t x, int32_t y, int32_t z,
                       char* outBiome, size_t bufSize);
    bool (*setBiomeAt)(const char* dimension, int32_t x, int32_t y, int32_t z,
                       const char* biomeId);
    bool (*getLightLevel)(const char* dimension, int32_t x, int32_t y, int32_t z,
                          uint8_t* outSkyLight, uint8_t* outBlockLight);
    bool (*getWorldBorder)(const char* dimension, MantleWorldBorder* outBorder);
    bool (*setWorldBorder)(const char* dimension, const MantleWorldBorder* border);
    bool (*getSpawnLocation)(const char* dimension, double* outX, double* outY, double* outZ);
    bool (*setSpawnLocation)(const char* dimension, double x, double y, double z);
    bool (*saveAll)(bool flush);

    // Batch 1A: PvP Toggle, Dimension Players, Border/Nearest & Height Limits (API-U53, U131, U244, U265)
    bool (*setPvpEnabled)(const char* dimension, bool enabled);
    bool (*isPvpEnabled)(const char* dimension);
    size_t (*getPlayersInDimension)(const char* dimension, MantlePlayerState* outArray, size_t maxCount);
    bool (*isInsideWorldBorder)(const char* dimension, double x, double z);
    bool (*getNearestPlayer)(const char* dimension, double x, double y, double z, double maxRadius,
                             MantlePlayerState* outState);
    bool (*getNearestEntity)(const char* dimension, double x, double y, double z, double maxRadius,
                             const char* optionalTypeId, MantleEntitySnapshot* outSnapshot);
    int32_t (*getMinHeight)(const char* dimension);
    int32_t (*getMaxHeight)(const char* dimension);
    int32_t (*getSeaLevel)(const char* dimension);

    // Batch 1C: Safe RTP / Teleport Landing Finder (API-U437)
    bool (*findNearestSafeLocation)(const char* dimension, double x, double y, double z,
                                    int32_t maxRadius, double* outX, double* outY, double* outZ);

    // Batch 2: Bridge @minecraft/server P0 World APIs (API-U44, U50, U117)
    bool (*getTime)(int64_t* outAbsTick, int32_t* outDayTick);
    bool (*getWeather)(const char* dimension, char* outWeather, size_t bufSize);
    bool (*isBlockSolid)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*isBlockPassable)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*isBlockLiquid)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*isBlockWaterlogged)(const char* dimension, int32_t x, int32_t y, int32_t z);
    int32_t (*getBlockPower)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*getTopmostBlock)(const char* dimension, int32_t x, int32_t z, int32_t maxY, int32_t* outY);
    bool (*isBlockAir)(const char* dimension, int32_t x, int32_t y, int32_t z);

    // Batch 3A: Batch Block Write/Replace/Count, EntitiesByType, NearbyPlayers & AABB (API-U43, U46, U324, U382, U421)
    size_t (*getEntitiesByType)(const char* dimension, const char* typeId,
                                MantleEntitySnapshot* outArray, size_t maxCount);
    size_t (*getNearbyPlayers)(const char* dimension, double x, double y, double z, double radius,
                               MantlePlayerState* outArray, size_t maxCount);
    size_t (*getEntitiesInAABB)(const char* dimension,
                                double minX, double minY, double minZ,
                                double maxX, double maxY, double maxZ,
                                MantleEntitySnapshot* outArray, size_t maxCount);
    int32_t (*setBlocksBatchSync)(const char* dimension, const MantleBlockPlacement* placements, size_t count);
    int32_t (*setBlocksInChunkSync)(const char* dimension, int32_t chunkX, int32_t chunkZ,
                                    const MantleBlockPlacement* localPlacements, size_t count);
    int32_t (*replaceBlocksInBoxSync)(const char* dimension,
                                      int32_t minX, int32_t minY, int32_t minZ,
                                      int32_t maxX, int32_t maxY, int32_t maxZ,
                                      const char* fromBlockId, const char* toBlockId);
    int32_t (*countBlocksInBoxSync)(const char* dimension,
                                    int32_t minX, int32_t minY, int32_t minZ,
                                    int32_t maxX, int32_t maxY, int32_t maxZ,
                                    const char* blockId);

    // Batch 3B: Block Collision Boxes & BlockEntity NBT (API-U143, API-U146)
    size_t (*getBlockCollisionBoxes)(const char* dimension, int32_t x, int32_t y, int32_t z,
                                     MantleAABB* outBoxes, size_t maxBoxes);
    size_t (*getBlockEntityNbt)(const char* dimension, int32_t x, int32_t y, int32_t z,
                                char* outBuf, size_t bufSize);
    bool (*setBlockEntityNbt)(const char* dimension, int32_t x, int32_t y, int32_t z,
                              const char* nbtBase64);

    // P1 Batch 2: Dimensions, Location Loaded, World Folder & Outside Border (API-U129, API-U285)
    size_t (*getDimensionList)(MantleStringVisitorCallback cb, void* userData);
    bool (*isLocationLoaded)(const char* dimension, int32_t x, int32_t y, int32_t z);
    size_t (*getWorldFolderName)(char* outBuf, size_t bufSize);
    size_t (*getPlayersOutsideWorldBorder)(const char* dimension, MantleStringVisitorCallback cb, void* userData);

    // P1 Batch 3: Spawn Limits, AutoSave, BlockDataString & Animated Border (API-U61, U403, U423)
    bool (*setSpawnLimits)(int32_t perChunkMobCap, int32_t itemCap);
    bool (*setAutoSave)(bool enabled);
    size_t (*getBlockDataString)(const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize);
    bool (*setBlockDataString)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* dataStr);
    bool (*resizeWorldBorderOverTime)(const char* dimension, double targetSize, int32_t durationSec);

    // P1 Native Batch 3: All 25 Remaining MantleWorldApi Native Items (100% MantleWorldApi P1 Done!)
    // (API-U55, U56, U141, U142, U144, U145, U147, U174, U200, U201, U202, U218, U220,
    //  U245, U246, U247, U248, U266, U284, U305, U326, U364, U381, U404, U436)
    int64_t (*getWorldSeed)(void);
    size_t (*getLoadedChunkCount)(const char* dimension);
    size_t (*forEachLoadedChunk)(const char* dimension, MantleStringVisitorCallback cb, void* userData);
    bool (*loadChunk)(const char* dimension, int32_t cx, int32_t cz, bool generate);
    bool (*unloadChunk)(const char* dimension, int32_t cx, int32_t cz, bool save);
    bool (*isChunkGenerated)(const char* dimension, int32_t cx, int32_t cz);
    size_t (*getBiomeAtSync)(const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize);
    bool (*setBiomeAtSync)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* biomeId);
    bool (*getLightLevelSync)(const char* dimension, int32_t x, int32_t y, int32_t z, int32_t* outSky, int32_t* outBlock);
    bool (*setSpawnerConfig)(const char* dimension, int32_t x, int32_t y, int32_t z,
                             const char* entityId, int32_t delayTicks, int32_t range, int32_t spawnCount);
    bool (*broadcastLevelEvent)(const char* dimension, int32_t eventId, double x, double y, double z, int32_t data);
    bool (*getBlockPhysicsInfo)(const char* blockId, float* outHardness, float* outBlastResistance,
                                float* outFriction, bool* outFlammable);
    size_t (*getExtraBlockSync)(const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize);
    bool (*setExtraBlockSync)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* blockId);
    int32_t (*getWeatherDuration)(const char* dimension);
    bool (*setWeatherDuration)(const char* dimension, int32_t ticks);
    bool (*isThundering)(const char* dimension);
    bool (*setThundering)(const char* dimension, bool thundering);
    bool (*spawnExperienceOrb)(const char* dimension, double x, double y, double z, int32_t amount);
    size_t (*getBlockDrops)(const char* dimension, int32_t x, int32_t y, int32_t z,
                            const MantleItemStack* toolItem, MantleSlotItem* outItems, size_t maxCount);
    bool (*getHighestBlockYAt)(const char* dimension, int32_t x, int32_t z, int32_t heightMapType, int32_t* outY);
    bool (*createExplosionWithSource)(const char* dimension, double x, double y, double z,
                                      float power, bool causesFire, bool breaksBlocks, int64_t sourceEntityId);
    bool (*setBiomeRectSync)(const char* dimension, int32_t minX, int32_t minZ, int32_t maxX, int32_t maxZ, const char* biomeId);
    bool (*isChunkInUse)(const char* dimension, int32_t cx, int32_t cz);
    int32_t (*getChunkViewerCount)(const char* dimension, int32_t cx, int32_t cz);
    bool (*sendBlockAction)(const char* dimension, int32_t x, int32_t y, int32_t z, int32_t actionId, int32_t data);
    size_t (*getChunkHeightmapGrid)(const char* dimension, int32_t cx, int32_t cz, int32_t* out256);
    bool (*getItemFrameItem)(const char* dimension, int32_t x, int32_t y, int32_t z, MantleSlotItem* outItem, int32_t* outRot);
    bool (*setItemFrameItem)(const char* dimension, int32_t x, int32_t y, int32_t z, const MantleItemStack* item, int32_t rot);
    bool (*isPositionInStructure)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* structureType);
    size_t (*getChunkStructures)(const char* dimension, int32_t cx, int32_t cz, MantleStringVisitorCallback cb, void* userData);
    bool (*raycastBlockEx)(const char* dimension, double ox, double oy, double oz, double dx, double dy, double dz,
                           double maxDist, bool includeFluids, bool ignorePassable, MantleBlockRaycastHit* outHit);
    bool (*getHighestSolidBlockY)(const char* dimension, int32_t x, int32_t z, int32_t* outY);
    size_t (*getLoadedChunkCoords)(const char* dimension, int32_t* outXZPairs, size_t maxChunks);
    int64_t (*dropItemNaturally)(const char* dimension, double x, double y, double z, const MantleItemStack* item);
    bool (*relightChunk)(const char* dimension, int32_t cx, int32_t cz);
    bool (*isChunkEntitiesLoaded)(const char* dimension, int32_t cx, int32_t cz);
    size_t (*getSubChunkSnapshot)(const char* dimension, int32_t cx, int32_t subChunkY, int32_t cz,
                                  char* outBuf, size_t bufSize);

    // P1 Final Batch (Hybrid U54, U57, U203 + Bridge U45, U47, U48, U49, U51, U60, U105, U116, U122, U249)
    bool (*addPluginChunkTicket)(const char* pluginName, const char* dimension, int32_t cx, int32_t cz);
    bool (*removePluginChunkTicket)(const char* pluginName, const char* dimension, int32_t cx, int32_t cz);
    size_t (*getChunkEntities)(const char* dimension, int32_t chunkX, int32_t chunkZ,
                               MantleEntitySnapshot* outArray, size_t maxCount);
    size_t (*getLoadedEntities)(const char* dimension, MantleEntitySnapshot* outArray, size_t maxCount);
    int32_t (*getSpawnRadius)(void);
    bool (*setSpawnRadius)(int32_t radius);
    int32_t (*getDifficulty)(void);
    bool (*setDifficulty)(int32_t difficulty);
    int32_t (*getMoonPhase)(void);
    bool (*strikeLightning)(const char* dimension, double x, double y, double z, bool effectOnly);
    bool (*breakBlockNaturally)(const char* dimension, int32_t x, int32_t y, int32_t z);
    int32_t (*getContainerSize)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*clearContainer)(const char* dimension, int32_t x, int32_t y, int32_t z);
    size_t (*getContainerItems)(const char* dimension, int32_t x, int32_t y, int32_t z,
                                MantleSlotItem* outItems, size_t maxCount);
    bool (*spawnParticleEx)(const char* dimension, const char* particleId,
                            double x, double y, double z, const char* molangVarsJson);
    bool (*copyRegion)(const char* srcDim, int32_t minX, int32_t minY, int32_t minZ,
                       int32_t maxX, int32_t maxY, int32_t maxZ,
                       const char* dstDim, int32_t dstX, int32_t dstY, int32_t dstZ);
    size_t (*rollLootTable)(const char* lootTableId, MantleSlotItem* outItems, size_t maxCount);
    size_t (*getBlocksInVolume)(const char* dimension, int32_t minX, int32_t minY, int32_t minZ,
                                int32_t maxX, int32_t maxY, int32_t maxZ, const char* filterBlockId);
    bool (*containsBlock)(const char* dimension, int32_t minX, int32_t minY, int32_t minZ,
                          int32_t maxX, int32_t maxY, int32_t maxZ, const char* blockId);
    bool (*setStorm)(const char* dimension, bool storm);
    bool (*clearWeather)(const char* dimension);
    // Registry Helpers (API-U105, API-U122)
    size_t (*getItemTags)(const char* itemId, MantleStringVisitorCallback cb, void* userData);
    bool (*hasItemTag)(const char* itemId, const char* tag);
    size_t (*getBlockTags)(const char* blockId, MantleStringVisitorCallback cb, void* userData);
    bool (*hasBlockTag)(const char* blockId, const char* tag);
    int32_t (*getItemMaxStackSize)(const char* itemId);
    size_t (*getRegisteredItems)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getRegisteredBlocks)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getRegisteredEntities)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getRegisteredEffects)(MantleStringVisitorCallback cb, void* userData);

    // Extended World, Chunk, BlockActor, Dragon, Raid & Gamerule Helpers
    bool (*isSlimeChunk)(int32_t chunkX, int32_t chunkZ);
    int64_t (*spawnFirework)(const char* dimension, double x, double y, double z, const char* configJson);
    int64_t (*spawnAreaEffectCloud)(const char* dimension, double x, double y, double z, const char* effectId,
                                    float radius, int32_t durationTicks);
    int64_t (*spawnFallingBlock)(const char* dimension, double x, double y, double z, const char* blockId);
    bool (*locateNearestStructure)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* structureId,
                                   int32_t* outX, int32_t* outZ);
    bool (*locateNearestBiome)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* biomeId,
                               int32_t* outX, int32_t* outZ);
    int32_t (*getDayCount)(const char* dimension);
    bool (*isDay)(const char* dimension);
    bool (*isNight)(const char* dimension);
    bool (*getBlockActorStateJson)(const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize);
    bool (*setBlockActorStateJson)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* stateJson);
    bool (*getDragonBattle)(char* outJson, size_t bufSize);
    bool (*initiateDragonRespawn)(void);
    bool (*getEndPortalLocation)(int32_t* outX, int32_t* outY, int32_t* outZ);
    bool (*locateNearestRaid)(const char* dimension, int32_t x, int32_t y, int32_t z, int32_t* outX, int32_t* outZ);
    bool (*getRaidInfo)(const char* dimension, int32_t x, int32_t y, int32_t z, char* outJson, size_t bufSize);
    bool (*cancelRaid)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*generateTree)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* treeType);
    bool (*placeFeature)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* featureId);
    int32_t (*getBlockLightEmission)(const char* blockId);
    int32_t (*getBlockOpacity)(const char* blockId);
    size_t (*getPistonPushReaction)(const char* blockId, char* outBuf, size_t bufSize);
    float (*getBiomeTemperature)(const char* dimension, int32_t x, int32_t y, int32_t z);
    float (*getBiomeRainfall)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*setGameRuleBool)(const char* ruleName, bool value);
    bool (*setGameRuleInt)(const char* ruleName, int32_t value);
    bool (*getGameRuleBool)(const char* ruleName, bool* outValue);
    bool (*getGameRuleInt)(const char* ruleName, int32_t* outValue);
    bool (*isHardcore)(void);
    bool (*setHardcore)(bool hardcore);
    size_t (*getWorldGeneratorType)(char* outBuf, size_t bufSize);
    bool (*isBlockOccluding)(const char* blockId);
    bool (*isBlockReplaceable)(const char* blockId);
    bool (*simulateRandomTick)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*isSpawnChunk)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    bool (*getWorldSpawnChunk)(const char* dimension, int32_t* outChunkX, int32_t* outChunkZ);
    bool (*getBlockMapColor)(const char* dimension, int32_t x, int32_t y, int32_t z,
                             uint8_t* outR, uint8_t* outG, uint8_t* outB);
    size_t (*getLivingEntityCount)(const char* dimension);
    size_t (*getChunkEntityCount)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    size_t (*getSavedStructures)(MantleStringVisitorCallback cb, void* userData);
    bool (*deleteStructure)(const char* name);
    bool (*isChunkForceLoaded)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    size_t (*getBlockStatePropertyNames)(const char* blockId, MantleStringVisitorCallback cb, void* userData);
    bool (*setChunkBiome)(const char* dimension, int32_t chunkX, int32_t chunkZ, const char* biomeId);
    size_t (*getGameRulesList)(MantleStringVisitorCallback cb, void* userData);
    bool (*isDifficultyLocked)(void);
    bool (*setDifficultyLocked)(bool locked);
    int64_t (*getChunkInhabitedTime)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    bool (*setChunkInhabitedTime)(const char* dimension, int32_t chunkX, int32_t chunkZ, int64_t ticks);
    bool (*getSignLines)(const char* dimension, int32_t x, int32_t y, int32_t z, bool backSide,
                         char* outL1, char* outL2, char* outL3, char* outL4, size_t lineSize);
    bool (*setSignLines)(const char* dimension, int32_t x, int32_t y, int32_t z, bool backSide,
                         const char* l1, const char* l2, const char* l3, const char* l4);
    bool (*getBeaconState)(const char* dimension, int32_t x, int32_t y, int32_t z,
                           int32_t* outPrimary, int32_t* outSecondary, int32_t* outTier);
    size_t (*getJukeboxRecord)(const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize);
    bool (*setJukeboxRecord)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* itemId);
    bool (*getCampfireItem)(const char* dimension, int32_t x, int32_t y, int32_t z, int32_t slot,
                            char* outItemId, size_t itemSize, int32_t* outCookTicks);
    bool (*setCampfireItem)(const char* dimension, int32_t x, int32_t y, int32_t z, int32_t slot,
                            const char* itemId, int32_t cookTicks);
    int64_t (*getChunkLoadedAtTick)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    // Dynamic Custom Dimension Registry (Mojang 1.26.50+ Custom Dimensions)
    bool (*registerCustomDimension)(const char* dimensionId, int32_t numericId);
    bool (*unregisterCustomDimension)(const char* dimensionId);
    int32_t (*getDimensionNumericId)(const char* dimensionId);
} MantleWorldApi;

// @stability stable  @backend hybrid (native + bridge)
typedef struct MantleEntityApi {
    uint32_t structSize;
    // API-01: spawn() mengembalikan int64_t ActorUniqueID (0 jika gagal)
    int64_t (*spawn)(const char* dimension, const char* entityTypeId,
                     double x, double y, double z, const char* nameTag);
    bool (*remove)(const char* entityId);
    bool (*setNameTag)(const char* entityId, const char* nameTag);
    bool (*teleport)(const char* entityId, const char* dimension, double x, double y, double z);
    bool (*queryInRadius)(const char* dimension, double x, double y, double z,
                          double radius, MantleEntitiesQueryCallback cb, void* userData);

    // Sync Query (API-18)
    size_t (*queryInRadiusSync)(const char* dimension, double x, double y, double z,
                                double radius, MantleEntitySnapshot* outArray, size_t maxCount);

    // Attributes, AI & Physics Control (API-23)
    bool (*getAttribute)(int64_t uniqueId, const char* attributeName, float* outValue);
    bool (*setAttribute)(int64_t uniqueId, const char* attributeName, float value);
    bool (*setAI)(int64_t uniqueId, bool enabled);
    bool (*hasAI)(int64_t uniqueId);
    bool (*setGravity)(int64_t uniqueId, bool enabled);
    bool (*setSilent)(int64_t uniqueId, bool silent);
    bool (*setVelocity)(int64_t uniqueId, float vx, float vy, float vz);
    bool (*getVelocity)(int64_t uniqueId, float* outVx, float* outVy, float* outVz);
    bool (*setFireTicks)(int64_t uniqueId, int32_t ticks);
    bool (*lookAt)(int64_t uniqueId, double x, double y, double z);

    // Hierarchy, Scoreboard Tags & Equipment (API-31)
    bool (*addPassenger)(int64_t vehicleUniqueId, int64_t passengerUniqueId);
    bool (*ejectPassengers)(int64_t vehicleUniqueId);
    bool (*addScoreboardTag)(int64_t uniqueId, const char* tag);
    bool (*removeScoreboardTag)(int64_t uniqueId, const char* tag);
    bool (*hasScoreboardTag)(int64_t uniqueId, const char* tag);
    bool (*setEntityEquipment)(int64_t uniqueId, MantleEquipmentSlot slot, const MantleItemStack* item);

    // Batch 2: Bridge @minecraft/server P0 Entity APIs (API-U29..U32, U34, U113, U114)
    bool (*damageEntity)(int64_t uniqueId, float amount, const char* cause, int64_t attackerUniqueId);
    bool (*triggerEntityEvent)(int64_t uniqueId, const char* eventName);
    bool (*playAnimation)(int64_t uniqueId, const char* animation, const char* controller, float blendOutTime);
    bool (*addEntityEffect)(int64_t uniqueId, const char* effectId, int32_t durationSec,
                            int32_t amplifier, bool showParticles);
    bool (*removeEntityEffect)(int64_t uniqueId, const char* effectId);
    bool (*clearEntityEffects)(int64_t uniqueId);
    bool (*hasEntityEffect)(int64_t uniqueId, const char* effectId);
    size_t (*getEntityEffects)(int64_t uniqueId, MantleEffectInfo* outArray, size_t maxCount);
    bool (*getEntityEquipment)(int64_t uniqueId, MantleEquipmentSlot slot, MantleSlotItem* outSlotItem);
    bool (*setEntityRotation)(int64_t uniqueId, float yaw, float pitch);
    bool (*getEntityRotation)(int64_t uniqueId, float* outYaw, float* outPitch);

    // Batch 3A: Entity State, Vitals, Persistence, Invulnerable, Visibility & FloatingText (API-U28, U33, U35, U196)
    bool (*getEntityState)(int64_t uniqueId, MantleEntitySnapshot* outSnapshot);
    bool (*isEntityValid)(int64_t uniqueId);
    bool (*setEntityHealth)(int64_t uniqueId, float health);
    bool (*setEntityMaxHealth)(int64_t uniqueId, float maxHealth);
    bool (*setPersistent)(int64_t uniqueId, bool persistent);
    bool (*setInvulnerable)(int64_t uniqueId, bool invulnerable);
    bool (*setInvisible)(int64_t uniqueId, bool invisible);
    bool (*isInvisible)(int64_t uniqueId);
    bool (*setCustomNameVisible)(int64_t uniqueId, bool visible);
    int64_t (*spawnFloatingText)(const char* viewerOrNull, const char* dimension,
                                 double x, double y, double z, const char* text);
    bool (*updateFloatingText)(int64_t holoId, const char* text);
    bool (*removeFloatingText)(int64_t holoId);

    // Batch 3B: Entity NBT & Mob Target Control (API-U149, API-U150)
    size_t (*getEntityNbt)(int64_t uniqueId, char* outBuf, size_t bufSize);
    bool (*setEntityNbt)(int64_t uniqueId, const char* nbtBase64);
    int64_t (*getMobTarget)(int64_t mobUniqueId);
    bool (*setMobTarget)(int64_t mobUniqueId, int64_t targetUniqueId);

    // P1 Batch 3: Entity Collidable Toggle & Cached Spawn Reason (API-U42, API-U366)
    bool (*setCollidable)(int64_t uniqueId, bool collidable);
    MantleSpawnReason (*getEntitySpawnReason)(int64_t uniqueId);

    // P1 Native Batch 4: All 13 Remaining MantleEntityApi Native Controls (100% Entity P1 Done!)
    // (API-U151, U152, U154, U177, U197, U198, U222, U223, U240, U267, U385, U387, U459)
    bool (*moveEntityTo)(int64_t mobId, double x, double y, double z, float speed);
    bool (*hasLineOfSight)(int64_t entityId, int64_t targetId);
    bool (*setItemPickupDelay)(int64_t itemEntityId, int32_t ticks);
    bool (*setItemOwner)(int64_t itemEntityId, const char* xuid);
    bool (*setVillagerProfession)(int64_t entityId, int32_t profession);
    bool (*setVillagerLevel)(int64_t entityId, int32_t level);
    bool (*setVillagerExperience)(int64_t entityId, int32_t xp);
    bool (*setVillagerBiomeType)(int64_t entityId, int32_t biomeType);
    bool (*isSilent)(int64_t uniqueId);
    float (*getEntityMaxHealth)(int64_t uniqueId);
    int32_t (*getEntityAge)(int64_t uniqueId);
    bool (*setEntityAge)(int64_t uniqueId, int32_t ageTicks);
    size_t (*getNearbyEntitiesBox)(int64_t entityId, double rx, double ry, double rz,
                                   MantleEntitySnapshot* outArray, size_t maxCount);
    bool (*ejectVehicle)(int64_t passengerUniqueId);
    bool (*isEntityDead)(int64_t uniqueId);
    bool (*isEntityOnGround)(int64_t uniqueId);
    bool (*setArmorStandFlags)(int64_t entityId, bool isSmall, bool showArms, bool isMarker, bool noBasePlate);
    bool (*getEntityGravity)(int64_t uniqueId);
    bool (*isEntitySwimming)(int64_t uniqueId);
    bool (*isEntityGliding)(int64_t uniqueId);
    bool (*isEntityInLava)(int64_t uniqueId);
    bool (*setSitting)(int64_t entityId, bool sitting);
    bool (*setTamed)(int64_t entityId, bool tamed);
    bool (*setSaddled)(int64_t entityId, bool saddled);
    size_t (*getEntityEquipmentAll)(int64_t uniqueId, MantleSlotItem* out6);
    bool (*setEntityEquipmentAll)(int64_t uniqueId, const MantleItemStack* items6);
    bool (*setMobFollowRange)(int64_t uniqueId, float range);
    bool (*setEntityAttackDamage)(int64_t uniqueId, float damage);
    bool (*setEntityArmor)(int64_t uniqueId, float armor);
    bool (*setEntityKnockbackRes)(int64_t uniqueId, float resistance);
    bool (*setArmorStandLockedSlots)(int64_t entityId, uint32_t slotMask);

    // P1 Final Batch (Hybrid U41, U307, U360 + Bridge U36, U37, U38, U39, U40, U115, U137)
    bool (*setEntityScale)(int64_t uniqueId, float scale);
    bool (*setBaby)(int64_t uniqueId, bool baby);
    bool (*extinguishFire)(int64_t uniqueId);
    size_t (*getLastDamageCause)(int64_t uniqueId, char* outBuf, size_t bufSize);
    int64_t (*spawnEntityWithEquipment)(const char* dimension, const char* typeId,
                                        double x, double y, double z, const char* nameTag,
                                        const MantleItemStack* equipment6);
    size_t (*getEntityTypeCategory)(const char* typeId, char* outBuf, size_t bufSize);
    bool (*isEntityAlive)(int64_t uniqueId);
    int64_t (*launchProjectile)(int64_t shooterId, const char* projectileTypeId, float vx, float vy, float vz);
    int64_t (*getOwner)(int64_t uniqueId);
    bool (*setOwner)(int64_t uniqueId, int64_t ownerId);
    bool (*setLeashHolder)(int64_t uniqueId, int64_t holderId);
    size_t (*getPassengers)(int64_t uniqueId, int64_t* outIds, size_t maxCount);
    int64_t (*getVehicle)(int64_t uniqueId);
    bool (*setEntityVariant)(int64_t uniqueId, int32_t variant);
    bool (*setEntityColor)(int64_t uniqueId, int32_t color);
    bool (*setArmorStandPoseIndex)(int64_t uniqueId, int32_t poseIndex);
    bool (*getItemEntityStack)(int64_t itemEntityId, MantleSlotItem* outSlotItem);
    bool (*getEntityBoundingBox)(int64_t uniqueId, MantleAABB* outBox);
    bool (*getEntityHeadLocation)(int64_t uniqueId, double* outX, double* outY, double* outZ);
    bool (*getViewDirection)(int64_t uniqueId, float* outDx, float* outDy, float* outDz);
    bool (*applyImpulse)(int64_t uniqueId, float vx, float vy, float vz);
    bool (*clearVelocity)(int64_t uniqueId);
    bool (*isEntityInWater)(int64_t uniqueId);

    // Extended Entity & Mob State Controls
    bool (*setFuseTicks)(int64_t tntId, int32_t ticks);
    bool (*setCreeperPowered)(int64_t creeperId, bool powered);
    bool (*getEntityHomePos)(int64_t uniqueId, int32_t* outX, int32_t* outY, int32_t* outZ);
    bool (*setEntityHomePos)(int64_t uniqueId, int32_t x, int32_t y, int32_t z);
    bool (*getVillagerJobSite)(int64_t villagerId, int32_t* outX, int32_t* outY, int32_t* outZ);
    bool (*setProjectileDamage)(int64_t projectileId, float damage);
    bool (*setArrowPierceLevel)(int64_t arrowId, int32_t level);
    bool (*setProjectileCritical)(int64_t projectileId, bool critical);
    bool (*setCreeperIgnited)(int64_t creeperId, bool ignited);
    bool (*explodeCreeperNow)(int64_t creeperId);
    bool (*setEndermanCarriedBlock)(int64_t endermanId, const char* blockId);
    bool (*setWolfCollarColor)(int64_t wolfId, int32_t color);
    bool (*setWolfAngry)(int64_t wolfId, bool angry);
    bool (*setShulkerPeek)(int64_t shulkerId, float peek);
    bool (*setBeeAnger)(int64_t beeId, int32_t ticks);
    bool (*isInsideVehicle)(int64_t uniqueId);
    bool (*isVehicleEmpty)(int64_t vehicleId);
    bool (*setIronGolemPlayerCreated)(int64_t golemId, bool playerCreated);
    bool (*setSlimeSize)(int64_t entityId, int32_t size);
    bool (*setPhantomSize)(int64_t entityId, int32_t size);
    bool (*setWardenAnger)(int64_t wardenId, int64_t targetId, int32_t anger);
    bool (*setPiglinZombificationImmune)(int64_t entityId, bool immune);
    bool (*setGuardianElder)(int64_t entityId, bool elder);
    bool (*setSheared)(int64_t entityId, bool sheared);
    bool (*setEntityNoClip)(int64_t entityId, bool noClip);
    size_t (*getEntityCategory)(int64_t uniqueId, char* outBuf, size_t bufSize);
    bool (*setCustomProjectileVelocity)(int64_t projectileId, float vx, float vy, float vz);
    int64_t (*getProjectileShooter)(int64_t projectileId);
    bool (*isProjectileInGround)(int64_t projectileId);
    size_t (*getPaintingMotif)(int64_t entityId, char* outBuf, size_t bufSize);
    bool (*setPaintingMotif)(int64_t entityId, const char* motifName);
    bool (*setMinecartMaxSpeed)(int64_t minecartId, float maxSpeed);
    bool (*setMinecartDisplayBlock)(int64_t minecartId, const char* blockId);
    bool (*setArrowPickupStatus)(int64_t arrowId, int32_t status);
    bool (*restockVillagerTrades)(int64_t villagerId);
    bool (*setEndermanScreaming)(int64_t entityId, bool screaming);
    bool (*setShulkerColor)(int64_t shulkerId, int32_t color);
    bool (*setTropicalFishVariant)(int64_t fishId, int32_t variant);
    bool (*setHorseStyle)(int64_t horseId, int32_t style);
    int32_t (*getEntityTicksLived)(int64_t uniqueId);
    bool (*setEntityTicksLived)(int64_t uniqueId, int32_t ticks);
    bool (*isEntityPersistent)(int64_t uniqueId);
    bool (*setMobAware)(int64_t uniqueId, bool aware);
    bool (*setAllayDancing)(int64_t allayId, bool dancing);
    bool (*setSnifferState)(int64_t snifferId, int32_t state);
    bool (*setArmadilloState)(int64_t armadilloId, int32_t state);
    bool (*setCamelDashing)(int64_t camelId, bool dashing);
    int32_t (*getEntityAirSupply)(int64_t uniqueId);
    bool (*setEntityMaxAirSupply)(int64_t uniqueId, int32_t maxTicks);
    bool (*setGuardianLaserTarget)(int64_t guardianId, int64_t targetId);
    bool (*setVexLifeTicks)(int64_t vexId, int32_t ticks);
    bool (*setGoatScreaming)(int64_t goatId, bool screaming);
    bool (*setGoatHorns)(int64_t goatId, bool leftHorn, bool rightHorn);
    bool (*setBeeNectar)(int64_t beeId, bool hasNectar);
    bool (*setBeeStung)(int64_t beeId, bool hasStung);
    bool (*setEntityFireImmune)(int64_t uniqueId, bool immune);
    bool (*isEntityFireImmune)(int64_t uniqueId);
    bool (*setEndCrystalShowBase)(int64_t crystalId, bool showBase);
    bool (*setEndCrystalBeamTarget)(int64_t crystalId, int32_t x, int32_t y, int32_t z);
    bool (*setFallingBlockDropItem)(int64_t fallingId, bool dropItem);
    int32_t (*getEntityVariant)(int64_t uniqueId);
    int32_t (*getEntityColor)(int64_t uniqueId);
    bool (*addEntityVelocity)(int64_t uniqueId, float dvx, float dvy, float dvz);
    bool (*detonateFirework)(int64_t fireworkId);
    bool (*setFireworkShotAtAngle)(int64_t fireworkId, bool shotAtAngle);
    bool (*setArrowKnockbackStrength)(int64_t arrowId, int32_t level);
    bool (*setWitherInvulTicks)(int64_t witherId, int32_t ticks);
    size_t (*getEntityPassengersRecursive)(int64_t uniqueId, int64_t* outIds, size_t maxCount);
    size_t (*getEntityFacing)(int64_t uniqueId, char* outBuf, size_t bufSize);
    bool (*teleportWithVelocity)(int64_t uniqueId, const char* dimension, double x, double y, double z,
                                 float vx, float vy, float vz);
    bool (*setMobTargetPlayer)(int64_t mobId, const char* playerName);
    bool (*setThrownPotionEffect)(int64_t potionId, const char* effectId, int32_t durationTicks, int32_t amplifier);
    bool (*setZombieVillagerConversionTime)(int64_t entityId, int32_t ticks);
    bool (*setCreeperExplosionRadius)(int64_t creeperId, float radius);
    bool (*setEntityHitboxSize)(int64_t entityId, float width, float height);
    bool (*getEntityHitboxSize)(int64_t entityId, float* outWidth, float* outHeight);
    bool (*isEntityLookingAt)(int64_t entityId, double x, double y, double z, float maxAngleDeg);
    double (*getEntityDistanceSq)(int64_t entityIdA, int64_t entityIdB);
    bool (*setVillagerWillingToBreed)(int64_t villagerId, bool willing);
    bool (*setTntSourceEntity)(int64_t tntId, int64_t sourceEntityId);
    bool (*setEndermanTeleportDisabled)(int64_t endermanId, bool disabled);
    float (*getAttributeBase)(int64_t uniqueId, const char* attrName);
    bool (*resetAttribute)(int64_t uniqueId, const char* attrName);
    double (*getEntitySpeed)(int64_t uniqueId);
    bool (*isEntityMoving)(int64_t uniqueId);
} MantleEntityApi;

// @stability stable  @backend hybrid (native packets + bridge fallback)
typedef struct MantleUiApi {
    uint32_t structSize;
    bool (*isNativeUiPacketsAvailable)(void);
    uint64_t (*showActionForm)(const char* playerName, const char* title, const char* body,
                               const MantleActionFormButton* buttons, size_t buttonCount,
                               MantleFormResponseCallback cb, void* userData);
    uint64_t (*showMessageForm)(const char* playerName, const char* title, const char* body,
                                const char* button1, const char* button2,
                                MantleFormResponseCallback cb, void* userData);
    uint64_t (*showModalForm)(const char* playerName, const char* title, const char* fieldsJson,
                              MantleFormResponseCallback cb, void* userData);
    bool (*setBossBar)(const char* playerName, const char* barId, const char* title,
                       float percent, MantleBossBarColor color);
    bool (*removeBossBar)(const char* playerName, const char* barId);

    // Camera, Fog & Virtual Chest GUI (API-13)
    bool (*setCameraFade)(const char* playerName, float fadeInSec, float holdSec, float fadeOutSec,
                          uint8_t r, uint8_t g, uint8_t b);
    bool (*setCameraPreset)(const char* playerName, const char* presetId, const char* optionsJson);
    bool (*cameraShake)(const char* playerName, float intensity, float durationSec, const char* shakeType);
    bool (*pushFog)(const char* playerName, const char* fogId, const char* userProvidedId);
    bool (*popFog)(const char* playerName, const char* userProvidedId);
    uint64_t (*openVirtualChest)(const char* playerName, const char* title, int32_t size,
                                 const MantleItemStack* initialItems, size_t itemCount,
                                 MantleVirtualChestClickCallback onClick,
                                 MantleVirtualChestCloseCallback onClose, void* userData);
    bool (*updateVirtualChestSlot)(uint64_t chestId, int32_t slot, const MantleItemStack* item);
    bool (*closeVirtualChest)(uint64_t chestId);

    // Batch 1C: Structured ModalForm Builder (API-U128)
    uint64_t (*showModalFormFields)(const char* playerName, const char* title,
                                    const MantleModalFormField* fields, size_t fieldCount,
                                    MantleFormResponseCallback cb, void* userData);

    // Batch 2: Bridge @minecraft/server P0 UI/Camera/HUD APIs (API-U88, API-U89)
    bool (*clearCamera)(const char* playerName);
    bool (*clearTitle)(const char* playerName);
    bool (*setHudVisibility)(const char* playerName, uint32_t hudElementMask, bool visible);

    // P1 Batch 3: Global BossBar & DarkenSky (API-U90)
    bool (*setBossBarGlobal)(const char* barId, const char* title, float percent, MantleBossBarColor color);
    bool (*removeBossBarGlobal)(const char* barId);
    bool (*setBossBarDarkenSky)(const char* barId, bool darkenSky);

    // P1 Native Batch 4: Virtual Containers, Villager Merchant & Editors (API-U92, U153, U167 — 100% UI P1 Done!)
    uint64_t (*openVirtualContainer)(const char* playerName, const char* containerType,
                                     const char* title, int32_t size,
                                     const MantleItemStack* initialItems, size_t itemCount,
                                     MantleVirtualChestClickCallback onClick,
                                     MantleVirtualChestCloseCallback onClose, void* userData);
    size_t (*getVillagerRecipes)(int64_t entityId, char* outBuf, size_t bufSize);
    bool (*setVillagerRecipes)(int64_t entityId, const char* recipesJson);
    bool (*openMerchant)(const char* playerName, int64_t entityId, const char* title);
    bool (*openVirtualWorkbench)(const char* playerName);
    bool (*openVirtualAnvil)(const char* playerName);
    bool (*openSignEditor)(const char* playerName, int32_t x, int32_t y, int32_t z, bool backSide);

    // P1 Final Batch (Hybrid U91 + Bridge U133, U299)
    bool (*openNpcDialogue)(const char* playerName, int64_t entityId, const char* scene,
                            const char* title, const char* body, const char* buttonsJson);
    bool (*setCameraEase)(const char* playerName, const char* easeType, float durationSec,
                          double posX, double posY, double posZ,
                          double faceX, double faceY, double faceZ);
    bool (*clearFog)(const char* playerName);
    bool (*resetAllBossBars)(const char* playerName);

    // Extended UI: Map Rendering, Subtitle Update, BossBar & Toast Helpers
    bool (*createMap)(int64_t mapId, int32_t width, int32_t height, const uint8_t* rgbaData, size_t dataSize);
    bool (*sendMapData)(const char* playerName, int64_t mapId, const uint8_t* rgbaData, size_t dataSize);
    bool (*updateTitleSubtitle)(const char* playerName, const char* subtitle);
    uint64_t (*showActionFormWithCloseReason)(const char* playerName, const char* title, const char* body,
                                              const MantleActionFormButton* buttons, size_t buttonCount,
                                              MantleFormResponseCallback cb, void* userData);
    bool (*isFormPending)(const char* playerName);
    bool (*broadcastToast)(const char* title, const char* body);
    bool (*sendMiniActionBar)(const char* playerName, const char* miniText);
    bool (*updateBossBarPercent)(const char* barId, float percent);
    bool (*updateBossBarTitle)(const char* barId, const char* title);
} MantleUiApi;

// @stability stable  @backend hybrid (native packets + bridge fallback)
typedef struct MantleScoreboardApi {
    uint32_t structSize;
    bool (*setSidebar)(const char* playerName, const char* title,
                       const char* const* lines, size_t lineCount);
    bool (*clearSidebar)(const char* playerName);
    bool (*queryScore)(const char* objective, const char* target,
                       MantleScoreQueryCallback cb, void* userData);
    bool (*setScore)(const char* objective, const char* target, int32_t score);

    // BelowName & List Display (API-14)
    bool (*setBelowName)(const char* objective, const char* displayName);
    bool (*clearBelowName)(void);
    bool (*setListScore)(const char* objective, const char* displayName, bool ascending);

    // Batch 2: Bridge @minecraft/server P0 Scoreboard APIs (API-U85)
    bool (*createObjective)(const char* objective, const char* displayName);
    bool (*removeObjective)(const char* objective);
    bool (*addScore)(const char* objective, const char* target, int32_t delta);
    bool (*resetScore)(const char* objective, const char* target);
    size_t (*getObjectiveScores)(const char* objective, MantleScoreEntryVisitorCallback cb, void* userData);

    // Batch 3A: Sync Scoreboard Read & Display Slot (API-U226)
    bool (*getScoreSync)(const char* objective, const char* target, int32_t* outScore);
    size_t (*getObjectiveList)(MantleStringVisitorCallback cb, void* userData);
    bool (*setDisplaySlot)(const char* slotName, const char* objective, bool ascending);

    // P1 Batch 3: Flicker-Free Sidebar Line Diff Update (API-U86)
    bool (*updateSidebarLine)(const char* playerName, int32_t lineIndex, const char* text);

    // P1 Batch 4: Full Team Primitives Lifecycle (API-U87, API-U372)
    bool (*createTeam)(const char* teamName, const char* prefix, const char* suffix, bool friendlyFire);
    bool (*addTeamEntry)(const char* teamName, const char* entry);
    bool (*removeTeam)(const char* teamName);
    bool (*removeTeamEntry)(const char* teamName, const char* entry);
    size_t (*getTeamEntries)(const char* teamName, MantleStringVisitorCallback cb, void* userData);
    bool (*getTeamInfo)(const char* teamName, char* outPrefix, size_t prefixSize,
                        char* outSuffix, size_t suffixSize, bool* outFriendlyFire);

    // Native Scoreboard/Sidebar Packet Diagnostics
    bool (*isNativeScoreboardPacketsAvailable)(void);
} MantleScoreboardApi;

// @stability stable  @backend hybrid (bridge scriptevent + pure cross-plugin)
typedef struct MantleMessengerApi {
    uint32_t structSize;
    bool (*sendScriptEvent)(const char* eventId, const char* message);
    uint64_t (*registerIncomingChannel)(const char* channel, MantlePluginMessageCallback cb, void* userData);
    bool (*unregisterIncomingChannel)(uint64_t registrationId);

    // P1 Batch 4: Cross-Plugin Lightweight Messaging (API-U95)
    bool (*sendCrossPluginMessage)(const char* targetPlugin, const char* channel,
                                   const char* payload, size_t size);

    // Messaging Channel Inspection
    size_t (*listRegisteredChannels)(MantleStringVisitorCallback cb, void* userData);
    bool (*isChannelRegistered)(const char* channel);
} MantleMessengerApi;

// @stability stable  @backend pure
typedef struct MantleDiagnosticsApi {
    uint32_t structSize;
    void (*getStats)(MantleStatsSnapshot* outStats);
    bool (*triggerMemoryTrim)(void);
    uint64_t (*onMsptWarn)(MantleMsptWarnCallback cb, void* userData);
    size_t (*getLatestWorldJson)(char* outBuf, size_t bufSize);
    bool (*setServerMotd)(const char* motd, const char* subMotd);
    bool (*setMaxPlayers)(int32_t maxPlayers);
    const char* (*getPluginDataDir)(const char* pluginName, char* outBuf, size_t bufSize);
    bool (*isNativePreDamageAvailable)(void);
    bool (*isNativePreLoginAvailable)(void);
    bool (*isNativeAntiDupeAvailable)(void);
    // API Debug & Diagnostics Helpers (appended at end, MantleAPI v1 ABI compatible)
    bool (*isApiDebugEnabled)(void);
    size_t (*getLastApiError)(char* outBuf, size_t bufSize);
    void (*traceCustom)(const char* pluginName, const char* tag, const char* detail);
    size_t (*getApiDebugSnapshotJson)(char* outBuf, size_t bufSize);

    // Batch 1A: Unified Capability Query, Shutdown & Server Metadata (API-U97)
    bool (*hasCapability)(MantleCapability cap);
    bool (*shutdown)(const char* reason);
    size_t (*getBdsVersion)(char* outBuf, size_t bufSize);
    int32_t (*getMaxPlayers)(void);

    // Batch 1C: Spark Profiler Span Integration (API-U96)
    uint64_t (*beginProfileSpan)(const char* pluginName, const char* spanName);
    double (*endProfileSpan)(uint64_t spanId);

    // P1 Batch 1: TPS History, Safe Plugin Paths, Runtime Props & Scalar Status (API-U98, U127, U212, U337)
    bool (*getTpsHistory)(double* out10s, double* out1m, double* out5m);
    size_t (*getTickTimesNs)(uint64_t* outBuf, size_t maxCount);
    size_t (*getServerProperty)(const char* key, char* outBuf, size_t bufSize);
    const char* (*resolveSafePluginPath)(const char* pluginName, const char* relPath, char* outBuf, size_t bufSize);
    const char* (*ensurePluginSubDir)(const char* pluginName, const char* relSubDir, char* outBuf, size_t bufSize);
    int32_t (*getViewDistance)(void);
    int32_t (*getSimulationDistance)(void);
    int32_t (*getServerPort)(void);
    size_t (*getServerIp)(char* outBuf, size_t bufSize);
    int32_t (*getOnlinePlayerCount)(void);
    int32_t (*getLoadedDimensionsCount)(void);
    bool (*isServerStopping)(void);

    // P1 Batch 2: Live Reload Helpers (API-U213)
    bool (*reloadWhitelist)(void);
    bool (*reloadPermissions)(void);
    bool (*reloadRecipes)(void);

    // P1 Batch 3: Entity Counts By Type & Memory Breakdown (API-U99)
    size_t (*getLoadedEntityCountsByType)(MantleStringVisitorCallback cb, void* userData);
    bool (*getMemoryBreakdown)(double* outPrivateMb, double* outRssMb, double* outPeakMb, double* outSystemTotalMb);

    // P1 Batch 4: AOB Hook Status & Active Hook Listing (API-U279)
    bool (*getAobHookStatus)(const char* hookName, char* outBuf, size_t bufSize);
    size_t (*listActiveHooks)(MantleStringVisitorCallback cb, void* userData);

    // Extended Server Config, Tick Distribution & Telemetry Diagnostics
    int32_t (*getDefaultGamemode)(void);
    bool (*setDefaultGamemode)(int32_t gamemode);
    int32_t (*getIdleTimeout)(void);
    bool (*setIdleTimeout)(int32_t minutes);
    size_t (*getServerMotd)(char* outBuf, size_t bufSize);
    size_t (*getServerSubMotd)(char* outBuf, size_t bufSize);
    size_t (*getServerName)(char* outBuf, size_t bufSize);
    size_t (*getMantleConfigSummaryJson)(char* outBuf, size_t bufSize);
    bool (*reloadMantleConfig)(void);
    bool (*getSpawnLimits)(int32_t* outMonster, int32_t* outAnimal, int32_t* outWater, int32_t* outAmbient);
    bool (*getTickTimesSummary)(double* outMinMs, double* outP50Ms, double* outP95Ms, double* outP99Ms, double* outMaxMs);
    int64_t (*getWorldTimeMs)(void);
    size_t (*getPluginCount)(void);
    bool (*isAntiXrayEnabled)(void);
    double (*getNativeMemoryRssMb)(void);
    size_t (*getLoadedChunksTotalCount)(void);
    size_t (*getWorldSavePendingCount)(void);
    bool (*triggerAsyncWorldBackupSnapshot)(void);
    bool (*getWorldTimeDeltaStats)(double* outAvgDriftMs, double* outMaxDriftMs);
    bool (*isProfilerRunning)(void);
    size_t (*getWorldLoadedPlayerCount)(const char* dimension);
    bool (*getAobSignatureCacheStats)(size_t* outHits, size_t* outMisses);
    int64_t (*getServerStartEpochSec)(void);
    uint64_t (*getTotalPacketsProcessed)(void);

    // Unified Runtime Capability Inspection (Append-Only)
    // @stability stable  @backend pure
    bool (*hasCapabilityByName)(const char* capName);
    size_t (*listCapabilities)(MantleStringVisitorCallback cb, void* userData);
} MantleDiagnosticsApi;

typedef struct MantleUnsafeApi {
    uint32_t structSize;
    // Diblokir secara default oleh Safe API (allow_privileged_hooks: false)
    void* (*scanSignature)(const char* aobPattern);
    bool (*installHook)(void* target, void* detour, void** originalOut);
} MantleUnsafeApi;

// --- 5 Sub-Interface Domain Baru ---

// API-16: Persistent Data (Dynamic Properties World/Player/Entity)
// @stability stable  @backend pure
typedef struct MantleStorageApi {
    uint32_t structSize;
    bool (*setProperty)(MantleStorageScope scope, const char* targetId,
                        const char* key, const char* value);
    bool (*getProperty)(MantleStorageScope scope, const char* targetId,
                        const char* key, char* outBuf, size_t bufSize);
    bool (*removeProperty)(MantleStorageScope scope, const char* targetId,
                           const char* key);

    // Batch 1A: Prefix Inspection & Typed Persistent Data (API-U100, API-U101)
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

    // P1 Batch 1: Atomic Int64 Increment (API-U357)
    bool (*atomicIncrementInt64)(MantleStorageScope scope, const char* targetId,
                                 const char* key, int64_t delta, int64_t* outNewValue);

    // Storage Scope Export/Import, Target Listing & Property Copy
    size_t (*exportScopeJson)(MantleStorageScope scope, const char* targetId, char* outBuf, size_t bufSize);
    bool (*importScopeJson)(MantleStorageScope scope, const char* targetId, const char* jsonStr);
    size_t (*listPropertyTargets)(MantleStorageScope scope, MantleStringVisitorCallback cb, void* userData);
    size_t (*copyProperties)(MantleStorageScope scope, const char* srcTargetId, const char* dstTargetId,
                             const char* prefix);
} MantleStorageApi;

// API-17: Network Packet Hook (Safe Filtered Packet API)
// @stability stable  @backend native
typedef struct MantlePacketApi {
    uint32_t structSize;
    uint64_t (*onPacketReceive)(int32_t packetId, MantlePacketCallback cb,
                                MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPacketSend)(int32_t packetId, MantlePacketCallback cb,
                             MantleEventPriority priority, bool ignoreCancelled, void* userData);
    bool (*unregister)(uint64_t listenerId);

    // P1 Batch 1: Packet Listener Inspection (API-U418)
    size_t (*getRegisteredPacketListenerCount)(int32_t packetId);
    size_t (*clearPluginPacketListeners)(const char* pluginName);

    // P1 Native Batch 4: Raw Packet Send/Broadcast (API-U104 — 100% Packet P1 Done!)
    bool (*sendRawPacket)(const char* playerName, int32_t packetId, const uint8_t* payload, size_t size);
    bool (*broadcastRawPacket)(int32_t packetId, const uint8_t* payload, size_t size);

    // Network Flush & Per-Packet Statistics
    bool (*flushPlayerNetwork)(const char* playerName);
    bool (*getPacketStats)(int32_t packetId, uint64_t* outInbound, uint64_t* outOutbound);
} MantlePacketApi;

// API-28: Plugin Inspection & Built-in JSON/YAML Config Helper
// @stability stable  @backend pure
typedef struct MantlePluginApi {
    uint32_t structSize;
    bool (*getPluginInfo)(const char* pluginName, MantleLoadedPluginInfo* outInfo);
    bool (*isPluginEnabled)(const char* pluginName);
    size_t (*getLoadedPlugins)(MantleLoadedPluginInfo* outArray, size_t maxCount);

    uint64_t (*loadPluginConfig)(const char* pluginName, const char* fileName);
    bool (*saveDefaultConfig)(const char* pluginName, const char* fileName, const char* defaultContent);
    bool (*savePluginConfig)(uint64_t configHandle);
    void (*closePluginConfig)(uint64_t configHandle);

    bool (*getConfigString)(uint64_t configHandle, const char* keyPath,
                            const char* defaultVal, char* outBuf, size_t bufSize);
    int64_t (*getConfigInt)(uint64_t configHandle, const char* keyPath, int64_t defaultVal);
    double (*getConfigDouble)(uint64_t configHandle, const char* keyPath, double defaultVal);
    bool (*getConfigBool)(uint64_t configHandle, const char* keyPath, bool defaultVal);

    bool (*setConfigString)(uint64_t configHandle, const char* keyPath, const char* value);
    bool (*setConfigInt)(uint64_t configHandle, const char* keyPath, int64_t value);
    bool (*setConfigDouble)(uint64_t configHandle, const char* keyPath, double value);
    bool (*setConfigBool)(uint64_t configHandle, const char* keyPath, bool value);

    // Batch 1A: Advanced Config Helpers (API-U102, API-U130)
    bool (*hasConfigKey)(uint64_t configHandle, const char* keyPath);
    size_t (*getConfigStringList)(uint64_t configHandle, const char* keyPath,
                                  MantleStringVisitorCallback cb, void* userData);
    bool (*setConfigStringList)(uint64_t configHandle, const char* keyPath,
                                const char* const* items, size_t count);
    bool (*reloadPluginConfig)(uint64_t configHandle);
    size_t (*getConfigKeys)(uint64_t configHandle, const char* sectionPath,
                            MantleStringVisitorCallback cb, void* userData);
    bool (*removeConfigKey)(uint64_t configHandle, const char* keyPath);

    // P1 Batch 2: Config String Default & JSON Section Read/Write (API-U375)
    size_t (*getConfigStringDefault)(uint64_t configHandle, const char* keyPath,
                                     const char* defaultVal, char* outBuf, size_t bufSize);
    size_t (*getConfigSectionJson)(uint64_t configHandle, const char* sectionPath,
                                   char* outBuf, size_t bufSize);
    bool (*setConfigSectionJson)(uint64_t configHandle, const char* sectionPath,
                                 const char* jsonStr);

    // P1 Batch 5: Runtime Plugin Disable & Metrics (API-U103)
    bool (*disablePlugin)(const char* pluginName);
    bool (*getPluginMetrics)(const char* pluginName, uint64_t* outCpuUs,
                             size_t* outTaskCount, size_t* outListenerCount);

    // Plugin Version Checks, Dependency Graph & Safe Data File Helpers
    bool (*checkPluginVersion)(const char* pluginName, const char* minSemver);
    size_t (*getPluginDependencies)(const char* pluginName, MantleStringVisitorCallback cb, void* userData);
    size_t (*getPluginSoftDependencies)(const char* pluginName, MantleStringVisitorCallback cb, void* userData);
    size_t (*getPluginDescription)(const char* pluginName, char* outBuf, size_t bufSize);
    size_t (*getPluginLoadOrder)(MantleStringVisitorCallback cb, void* userData);
    size_t (*listPluginDataFiles)(const char* pluginName, const char* relSubDir,
                                  MantleStringVisitorCallback cb, void* userData);
    const char* (*getPluginConfigFilePath)(const char* pluginName, const char* fileName,
                                           char* outBuf, size_t bufSize);

    // Per-Plugin Ownership & Dev Hot-Reload Lifecycle (Append-Only)
    // @stability experimental  @backend pure
    bool (*loadPlugin)(const char* filename);
    bool (*unloadPlugin)(const char* pluginName);
    bool (*reloadPlugin)(const char* pluginName);
    size_t (*getOwnedResourceCount)(const char* pluginName);
} MantlePluginApi;

// API-29: Custom Recipe Registry
// @stability stable  @backend hybrid
typedef struct MantleRecipeApi {
    uint32_t structSize;
    bool (*addShapedRecipe)(const MantleShapedRecipe* recipe);
    bool (*addShapelessRecipe)(const MantleShapelessRecipe* recipe);
    bool (*addFurnaceRecipe)(const MantleFurnaceRecipe* recipe);
    bool (*removeRecipe)(const char* recipeId);
    bool (*syncRecipesToPlayer)(const char* playerName);

    // P1 Batch 2: Recipe Inspection & Clear (API-U187)
    size_t (*getRecipesForItem)(const char* itemId, MantleStringVisitorCallback cb, void* userData);
    size_t (*getAllRecipes)(MantleStringVisitorCallback cb, void* userData);
    size_t (*clearCustomRecipes)(void);

    // P1 Native Batch 4: Smithing/Stonecutter/Brewing & Vanilla Toggle (API-U186, U416 — 100% Recipe P1 Done!)
    bool (*addSmithingRecipe)(const char* recipeId, const char* baseItem, const char* additionItem,
                              const char* templateItem, const char* resultItem);
    bool (*addStonecutterRecipe)(const char* recipeId, const char* inputItem, const char* resultItem, int32_t resultCount);
    bool (*addBrewingRecipe)(const char* recipeId, const char* inputItem, const char* reagentItem, const char* outputItem);
    bool (*disableVanillaRecipe)(const char* recipeId);
    bool (*restoreVanillaRecipe)(const char* recipeId);

    // Recipe Book Discovery & Query Helpers
    bool (*discoverRecipe)(const char* playerName, const char* recipeId);
    bool (*undiscoverRecipe)(const char* playerName, const char* recipeId);
    bool (*hasRecipe)(const char* recipeId);
    size_t (*getCustomRecipeCount)(void);
} MantleRecipeApi;

// API-34: Rich Text Formatter (MiniMessage-style -> Bedrock section-sign)
// @stability stable  @backend pure
typedef struct MantleTextApi {
    uint32_t structSize;
    size_t (*formatMiniText)(const char* miniText, char* outBuf, size_t bufSize);
    size_t (*stripFormatting)(const char* text, char* outBuf, size_t bufSize);

    // Batch 1C: RawText JSON & Escape Helpers (API-U94)
    size_t (*toRawTextJson)(const char* miniText, char* outBuf, size_t bufSize);
    size_t (*escapeMiniText)(const char* plainText, char* outBuf, size_t bufSize);
    bool (*sendRawTextJson)(const char* playerName, const char* rawJson);

    // P1 Batch 1: Legacy Ampersand Codes & Batch Placeholders (API-U395, API-U449)
    size_t (*ampersandToSection)(const char* text, char* outBuf, size_t bufSize);
    size_t (*replacePlaceholders)(const char* text, const char* const* keys,
                                  const char* const* vals, size_t count,
                                  char* outBuf, size_t bufSize);

    // Formatting Width, Duration/Compact Number, Wrapping & Raw Translation Helpers
    size_t (*truncateFormatted)(const char* text, size_t maxVisibleChars, char* outBuf, size_t bufSize);
    size_t (*padCenterFormatted)(const char* text, size_t width, char* outBuf, size_t bufSize);
    size_t (*formatDurationMs)(int64_t durationMs, char* outBuf, size_t bufSize);
    size_t (*formatNumberCompact)(double value, char* outBuf, size_t bufSize);
    size_t (*parseMiniColor)(const char* text, char* outBuf, size_t bufSize);
    size_t (*formatBedrockRawTranslation)(const char* transKey, const char* const* args, size_t argCount,
                                          char* outBuf, size_t bufSize);
    size_t (*splitMiniTextLines)(const char* miniText, size_t maxLineWidth,
                                 MantleStringVisitorCallback cb, void* userData);
    size_t (*centerChatLine)(const char* text, int32_t lineWidthPx, char* outBuf, size_t bufSize);
    size_t (*stripLegacyAmpersand)(const char* text, char* outBuf, size_t bufSize);
} MantleTextApi;

// Async HTTP/1.1 Client Domain
// @stability stable  @backend pure (HTTP/1.1 + optional dlopen-OpenSSL HTTPS)
typedef struct MantleHttpApi {
    uint32_t structSize;
    uint64_t (*requestAsync)(const char* method, const char* url, const char* headersJson,
                             const char* body, int32_t timeoutMs,
                             MantleHttpResponseCallback cb, void* userData);
    size_t (*getPendingRequestCount)(void);
    bool (*cancelRequest)(uint64_t requestId);
} MantleHttpApi;

// Built-in Async SQLite3 & Optional MySQL/MariaDB Database Domain
// @stability stable  @backend pure (dlopen SQLite3 + optional MySQL)
typedef struct MantleDatabaseApi {
    uint32_t structSize;
    uint64_t (*open)(const char* pluginName, const char* fileName);
    bool (*execAsync)(uint64_t handle, const char* sql, MantleDbExecCallback cb, void* userData);
    bool (*queryAsync)(uint64_t handle, const char* sql, MantleDbQueryCallback cb, void* userData);
    bool (*close)(uint64_t handle);
    bool (*isOpen)(uint64_t handle);
    size_t (*getLastError)(uint64_t handle, char* outBuf, size_t bufSize);

    // Append-Only: Parameterized Queries, Atomic Transactions, Main-Thread Delivery, Maintenance & MySQL Pool
    bool (*execParamsAsync)(uint64_t handle, const char* sql,
                            const MantleDbParam* params, size_t paramCount,
                            MantleDbExecCallback cb, void* userData);
    bool (*queryParamsAsync)(uint64_t handle, const char* sql,
                             const MantleDbParam* params, size_t paramCount,
                             MantleDbQueryCallback cb, void* userData);
    bool (*runTransactionAsync)(uint64_t handle, const MantleDbStatement* statements, size_t statementCount,
                                MantleDbExecCallback cb, void* userData);
    bool (*setMainThreadCallbacks)(uint64_t handle, bool deliverOnMainThread);
    bool (*checkpoint)(uint64_t handle);
    size_t (*getPendingQueryCount)(uint64_t handle);
    uint64_t (*openMysql)(const MantleMysqlConfig* config);
    bool (*isMysqlDriverAvailable)(void);
} MantleDatabaseApi;

// Async WebSocket Client Domain (RFC 6455, ws:// & optional dlopen-OpenSSL wss://)
// @stability stable  @backend pure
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

// @stability stable  @backend pure (RFC 6455 ws:// + optional dlopen-OpenSSL wss://)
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
} MantleWebSocketApi;

// HTTP Server & Webhook Route Domain (POSIX HTTP/1.1 router + WebProfiler integration)
// @stability stable  @backend pure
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

// @stability stable  @backend pure (POSIX HTTP/1.1 standalone & WebProfiler shared router)
typedef struct MantleHttpServerApi {
    uint32_t structSize;
    bool (*start)(const char* bindAddress, uint16_t port);
    bool (*stop)(void);
    bool (*isRunning)(void);
    uint16_t (*getPort)(void);
    uint64_t (*registerRoute)(const char* method, const char* pathPattern,
                              bool requireAuth, bool runOnMainThread,
                              MantleHttpRouteCallback cb, void* userData);
    bool (*unregisterRoute)(uint64_t routeId);
    size_t (*getRegisteredRouteCount)(void);
    size_t (*listRoutes)(MantleStringVisitorCallback cb, void* userData);
    bool (*setAuthToken)(const char* token);
    bool (*setResponseText)(MantleHttpServerResponse* res, int32_t statusCode,
                            const char* contentType, const char* body);
    bool (*setResponseBytes)(MantleHttpServerResponse* res, int32_t statusCode,
                             const char* contentType, const uint8_t* data, size_t len);
    bool (*setResponseHeader)(MantleHttpServerResponse* res, const char* name, const char* value);
} MantleHttpServerApi;

// Resource Pack & Behavior Pack Inspection Domain (100% Pure C++ — .mpl Companion Packs)
// @stability stable  @backend pure
typedef enum MantlePluginPackStatus {
    MANTLE_PACK_STATUS_NONE            = 0,
    MANTLE_PACK_STATUS_PENDING_RESTART = 1,
    MANTLE_PACK_STATUS_ACTIVE          = 2
} MantlePluginPackStatus;

typedef struct MantlePackInfo {
    char uuid[64];
    char name[128];
    char version[32];
    char type[32];          // "resource_pack" | "behavior_pack"
    bool activeInWorld;
    bool managedByPlugin;
    char ownerPlugin[64];
} MantlePackInfo;

// @stability stable  @backend pure
typedef struct MantlePackApi {
    uint32_t structSize;
    size_t (*getInstalledPacks)(MantlePackInfo* outArray, size_t maxCount);
    bool (*isPackActive)(const char* uuid);
    bool (*isTexturePackRequired)(void);
    MantlePluginPackStatus (*getPluginPackStatus)(const char* pluginName);
    bool (*getPluginPackUuids)(const char* pluginName,
                               char* outRpUuid, size_t rpCap,
                               char* outBpUuid, size_t bpCap);
} MantlePackApi;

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
    // 5 Domain Sub-Interfaces Baru (Total 19 Modular Domains)
    const MantleStorageApi*     storage;
    const MantlePacketApi*      packets;
    const MantlePluginApi*      plugins;
    const MantleRecipeApi*      recipes;
    const MantleTextApi*        text;
    // Networking & Database Domains (Total 21 Modular Domains)
    const MantleHttpApi*        http;
    const MantleDatabaseApi*    database;
    // Realtime WebSocket Client Domain (Total 22 Modular Domains — Append-Only ABI v1)
    const MantleWebSocketApi*   websocket;
    // HTTP Server & Webhook Route Domain (Total 23 Modular Domains — Append-Only ABI v1)
    const MantleHttpServerApi*  httpServer;
    // Resource & Behavior Pack Inspection Domain (Total 24 Modular Domains — Append-Only ABI v1)
    const MantlePackApi*        packs;
} MantleServerContext;

// Setiap plugin eksternal (.so di mantle/plugins/) mengekspor simbol berikut:
//   const MantlePluginInfo* Mantle_GetInfo(void);
//   bool                    Mantle_OnLoad(const MantleServerContext* ctx);
//   void                    Mantle_OnPostLoad(const MantleServerContext* ctx);
//   void                    Mantle_OnUnload(void);

#ifdef __cplusplus
}
#endif
