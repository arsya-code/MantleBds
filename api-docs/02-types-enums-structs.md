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

### `struct MantlePluginInfo`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*        name;` | - |
| `const char*        version;` | - |
| `const char*        author;` | - |
| `const char*        description;` | - |
| `const char* const* depend;` | - |
| `size_t             dependCount;` | - |
| `const char* const* softDepend;` | - |
| `size_t             softDependCount;` | - |

### `struct MantleLoadedPluginInfo`

| Deklarasi Field | Keterangan |
|---|---|
| `char name[64];` | - |
| `char version[32];` | - |
| `char author[64];` | - |
| `char filename[128];` | - |
| `char sha256[65];` | - |
| `bool enabled;` | - |

### `struct MantleStatsSnapshot`

| Deklarasi Field | Keterangan |
|---|---|
| `double     currentMspt;` | - |
| `double     averageMspt;` | - |
| `double     tps;` | - |
| `double     ramRssMb;` | - |
| `uint64_t   totalTicks;` | - |
| `uint64_t   aiCallsTotal;` | - |
| `uint64_t   aiCallsSkipped;` | - |
| `uint64_t   collisionsSkipped;` | - |
| `MantleZone zone;` | - |

### `struct MantleCmdParam`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*        name;` | - |
| `MantleCmdParamType type;` | - |
| `const char*        enumName;` | - |
| `bool               optional;` | - |

### `struct MantleNativeCmdContext`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*        senderName;` | - |
| `const char*        senderXuid;` | - |
| `bool               isConsole;` | - |
| `const char*        rawCommand;` | - |
| `const char* const* argv;` | - |
| `size_t             argc;` | - |

### `struct MantlePermChild`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* node;` | - |
| `bool        value;` | - |

### `struct MantlePermissionDef`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*            node;` | - |
| `const char*            description;` | - |
| `MantlePermDefault      defaultVal;` | - |
| `const MantlePermChild* children;` | - |
| `size_t                 childCount;` | - |

### `struct MantlePermissionProvider`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* providerName;` | - |
| `int32_t     priority;` | - |
| `MantleTriState (*checkPermission)(const char* nameOrXuid, const char* xuid,` | - |
| `const char* permission, void* userData);` | - |
| `MantleTriState (*isOperator)(const char* nameOrXuid, const char* xuid, void* userData);` | - |
| `void (*onPermissionRegistered)(const MantlePermissionDef* def, void* userData);` | - |
| `void* userData;` | - |

### `struct MantlePlayerState`

| Deklarasi Field | Keterangan |
|---|---|
| `char           name[64];` | - |
| `char           xuid[32];` | - |
| `char           dimension[32];` | - |
| `double         x;` | - |
| `double         y;` | - |
| `double         z;` | - |
| `float          yaw;` | - |
| `float          pitch;` | - |
| `float          health;` | - |
| `float          maxHealth;` | - |
| `MantleGamemode gamemode;` | - |
| `char           heldItemId[64];` | - |
| `bool           online;` | - |
| `int64_t        uniqueId;` | - |
| `uint64_t       runtimeId;` | - |

### `struct MantlePlayerNetworkInfo`

| Deklarasi Field | Keterangan |
|---|---|
| `char    name[64];` | - |
| `char    xuid[32];` | - |
| `char    ipAddress[64];` | - |
| `int32_t deviceOS;` | - |
| `int32_t pingMs;` | - |
| `int32_t avgPingMs;` | - |
| `bool    online;` | - |
| `char    uuid[40];` | - |
| `char    deviceId[64];` | - |

### `struct MantlePlayerMovementFlags`

| Deklarasi Field | Keterangan |
|---|---|
| `bool onGround;` | - |
| `bool sprinting;` | - |
| `bool sneaking;` | - |
| `bool gliding;` | - |
| `bool swimming;` | - |
| `bool flying;` | - |
| `bool inWater;` | - |
| `bool online;` | - |

### `struct MantleItemEnchantment`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* id;` | - |
| `int32_t     level;` | - |

