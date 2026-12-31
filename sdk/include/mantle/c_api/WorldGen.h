#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// 5.25 Native World Generation & Mega-Structure Domain (Domain #25, ABI v1)
// @stability stable @backend native

typedef uint32_t MantleBlockHandle; // 0 = invalid / unresolved
typedef uint16_t MantleBiomeHandle; // 0xFFFF = invalid / unresolved

typedef enum MantleWorldGenMode {
    MANTLE_WORLDGEN_MODIFY_VANILLA  = 0, // Vanilla runs first; plugin modifies output
    MANTLE_WORLDGEN_REPLACE_VANILLA = 1  // Skip vanilla completely (0% vanilla noise/decoration waste)
} MantleWorldGenMode;

typedef enum MantleWorldGenStageFlags {
    MANTLE_WG_STAGE_NONE                      = 0u,
    MANTLE_WG_STAGE_REPLACE_BIOMES            = (1u << 0),
    MANTLE_WG_STAGE_REPLACE_TERRAIN           = (1u << 1),
    MANTLE_WG_STAGE_REPLACE_CAVES             = (1u << 2),
    MANTLE_WG_STAGE_REPLACE_SURFACE           = (1u << 3),
    MANTLE_WG_STAGE_REPLACE_STRUCTURES        = (1u << 4),
    MANTLE_WG_STAGE_REPLACE_POSTPROCESS       = (1u << 5),
    MANTLE_WG_STAGE_REPLACE_ALL               = 0x3Fu,
    MANTLE_WG_PRESERVE_END_CENTRAL_ISLAND     = (1u << 8) // Keep r<=128 around (0,0) in the_end for Ender Dragon
} MantleWorldGenStageFlags;

typedef enum MantleStructureFormat {
    MANTLE_STRUCT_FMT_AUTO        = 0, // Detect from extension / magic bytes
    MANTLE_STRUCT_FMT_SCHEM       = 1, // Sponge Schematic v2 / v3 (.schem, gzip NBT)
    MANTLE_STRUCT_FMT_LITEMATIC   = 2, // Litematica (.litematic, gzip NBT)
    MANTLE_STRUCT_FMT_JAVA_NBT    = 3, // Java Structure NBT (.nbt, auto Java->Bedrock block mapper)
    MANTLE_STRUCT_FMT_MCSTRUCTURE = 4  // Bedrock Native (.mcstructure, no 64x64 limit)
} MantleStructureFormat;

typedef enum MantleStructureMirror {
    MANTLE_MIRROR_NONE = 0,
    MANTLE_MIRROR_X    = 1,
    MANTLE_MIRROR_Z    = 2,
    MANTLE_MIRROR_XZ   = 3
} MantleStructureMirror;

typedef enum MantleTerrainAdaptation {
    MANTLE_TERRAIN_ADAPT_NONE       = 0,
    MANTLE_TERRAIN_ADAPT_BEARD_THIN = 1, // Thin foundation skirt beneath floor + clear air above
    MANTLE_TERRAIN_ADAPT_BEARD_BOX  = 2, // Solid foundation box down to terrain
    MANTLE_TERRAIN_ADAPT_BURY       = 3  // Bury structure into surrounding terrain (dungeons/ruins)
} MantleTerrainAdaptation;

typedef enum MantleVanillaStructureDecision {
    MANTLE_VANILLA_STRUCT_ALLOW    = 0,
    MANTLE_VANILLA_STRUCT_DENY     = 1,
    MANTLE_VANILLA_STRUCT_ADJUST_Y = 2
} MantleVanillaStructureDecision;

typedef enum MantleBlockFlags {
    MANTLE_BLOCK_FLAG_NONE        = 0u,
    MANTLE_BLOCK_FLAG_AIR         = (1u << 0),
    MANTLE_BLOCK_FLAG_LIQUID      = (1u << 1),
    MANTLE_BLOCK_FLAG_SOLID       = (1u << 2),
    MANTLE_BLOCK_FLAG_REPLACEABLE = (1u << 3),
    MANTLE_BLOCK_FLAG_ORE         = (1u << 4),
    MANTLE_BLOCK_FLAG_WOOD        = (1u << 5),
    MANTLE_BLOCK_FLAG_LEAVES      = (1u << 6),
    MANTLE_BLOCK_FLAG_GLASS       = (1u << 7)
} MantleBlockFlags;

