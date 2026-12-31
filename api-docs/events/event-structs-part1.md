# Event Structs Reference (Part 1)

Bagian dari [03-events-reference.md](../03-events-reference.md).


### `struct MantleTickEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `uint64_t tickCount;` | - |
| `double   lastMspt;` | - |

### `struct MantlePlayerJoinEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int64_t     uniqueId;` | - |
| `uint64_t    runtimeId;` | - |

### `struct MantlePlayerQuitEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantlePlayerRespawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantlePlayerPreLoginEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* ipAddress;` | - |
| `int32_t     deviceOS;` | - |
| `const char* clientVersion;` | - |
| `bool        cancelled;` | - |
| `char        kickReason[256];` | - |
| `const char* uuid;` | - |
| `const char* deviceId;` | - |

### `struct MantleChatEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* senderName;` | - |
| `const char* senderXuid;` | - |
| `const char* message;` | - |
| `char        modifiedMessage[512];` | - |
| `bool        messageModified;` | - |
| `bool        cancelled;` | - |
| `char        recipients[64][64];` | daftar gamertag penerima jika recipientsModified == true |
| `size_t      recipientCount;` | - |
| `bool        recipientsModified;` | - |

### `struct MantlePlayerDeathEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* cause;` | - |
| `const char* killerName;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantlePlayerMoveEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      fromX;` | - |
| `double      fromY;` | - |
| `double      fromZ;` | - |
| `double      toX;` | - |
| `double      toY;` | - |
| `double      toZ;` | - |
| `bool        cancelled;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantleDimensionChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* fromDimension;` | - |
| `const char* toDimension;` | - |
| `double      toX;` | - |
| `double      toY;` | - |
| `double      toZ;` | - |
| `bool        cancelled;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantleCommandPreprocessEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `bool        isConsole;` | - |
| `const char* rawCommand;` | - |
| `bool        cancelled;` | - |

### `struct MantleBlockEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     x;` | - |
| `int32_t     y;` | - |
| `int32_t     z;` | - |
| `const char* blockId;` | - |
| `const char* itemId;` | - |
| `bool        cancelled;` | - |

### `struct MantlePistonMoveEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     pistonX;` | - |
| `int32_t     pistonY;` | - |
| `int32_t     pistonZ;` | - |
| `int32_t     attachedBlockCount;` | - |
| `bool        isExpanding;` | - |
| `bool        cancelled;` | - |

### `struct MantleExplosionEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* sourceTypeId;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `int32_t     impactedBlockCount;` | - |
| `bool        cancelled;` | - |

### `struct MantleEntityInteractEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* targetTypeId;` | - |
| `const char* targetName;` | - |
| `const char* itemId;` | - |
| `bool        cancelled;` | - |
| `int64_t     targetUniqueId;` | - |
| `uint64_t    targetRuntimeId;` | - |

### `struct MantleEntityDamageEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* victimTypeId;` | - |
| `const char* victimName;` | - |
| `const char* victimXuid;` | - |
| `const char* attackerTypeId;` | - |
| `const char* attackerName;` | - |
| `const char* attackerXuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `float       damage;` | dapat dimodifikasi oleh listener sebelum damage diterapkan |
| `const char* cause;` | - |
| `bool        cancelled;` | - |
| `int64_t     victimUniqueId;` | - |
| `uint64_t    victimRuntimeId;` | - |
| `int64_t     attackerUniqueId;` | - |
| `uint64_t    attackerRuntimeId;` | - |

### `struct MantleEntityDeathEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     uniqueId;` | - |
| `uint64_t    runtimeId;` | - |
| `const char* entityTypeId;` | - |
| `const char* entityName;` | - |
| `const char* killerTypeId;` | - |
| `const char* killerName;` | - |
| `const char* killerXuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* cause;` | - |

### `struct MantleMobSpawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*       entityTypeId;` | - |
| `const char*       dimension;` | - |
| `double            x;` | - |
| `double            y;` | - |
| `double            z;` | - |
| `bool              isNatural;` | - |
| `bool              cancelled;` | - |
| `int64_t           uniqueId;` | - |
| `uint64_t          runtimeId;` | - |
| `MantleSpawnReason spawnReason;` | - |

### `struct MantleItemUseEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* itemId;` | - |
| `bool        cancelled;` | - |

### `struct MantleItemStackRequestEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int32_t     actionType;` | - |
| `const char* itemId;` | - |
| `int32_t     count;` | - |
| `int32_t     srcContainerId;` | - |
| `int32_t     srcSlot;` | - |
| `int32_t     dstContainerId;` | - |
| `int32_t     dstSlot;` | - |
| `bool        cancelled;` | - |

### `struct MantleItemTransferEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* itemId;` | - |
| `int32_t     count;` | - |
| `bool        cancelled;` | - |

### `struct MantleContainerOpenEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     x;` | - |
| `int32_t     y;` | - |
| `int32_t     z;` | - |
| `const char* containerType;` | - |
| `const char* targetId;` | - |
| `bool        isEntityContainer;` | - |
| `bool        cancelled;` | - |

### `struct MantleProjectileHitEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* projectileTypeId;` | - |
| `const char* shooterName;` | - |
| `const char* shooterXuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* hitBlockId;` | - |
| `const char* hitEntityTypeId;` | - |
| `const char* hitEntityName;` | - |
| `int64_t     projectileUniqueId;` | - |
| `int64_t     hitEntityUniqueId;` | - |

### `struct MantleProjectileLaunchEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     projectileUniqueId;` | - |
| `const char* projectileTypeId;` | - |
| `int64_t     shooterUniqueId;` | - |
| `const char* shooterName;` | - |
| `const char* shooterXuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `bool        cancelled;` | - |

