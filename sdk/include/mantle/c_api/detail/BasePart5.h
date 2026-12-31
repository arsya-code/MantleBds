#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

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

typedef struct MantleBlockSample {
    uint32_t structSize;
    int32_t  x;
    int32_t  y;
    int32_t  z;
    char     blockId[64];
} MantleBlockSample;

typedef void (*MantleTeleportAsyncCallback)(const char* playerName, bool success, void* userData);

typedef struct MantleBanInfo {
    uint32_t structSize;
    char     target[64];
    char     reason[256];
    char     source[64];
    int64_t  createdAtEpochSec;
    int64_t  expiresAtEpochSec;
    uint8_t  isIpBan;
} MantleBanInfo;

typedef struct MantlePermissionContext {
    uint32_t    structSize;
    const char* dimension;
    int32_t     gamemode;
    const char* contextJson;
} MantlePermissionContext;

typedef struct MantlePermissionChangeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* permission;
    int32_t     oldValue;
    int32_t     newValue;
    const char* source;
} MantlePermissionChangeEvent;

typedef void (*MantlePermissionChangeCallback)(const MantlePermissionChangeEvent* ev, void* userData);

typedef struct MantlePlayerOpChangeEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    bool        wasOp;
    bool        isOp;
} MantlePlayerOpChangeEvent;

typedef void (*MantlePlayerOpChangeCallback)(const MantlePlayerOpChangeEvent* ev, void* userData);

typedef struct MantleContainerTransactionEvent {
    uint32_t       structSize;
    const char*    playerName;
    const char*    xuid;
    const char*    dimension;
    int32_t        x;
    int32_t        y;
    int32_t        z;
    int32_t        slot;
    int32_t        actionType;
    MantleSlotItem oldItem;
    MantleSlotItem newItem;
    bool           cancelled;
} MantleContainerTransactionEvent;

typedef void (*MantleContainerTransactionCallback)(MantleContainerTransactionEvent* ev, void* userData);

typedef enum MantleTeamVisibility {
    MANTLE_TEAM_VIS_ALWAYS         = 0,
    MANTLE_TEAM_VIS_NEVER          = 1,
    MANTLE_TEAM_VIS_HIDE_FOR_OTHER = 2,
    MANTLE_TEAM_VIS_HIDE_FOR_OWN   = 3
} MantleTeamVisibility;

typedef enum MantleTeamCollision {
    MANTLE_TEAM_COLLIDE_ALWAYS     = 0,
    MANTLE_TEAM_COLLIDE_NEVER      = 1,
    MANTLE_TEAM_COLLIDE_PUSH_OTHER = 2,
    MANTLE_TEAM_COLLIDE_PUSH_OWN   = 3
} MantleTeamCollision;

typedef struct MantleTeamOptions {
    uint32_t structSize;
    int32_t  color;
    int32_t  nametagVisibility;
    int32_t  collisionRule;
    uint8_t  seeFriendlyInvisibles;
} MantleTeamOptions;

typedef struct MantleSidebarEntry {
    uint32_t    structSize;
    const char* text;
    int32_t     score;
} MantleSidebarEntry;

typedef enum MantleClickType {
    MANTLE_CLICK_LEFT        = 0,
    MANTLE_CLICK_RIGHT       = 1,
    MANTLE_CLICK_SHIFT_LEFT  = 2,
    MANTLE_CLICK_SHIFT_RIGHT = 3,
    MANTLE_CLICK_MIDDLE      = 4,
    MANTLE_CLICK_DROP        = 5,
    MANTLE_CLICK_DOUBLE      = 6,
    MANTLE_CLICK_UNKNOWN     = 99
} MantleClickType;

typedef enum MantleFakeEntityAction {
    MANTLE_FAKE_INTERACT = 0,
    MANTLE_FAKE_ATTACK   = 1
} MantleFakeEntityAction;

typedef struct MantleFakeEntityInteractEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int64_t     fakeEntityId;
    int32_t     actionType;
    bool        cancelled;
} MantleFakeEntityInteractEvent;

typedef void (*MantleFakeEntityInteractCallback)(MantleFakeEntityInteractEvent* ev, void* userData);

