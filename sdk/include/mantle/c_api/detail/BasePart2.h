#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct MantleSlotItem {
    uint32_t structSize;
    int32_t  slot;
    char     itemId[64];
    int32_t  count;
    int32_t  data;
    char     nameTag[128];
    int32_t  durabilityDamage;
    bool     keepOnDeath;
    char     lockMode[32];
    size_t   loreCount;
    size_t   enchantCount;
    size_t   canPlaceOnCount;
    size_t   canDestroyCount;
    size_t   customTagLen;     // Panjang penuh customTagJson (bila > 511, gunakan getSlotItemCustomTagJson)
    size_t   nbtBase64Len;     // Panjang penuh nbtBase64 (bila > 1023, gunakan getSlotItemNbtBase64)
    char     customTagJson[512];
    char     nbtBase64[1024];
    bool     truncated;        // true jika customTagJson atau nbtBase64 terpotong dari buffer inline
    bool     empty;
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
    const char* statesJson;   // opsional NULL
    //
    const char* extraBlockId; // opsional: layer 1 / waterlogging
    const char* nbtBase64;    // opsional: block entity NBT base64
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
    int64_t           uniqueId;
    uint64_t          runtimeId;
    char              typeId[64];
    char              nameTag[128];
    char              dimension[32];
    double            x;
    double            y;
    double            z;
    float             health;
    float             maxHealth;
    //
    float             yaw;
    float             pitch;
    float             headYaw;
    double            vx;
    double            vy;
    double            vz;
    int64_t           ownerUniqueId;
    MantleSpawnReason spawnReason;
    int32_t           variant;
    int32_t           color;
    float             scale;
    float             hitboxWidth;
    float             hitboxHeight;
    bool              onGround;
    bool              isBaby;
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

typedef enum MantleChunkBlockLayout {
    MANTLE_CHUNK_LAYOUT_YZX = 0, // index = ((y - minY) * 16 + z) * 16 + x
    MANTLE_CHUNK_LAYOUT_XZY = 1  // index = (x * 16 + z) * height + (y - minY)
} MantleChunkBlockLayout;

typedef struct MantleChunkBlockEntity {
    uint32_t    structSize;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* id;
    const char* nbtJson; // NULL jika tidak tersedia
} MantleChunkBlockEntity;

typedef struct MantleChunkSnapshot {
    uint32_t                      structSize;
    char                          dimension[32];
    int32_t                       chunkX;
    int32_t                       chunkZ;
    int32_t                       minY;                    // mis. -64
    int32_t                       height;                  // mis. 384
    uint32_t                      layout;                  // MantleChunkBlockLayout
    uint32_t                      paletteCount;
    const char* const*            blockPalette;            // array string blockId ukuran paletteCount
    const char* const*            blockPaletteStatesJson;  // opsional: JSON states per entri palet (NULL jika kosong)
    const uint16_t*               blockIndices;            // indeks palette [16 * height * 16] sesuai field layout
    const uint16_t*               extraBlockIndices;       // opsional: layer 1 / waterlogging [16 * height * 16] (NULL jika tidak ada)
    bool                          isBiome3D;               // false = [16*16] (z*16+x), true = [16*height*16] sesuai layout
    uint32_t                      biomeIdsCount;           // jumlah elemen valid pada biomeIds
    uint32_t                      biomePaletteCount;       // jumlah entri valid pada biomePalette
    const char* const*            biomePalette;            // opsional: array string biomeId ukuran biomePaletteCount
    const uint16_t*               biomeIds;                // indeks biome berukuran biomeIdsCount
    const uint8_t*                skyLight;                // opsional: [16 * height * 16] nilai 0..15 (NULL jika tidak tersedia)
    const uint8_t*                blockLight;              // opsional: [16 * height * 16] nilai 0..15 (NULL jika tidak tersedia)
    const int16_t*                heightmap;               // opsional: [16 * 16] (z * 16 + x), tertinggi per kolom (NULL jika tidak tersedia)
    uint32_t                      blockEntityCount;
    const MantleChunkBlockEntity* blockEntities;           // opsional: array block entity ukuran blockEntityCount
    uint64_t                      capturedAtTick;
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
    char        key;           // untuk shaped recipe (mis. 'D', 'S'); abaikan di shapeless
    const char* itemId;        // mis. "minecraft:diamond"
    int32_t     data;          // -1 = any data
    int32_t     count;
    //
    const char* itemTag;       // opsional: item tag (mis. "minecraft:planks")
    const char* customTagJson; // opsional: JSON metadata kustom
    const char* nbtBase64;     // opsional: raw NBT base64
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
    const char*     tag;           // "furnace" | "blast_furnace" | "smoker" | "campfire"
    //
    float           xp;            // XP per item smelted (0 = default vanilla)
    int32_t         cookTimeTicks; // durasi masak dalam tick (0 = default vanilla)
} MantleFurnaceRecipe;

typedef struct MantleTickEvent {
    uint32_t    structSize;
    uint64_t tickCount;
    double   lastMspt;
} MantleTickEvent;

typedef struct MantlePlayerJoinEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int64_t     uniqueId;
    uint64_t    runtimeId;
    //
    const char* ipAddress;
    int32_t     deviceOS;
    bool        firstJoin;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* modifiedJoinMessage;
    bool        joinMessageModified;
} MantlePlayerJoinEvent;

typedef struct MantlePlayerQuitEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int64_t     uniqueId;
    //
    const char* quitReason; // "disconnect" | "timeout" | "kick"
    const char* dimension;
    double      x;
    double      y;
    double      z;
    uint64_t    runtimeId;
    const char* modifiedQuitMessage;
    bool        quitMessageModified;
} MantlePlayerQuitEvent;