typedef struct MantleBuiltinBlocks {
    MantleBlockHandle air;
    MantleBlockHandle stone;
    MantleBlockHandle deepslate;
    MantleBlockHandle bedrock;
    MantleBlockHandle water;
    MantleBlockHandle lava;
    MantleBlockHandle grass;
    MantleBlockHandle dirt;
    MantleBlockHandle sand;
    MantleBlockHandle gravel;
    MantleBlockHandle snow;
    MantleBlockHandle netherrack;
    MantleBlockHandle soulSand;
    MantleBlockHandle basalt;
    MantleBlockHandle blackstone;
    MantleBlockHandle endStone;
    MantleBlockHandle obsidian;
} MantleBuiltinBlocks;

typedef struct MantleStructureBlockSwap {
    MantleBlockHandle fromBlock;
    MantleBlockHandle toBlock;
} MantleStructureBlockSwap;

typedef struct MantleStructurePlaceOptions {
    uint32_t                        structSize;
    int32_t                         x;
    int32_t                         y;
    int32_t                         z;
    int32_t                         rotationDeg;       // 0, 90, 180, 270
    MantleStructureMirror           mirror;
    float                           integrity;         // 0.0..1.0 (1.0 = intact, <1.0 = ruined/eroded)
    uint64_t                        seed;
    bool                            ignoreAir;
    bool                            waterlogMode;      // Preserve water when placing underwater
    bool                            includeEntities;
    MantleTerrainAdaptation         terrainAdaptation;
    MantleBlockHandle               foundationBlock;   // 0 = auto (stone/netherrack/end_stone)
    const MantleStructureBlockSwap* swaps;
    size_t                          swapCount;
    const char*                     lootTableOverride; // Optional loot table for chests/barrels
} MantleStructurePlaceOptions;

typedef struct MantleChunkGenContext MantleChunkGenContext;
struct MantleChunkGenContext {
    uint32_t    structSize;
    const char* dimension;
    int32_t     dimensionId;
    int64_t     worldSeed;
    int32_t     chunkX;
    int32_t     chunkZ;
    int32_t     minY;
    int32_t     maxY;
    int32_t     seaLevel;
    void*       internalChunk; // Opaque internal handle (do not dereference)
    void*       userData;

    // Lock-free fast direct LevelChunk R/W (lx, lz in [0..15], y in [minY..maxY])
    bool (*setBlock)(MantleChunkGenContext* ctx, int32_t lx, int32_t y, int32_t lz, MantleBlockHandle block);
    MantleBlockHandle (*getBlock)(const MantleChunkGenContext* ctx, int32_t lx, int32_t y, int32_t lz);
    bool (*fillColumn)(MantleChunkGenContext* ctx, int32_t lx, int32_t minY, int32_t maxY, int32_t lz,
                       MantleBlockHandle block);
    bool (*fillBox)(MantleChunkGenContext* ctx,
                    int32_t minLx, int32_t minY, int32_t minLz,
                    int32_t maxLx, int32_t maxY, int32_t maxLz,
                    MantleBlockHandle block);
    bool (*setExtraBlock)(MantleChunkGenContext* ctx, int32_t lx, int32_t y, int32_t lz, MantleBlockHandle block);

    // Direct 3D Biome R/W
    bool (*setBiome3D)(MantleChunkGenContext* ctx, int32_t lx, int32_t y, int32_t lz, MantleBiomeHandle biome);
    bool (*fillBiomeColumn)(MantleChunkGenContext* ctx, int32_t lx, int32_t lz, MantleBiomeHandle biome);
    MantleBiomeHandle (*getBiome3D)(const MantleChunkGenContext* ctx, int32_t lx, int32_t y, int32_t lz);

    // Heightmap query & recompute
    int32_t (*getHighestY)(const MantleChunkGenContext* ctx, int32_t lx, int32_t lz, MantleHeightmapType type);
    bool (*recomputeHeightmap)(MantleChunkGenContext* ctx);