### `struct MantleItemStack`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*                  itemId;` | - |
| `int32_t                      count;` | - |
| `int32_t                      data;` | - |
| `const char*                  nameTag;` | - |
| `const char* const*           loreLines;` | - |
| `size_t                       loreCount;` | - |
| `const MantleItemEnchantment* enchants;` | - |
| `size_t                       enchantCount;` | - |
| `int32_t                      durabilityDamage;` | - |
| `bool                         keepOnDeath;` | - |
| `const char*                  lockMode;` | - |
| `const char*                  customTagJson;` | opsional: JSON metadata kustom item |
| `const char*                  nbtBase64;` | opsional: raw NBT terenkode base64 |

### `struct MantleSlotItem`

| Deklarasi Field | Keterangan |
|---|---|
| `int32_t slot;` | - |
| `char    itemId[64];` | - |
| `int32_t count;` | - |
| `int32_t data;` | - |
| `char    nameTag[128];` | - |
| `int32_t durabilityDamage;` | - |
| `char    customTagJson[512];` | - |
| `char    nbtBase64[1024];` | - |
| `bool    empty;` | - |

### `struct MantleItemAdventureFlags`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* const* canPlaceOn;` | - |
| `size_t             canPlaceOnCount;` | - |
| `const char* const* canDestroy;` | - |
| `size_t             canDestroyCount;` | - |

### `struct MantleEffectInfo`

| Deklarasi Field | Keterangan |
|---|---|
| `char    effectId[64];` | - |
| `int32_t durationTicks;` | - |
| `int32_t amplifier;` | - |

### `struct MantleBlockPos`

| Deklarasi Field | Keterangan |
|---|---|
| `int32_t x;` | - |
| `int32_t y;` | - |
| `int32_t z;` | - |

### `struct MantleBlockPlacement`

| Deklarasi Field | Keterangan |
|---|---|
| `int32_t     x;` | - |
| `int32_t     y;` | - |
| `int32_t     z;` | - |
| `const char* blockId;` | - |
| `const char* statesJson;` | opsional NULL |

### `struct MantleAABB`

| Deklarasi Field | Keterangan |
|---|---|
| `double minX;` | - |
| `double minY;` | - |
| `double minZ;` | - |
| `double maxX;` | - |
| `double maxY;` | - |
| `double maxZ;` | - |

### `struct MantleEntitySnapshot`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t  uniqueId;` | - |
| `uint64_t runtimeId;` | - |
| `char     typeId[64];` | - |
| `char     nameTag[128];` | - |
| `char     dimension[32];` | - |
| `double   x;` | - |
| `double   y;` | - |
| `double   z;` | - |
| `float    health;` | - |
| `float    maxHealth;` | - |

### `struct MantleActionFormButton`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* text;` | - |
| `const char* iconPath;` | - |

### `struct MantleModalFormField`

| Deklarasi Field | Keterangan |
|---|---|
| `MantleModalFieldType type;` | - |
| `const char*          label;` | - |
| `const char*          placeholder;` | untuk INPUT |
| `const char*          defaultText;` | untuk INPUT |
| `bool                 defaultBool;` | untuk TOGGLE |
| `float                minVal;` | untuk SLIDER |
| `float                maxVal;` | untuk SLIDER |
| `float                stepVal;` | untuk SLIDER |
| `float                defaultFloat;` | untuk SLIDER |
| `const char* const*   options;` | untuk DROPDOWN |
| `size_t               optionCount;` | untuk DROPDOWN |
| `int32_t              defaultIndex;` | untuk DROPDOWN |

### `struct MantleAntiXrayConfig`

| Deklarasi Field | Keterangan |
|---|---|
| `bool               enabled;` | - |
| `int32_t            mode;` | - |
| `const char* const* hiddenBlockIds;` | - |
| `size_t             hiddenBlockCount;` | - |

### `struct MantleBlockRaycastHit`

