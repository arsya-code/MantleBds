# 02. Konstanta, Enum, Struct Data & Callback Typedefs

Dokumen ini merinci seluruh tipe data dasar C ABI yang didefinisikan di `sdk/include/mantle/MantleAPI.h`: konstanta versi, **25 enum**, **41 struct data/konfigurasi**, dan **109 callback typedef**.

> Lihat juga: [03-events-reference.md](03-events-reference.md) untuk daftar lengkap 89 Event Struct.

---

## 1. Konstanta Makro

| Makro | Nilai | Baris |
|---|---|---:|
| `MANTLE_API_VERSION` | `1` | 12 |

---

## 2. Daftar Enum (25 Enum)

### `MantleZone`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_ZONE_GREEN` | `0` | - |
| `MANTLE_ZONE_YELLOW` | `1` | - |
| `MANTLE_ZONE_RED` | `2` | - |

### `MantleEventPriority`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_PRIORITY_LOWEST` | `0` | - |
| `MANTLE_PRIORITY_LOW` | `1` | - |
| `MANTLE_PRIORITY_NORMAL` | `2` | - |
| `MANTLE_PRIORITY_HIGH` | `3` | - |
| `MANTLE_PRIORITY_HIGHEST` | `4` | - |
| `MANTLE_PRIORITY_MONITOR` | `5` | - |

### `MantleServicePriority`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_SERVICE_LOWEST` | `0` | - |
| `MANTLE_SERVICE_LOW` | `1` | - |
| `MANTLE_SERVICE_NORMAL` | `2` | - |
| `MANTLE_SERVICE_HIGH` | `3` | - |
| `MANTLE_SERVICE_HIGHEST` | `4` | - |

### `MantleServiceEventAction`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_SERVICE_REGISTERED` | `0` | - |
| `MANTLE_SERVICE_UNREGISTERED` | `1` | - |

### `MantlePermDefault`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_PERM_DEFAULT_FALSE` | `0` | Ditolak secara default (bahkan OP harus diberi eksplisit) |
| `MANTLE_PERM_DEFAULT_TRUE` | `1` | Diizinkan untuk semua player secara default |
| `MANTLE_PERM_DEFAULT_OP` | `2` | Diizinkan hanya untuk Operator (permissions.json / op) |
| `MANTLE_PERM_DEFAULT_NOT_OP` | `3` | Diizinkan hanya untuk non-Operator secara default |

### `MantleTriState`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_TRISTATE_UNDEFINED` | `-1` | Tidak diatur -> fallback ke provider berikutnya / default node |
| `MANTLE_TRISTATE_FALSE` | `0` | Ditolak secara eksplisit |
| `MANTLE_TRISTATE_TRUE` | `1` | Diizinkan secara eksplisit |

### `MantleCmdParamType`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_CMD_PARAM_ENUM` | `0` | - |
| `MANTLE_CMD_PARAM_SOFT_ENUM` | `1` | - |
| `MANTLE_CMD_PARAM_PLAYER_SELECTOR` | `2` | - |
| `MANTLE_CMD_PARAM_ENTITY_SELECTOR` | `3` | - |
| `MANTLE_CMD_PARAM_STRING` | `4` | - |
| `MANTLE_CMD_PARAM_INT` | `5` | - |
| `MANTLE_CMD_PARAM_FLOAT` | `6` | - |
| `MANTLE_CMD_PARAM_BOOL` | `7` | - |
| `MANTLE_CMD_PARAM_BLOCK_POS` | `8` | - |
| `MANTLE_CMD_PARAM_RAW_TEXT` | `9` | - |

### `MantleCmdPermLevel`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_CMD_PERM_ANY` | `0` | - |
| `MANTLE_CMD_PERM_GAME_DIRECTORS` | `1` | - |
| `MANTLE_CMD_PERM_ADMIN` | `2` | - |
| `MANTLE_CMD_PERM_HOST` | `3` | - |
| `MANTLE_CMD_PERM_OWNER` | `4` | - |

