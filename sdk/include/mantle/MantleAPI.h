#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Baseline bersih MantleAPI v1 (Paper-Style Modular Native C ABI — 19 Domain Sub-Interfaces)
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

// ============================================================================
// 5. 19 Modular Domain Sub-Interfaces
// ============================================================================

typedef struct MantleLoggerApi {
    uint32_t structSize;
    void (*info)(const char* pluginName, const char* message);
    void (*warn)(const char* pluginName, const char* message);
    void (*error)(const char* pluginName, const char* message);
    void (*debug)(const char* pluginName, const char* message);
} MantleLoggerApi;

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
} MantleEventApi;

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
} MantleCommandApi;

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
} MantlePermissionApi;

typedef struct MantleServiceApi {
    uint32_t structSize;
    bool (*registerService)(const char* serviceName, uint32_t serviceVersion,
                            const void* apiTable, MantleServicePriority priority);
    bool (*unregisterService)(const char* serviceName, const void* apiTable);
    const void* (*getService)(const char* serviceName, uint32_t* outVersion);
} MantleServiceApi;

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

    // Lifecycle-Bound Scheduler ala Paper/Folia (API-24)
    uint64_t (*runEntityTaskLater)(int64_t entityUniqueId, uint64_t delayTicks,
                                   MantleTaskCallback cb, void* userData);
    uint64_t (*runEntityTaskTimer)(int64_t entityUniqueId, uint64_t delayTicks, uint64_t intervalTicks,
                                   MantleTaskCallback cb, void* userData);
    uint64_t (*runRegionTaskLater)(const char* dimension, int32_t chunkX, int32_t chunkZ,
                                   uint64_t delayTicks, MantleTaskCallback cb, void* userData);
} MantleSchedulerApi;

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

    // Paper-Style Server Primitives: BanList, Whitelist, Cooldown, Per-Player Env & Input Lock (API-33)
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
} MantlePlayerApi;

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

    // World Environment, Light & Paper-Style WorldBorder (API-30)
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
} MantleWorldApi;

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
} MantleEntityApi;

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
} MantleUiApi;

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
} MantleScoreboardApi;

typedef struct MantleMessengerApi {
    uint32_t structSize;
    bool (*sendScriptEvent)(const char* eventId, const char* message);
    uint64_t (*registerIncomingChannel)(const char* channel, MantlePluginMessageCallback cb, void* userData);
    bool (*unregisterIncomingChannel)(uint64_t registrationId);
} MantleMessengerApi;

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
} MantleDiagnosticsApi;

typedef struct MantleUnsafeApi {
    uint32_t structSize;
    // Diblokir secara default oleh Safe API (allow_privileged_hooks: false)
    void* (*scanSignature)(const char* aobPattern);
    bool (*installHook)(void* target, void* detour, void** originalOut);
} MantleUnsafeApi;

// --- 5 Sub-Interface Domain Baru ---

// API-16: Persistent Data (Dynamic Properties World/Player/Entity)
typedef struct MantleStorageApi {
    uint32_t structSize;
    bool (*setProperty)(MantleStorageScope scope, const char* targetId,
                        const char* key, const char* value);
    bool (*getProperty)(MantleStorageScope scope, const char* targetId,
                        const char* key, char* outBuf, size_t bufSize);
    bool (*removeProperty)(MantleStorageScope scope, const char* targetId,
                           const char* key);
} MantleStorageApi;

// API-17: Network Packet Hook (Safe Filtered Packet API)
typedef struct MantlePacketApi {
    uint32_t structSize;
    uint64_t (*onPacketReceive)(int32_t packetId, MantlePacketCallback cb,
                                MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPacketSend)(int32_t packetId, MantlePacketCallback cb,
                             MantleEventPriority priority, bool ignoreCancelled, void* userData);
    bool (*unregister)(uint64_t listenerId);
} MantlePacketApi;

// API-28: Plugin Inspection & Built-in JSON/YAML Config Helper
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
} MantlePluginApi;

// API-29: Custom Recipe Registry
typedef struct MantleRecipeApi {
    uint32_t structSize;
    bool (*addShapedRecipe)(const MantleShapedRecipe* recipe);
    bool (*addShapelessRecipe)(const MantleShapelessRecipe* recipe);
    bool (*addFurnaceRecipe)(const MantleFurnaceRecipe* recipe);
    bool (*removeRecipe)(const char* recipeId);
    bool (*syncRecipesToPlayer)(const char* playerName);
} MantleRecipeApi;

// API-34: Rich Text Formatter (MiniMessage-style -> Bedrock section-sign)
typedef struct MantleTextApi {
    uint32_t structSize;
    size_t (*formatMiniText)(const char* miniText, char* outBuf, size_t bufSize);
    size_t (*stripFormatting)(const char* text, char* outBuf, size_t bufSize);
} MantleTextApi;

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
} MantleServerContext;

// Setiap plugin eksternal (.so di mantle/plugins/) mengekspor simbol berikut:
//   const MantlePluginInfo* Mantle_GetInfo(void);
//   bool                    Mantle_OnLoad(const MantleServerContext* ctx);
//   void                    Mantle_OnPostLoad(const MantleServerContext* ctx);
//   void                    Mantle_OnUnload(void);

#ifdef __cplusplus
}
#endif