typedef struct MantleFakePlayerConfig {
    uint32_t    structSize;
    const char* nameTag;
    const char* skinId;
    const char* skinDataBase64;
    const char* capeDataBase64;
    const char* geometryName;
    const char* geometryJson;
    float       scale;
} MantleFakePlayerConfig;

typedef enum MantleBlockUpdateFlags {
    MANTLE_BLOCK_UPDATE_NONE      = 0,
    MANTLE_BLOCK_UPDATE_NEIGHBORS = 1,
    MANTLE_BLOCK_UPDATE_CLIENTS   = 2,
    MANTLE_BLOCK_UPDATE_ALL       = 3
} MantleBlockUpdateFlags;

typedef struct MantleBlockExplodeEvent {
    uint32_t    structSize;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* blockId;
    float       yield;
    bool        cancelled;
} MantleBlockExplodeEvent;

typedef void (*MantleBlockExplodeCallback)(MantleBlockExplodeEvent* ev, void* userData);

typedef enum MantleFakeEntityFlags {
    MANTLE_FAKE_FLAG_NONE      = 0,
    MANTLE_FAKE_FLAG_ON_FIRE   = 1 << 0,
    MANTLE_FAKE_FLAG_SNEAKING  = 1 << 1,
    MANTLE_FAKE_FLAG_INVISIBLE = 1 << 2,
    MANTLE_FAKE_FLAG_BABY      = 1 << 3,
    MANTLE_FAKE_FLAG_GLOWING   = 1 << 4
} MantleFakeEntityFlags;

typedef enum MantleBossBarOverlay {
    MANTLE_BOSSBAR_OVERLAY_PROGRESS   = 0,
    MANTLE_BOSSBAR_OVERLAY_NOTCHED_6  = 1,
    MANTLE_BOSSBAR_OVERLAY_NOTCHED_10 = 2,
    MANTLE_BOSSBAR_OVERLAY_NOTCHED_12 = 3,
    MANTLE_BOSSBAR_OVERLAY_NOTCHED_20 = 4
} MantleBossBarOverlay;

typedef struct MantleOfflinePlayerState {
    uint32_t structSize;
    int32_t  gameMode;
    int32_t  xpLevel;
    float    xpProgress;
    char     respawnDimension[64];
    double   respawnX;
    double   respawnY;
    double   respawnZ;
    uint8_t  hasRespawnPos;
} MantleOfflinePlayerState;

typedef struct MantleBlockStateSample {
    uint32_t structSize;
    int32_t  x;
    int32_t  y;
    int32_t  z;
    char     blockId[64];
    char     statesJson[256];
    char     extraBlockId[64];
} MantleBlockStateSample;

typedef struct MantleFloatingTextInfo {
    uint32_t structSize;
    int64_t  holoId;
    char     dimension[64];
    double   x;
    double   y;
    double   z;
    char     text[512];
    char     ownerPlugin[64];
    uint8_t  visible;
} MantleFloatingTextInfo;

typedef struct MantleContextualPermissionProvider {
    uint32_t    structSize;
    const char* providerName;
    int32_t     priority;
    MantleTriState (*checkPermissionInContext)(const char* nameOrXuid, const char* xuid,
                                               const char* permission,
                                               const MantlePermissionContext* ctx,
                                               void* userData);
    MantleTriState (*isOperator)(const char* nameOrXuid, const char* xuid, void* userData);
    void (*onPermissionRegistered)(const MantlePermissionDef* def, void* userData);
    void*       userData;
} MantleContextualPermissionProvider;

typedef void (*MantleAnvilInputCallback)(uint64_t sessionId, const char* playerName,
                                         const char* submittedText, bool cancelled,
                                         void* userData);

typedef struct MantleFakeEntityInfo {
    uint32_t structSize;
    int64_t  fakeEntityId;
    char     viewerPlayer[64];
    char     entityTypeId[64];
    char     nameTag[256];
    char     ownerPlugin[64];
    double   x;
    double   y;
    double   z;
    float    yaw;
    float    pitch;
    float    headYaw;
    float    scale;
    int32_t  poseId;
    uint32_t flagsMask;
    int64_t  passengerFakeId;
    uint8_t  isFakePlayer;
    uint32_t viewerCount;
} MantleFakeEntityInfo;

#ifdef __cplusplus
}
#endif