### `MantleGamemode`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_GAMEMODE_SURVIVAL` | `0` | - |
| `MANTLE_GAMEMODE_CREATIVE` | `1` | - |
| `MANTLE_GAMEMODE_ADVENTURE` | `2` | - |
| `MANTLE_GAMEMODE_SPECTATOR` | `3` | - |
| `MANTLE_GAMEMODE_UNKNOWN` | `-1` | - |

### `MantleDeviceOS`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_OS_UNKNOWN` | `0` | - |
| `MANTLE_OS_ANDROID` | `1` | - |
| `MANTLE_OS_IOS` | `2` | - |
| `MANTLE_OS_OSX` | `3` | - |
| `MANTLE_OS_FIREOS` | `4` | - |
| `MANTLE_OS_GEARVR` | `5` | - |
| `MANTLE_OS_HOLOLENS` | `6` | - |
| `MANTLE_OS_WIN10` | `7` | - |
| `MANTLE_OS_WIN32` | `8` | - |
| `MANTLE_OS_DEDICATED` | `9` | - |
| `MANTLE_OS_TVOS` | `10` | - |
| `MANTLE_OS_PLAYSTATION` | `11` | - |
| `MANTLE_OS_NINTENDO` | `12` | - |
| `MANTLE_OS_XBOX` | `13` | - |
| `MANTLE_OS_WINPHONE` | `14` | - |

### `MantleBossBarColor`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_BOSSBAR_PINK` | `0` | - |
| `MANTLE_BOSSBAR_BLUE` | `1` | - |
| `MANTLE_BOSSBAR_RED` | `2` | - |
| `MANTLE_BOSSBAR_GREEN` | `3` | - |
| `MANTLE_BOSSBAR_YELLOW` | `4` | - |
| `MANTLE_BOSSBAR_PURPLE` | `5` | - |
| `MANTLE_BOSSBAR_REBECCA_PURPLE` | `6` | - |
| `MANTLE_BOSSBAR_WHITE` | `7` | - |

### `MantleInventorySlotType`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_INV_HOTBAR` | `0` | - |
| `MANTLE_INV_INVENTORY` | `1` | - |
| `MANTLE_INV_ARMOR` | `2` | - |
| `MANTLE_INV_OFFHAND` | `3` | - |
| `MANTLE_INV_ENDERCHEST` | `4` | - |

### `MantleEquipmentSlot`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_EQUIP_MAINHAND` | `0` | - |
| `MANTLE_EQUIP_OFFHAND` | `1` | - |
| `MANTLE_EQUIP_HEAD` | `2` | - |
| `MANTLE_EQUIP_CHEST` | `3` | - |
| `MANTLE_EQUIP_LEGS` | `4` | - |
| `MANTLE_EQUIP_FEET` | `5` | - |

### `MantleStorageScope`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_STORAGE_WORLD` | `0` | - |
| `MANTLE_STORAGE_PLAYER` | `1` | - |
| `MANTLE_STORAGE_ENTITY` | `2` | - |

### `MantleSpawnReason`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_SPAWN_UNKNOWN` | `0` | - |
| `MANTLE_SPAWN_NATURAL` | `1` | - |
| `MANTLE_SPAWN_SPAWNER` | `2` | - |
| `MANTLE_SPAWN_BREEDING` | `3` | - |
| `MANTLE_SPAWN_EGG` | `4` | - |
| `MANTLE_SPAWN_RAID` | `5` | - |
| `MANTLE_SPAWN_COMMAND` | `6` | - |
| `MANTLE_SPAWN_CUSTOM` | `7` | - |
| `MANTLE_SPAWN_STRUCTURE` | `8` | - |
| `MANTLE_SPAWN_LIGHTNING` | `9` | - |