### `struct MantleEntityEffectEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `const char* playerName;` | - |
| `const char* effectId;` | - |
| `int32_t     durationTicks;` | - |
| `int32_t     amplifier;` | - |
| `bool        cancelled;` | - |

### `struct MantleLiquidFlowEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     fromX, fromY, fromZ;` | - |
| `int32_t     toX, toY, toZ;` | - |
| `const char* liquidBlockId;` | - |
| `bool        cancelled;` | - |

### `struct MantleHopperTransferEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     srcX, srcY, srcZ;` | - |
| `int32_t     dstX, dstY, dstZ;` | - |
| `const char* itemId;` | - |
| `int32_t     count;` | - |
| `bool        cancelled;` | - |

### `struct MantleEntityGriefEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `const char* blockId;` | - |
| `bool        cancelled;` | - |

### `struct MantleBlockChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `const char* oldBlockId;` | - |
| `const char* newBlockId;` | - |
| `int32_t     sourceX, sourceY, sourceZ;` | - |
| `bool        cancelled;` | - |

### `struct MantleFarmlandTrampleEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `const char* playerName;` | - |
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `bool        cancelled;` | - |

### `struct MantleSignChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `bool        backSide;` | - |
| `const char* oldText;` | - |
| `const char* newText;` | - |
| `char        modifiedText[512];` | - |
| `bool        textModified;` | - |
| `bool        cancelled;` | - |

### `struct MantleHeldSlotChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int32_t     previousSlot;` | - |
| `int32_t     newSlot;` | - |
| `bool        cancelled;` | - |

### `struct MantleGamemodeChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*    playerName;` | - |
| `const char*    xuid;` | - |
| `MantleGamemode oldGamemode;` | - |
| `MantleGamemode newGamemode;` | - |
| `bool           cancelled;` | - |

### `struct MantleCraftEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* recipeId;` | - |
| `const char* resultItemId;` | - |
| `int32_t     resultCount;` | - |
| `bool        cancelled;` | - |

### `struct MantleAnvilUseEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* baseItemId;` | - |
| `const char* materialItemId;` | - |
| `const char* resultItemId;` | - |
| `const char* renameText;` | - |
| `int32_t     xpCost;` | - |
| `bool        cancelled;` | - |

### `struct MantleChunkEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     chunkX;` | - |
| `int32_t     chunkZ;` | - |
| `bool        newlyGenerated;` | - |

### `struct MantleCustomEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* eventName;` | - |
| `uint32_t    eventTypeId;` | - |
| `const char* sourcePlugin;` | - |
| `void*       payload;` | - |
| `size_t      payloadSize;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerArmorChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*         playerName;` | - |
| `const char*         xuid;` | - |
| `MantleEquipmentSlot slot;` | - |
| `const char*         oldItemId;` | - |
| `const char*         newItemId;` | - |
| `bool                cancelled;` | - |

### `struct MantlePlayerToggleEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `bool        newState;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerAttackEntityEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int64_t     targetUniqueId;` | - |
| `const char* targetTypeId;` | - |
| `const char* targetName;` | - |
| `const char* itemId;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerBucketEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `const char* bucketItemId;` | - |
| `const char* blockId;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerPortalEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* fromDimension;` | - |
| `const char* toDimension;` | - |
| `double      x, y, z;` | - |
| `bool        cancelled;` | - |

### `struct MantleBlockRedstoneEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `const char* blockId;` | - |
| `int32_t     oldPower;` | - |
| `int32_t     newPower;` | - |

### `struct MantleStructureGrowEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `const char* species;` | - |
| `const char* playerName;` | NULL jika natural |
| `bool        cancelled;` | - |

### `struct MantleEntityTargetEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `int64_t     targetUniqueId;` | - |
| `const char* targetTypeId;` | - |
| `const char* targetPlayerName;` | - |
| `bool        cancelled;` | - |