    // Append-only fields (ABI: structSize >= 104)

    // Bulk sub-chunk R/W. subY is an absolute sub-chunk index: base Y = subY * 16
    // must lie fully within [minY..maxY]. Buffer layout is X-major then Z then Y:
    // index = (y * 16 + z) * 16 + x, i.e. blocks[(yLocal*16+lz)*16+lx], 16*16*16 = 4096 entries.
    bool (*setSubChunkBuffer)(MantleChunkGenContext* ctx, int32_t subY, const MantleBlockHandle* blocks);
    bool (*getSubChunkBuffer)(const MantleChunkGenContext* ctx, int32_t subY, MantleBlockHandle* outBlocks);
    bool (*setSubChunkUniform)(MantleChunkGenContext* ctx, int32_t subY, MantleBlockHandle block);

    // Bulk biome volume write: 4x4x4 biome cells (64 entries, same index order as blocks)
    // covering the full 16x16x16 sub-chunk grid of this chunk (all sub-chunks, cell (cy,cz,cy) at y = cy*4).
    // Cell index = (cy * 4 + cz) * 4 + cx, cells[cy][cz][cx]; full chunk height must fit in 4-cell columns.
    bool (*setBiomeVolume4x4)(MantleChunkGenContext* ctx, const MantleBiomeHandle* cells);

    // Worker-thread identity & scratch memory (stable within one callback invocation).
    int32_t (*getWorkerThreadIndex)(const MantleChunkGenContext* ctx);
    void* (*getWorkerScratchBuffer)(MantleChunkGenContext* ctx, size_t minBytes);
};

typedef struct MantlePostProcessContext MantlePostProcessContext;
struct MantlePostProcessContext {
    uint32_t    structSize;
    const char* dimension;
    int32_t     dimensionId;
    int64_t     worldSeed;
    int32_t     chunkX;
    int32_t     chunkZ;
    int32_t     minY;
    int32_t     maxY;
    int32_t     seaLevel;
    void*       internalView; // Opaque ChunkViewSource / 3x3 view handle
    void*       userData;

    // Cross-chunk safe world-coordinate R/W (3x3 chunk window around chunkX, chunkZ)
    bool (*setBlockWorld)(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz, MantleBlockHandle block);
    MantleBlockHandle (*getBlockWorld)(const MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz);
    bool (*setExtraBlockWorld)(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz, MantleBlockHandle block);
    bool (*setBlockEntityNbtWorld)(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz, const char* nbtBase64);
    MantleBiomeHandle (*getBiomeWorld)(const MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz);
    int32_t (*getHighestYWorld)(const MantlePostProcessContext* ctx, int32_t wx, int32_t wz, MantleHeightmapType type);
    bool (*spawnEntityInChunk)(MantlePostProcessContext* ctx, const char* entityTypeId,
                               double wx, double wy, double wz, float yaw, float pitch, const char* nbtBase64);

    // Fast structure & feature helpers
    bool (*placeStructure)(MantlePostProcessContext* ctx, uint64_t templateId, const MantleStructurePlaceOptions* opts);
    bool (*placeTreeFast)(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz,
                          const char* treeType, uint64_t seed);
    int32_t (*placeOreVeinFast)(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz,
                                MantleBlockHandle oreBlock, int32_t size, MantleBlockHandle replaceTarget, uint64_t seed);
    int32_t (*placeDiskFast)(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz,
                             int32_t radius, int32_t halfHeight, MantleBlockHandle block,
                             MantleBlockHandle replaceTarget, uint64_t seed);
    bool (*recordPlacedStructureBox)(MantlePostProcessContext* ctx, const char* structureTypeId,
                                     int32_t minX, int32_t minY, int32_t minZ,
                                     int32_t maxX, int32_t maxY, int32_t maxZ);