### `MantleInputPermBit`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_INPUT_CAMERA` | `(1u << 0)` | - |
| `MANTLE_INPUT_MOVEMENT` | `(1u << 1)` | - |
| `MANTLE_INPUT_LATERAL_MOVE` | `(1u << 2)` | - |
| `MANTLE_INPUT_JUMP` | `(1u << 3)` | - |
| `MANTLE_INPUT_SNEAK` | `(1u << 4)` | - |
| `MANTLE_INPUT_DISMOUNT` | `(1u << 5)` | - |
| `MANTLE_INPUT_MOUNT` | `(1u << 6)` | - |

### `MantleResourcePackStatus`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_RP_STATUS_NONE` | `0` | - |
| `MANTLE_RP_STATUS_REFUSED` | `1` | - |
| `MANTLE_RP_STATUS_SEND_PACK` | `2` | - |
| `MANTLE_RP_STATUS_HAVE_ALL` | `3` | - |
| `MANTLE_RP_STATUS_COMPLETED` | `4` | - |

### `MantleFishState`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_FISH_CAST` | `0` | - |
| `MANTLE_FISH_CAUGHT` | `1` | - |
| `MANTLE_FISH_BITE` | `2` | - |
| `MANTLE_FISH_REEL_IN` | `3` | - |
| `MANTLE_FISH_FAILED` | `4` | - |

### `MantleCapability`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_CAP_NATIVE_BLOCK_ACCESS` | `1` | - |
| `MANTLE_CAP_NATIVE_CHUNK_QUERY` | `2` | - |
| `MANTLE_CAP_NATIVE_PRE_DAMAGE` | `3` | - |
| `MANTLE_CAP_NATIVE_PRE_LOGIN` | `4` | - |
| `MANTLE_CAP_NATIVE_ANTI_DUPE` | `5` | - |
| `MANTLE_CAP_NATIVE_COMMANDS` | `6` | - |
| `MANTLE_CAP_NATIVE_UI_PACKETS` | `7` | - |
| `MANTLE_CAP_FAKE_SEED` | `8` | - |
| `MANTLE_CAP_ANTI_XRAY` | `9` | - |
| `MANTLE_CAP_PACKET_VTABLE_HOOKS` | `10` | - |
| `MANTLE_CAP_ITEM_STACK_REQUEST` | `11` | - |
| `MANTLE_CAP_ANIMATE_HOOK` | `12` | - |
| `MANTLE_CAP_CLIENT_LOADED_HOOK` | `13` | - |
| `MANTLE_CAP_COMMAND_SEND_FILTER` | `14` | - |
| `MANTLE_CAP_CONTAINER_CLOSE_HOOK` | `15` | - |
| `MANTLE_CAP_LOGIN_PACKET_HOOK` | `16` | - |
| `MANTLE_CAP_INV_TX_HOOK` | `17` | - |
| `MANTLE_CAP_CHUNK_VIEW_HOOK` | `18` | - |
| `MANTLE_CAP_CHUNK_RADIUS_HOOK` | `19` | - |
| `MANTLE_CAP_AUTH_INPUT_HOOK` | `20` | - |
| `MANTLE_CAP_PLAYER_ACTION_HOOK` | `21` | - |
| `MANTLE_CAP_PLAYER_SKIN_HOOK` | `22` | - |
| `MANTLE_CAP_ABILITIES_HOOK` | `23` | - |
| `MANTLE_CAP_MOVE_PLAYER_HOOK` | `24` | - |
| `MANTLE_CAP_ACTOR_EVENT_HOOK` | `25` | - |
| `MANTLE_CAP_LEVEL_EVENT_HOOK` | `26` | - |
| `MANTLE_CAP_MOB_EFFECT_HOOK` | `27` | - |
| `MANTLE_CAP_BLOCK_ACTOR_DATA_HOOK` | `28` | - |
| `MANTLE_CAP_MODAL_FORM_RESP_HOOK` | `29` | - |
| `MANTLE_CAP_NATIVE_SCOREBOARD` | `30` | Native scoreboard/sidebar packets |
| `MANTLE_CAP_BRIDGE_INSPECTOR` | `31` | Companion Behavior Pack `mantle_inspector` bridge |
| `MANTLE_CAP_SQLITE` | `32` | Built-in SQLite3 async database driver |
| `MANTLE_CAP_MYSQL` | `33` | Optional `dlopen` MySQL/MariaDB driver |
| `MANTLE_CAP_TLS_OPENSSL` | `34` | Optional `dlopen` OpenSSL (`libssl.so.3`/`1.1`) for `https://` & `wss://` |
| `MANTLE_CAP_WEBSOCKET` | `35` | Async RFC 6455 WebSocket Client (`ctx->websocket`) |
| `MANTLE_CAP_HOT_RELOAD` | `36` | Per-plugin ownership cleanup & `load/unload/reloadPlugin` |

