#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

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

#ifdef __cplusplus
}
#endif
