# Event Structs Reference (Part 2)

Bagian dari [03-events-reference.md](../03-events-reference.md).

### `struct MantlePlayerFishEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*     playerName;` | - |
| `const char*     xuid;` | - |
| `MantleFishState state;` | - |
| `const char*     caughtItemId;` | - |
| `int64_t         caughtEntityUniqueId;` | - |
| `bool            cancelled;` | - |

### `struct MantlePlayerBedEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     bedX, bedY, bedZ;` | - |
| `bool        cancelled;` | - |

### `struct MantleResourcePackStatusEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*              playerName;` | - |
| `const char*              xuid;` | - |
| `MantleResourcePackStatus status;` | - |

### `struct MantleEntityTeleportEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `const char* fromDimension;` | - |
| `double      fromX, fromY, fromZ;` | - |
| `const char* toDimension;` | - |
| `double      toX, toY, toZ;` | - |
| `bool        cancelled;` | - |

### `struct MantleEntityMountEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     riderUniqueId;` | - |
| `const char* riderTypeId;` | - |
| `const char* riderPlayerName;` | - |
| `int64_t     vehicleUniqueId;` | - |
| `const char* vehicleTypeId;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerTradeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int64_t     villagerUniqueId;` | - |
| `const char* buyItemId;` | - |
| `int32_t     buyCount;` | - |
| `const char* sellItemId;` | - |
| `int32_t     sellCount;` | - |
| `bool        cancelled;` | - |

### `struct MantleVillagerReplenishEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t villagerUniqueId;` | - |
| `int32_t recipeIndex;` | - |
| `bool    cancelled;` | - |

### `struct MantlePacketEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int32_t        packetId;` | - |
| `const char*    playerName;` | - |
| `const char*    xuid;` | - |
| `const uint8_t* payload;` | - |
| `size_t         payloadSize;` | - |
| `bool           isOutgoing;` | - |
| `bool           cancelled;` | - |

### `struct MantleVirtualChestClickEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `uint64_t       chestId;` | - |
| `const char*    playerName;` | - |
| `const char*    xuid;` | - |
| `int32_t        slot;` | - |
| `int32_t        actionType;` | - |
| `MantleSlotItem clickedItem;` | - |
| `bool           cancelled;` | default true untuk menu GUI |

### `struct MantlePlayerKickEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* reason;` | - |
| `char        modifiedReason[256];` | - |
| `bool        reasonModified;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerChunkChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     fromChunkX;` | - |
| `int32_t     fromChunkZ;` | - |
| `int32_t     toChunkX;` | - |
| `int32_t     toChunkZ;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantleInventoryClickEvent`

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
| `bool        isDrag;` | - |
| `bool        cancelled;` | - |

### `struct MantleInventoryCreativeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* itemId;` | - |
| `int32_t     count;` | - |
| `int32_t     dstSlot;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerArmSwingEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int32_t     actionId;` | - |
| `uint64_t    entityRuntimeId;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerClientLoadedEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `uint64_t    runtimeId;` | - |

### `struct MantlePlayerCommandSendEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* commandName;` | - |
| `bool        hidden;` | set true untuk menyembunyikan command ini dari AvailableCommandsPacket |

### `struct MantleWeatherChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `const char* oldWeather;` | - |
| `const char* newWeather;` | - |

### `struct MantleEntitySpawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     uniqueId;` | - |
| `const char* typeId;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |

### `struct MantleEntityRemoveEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     uniqueId;` | - |
| `const char* typeId;` | - |
| `const char* dimension;` | - |

### `struct MantleExplosionBlocksEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*     sourceTypeId;` | - |
| `const char*     dimension;` | - |
| `double          x;` | - |
| `double          y;` | - |
| `double          z;` | - |
| `MantleBlockPos* blocks;` | - |
| `size_t          blockCount;` | - |
| `bool            cancelled;` | - |

### `struct MantlePlayerDeathMutableEvent`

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
| `bool        keepInventory;` | - |
| `bool        keepXp;` | - |
| `char        modifiedDeathMessage[256];` | - |
| `bool        deathMessageModified;` | - |

### `struct MantlePlayerRespawnMutableEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `char        respawnDimension[32];` | - |
| `double      respawnX;` | - |
| `double      respawnY;` | - |
| `double      respawnZ;` | - |
| `bool        locationModified;` | - |

### `struct MantleEntityKnockbackEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     victimUniqueId;` | - |
| `const char* victimTypeId;` | - |
| `const char* victimName;` | - |
| `int64_t     attackerUniqueId;` | - |
| `const char* attackerTypeId;` | - |
| `float       dx;` | - |
| `float       dy;` | - |
| `float       dz;` | - |
| `bool        cancelled;` | - |

### `struct MantleLootGenerateEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*     lootTableId;` | - |
| `const char*     dimension;` | - |
| `double          x, y, z;` | - |
| `MantleSlotItem* items;` | - |
| `size_t          itemCount;` | - |
| `size_t          maxItems;` | - |
| `bool            cancelled;` | - |

### `struct MantlePlayerLoginEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* ipAddress;` | - |
| `int64_t     uniqueId;` | - |
| `uint64_t    runtimeId;` | - |
| `bool        cancelled;` | - |
| `char        kickReason[256];` | - |

### `struct MantlePlayerTeleportEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*         playerName;` | - |
| `const char*         xuid;` | - |
| `const char*         fromDimension;` | - |
| `double              fromX, fromY, fromZ;` | - |
| `char                toDimension[32];` | - |
| `double              toX, toY, toZ;` | - |
| `float               toYaw, toPitch;` | - |
| `MantleTeleportCause cause;` | - |
| `bool                cancelled;` | - |