### `MantleWsEventType`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_WS_OPEN` | `0` | Koneksi WebSocket berhasil dibuka (`101 Switching Protocols`) |
| `MANTLE_WS_TEXT` | `1` | Frame teks diterima |
| `MANTLE_WS_BINARY` | `2` | Frame biner diterima |
| `MANTLE_WS_CLOSE` | `3` | Koneksi ditutup (lihat `closeCode` & `reason`) |
| `MANTLE_WS_ERROR` | `4` | Terjadi kesalahan koneksi / handshake / TLS |

### `MantleInputMode`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_INPUT_MODE_UNKNOWN` | `0` | - |
| `MANTLE_INPUT_MODE_KEYBOARD_MOUSE` | `1` | - |
| `MANTLE_INPUT_MODE_TOUCH` | `2` | - |
| `MANTLE_INPUT_MODE_GAMEPAD` | `3` | - |
| `MANTLE_INPUT_MODE_MOTION_CONTROLLER` | `4` | - |

### `MantleHudElementBit`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_HUD_PAPER_DOLL` | `(1u << 0)` | - |
| `MANTLE_HUD_ARMOR` | `(1u << 1)` | - |
| `MANTLE_HUD_TOOLTIPS` | `(1u << 2)` | - |
| `MANTLE_HUD_TOUCH_CONTROLS` | `(1u << 3)` | - |
| `MANTLE_HUD_CROSSHAIR` | `(1u << 4)` | - |
| `MANTLE_HUD_HOTBAR` | `(1u << 5)` | - |
| `MANTLE_HUD_HEALTH` | `(1u << 6)` | - |
| `MANTLE_HUD_PROGRESS_BAR` | `(1u << 7)` | - |
| `MANTLE_HUD_HUNGER` | `(1u << 8)` | - |
| `MANTLE_HUD_AIR_BUBBLES` | `(1u << 9)` | - |
| `MANTLE_HUD_HORSE_HEALTH` | `(1u << 10)` | - |
| `MANTLE_HUD_STATUS_EFFECTS` | `(1u << 11)` | - |
| `MANTLE_HUD_ITEM_TEXT` | `(1u << 12)` | - |

### `MantleTeleportCause`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_TP_UNKNOWN` | `0` | - |
| `MANTLE_TP_PLUGIN` | `1` | - |
| `MANTLE_TP_COMMAND` | `2` | - |
| `MANTLE_TP_ENDER_PEARL` | `3` | - |
| `MANTLE_TP_NETHER_PORTAL` | `4` | - |
| `MANTLE_TP_END_PORTAL` | `5` | - |
| `MANTLE_TP_CHORUS_FRUIT` | `6` | - |

### `MantleItemFrameAction`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_FRAME_PLACE` | `0` | - |
| `MANTLE_FRAME_REMOVE` | `1` | - |
| `MANTLE_FRAME_ROTATE` | `2` | - |

### `MantleModalFieldType`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_MODAL_INPUT` | `0` | - |
| `MANTLE_MODAL_TOGGLE` | `1` | - |
| `MANTLE_MODAL_SLIDER` | `2` | - |
| `MANTLE_MODAL_DROPDOWN` | `3` | - |
| `MANTLE_MODAL_HEADER` | `4` | - |
| `MANTLE_MODAL_LABEL` | `5` | - |
| `MANTLE_MODAL_DIVIDER` | `6` | - |