    // Post-process loot, spawner & helpers (append-only for C ABI)
    bool (*setChestLootWorld)(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz,
                              const char* lootTableId);                     // attach vanilla loot table to container block entity
    bool (*setSpawnerWorld)(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz,
                            const char* entityTypeId, int16_t maxNearbyEntities,
                            int16_t requiredPlayerRange, int16_t spawnRange, int16_t delay); // configure mob spawner block entity
    bool (*setRandomTickSpeedWorld)(MantlePostProcessContext* ctx, int32_t value);           // per-dimension random tick speed override (0 = clear)
    bool (*fillBlocksWorld)(MantlePostProcessContext* ctx, int32_t minX, int32_t minY, int32_t minZ,
                            int32_t maxX, int32_t maxY, int32_t maxZ, MantleBlockHandle block); // bulk box fill (cross-chunk safe)
    int64_t (*getWorldSeed)(const MantlePostProcessContext* ctx);                             // per-dimension world seed
    bool (*getChunkBiomeName)(const MantlePostProcessContext* ctx, int32_t wx, int32_t wz,
                              char* outBuf, size_t bufSize);                                  // canonical biome name at world position
    int32_t (*getSurfaceHeightWorld)(const MantlePostProcessContext* ctx, int32_t wx, int32_t wz); // top solid surface Y
    bool (*isChunkGenerated)(const MantlePostProcessContext* ctx, int32_t chunkX, int32_t chunkZ); // neighbor chunk generated?
};

typedef struct MantleHeightQueryEvent {
    uint32_t structSize;
    const char* dimension;
    int32_t     dimensionId;
    int64_t     worldSeed;
    int32_t     x;
    int32_t     z;
    int32_t     outHeight;
    bool        handled;
    void*       userData;
} MantleHeightQueryEvent;

typedef struct MantleBiomeQueryEvent {
    uint32_t          structSize;
    const char*       dimension;
    int32_t           dimensionId;
    int64_t           worldSeed;
    int32_t           x;
    int32_t           y;
    int32_t           z;
    MantleBiomeHandle outBiome;
    bool              handled;
    void*             userData;
} MantleBiomeQueryEvent;

typedef struct MantleVanillaStructureCheckEvent {
    uint32_t structSize;
    const char*                    dimension;
    int32_t                        dimensionId;
    const char*                    structureId;
    int32_t                        chunkX;
    int32_t                        chunkZ;
    MantleBiomeHandle              biome;
    int32_t                        suggestedY;
    MantleVanillaStructureDecision decision;
    int32_t                        overrideY;
    void*                          userData;
} MantleVanillaStructureCheckEvent;

typedef struct MantleWorldGenStats {
    uint64_t chunksGenerated;
    uint64_t chunksPostProcessed;
    uint64_t vanillaLoadSkipped;
    uint64_t vanillaPostSkipped;
    uint64_t structuresPlaced;
    uint64_t megaStructureSlicesRasterized;
    double   avgLoadChunkMs;
    double   avgPostProcessMs;
    uint32_t activeGeneratorCount;
    uint32_t loadedTemplateCount;
    uint32_t plannedMegaStructureCount;
    bool     clientSideChunkGenDisabled;
} MantleWorldGenStats;

typedef void (*MantleChunkGenCallback)(MantleChunkGenContext* ctx);
typedef void (*MantlePostProcessCallback)(MantlePostProcessContext* ctx);
typedef void (*MantleHeightQueryCallback)(MantleHeightQueryEvent* ev);
typedef void (*MantleBiomeQueryCallback)(MantleBiomeQueryEvent* ev);
typedef void (*MantleVanillaStructureCheckCallback)(MantleVanillaStructureCheckEvent* ev);

typedef struct MantleStructurePlacedEvent {
    uint32_t structSize;
    const char* dimension;
    int32_t     dimensionId;
    const char* structureTypeId;
    int32_t     minX;
    int32_t     minY;
    int32_t     minZ;
    int32_t     maxX;
    int32_t     maxY;
    int32_t     maxZ;
    int64_t     worldSeed;
    bool        fromVanilla; // true if placed by vanilla worldgen, false by plugin/template
    void*       userData;
} MantleStructurePlacedEvent;

typedef struct MantleSpawnFindEvent MantleSpawnFindEvent;