| Deklarasi Field | Keterangan |
|---|---|
| `bool    hit;` | - |
| `int32_t x;` | - |
| `int32_t y;` | - |
| `int32_t z;` | - |
| `int32_t face;` | 0=down,1=up,2=north,3=south,4=west,5=east |
| `double  hitX;` | - |
| `double  hitY;` | - |
| `double  hitZ;` | - |
| `double  distance;` | - |
| `char    blockId[64];` | - |

### `struct MantleEntityRaycastHit`

| Deklarasi Field | Keterangan |
|---|---|
| `bool    hit;` | - |
| `int64_t uniqueId;` | - |
| `char    typeId[64];` | - |
| `char    nameTag[128];` | - |
| `double  hitX;` | - |
| `double  hitY;` | - |
| `double  hitZ;` | - |
| `double  distance;` | - |

### `struct MantleChunkSnapshot`

| Deklarasi Field | Keterangan |
|---|---|
| `char            dimension[32];` | - |
| `int32_t         chunkX;` | - |
| `int32_t         chunkZ;` | - |
| `int32_t         minY;` | mis. -64 |
| `int32_t         height;` | mis. 384 |
| `uint32_t        paletteCount;` | - |
| `const char* const* blockPalette;` | array string blockId ukuran paletteCount |
| `const uint16_t* blockIndices;` | indeks palette [16 * height * 16] (y-major atau x,z,y) |
| `const uint16_t* biomeIds;` | biome id [16 * 16] atau [16 * height * 16] |
| `uint64_t        capturedAtTick;` | - |

### `struct MantleWorldBorder`

| Deklarasi Field | Keterangan |
|---|---|
| `double centerX;` | - |
| `double centerZ;` | - |
| `double size;` | diameter penuh (radius = size / 2), <= 0 = nonaktif |
| `double damageBuffer;` | jarak luar border sebelum mulai kena damage |
| `double damageAmount;` | damage per blok per detik di luar buffer |
| `double warningDistance;` | jarak peringatan visual/partikel |
| `bool   enabled;` | - |

### `struct MantleRecipeIngredient`

| Deklarasi Field | Keterangan |
|---|---|
| `char        key;` | untuk shaped recipe (mis. 'D', 'S'); abaikan di shapeless |
| `const char* itemId;` | mis. "minecraft:diamond" |
| `int32_t     data;` | -1 = any data |
| `int32_t     count;` | - |

### `struct MantleShapedRecipe`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*                   recipeId;` | - |
| `const char*                   pattern[3];` | hingga 3 baris (boleh NULL jika < 3) |
| `size_t                        patternRows;` | - |
| `const MantleRecipeIngredient* ingredients;` | - |
| `size_t                        ingredientCount;` | - |
| `MantleItemStack               result;` | - |
| `const char*                   tag;` | default "crafting_table" |

### `struct MantleShapelessRecipe`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*                   recipeId;` | - |
| `const MantleRecipeIngredient* ingredients;` | - |
| `size_t                        ingredientCount;` | - |
| `MantleItemStack               result;` | - |
| `const char*                   tag;` | default "crafting_table" |

### `struct MantleFurnaceRecipe`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*     recipeId;` | - |
| `const char*     inputItemId;` | - |
| `int32_t         inputData;` | - |
| `MantleItemStack result;` | - |
| `const char*     tag;` | "furnace" \| "blast_furnace" \| "smoker" \| "campfire" |

### `struct MantleHttpResponse`

| Deklarasi Field | Keterangan |
|---|---|
| `uint64_t    requestId;` | - |
| `int32_t     statusCode;` | - |
| `const char* headersJson;` | - |
| `const char* body;` | - |
| `size_t      bodySize;` | - |
| `const char* error;` | - |
| `bool        ok;` | - |

### `struct MantleDbExecResult`

| Deklarasi Field | Keterangan |
|---|---|
| `bool        ok;` | - |
| `int64_t     rowsAffected;` | - |
| `int64_t     lastInsertId;` | - |
| `const char* error;` | - |

### `struct MantleDbQueryResult`

| Deklarasi Field | Keterangan |
|---|---|
| `bool        ok;` | - |
| `const char* rowsJson;` | - |
| `size_t      rowCount;` | - |
| `const char* error;` | - |