### `MantleDbParamType`

| Nilai Enum | Kode | Keterangan |
|---|---|---|
| `MANTLE_DB_PARAM_NULL` | `0` | - |
| `MANTLE_DB_PARAM_INT64` | `1` | - |
| `MANTLE_DB_PARAM_DOUBLE` | `2` | - |
| `MANTLE_DB_PARAM_TEXT` | `3` | - |
| `MANTLE_DB_PARAM_BLOB` | `4` | - |

---

## 3. Struct Data, Konfigurasi & Context (41 Struct)

Daftar lengkap struct data, konfigurasi, dan context dipisahkan ke:
- [Struct Data, Konfigurasi & Context](types/structs-reference.md)

## 4. Callback Typedefs (109 Callback)

Seluruh callback C ABI menerima `void* userData` sebagai parameter terakhir agar plugin dapat meneruskan state secara aman.

```c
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
typedef void (*MantleBlockQueryCallback)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* blockId, void* userData);
typedef void (*MantleFormResponseCallback)(const char* playerName, bool cancelled, int32_t selection, const char* responseJson, void* userData);
typedef void (*MantleInventoryQueryCallback)(const char* playerName, const char* itemsJson, void* userData);
typedef void (*MantleEntitiesQueryCallback)(const char* entitiesJson, void* userData);
typedef void (*MantleScoreQueryCallback)(const char* objective, const char* target, bool found, int32_t score, void* userData);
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
typedef void (*MantlePluginStateChangeCallback)(const MantlePluginStateChangeEvent* ev, void* userData);
typedef void (*MantlePlayerPostRespawnCallback)(const MantlePlayerPostRespawnEvent* ev, void* userData);
typedef void (*MantleServerCommandCallback)(MantleServerCommandEvent* ev, void* userData);
typedef void (*MantleServerLoadCallback)(const MantleServerLoadEvent* ev, void* userData);
typedef void (*MantlePlayerLevelChangeCallback)(const MantlePlayerLevelChangeEvent* ev, void* userData);
typedef void (*MantleDynamicTabCompleteCallback)(const char* cmdName, const char* senderName, const char* args, MantleStringVisitorCallback outCb, void* outUserData, void* userData);
typedef void (*MantleServerListPingCallback)(MantleServerListPingEvent* ev, void* userData);
typedef void (*MantleP1NativeEventCallback)(MantleP1NativeEvent* ev, void* userData);
typedef void (*MantleGameplayEventCallback)(MantleGameplayEvent* ev, void* userData);
typedef void (*MantleHttpResponseCallback)(const MantleHttpResponse* resp, void* userData);
typedef void (*MantleDbExecCallback)(const MantleDbExecResult* res, void* userData);
typedef void (*MantleDbQueryCallback)(const MantleDbQueryResult* res, void* userData);
typedef void (*MantleServiceEventCallback)(const MantleServiceEvent* ev, void* userData);
```

---
[← Kembali ke Indeks](README.md) | [Lanjut ke Referensi Event →](03-events-reference.md)


---

## Struct & Enum Tambahan (Plugin Ecosystem Fase 1)

- `MantleBlockSample` (`structSize`, `x`, `y`, `z`, `blockId[64]`)
- `MantleBanInfo` (`structSize`, `target[64]`, `reason[256]`, `source[64]`, `createdAtEpochSec`, `expiresAtEpochSec`, `isIpBan`)
- `MantlePermissionContext` (`structSize`, `dimension`, `gamemode`, `contextJson`)
- `MantlePermissionChangeEvent` (`structSize`, `playerName`, `xuid`, `permission`, `oldValue`, `newValue`, `source`)
- `MantlePlayerOpChangeEvent` (`structSize`, `playerName`, `xuid`, `wasOp`, `isOp`)
- `MantleContainerTransactionEvent` (`structSize`, `playerName`, `xuid`, `dimension`, `x`, `y`, `z`, `slot`, `actionType`, `oldItem`, `newItem`, `cancelled`)
- `MantleTeamVisibility`, `MantleTeamCollision`, `MantleTeamOptions` (`structSize`, `color`, `nametagVisibility`, `collisionRule`, `seeFriendlyInvisibles`)
- `MantleSidebarEntry` (`structSize`, `text`, `score`)
- `MantleClickType` (`MANTLE_CLICK_LEFT` .. `MANTLE_CLICK_DOUBLE`, `MANTLE_CLICK_UNKNOWN`)
- Callback typedef: `MantleTeleportAsyncCallback`, `MantlePermissionChangeCallback`, `MantlePlayerOpChangeCallback`, `MantleContainerTransactionCallback`