typedef struct MantleSpawnFindEvent {
    uint32_t structSize;
    const char* dimension;
    int32_t     dimensionId;
    const char* spawnClass;    // e.g. "animal", "monster", "ambient", "water_animal"
    float       x;
    float       y;
    float       z;
    const char* entityTypeId;  // candidate; writable via setEntityTypeId
    int32_t     biome;
    bool        handled;       // set true to consume the spawn attempt
    void*       userData;
    // Set a replacement entity type id (null = keep candidate)
    bool (*setEntityTypeId)(MantleSpawnFindEvent* ev, const char* entityTypeId);
    void*       _impl;         // internal: std::string* out buffer (do not use)
} MantleSpawnFindEvent;

typedef void (*MantleStructurePlacedCallback)(MantleStructurePlacedEvent* ev);
typedef void (*MantleSpawnFindCallback)(MantleSpawnFindEvent* ev);

typedef struct MantleWorldGenDescriptor {
    uint32_t                            structSize;
    const char*                         pluginName;
    const char*                         generatorName;
    const char*                         dimension;   // "overworld", "nether", "the_end", or custom
    int32_t                             priority;    // Lower executes first
    MantleWorldGenMode                  mode;
    uint32_t                            stageFlags;  // Bitmask of MantleWorldGenStageFlags
    void*                               userData;

    MantleChunkGenCallback              onGenerateBiomes;
    MantleChunkGenCallback              onGenerateTerrain;
    MantleChunkGenCallback              onCarveCaves;
    MantleChunkGenCallback              onBuildSurface;
    MantlePostProcessCallback           onPlaceStructures;
    MantlePostProcessCallback           onPostProcess;
    MantleHeightQueryCallback           onQueryPreliminaryHeight;
    MantleVanillaStructureCheckCallback onVanillaStructureCheck;

    // Extended worldgen fields (append-only for C ABI)
    MantleStructurePlacedCallback       onStructurePlaced;
    MantleSpawnFindCallback             onSpawnFind;
    MantleBiomeQueryCallback            onQueryBiome;
} MantleWorldGenDescriptor;