### `struct MantleEntityPlaceEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* entityTypeId;` | - |
| `const char* dimension;` | - |
| `double      x, y, z;` | - |
| `bool        cancelled;` | - |

### `struct MantleHangingEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* hangingTypeId;` | "minecraft:painting" / "minecraft:item_frame" |
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `int32_t     face;` | - |
| `bool        cancelled;` | - |

### `struct MantleArmorStandManipulateEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*         playerName;` | - |
| `const char*         xuid;` | - |
| `int64_t             armorStandUniqueId;` | - |
| `MantleEquipmentSlot slot;` | - |
| `const char*         playerItemId;` | - |
| `const char*         armorStandItemId;` | - |
| `bool                cancelled;` | - |

### `struct MantleBlockPistonEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*           dimension;` | - |
| `int32_t               pistonX, pistonY, pistonZ;` | - |
| `int32_t               direction;` | 0=down,1=up,2=north,3=south,4=west,5=east |
| `const MantleBlockPos* movedBlocks;` | - |
| `size_t                movedBlockCount;` | - |
| `bool                  isSticky;` | - |
| `bool                  cancelled;` | - |

### `struct MantleEntityShootBowEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     shooterUniqueId;` | - |
| `const char* shooterTypeId;` | - |
| `const char* shooterName;` | - |
| `const char* bowItemId;` | - |
| `const char* projectileTypeId;` | - |
| `float       force;` | - |
| `bool        cancelled;` | - |

### `struct MantleItemSpawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* itemId;` | - |
| `int32_t     count;` | - |
| `const char* dimension;` | - |
| `double      x, y, z;` | - |
| `bool        cancelled;` | - |

### `struct MantleSpawnerSpawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `const char* dimension;` | - |
| `int32_t     spawnerX, spawnerY, spawnerZ;` | - |
| `double      spawnX, spawnY, spawnZ;` | - |
| `bool        cancelled;` | - |

### `struct MantleItemFrameChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*           playerName;` | - |
| `const char*           xuid;` | - |
| `const char*           dimension;` | - |
| `int32_t               x, y, z;` | - |
| `const char*           itemId;` | - |
| `MantleItemFrameAction action;` | - |
| `bool                  cancelled;` | - |

### `struct MantleExplosionPrimeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* sourceTypeId;` | - |
| `const char* dimension;` | - |
| `double      x, y, z;` | - |
| `float       radius;` | - |
| `bool        causesFire;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerChunkEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     chunkX;` | - |
| `int32_t     chunkZ;` | - |

### `struct MantleDeathDropsEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t         entityUniqueId;` | - |
| `const char*     entityTypeId;` | - |
| `const char*     playerName;` | NULL jika bukan player |
| `const char*     dimension;` | - |
| `double          x, y, z;` | - |
| `MantleSlotItem* drops;` | - |
| `size_t          dropCount;` | - |
| `size_t          maxDrops;` | - |
| `int32_t         droppedExp;` | - |

### `struct MantlePluginStateChangeEvent`
> P1 Batch 5: Final Core C++ Pure Event Structs & Callbacks (API-U66, U252, U371, U409, U410)

| Deklarasi Field | Keterangan |
|---|---|
| `const char* pluginName;` | - |
| `const char* state;` | "enable" \| "disable" \| "reload" |

### `struct MantlePlayerPostRespawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |

### `struct MantleServerCommandEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* command;` | - |
| `char        modifiedCommand[512];` | - |
| `bool        commandModified;` | - |
| `bool        cancelled;` | - |

### `struct MantleServerLoadEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* loadType;` | "STARTUP" \| "RELOAD" |

### `struct MantlePlayerLevelChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int32_t     oldLevel;` | - |
| `int32_t     newLevel;` | - |

### `struct MantleServerListPingEvent`
> P1 Native Batch 5: MantleEventApi Native Events (39 items — 100% P1 Native Complete!)

| Deklarasi Field | Keterangan |
|---|---|
| `char    motd[256];` | - |
| `int32_t onlineCount;` | - |
| `int32_t maxPlayers;` | - |
| `bool    modified;` | - |

### `struct MantleP1NativeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* actorName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int64_t     entityId;` | - |
| `int64_t     targetEntityId;` | - |
| `int32_t     x;` | - |
| `int32_t     y;` | - |
| `int32_t     z;` | - |
| `double      hitX;` | - |
| `double      hitY;` | - |
| `double      hitZ;` | - |
| `float       floatValue;` | - |
| `int32_t     intValue;` | - |
| `const char* stringValue;` | - |
| `const char* payloadJson;` | - |
| `bool        cancelled;` | - |

### `struct MantleGameplayEvent`
> Extended Gameplay Event, HTTP & Database Helper Types

| Deklarasi Field | Keterangan |
|---|---|
| `const char* actorName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int64_t     entityId;` | - |
| `int64_t     targetEntityId;` | - |
| `int32_t     x;` | - |
| `int32_t     y;` | - |
| `int32_t     z;` | - |
| `double      hitX;` | - |
| `double      hitY;` | - |
| `double      hitZ;` | - |
| `float       floatValue;` | - |
| `int32_t     intValue;` | - |
| `int32_t     secondaryInt;` | - |
| `const char* stringValue;` | - |
| `const char* secondaryString;` | - |
| `const char* payloadJson;` | - |
| `bool        flag;` | - |
| `bool        cancelled;` | - |

---