## Struct & Enum Tambahan (Plugin Ecosystem Fase 2)

- `MantleFakeEntityAction` (`MANTLE_FAKE_INTERACT = 0`, `MANTLE_FAKE_ATTACK = 1`)
- `MantleFakeEntityInteractEvent` (`structSize`, `playerName`, `xuid`, `fakeEntityId`, `actionType`, `cancelled`)
- `MantleFakePlayerConfig` (`structSize`, `nameTag`, `skinId`, `skinDataBase64`, `capeDataBase64`, `geometryName`, `geometryJson`, `scale`)
- Callback typedef: `MantleFakeEntityInteractCallback`

## Struct & Enum Tambahan (Plugin Ecosystem Fase 3)

- `MantleBlockUpdateFlags` (`MANTLE_BLOCK_UPDATE_NONE = 0`, `NEIGHBORS = 1`, `CLIENTS = 2`, `ALL = 3`)
- `MantleBlockExplodeEvent` (`structSize`, `dimension`, `x`, `y`, `z`, `blockId`, `yield`, `cancelled`)
- Callback typedef: `MantleBlockExplodeCallback`


### Wave 2 Fase W2-1 (Append-Only Enums & Structs)
- Enum `MantleFakeEntityFlags`: bitmask flag penampilan fake entity (`NONE`, `ON_FIRE`, `SNEAKING`, `INVISIBLE`, `BABY`, `GLOWING`).
- Enum `MantleBossBarOverlay`: gaya notches BossBar (`PROGRESS`, `NOTCHED_6`, `NOTCHED_10`, `NOTCHED_12`, `NOTCHED_20`).
- Struct `MantleOfflinePlayerState`: `structSize`, `gameMode`, `xpLevel`, `xpProgress`, `respawnDimension[64]`, `respawnX/Y/Z`, `hasRespawnPos`.
- Struct `MantleBlockStateSample`: `structSize`, `x/y/z`, `blockId[64]`, `statesJson[256]`, `extraBlockId[64]`.
- Struct `MantleFloatingTextInfo`: `structSize`, `holoId`, `dimension[64]`, `x/y/z`, `text[512]`, `ownerPlugin[64]`, `visible`.
- Struct `MantleContextualPermissionProvider`: `structSize`, `providerName`, `priority`, `checkPermissionInContext(...)`, `isOperator(...)`, `onPermissionRegistered(...)`, `userData`.
- Append-only pada `MantleVirtualChestClickEvent`: `int32_t clickType` (`MantleClickType`) dan `MantleSlotItem cursorItem`.

### Wave 2 Fase W2-4 (Append-Only Callback Typedef)
- Callback typedef: `MantleAnvilInputCallback` (`void (*)(uint64_t sessionId, const char* playerName, const char* submittedText, bool cancelled, void* userData)`).

### Wave 3 (Append-Only Structs)
- Struct `MantleFakeEntityInfo`: `structSize`, `fakeEntityId`, `viewerPlayer[64]`, `entityTypeId[64]`, `nameTag[256]`, `ownerPlugin[64]`, `x/y/z`, `yaw`, `pitch`, `headYaw`, `scale`, `poseId`, `flagsMask`, `passengerFakeId`, `isFakePlayer`, `viewerCount`.