typedef struct MantlePlayerRespawnEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    int64_t     uniqueId;
    char        respawnDimension[32];
    double      respawnX;
    double      respawnY;
    double      respawnZ;
    uint8_t     locationModified;
} MantlePlayerRespawnEvent;

typedef struct MantlePlayerPreLoginEvent {
    uint32_t    structSize;
    const char*     playerName;
    const char*     xuid;
    const char*     ipAddress;
    int32_t         deviceOS;
    const char*     clientVersion;
    bool            cancelled;
    char            kickReason[256];
    const char*     uuid;
    const char*     deviceId;
    //
    int32_t         protocolVersion;
    const char*     serverAddress;
    bool            isAuthenticated;
    const char*     languageCode;
    MantleInputMode inputMode;
    int32_t         uiProfile;
    const char*     playFabId;
} MantlePlayerPreLoginEvent;

typedef struct MantleChatEvent {
    uint32_t    structSize;
    const char* senderName;
    const char* senderXuid;
    const char* message;
    const char* modifiedMessage;    // NULL jika tidak dimodifikasi; mutasi lewat setMessage()
    bool        messageModified;
    bool        cancelled;
    const char* const* recipients;  // daftar gamertag penerima jika recipientsModified == true (tanpa batas 64)
    size_t      recipientCount;
    bool        recipientsModified;
    void*       _internal;          // opaque host state untuk backing storage dinamis
    bool        (*setMessage)(struct MantleChatEvent* ev, const char* newMessage);
    bool        (*setRecipients)(struct MantleChatEvent* ev, const char* const* names, size_t count);
    bool        (*clearRecipients)(struct MantleChatEvent* ev);
} MantleChatEvent;

typedef struct MantlePlayerDeathEvent {
    uint32_t        structSize;
    const char*     playerName;
    const char*     xuid;
    int64_t         uniqueId;
    const char*     dimension;
    double          x;
    double          y;
    double          z;
    const char*     cause;
    const char*     killerName;
    uint8_t         keepInventory;
    uint8_t         keepXp;
    char            modifiedDeathMessage[256];
    uint8_t         deathMessageModified;
    MantleSlotItem* drops;
    size_t          dropCount;
    size_t          maxDrops;
    int32_t         droppedExp;
} MantlePlayerDeathEvent;

typedef struct MantlePlayerMoveEvent {
    uint32_t    structSize;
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
    //
    float       fromYaw;
    float       fromPitch;
    float       toYaw;
    float       toPitch;
    bool        onGround;
} MantlePlayerMoveEvent;

typedef struct MantleDimensionChangeEvent {
    uint32_t    structSize;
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
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    bool        isConsole;
    const char* rawCommand;
    bool        cancelled;
} MantleCommandPreprocessEvent;

typedef struct MantleBlockEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* blockId;
    const char* itemId;
    bool        cancelled;
    //
    int32_t     face;          // -1 = unknown, 0..5 = Bedrock block face
    float       hitX;
    float       hitY;
    float       hitZ;
    const char* statesJson;    // NULL jika tidak tersedia
    int32_t     hand;          // 0 = mainhand, 1 = offhand
    int32_t     expToDrop;
    bool        dropItems;
    int64_t     playerUniqueId;
} MantleBlockEvent;

typedef struct MantlePistonMoveEvent {
    uint32_t              structSize;
    const char*           dimension;
    int32_t               pistonX;
    int32_t               pistonY;
    int32_t               pistonZ;
    int32_t               direction; // 0=down,1=up,2=north,3=south,4=west,5=east
    uint8_t               isExtending;
    uint8_t               isSticky;
    const MantleBlockPos* movedBlocks;
    size_t                movedBlockCount;
    bool                  cancelled;
} MantlePistonMoveEvent;

typedef struct MantleExplosionEvent {
    uint32_t        structSize;
    const char*     sourceTypeId;
    const char*     dimension;
    double          x;
    double          y;
    double          z;
    int32_t         impactedBlockCount;
    bool            cancelled;
    //
    float           radius;
    uint8_t         causesFire;
    uint8_t         breaksBlocks;
    int64_t         sourceEntityUniqueId;
    float           yield;
    MantleBlockPos* blocks;
    size_t          blockCount;
    size_t          maxBlocks;
} MantleExplosionEvent;

typedef struct MantleEntityInteractEvent {
    uint32_t    structSize;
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

typedef enum MantleDamageCause {
    MANTLE_DAMAGE_UNKNOWN         = 0,
    MANTLE_DAMAGE_CONTACT         = 1,
    MANTLE_DAMAGE_ENTITY_ATTACK   = 2,
    MANTLE_DAMAGE_PROJECTILE      = 3,
    MANTLE_DAMAGE_SUFFOCATION     = 4,
    MANTLE_DAMAGE_FALL            = 5,
    MANTLE_DAMAGE_FIRE            = 6,
    MANTLE_DAMAGE_LAVA            = 7,
    MANTLE_DAMAGE_DROWNING        = 8,
    MANTLE_DAMAGE_EXPLOSION       = 9,
    MANTLE_DAMAGE_VOID            = 10,
    MANTLE_DAMAGE_MAGIC           = 11,
    MANTLE_DAMAGE_STARVATION      = 12,
    MANTLE_DAMAGE_LIGHTNING       = 13,
    MANTLE_DAMAGE_CUSTOM          = 99
} MantleDamageCause;

#ifdef __cplusplus
}
#endif
