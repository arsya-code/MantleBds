#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// @stability stable @backend hybrid (native + bridge)
typedef struct MantleWorldApi {
    uint32_t structSize;

    // Block Access (Native Sync + Async Fallback)
    bool (*isNativeBlockAccessAvailable)(void);
    bool (*getBlockSync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                         char* outBlockId, size_t outBufSize);
    bool (*setBlockSync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                         const char* blockId);
    int32_t (*fillBlocksSync)(const char* dimension,
                              int32_t minX, int32_t minY, int32_t minZ,
                              int32_t maxX, int32_t maxY, int32_t maxZ,
                              const char* blockId);
    bool (*queryBlockAsync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                            MantleBlockQueryCallback cb, void* userData,
                            MantleDestroyUserDataFn destroyUserData);

    // Chunk State Inspection
    bool (*isNativeChunkQueryAvailable)(void);
    bool (*isChunkLoaded)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    bool (*areChunksLoaded)(const char* dimension,
                            int32_t minChunkX, int32_t minChunkZ,
                            int32_t maxChunkX, int32_t maxChunkZ);

    // Environment & Visuals
    bool (*setTime)(int32_t timeTicks);
    bool (*setWeather)(const char* weather, int32_t durationSec);
    bool (*spawnParticle)(const char* dimension, const char* particleId, double x, double y, double z,
                          const char* molangVarsJson);

    // World Packet Features (Fake Seed & Anti-Xray)
    bool (*isFakeSeedAvailable)(void);
    bool (*setFakeSeed)(bool enabled, int64_t fakeSeed);
    bool (*getFakeSeed)(bool* outEnabled, int64_t* outFakeSeed);
    bool (*isAntiXrayAvailable)(void);
    bool (*setAntiXrayConfig)(const MantleAntiXrayConfig* config);

    // Container & Block Entity (API-05)
    bool (*getContainerItem)(const char* dimension, int32_t x, int32_t y, int32_t z,
                             int32_t slot, MantleSlotItem* outItem);
    bool (*setContainerItem)(const char* dimension, int32_t x, int32_t y, int32_t z,
                             int32_t slot, const MantleItemStack* item);
    bool (*getSignText)(const char* dimension, int32_t x, int32_t y, int32_t z,
                        bool backSide, char* outBuf, size_t bufSize);
    bool (*setSignText)(const char* dimension, int32_t x, int32_t y, int32_t z,
                        bool backSide, const char* text);

    // Block State Permutation, Surface & Gamerules (API-06)
    bool (*getBlockStateSync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                              char* outBlockId, size_t blockIdSize,
                              char* outStatesJson, size_t statesSize);
    bool (*setBlockStateSync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                              const char* blockId, const char* statesJson);
    bool (*getHighestBlockY)(const char* dimension, int32_t x, int32_t z, int32_t* outY);

    // World Actions, TickingArea & Structures (API-07)
    bool (*createExplosion)(const char* dimension, double x, double y, double z,
                            float radius, bool causesFire, bool breaksBlocks);
    bool (*playSoundAt)(const char* dimension, const char* soundId,
                        double x, double y, double z, float volume, float pitch);
    bool (*addTickingArea)(const char* dimension, const char* name,
                           int32_t minX, int32_t minZ, int32_t maxX, int32_t maxZ);
    bool (*removeTickingArea)(const char* name);
    bool (*saveStructure)(const char* name, const char* dimension,
                          int32_t minX, int32_t minY, int32_t minZ,
                          int32_t maxX, int32_t maxY, int32_t maxZ, bool includeEntities);
    bool (*loadStructure)(const char* name, const char* dimension,
                          int32_t x, int32_t y, int32_t z,
                          int32_t rotationDeg, bool mirrorX, bool includeEntities);

    // Client-Side Packet Visuals (API-15)
    bool (*sendFakeBlock)(const char* playerName, int32_t x, int32_t y, int32_t z,
                          const char* blockId, const char* statesJson);
    bool (*clearFakeBlocks)(const char* playerName);
    int64_t (*spawnFakeEntity)(const char* playerName, const char* entityTypeId,
                               double x, double y, double z, float yaw, float pitch,
                               const char* nameTag);
    bool (*updateFakeEntity)(const char* playerName, int64_t fakeEntityId,
                             double x, double y, double z, float yaw, float pitch,
                             const char* nameTag);
    bool (*removeFakeEntity)(const char* playerName, int64_t fakeEntityId);

    // Raycast & Thread-Safe ChunkSnapshot (API-21, API-22)
    bool (*raycastEntity)(const char* dimension,
                          double ox, double oy, double oz,
                          double dx, double dy, double dz,
                          double maxDistance, int64_t ignoreEntityId,
                          MantleEntityRaycastHit* outHit);
    const MantleChunkSnapshot* (*getChunkSnapshot)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    void (*freeChunkSnapshot)(const MantleChunkSnapshot* snapshot);

    // World Environment, Light & WorldBorder (API-30)
    bool (*getBiomeAt)(const char* dimension, int32_t x, int32_t y, int32_t z,
                       char* outBiome, size_t bufSize);
    bool (*setBiomeAt)(const char* dimension, int32_t x, int32_t y, int32_t z,
                       const char* biomeId);
    bool (*getLightLevel)(const char* dimension, int32_t x, int32_t y, int32_t z,
                          uint8_t* outSkyLight, uint8_t* outBlockLight);
    bool (*getWorldBorder)(const char* dimension, MantleWorldBorder* outBorder);
    bool (*setWorldBorder)(const char* dimension, const MantleWorldBorder* border);
    bool (*getSpawnLocation)(const char* dimension, double* outX, double* outY, double* outZ);
    bool (*setSpawnLocation)(const char* dimension, double x, double y, double z);
    bool (*saveAll)(bool flush);

    // PvP Toggle, Dimension Players, Border/Nearest & Height Limits (API-U53, U131, U244, U265)
    bool (*setPvpEnabled)(const char* dimension, bool enabled);
    bool (*isPvpEnabled)(const char* dimension);
    size_t (*getPlayersInDimension)(const char* dimension, MantlePlayerState* outArray, size_t maxCount);
    bool (*isInsideWorldBorder)(const char* dimension, double x, double z);
    bool (*getNearestPlayer)(const char* dimension, double x, double y, double z, double maxRadius,
                             MantlePlayerState* outState);
    bool (*getNearestEntity)(const char* dimension, double x, double y, double z, double maxRadius,
                             const char* optionalTypeId, MantleEntitySnapshot* outSnapshot);
    int32_t (*getMinHeight)(const char* dimension);
    int32_t (*getMaxHeight)(const char* dimension);
    int32_t (*getSeaLevel)(const char* dimension);

    // Safe RTP / Teleport Landing Finder (API-U437)
    bool (*findNearestSafeLocation)(const char* dimension, double x, double y, double z,
                                    int32_t maxRadius, double* outX, double* outY, double* outZ);

    // Bridge @minecraft/server P0 World APIs (API-U44, U50, U117)
    bool (*getTime)(int64_t* outAbsTick, int32_t* outDayTick);
    bool (*getWeather)(const char* dimension, char* outWeather, size_t bufSize);
    bool (*isBlockSolid)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*isBlockPassable)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*isBlockLiquid)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*isBlockWaterlogged)(const char* dimension, int32_t x, int32_t y, int32_t z);
    int32_t (*getBlockPower)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*isBlockAir)(const char* dimension, int32_t x, int32_t y, int32_t z);

    // Batch Block Write/Replace/Count, EntitiesByType, NearbyPlayers & AABB (API-U43, U46, U324, U382, U421)
    size_t (*getEntitiesByType)(const char* dimension, const char* typeId,
                                MantleEntitySnapshot* outArray, size_t maxCount);
    size_t (*getNearbyPlayers)(const char* dimension, double x, double y, double z, double radius,
                               MantlePlayerState* outArray, size_t maxCount);
    size_t (*getEntitiesInAABB)(const char* dimension,
                                double minX, double minY, double minZ,
                                double maxX, double maxY, double maxZ,
                                MantleEntitySnapshot* outArray, size_t maxCount);
    int32_t (*setBlocksBatchSync)(const char* dimension, const MantleBlockPlacement* placements, size_t count);
    int32_t (*setBlocksInChunkSync)(const char* dimension, int32_t chunkX, int32_t chunkZ,
                                    const MantleBlockPlacement* localPlacements, size_t count);
    int32_t (*replaceBlocksInBoxSync)(const char* dimension,
                                      int32_t minX, int32_t minY, int32_t minZ,
                                      int32_t maxX, int32_t maxY, int32_t maxZ,
                                      const char* fromBlockId, const char* toBlockId);
    int32_t (*countBlocksInBoxSync)(const char* dimension,
                                    int32_t minX, int32_t minY, int32_t minZ,
                                    int32_t maxX, int32_t maxY, int32_t maxZ,
                                    const char* blockId);

    // Block Collision Boxes & BlockEntity NBT (API-U143, API-U146)
    size_t (*getBlockCollisionBoxes)(const char* dimension, int32_t x, int32_t y, int32_t z,
                                     MantleAABB* outBoxes, size_t maxBoxes);
    size_t (*getBlockEntityNbt)(const char* dimension, int32_t x, int32_t y, int32_t z,
                                char* outBuf, size_t bufSize);
    bool (*setBlockEntityNbt)(const char* dimension, int32_t x, int32_t y, int32_t z,
                              const char* nbtBase64);

    // Dimensions, Location Loaded, World Folder & Outside Border (API-U129, API-U285)
    size_t (*getDimensionList)(MantleStringVisitorCallback cb, void* userData);
    bool (*isLocationLoaded)(const char* dimension, int32_t x, int32_t y, int32_t z);
    size_t (*getWorldFolderName)(char* outBuf, size_t bufSize);
    size_t (*getPlayersOutsideWorldBorder)(const char* dimension, MantleStringVisitorCallback cb, void* userData);

    // Spawn Limits, AutoSave, BlockDataString & Animated Border (API-U61, U403, U423)
    bool (*setSpawnLimits)(int32_t perChunkMobCap, int32_t itemCap);
    bool (*setAutoSave)(bool enabled);
    size_t (*getBlockDataString)(const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize);
    bool (*setBlockDataString)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* dataStr);
    bool (*resizeWorldBorderOverTime)(const char* dimension, double targetSize, int32_t durationSec);

    // All 25 Remaining MantleWorldApi Native Items (100% MantleWorldApi P1 Done!)
    // (API-U55, U56, U141, U142, U144, U145, U147, U174, U200, U201, U202, U218, U220,
    // U245, U246, U247, U248, U266, U284, U305, U326, U364, U381, U404, U436)
    int64_t (*getWorldSeed)(void);
    size_t (*getLoadedChunkCount)(const char* dimension);
    size_t (*forEachLoadedChunk)(const char* dimension, MantleStringVisitorCallback cb, void* userData);
    bool (*loadChunk)(const char* dimension, int32_t cx, int32_t cz, bool generate);
    bool (*unloadChunk)(const char* dimension, int32_t cx, int32_t cz, bool save);
    bool (*isChunkGenerated)(const char* dimension, int32_t cx, int32_t cz);
    bool (*setSpawnerConfig)(const char* dimension, int32_t x, int32_t y, int32_t z,
                             const char* entityId, int32_t delayTicks, int32_t range, int32_t spawnCount);
    bool (*broadcastLevelEvent)(const char* dimension, int32_t eventId, double x, double y, double z, int32_t data);
    bool (*getBlockPhysicsInfo)(const char* blockId, float* outHardness, float* outBlastResistance,
                                float* outFriction, bool* outFlammable);
    size_t (*getExtraBlockSync)(const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize);
    bool (*setExtraBlockSync)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* blockId);
    int32_t (*getWeatherDuration)(const char* dimension);
    bool (*setWeatherDuration)(const char* dimension, int32_t ticks);
    bool (*isThundering)(const char* dimension);
    bool (*setThundering)(const char* dimension, bool thundering);
    bool (*spawnExperienceOrb)(const char* dimension, double x, double y, double z, int32_t amount);
    size_t (*getBlockDrops)(const char* dimension, int32_t x, int32_t y, int32_t z,
                            const MantleItemStack* toolItem, MantleSlotItem* outItems, size_t maxCount);
    bool (*getHighestBlockYAt)(const char* dimension, int32_t x, int32_t z, MantleHeightmapType heightMapType, int32_t* outY);
    bool (*createExplosionWithSource)(const char* dimension, double x, double y, double z,
                                      float power, bool causesFire, bool breaksBlocks, int64_t sourceEntityId);
    bool (*setBiomeRectSync)(const char* dimension, int32_t minX, int32_t minZ, int32_t maxX, int32_t maxZ, const char* biomeId);
    bool (*isChunkInUse)(const char* dimension, int32_t cx, int32_t cz);
    int32_t (*getChunkViewerCount)(const char* dimension, int32_t cx, int32_t cz);
    bool (*sendBlockAction)(const char* dimension, int32_t x, int32_t y, int32_t z, int32_t actionId, int32_t data);
    size_t (*getChunkHeightmapGrid)(const char* dimension, int32_t cx, int32_t cz, int32_t* out256);
    bool (*getItemFrameItem)(const char* dimension, int32_t x, int32_t y, int32_t z, MantleSlotItem* outItem, int32_t* outRot);
    bool (*setItemFrameItem)(const char* dimension, int32_t x, int32_t y, int32_t z, const MantleItemStack* item, int32_t rot);
    bool (*isPositionInStructure)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* structureType);
    size_t (*getChunkStructures)(const char* dimension, int32_t cx, int32_t cz, MantleStringVisitorCallback cb, void* userData);
    bool (*raycastBlock)(const char* dimension, double ox, double oy, double oz, double dx, double dy, double dz,
                         double maxDist, bool includeFluids, bool ignorePassable, MantleBlockRaycastHit* outHit);
    size_t (*getLoadedChunkCoords)(const char* dimension, int32_t* outXZPairs, size_t maxChunks);
    int64_t (*dropItemNaturally)(const char* dimension, double x, double y, double z, const MantleItemStack* item);
    bool (*relightChunk)(const char* dimension, int32_t cx, int32_t cz);
    bool (*isChunkEntitiesLoaded)(const char* dimension, int32_t cx, int32_t cz);
    size_t (*getSubChunkSnapshot)(const char* dimension, int32_t cx, int32_t subChunkY, int32_t cz,
                                  char* outBuf, size_t bufSize);

    // P1 Final Batch (Hybrid U54, U57, U203 + Bridge U45, U47, U48, U49, U51, U60, U105, U116, U122, U249)
    bool (*addPluginChunkTicket)(const char* pluginName, const char* dimension, int32_t cx, int32_t cz);
    bool (*removePluginChunkTicket)(const char* pluginName, const char* dimension, int32_t cx, int32_t cz);
    size_t (*getChunkEntities)(const char* dimension, int32_t chunkX, int32_t chunkZ,
                               MantleEntitySnapshot* outArray, size_t maxCount);
    size_t (*getLoadedEntities)(const char* dimension, MantleEntitySnapshot* outArray, size_t maxCount);
    int32_t (*getSpawnRadius)(void);
    bool (*setSpawnRadius)(int32_t radius);
    int32_t (*getDifficulty)(void);
    bool (*setDifficulty)(int32_t difficulty);
    int32_t (*getMoonPhase)(void);
    bool (*strikeLightning)(const char* dimension, double x, double y, double z, bool effectOnly);
    bool (*breakBlockNaturally)(const char* dimension, int32_t x, int32_t y, int32_t z);
    int32_t (*getContainerSize)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*clearContainer)(const char* dimension, int32_t x, int32_t y, int32_t z);
    size_t (*getContainerItems)(const char* dimension, int32_t x, int32_t y, int32_t z,
                                MantleSlotItem* outItems, size_t maxCount);
    bool (*copyRegion)(const char* srcDim, int32_t minX, int32_t minY, int32_t minZ,
                       int32_t maxX, int32_t maxY, int32_t maxZ,
                       const char* dstDim, int32_t dstX, int32_t dstY, int32_t dstZ);
    size_t (*rollLootTable)(const char* lootTableId, MantleSlotItem* outItems, size_t maxCount);
    bool (*containsBlock)(const char* dimension, int32_t minX, int32_t minY, int32_t minZ,
                          int32_t maxX, int32_t maxY, int32_t maxZ, const char* blockId);
    bool (*setStorm)(const char* dimension, bool storm);
    bool (*clearWeather)(const char* dimension);
    // Registry Helpers (API-U105, API-U122)
    size_t (*getItemTags)(const char* itemId, MantleStringVisitorCallback cb, void* userData);
    bool (*hasItemTag)(const char* itemId, const char* tag);
    size_t (*getBlockTags)(const char* blockId, MantleStringVisitorCallback cb, void* userData);
    bool (*hasBlockTag)(const char* blockId, const char* tag);
    int32_t (*getItemMaxStackSize)(const char* itemId);
    size_t (*getRegisteredItems)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getRegisteredBlocks)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getRegisteredEntities)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getRegisteredEffects)(MantleStringVisitorCallback cb, void* userData);

    // Extended World, Chunk, BlockActor, Dragon, Raid & Gamerule Helpers
    bool (*isSlimeChunk)(int32_t chunkX, int32_t chunkZ);
    int64_t (*spawnFirework)(const char* dimension, double x, double y, double z, const char* configJson);
    int64_t (*spawnAreaEffectCloud)(const char* dimension, double x, double y, double z, const char* effectId,
                                    float radius, int32_t durationTicks);
    int64_t (*spawnFallingBlock)(const char* dimension, double x, double y, double z, const char* blockId);
    bool (*locateNearestStructure)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* structureId,
                                   int32_t* outX, int32_t* outZ);
    bool (*locateNearestBiome)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* biomeId,
                               int32_t* outX, int32_t* outZ);
    int32_t (*getDayCount)(const char* dimension);
    bool (*isDay)(const char* dimension);
    bool (*isNight)(const char* dimension);
    bool (*getBlockActorStateJson)(const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize);
    bool (*setBlockActorStateJson)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* stateJson);
    bool (*getDragonBattle)(char* outJson, size_t bufSize);
    bool (*initiateDragonRespawn)(void);
    bool (*getEndPortalLocation)(int32_t* outX, int32_t* outY, int32_t* outZ);
    bool (*locateNearestRaid)(const char* dimension, int32_t x, int32_t y, int32_t z, int32_t* outX, int32_t* outZ);
    bool (*getRaidInfo)(const char* dimension, int32_t x, int32_t y, int32_t z, char* outJson, size_t bufSize);
    bool (*cancelRaid)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*generateTree)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* treeType);
    bool (*placeFeature)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* featureId);
    int32_t (*getBlockLightEmission)(const char* blockId);
    int32_t (*getBlockOpacity)(const char* blockId);
    size_t (*getPistonPushReaction)(const char* blockId, char* outBuf, size_t bufSize);
    float (*getBiomeTemperature)(const char* dimension, int32_t x, int32_t y, int32_t z);
    float (*getBiomeRainfall)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*setGameRuleBool)(const char* ruleName, bool value);
    bool (*setGameRuleInt)(const char* ruleName, int32_t value);
    bool (*getGameRuleBool)(const char* ruleName, bool* outValue);
    bool (*getGameRuleInt)(const char* ruleName, int32_t* outValue);
    bool (*isHardcore)(void);
    bool (*setHardcore)(bool hardcore);
    size_t (*getWorldGeneratorType)(char* outBuf, size_t bufSize);
    bool (*isBlockOccluding)(const char* blockId);
    bool (*isBlockReplaceable)(const char* blockId);
    bool (*simulateRandomTick)(const char* dimension, int32_t x, int32_t y, int32_t z);
    bool (*isSpawnChunk)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    bool (*getWorldSpawnChunk)(const char* dimension, int32_t* outChunkX, int32_t* outChunkZ);
    bool (*getBlockMapColor)(const char* dimension, int32_t x, int32_t y, int32_t z,
                             uint8_t* outR, uint8_t* outG, uint8_t* outB);
    size_t (*getLivingEntityCount)(const char* dimension);
    size_t (*getChunkEntityCount)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    size_t (*getSavedStructures)(MantleStringVisitorCallback cb, void* userData);
    bool (*deleteStructure)(const char* name);
    bool (*isChunkForceLoaded)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    size_t (*getBlockStatePropertyNames)(const char* blockId, MantleStringVisitorCallback cb, void* userData);
    bool (*setChunkBiome)(const char* dimension, int32_t chunkX, int32_t chunkZ, const char* biomeId);
    size_t (*getGameRulesList)(MantleStringVisitorCallback cb, void* userData);
    bool (*isDifficultyLocked)(void);
    bool (*setDifficultyLocked)(bool locked);
    int64_t (*getChunkInhabitedTime)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    bool (*setChunkInhabitedTime)(const char* dimension, int32_t chunkX, int32_t chunkZ, int64_t ticks);
    bool (*getSignLines)(const char* dimension, int32_t x, int32_t y, int32_t z, bool backSide,
                         char* outL1, char* outL2, char* outL3, char* outL4, size_t lineSize);
    bool (*setSignLines)(const char* dimension, int32_t x, int32_t y, int32_t z, bool backSide,
                         const char* l1, const char* l2, const char* l3, const char* l4);
    bool (*getBeaconState)(const char* dimension, int32_t x, int32_t y, int32_t z,
                           int32_t* outPrimary, int32_t* outSecondary, int32_t* outTier);
    size_t (*getJukeboxRecord)(const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize);
    bool (*setJukeboxRecord)(const char* dimension, int32_t x, int32_t y, int32_t z, const char* itemId);
    bool (*getCampfireItem)(const char* dimension, int32_t x, int32_t y, int32_t z, int32_t slot,
                            char* outItemId, size_t itemSize, int32_t* outCookTicks);
    bool (*setCampfireItem)(const char* dimension, int32_t x, int32_t y, int32_t z, int32_t slot,
                            const char* itemId, int32_t cookTicks);
    int64_t (*getChunkLoadedAtTick)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    // Dynamic Custom Dimension Registry (Mojang 1.26.50+ Custom Dimensions)
    bool (*registerCustomDimension)(const char* dimensionId, int32_t numericId);
    bool (*unregisterCustomDimension)(const char* dimensionId);
    int32_t (*getDimensionNumericId)(const char* dimensionId);
    // Hot-Reload Per-Plugin Cleanup
    size_t (*clearPluginChunkTickets)(const char* pluginName);
} MantleWorldApi;

#ifdef __cplusplus
}
#endif