### `struct MantleDbParam`

| Deklarasi Field | Keterangan |
|---|---|
| `MantleDbParamType type;` | - |
| `int64_t           intVal;` | - |
| `double            doubleVal;` | - |
| `const char*       textVal;` | - |
| `const uint8_t*    blobVal;` | - |
| `size_t            blobSize;` | - |

### `struct MantleDbStatement`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*          sql;` | - |
| `const MantleDbParam* params;` | - |
| `size_t               paramCount;` | - |

### `struct MantleMysqlConfig`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* host;` | - |
| `uint16_t    port;` | default 3306 jika 0 |
| `const char* user;` | - |
| `const char* password;` | - |
| `const char* database;` | - |
| `uint32_t    poolSize;` | default 4, max 16 |
| `uint32_t    timeoutSec;` | default 5 |

### `struct MantleServiceDescriptor`

| Deklarasi Field | Keterangan |
|---|---|
| `uint32_t              structSize;` | sizeof(MantleServiceDescriptor) |
| `const char*           serviceName;` | mis. "mantle.placeholders" / "luckperms.api" |
| `const char*           ownerPlugin;` | opsional (auto-detect dari PluginLoader jika NULL) |
| `const char*           description;` | opsional |
| `uint32_t              serviceVersion;` | versi ABI saat ini (mis. 2) |
| `uint32_t              minCompatibleVersion;` | versi minimum yang masih kompatibel ABI (0 = sama dengan serviceVersion) |
| `uint32_t              apiStructSize;` | sizeof(MyPluginApiStruct), 0 jika tidak dicek |
| `const void*           apiTable;` | pointer ke struct vtable C ABI |
| `MantleServicePriority priority;` | - |

### `struct MantleServiceInfo`

| Deklarasi Field | Keterangan |
|---|---|
| `char                  serviceName[128];` | - |
| `char                  ownerPlugin[64];` | - |
| `char                  description[128];` | - |
| `uint32_t              serviceVersion;` | - |
| `uint32_t              minCompatibleVersion;` | - |
| `uint32_t              apiStructSize;` | - |
| `MantleServicePriority priority;` | - |
| `bool                  isPrimary;` | - |

### `struct MantleServiceEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `MantleServiceEventAction action;` | - |
| `const char*              serviceName;` | - |
| `const char*              ownerPlugin;` | - |
| `uint32_t                 serviceVersion;` | - |
| `uint32_t                 apiStructSize;` | - |
| `MantleServicePriority    priority;` | - |
| `const void*              apiTable;` | - |

### `struct MantleServerContext`

| Deklarasi Field | Keterangan |
|---|---|
| `uint32_t                    apiVersion;` | - |
| `uint32_t                    structSize;` | - |
| `const char*                 mantleVersion;` | - |
| `const MantleLoggerApi*      logger;` | - |
| `const MantleEventApi*       events;` | - |
| `const MantleCommandApi*     commands;` | - |
| `const MantlePermissionApi*  permissions;` | - |
| `const MantleServiceApi*     services;` | - |
| `const MantleSchedulerApi*   scheduler;` | - |
| `const MantlePlayerApi*      players;` | - |
| `const MantleWorldApi*       worlds;` | - |
| `const MantleEntityApi*      entities;` | - |
| `const MantleUiApi*          ui;` | - |
| `const MantleScoreboardApi*  scoreboard;` | - |
| `const MantleMessengerApi*   messenger;` | - |
| `const MantleDiagnosticsApi* diagnostics;` | - |
| `const MantleUnsafeApi*      unsafe;` | - |
| `const MantleStorageApi*     storage;` | - |
| `const MantlePacketApi*      packets;` | - |
| `const MantlePluginApi*      plugins;` | - |
| `const MantleRecipeApi*      recipes;` | - |
| `const MantleTextApi*        text;` | - |
| `const MantleHttpApi*        http;` | - |
| `const MantleDatabaseApi*    database;` | - |

---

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