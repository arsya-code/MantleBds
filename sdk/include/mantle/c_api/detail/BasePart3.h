#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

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
    uint32_t       structSize;
    uint64_t       chestId;
    const char*    playerName;
    const char*    xuid;
    int32_t        slot;
    int32_t        actionType;
    MantleSlotItem clickedItem;
    bool           cancelled; // default true untuk menu GUI
    int32_t        clickType; // MantleClickType
    MantleSlotItem cursorItem;
} MantleVirtualChestClickEvent;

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

#ifdef __cplusplus
}
#endif