// @stability stable @backend native
typedef struct MantleWorldGenApi {
    uint32_t structSize;

    // Availability & Diagnostics
    bool (*isNativeWorldGenAvailable)(void);
    bool (*getStats)(MantleWorldGenStats* outStats);

    // Zero-String Fast Handle Registry
    MantleBlockHandle (*resolveBlockHandle)(const char* blockId, const char* statesJson);
    size_t (*getBlockIdFromHandle)(MantleBlockHandle handle, char* outBuf, size_t bufSize);
    MantleBiomeHandle (*resolveBiomeHandle)(const char* biomeId);
    size_t (*getBiomeIdFromHandle)(MantleBiomeHandle handle, char* outBuf, size_t bufSize);
    bool (*getBuiltinBlocks)(MantleBuiltinBlocks* outBlocks);

    // Generator Registration & Lifecycle
    uint64_t (*registerGenerator)(const MantleWorldGenDescriptor* desc);
    bool (*unregisterGenerator)(uint64_t generatorId);
    size_t (*getRegisteredGeneratorCount)(const char* optionalDimension);

    // Multi-Format Structure Template Engine (.schem, .litematic, .nbt, .mcstructure, programmatic)
    uint64_t (*loadStructureTemplateFromFile)(const char* name, const char* filePath, MantleStructureFormat format);
    uint64_t (*loadStructureTemplateFromBytes)(const char* name, const uint8_t* data, size_t len,
                                               MantleStructureFormat format);
    uint64_t (*createStructureTemplate)(const char* name, int32_t sizeX, int32_t sizeY, int32_t sizeZ);
    bool (*setStructureTemplateBlock)(uint64_t templateId, int32_t x, int32_t y, int32_t z, MantleBlockHandle block);
    bool (*setStructureTemplateBlockEntity)(uint64_t templateId, int32_t x, int32_t y, int32_t z, const char* nbtBase64);
    bool (*unregisterStructureTemplate)(uint64_t templateId);
    bool (*getStructureTemplateSize)(uint64_t templateId, int32_t* outX, int32_t* outY, int32_t* outZ);

    // Mega-Structure Chunk-Sliced Streaming & Deterministic Grid
    uint64_t (*planStructurePlacement)(const char* dimension, const char* structureTypeId,
                                       uint64_t templateId, const MantleStructurePlaceOptions* opts);
    bool (*cancelStructurePlacement)(uint64_t placementId);
    bool (*computeStructureGrid)(int64_t worldSeed, uint32_t salt,
                                 int32_t spacingChunks, int32_t separationChunks,
                                 int32_t chunkX, int32_t chunkZ,
                                 int32_t* outOriginChunkX, int32_t* outOriginChunkZ);

    // Custom Structure Registry & /locate Integration
    bool (*registerCustomStructureType)(const char* structureTypeId, const char* displayName);
    bool (*locateCustomStructure)(const char* dimension, const char* structureTypeId,
                                  int32_t originX, int32_t originZ, int32_t maxRadiusBlocks,
                                  int32_t* outX, int32_t* outY, int32_t* outZ);

    // Block Flags, Tags & State Variants (append-only for C ABI)
    uint32_t (*getBlockFlags)(MantleBlockHandle handle);
    MantleBlockHandle (*withBlockState)(MantleBlockHandle handle, const char* statesJson);
    MantleBlockHandle (*rotateBlockHandle)(MantleBlockHandle handle, int32_t quarterTurns);
    uint64_t (*getBlockStateHash)(MantleBlockHandle handle);
    bool (*registerBlockTag)(const char* tagId, const MantleBlockHandle* members, size_t memberCount);
    bool (*blockHasTag)(MantleBlockHandle handle, const char* tagId);
    size_t (*getTagMembers)(const char* tagId, MantleBlockHandle* outHandles, size_t maxCount);

    // Structure Query (append-only for C ABI)
    bool (*hasStructureInBox)(const char* dimension, int32_t minX, int32_t minY, int32_t minZ,
                              int32_t maxX, int32_t maxY, int32_t maxZ, const char* optionalTypeId);
    // Returns number of planned/placed structure boxes intersecting the chunk. Buffer entries are
    // 9 int32_t each: [typeIdLen, minX, minY, minZ, maxX, maxY, maxZ, flags, reserved].
    // Pass outBoxes=nullptr to query the count. typeIdLen is the length of the type id string;
    // full strings are retrievable via getPlannedStructureTypeId.
    size_t (*getPlannedStructuresInChunk)(const char* dimension, int32_t chunkX, int32_t chunkZ,
                                          int32_t* outBoxes, size_t maxBoxCount);
    size_t (*getPlannedStructureTypeId)(size_t boxIndex, char* outBuf, size_t bufSize);

    // Loot, Spawner & Post-Process Helpers (append-only for C ABI)
    // These take the MantlePostProcessContext handed to the plugin's onPostProcess callback.
    bool (*setChestLootWorld)(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz, const char* lootTableId);
    bool (*setSpawnerWorld)(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz,
                            const char* entityTypeId, int16_t maxNearbyEntities,
                            int16_t requiredPlayerRange, int16_t spawnRange, int16_t delay);
    bool (*setRandomTickSpeedWorld)(MantlePostProcessContext* ctx, int32_t value);
    bool (*fillBlocksWorld)(MantlePostProcessContext* ctx, int32_t minX, int32_t minY, int32_t minZ,
                            int32_t maxX, int32_t maxY, int32_t maxZ, MantleBlockHandle block);
    int64_t (*getWorldSeed)(const MantlePostProcessContext* ctx);
    bool (*getChunkBiomeName)(const MantlePostProcessContext* ctx, int32_t wx, int32_t wz,
                              char* outBuf, size_t bufSize);
    int32_t (*getSurfaceHeightWorld)(const MantlePostProcessContext* ctx, int32_t wx, int32_t wz);
    bool (*isChunkGenerated)(const MantlePostProcessContext* ctx, int32_t chunkX, int32_t chunkZ);
} MantleWorldGenApi;

#ifdef __cplusplus
}
#endif
