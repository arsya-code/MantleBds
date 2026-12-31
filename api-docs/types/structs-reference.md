# Struct Data, Konfigurasi & Context Reference

Bagian dari [02-types-enums-structs.md](../02-types-enums-structs.md).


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

