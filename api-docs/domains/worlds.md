# Domain: Worlds (`MantleWorldApi`)

Mengelola pembacaan & penulisan blok, block states, chunk state & snapshot (`isChunkLoaded`, `captureChunkSnapshot`), raycast blok/entitas, cuaca & waktu, gamerule, world border, ledakan, FakeSeed, dan Anti-Xray.

---

## MantleWorldApi (`ctx->worlds`)

Interface manipulasi dunia & chunk (`212` fungsi C ABI). Mendukung graceful fallback apabila hook native tertentu tidak aktif.

**Total Fungsi C ABI:** `212` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 2529)

### Contoh Penggunaan
```cpp
// Cek status chunk dan baca snapshot chunk secara RAII
if (server.worlds().isChunkLoaded(0, 0, 0)) {
    auto snap = server.worlds().captureChunkSnapshot(0, 0, 0);
    if (snap.valid()) {
        // Baca blok secara aman dari snapshot
    }
}
```

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `isNativeBlockAccessAvailable` | `bool` | `void` | Block Access (Native Sync + Async Fallback) |
| `getBlockSync` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, char* outBlockId, size_t outBufSize` | - |
| `setBlockSync` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* blockId` | - |
| `fillBlocksSync` | `int32_t` | `const char* dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const char* blockId` | - |
| `queryBlockAsync` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, MantleBlockQueryCallback cb, void* userData` | - |
| `isNativeChunkQueryAvailable` | `bool` | `void` | Chunk State Inspection |
| `isChunkLoaded` | `bool` | `const char* dimension, int32_t chunkX, int32_t chunkZ` | - |
| `areChunksLoaded` | `bool` | `const char* dimension, int32_t minChunkX, int32_t minChunkZ, int32_t maxChunkX, int32_t maxChunkZ` | - |
| `setTime` | `bool` | `int32_t timeTicks` | Environment & Visuals |
| `setWeather` | `bool` | `const char* weather, int32_t durationSec` | - |
| `spawnParticle` | `bool` | `const char* dimension, const char* particleId, double x, double y, double z, const char* molangVarsJson` | - |
| `isFakeSeedAvailable` | `bool` | `void` | World Packet Features (Fake Seed & Anti-Xray) |
| `setFakeSeed` | `bool` | `bool enabled, int64_t fakeSeed` | - |
| `getFakeSeed` | `bool` | `bool* outEnabled, int64_t* outFakeSeed` | - |
| `isAntiXrayAvailable` | `bool` | `void` | - |
| `setAntiXrayConfig` | `bool` | `const MantleAntiXrayConfig* config` | - |
| `getContainerItem` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, int32_t slot, MantleSlotItem* outItem` | Container & Block Entity (API-05) |
| `setContainerItem` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, int32_t slot, const MantleItemStack* item` | - |
| `getSignText` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, bool backSide, char* outBuf, size_t bufSize` | - |
| `setSignText` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, bool backSide, const char* text` | - |
| `getBlockStateSync` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, char* outBlockId, size_t blockIdSize, char* outStatesJson, size_t statesSize` | Block State Permutation, Surface & Gamerules (API-06) |
| `setBlockStateSync` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* blockId, const char* statesJson` | - |
| `getHighestBlockY` | `bool` | `const char* dimension, int32_t x, int32_t z, int32_t* outY` | - |
| `setGamerule` | `bool` | `const char* ruleName, const char* value` | - |
| `getGamerule` | `bool` | `const char* ruleName, char* outValue, size_t bufSize` | - |
| `dropItem` | `int64_t` | `const char* dimension, double x, double y, double z, const MantleItemStack* item` | World Actions, TickingArea & Structures (API-07) |
| `createExplosion` | `bool` | `const char* dimension, double x, double y, double z, float radius, bool causesFire, bool breaksBlocks` | - |
| `playSoundAt` | `bool` | `const char* dimension, const char* soundId, double x, double y, double z, float volume, float pitch` | - |
| `addTickingArea` | `bool` | `const char* dimension, const char* name, int32_t minX, int32_t minZ, int32_t maxX, int32_t maxZ` | - |
| `removeTickingArea` | `bool` | `const char* name` | - |
| `saveStructure` | `bool` | `const char* name, const char* dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, bool includeEntities` | - |
| `loadStructure` | `bool` | `const char* name, const char* dimension, int32_t x, int32_t y, int32_t z, int32_t rotationDeg, bool mirrorX, bool includeEntities` | - |
| `sendFakeBlock` | `bool` | `const char* playerName, int32_t x, int32_t y, int32_t z, const char* blockId, const char* statesJson` | Client-Side Packet Visuals (API-15) |
| `clearFakeBlocks` | `bool` | `const char* playerName` | - |
| `spawnFakeEntity` | `int64_t` | `const char* playerName, const char* entityTypeId, double x, double y, double z, float yaw, float pitch, const char* nameTag` | - |
| `updateFakeEntity` | `bool` | `const char* playerName, int64_t fakeEntityId, double x, double y, double z, float yaw, float pitch, const char* nameTag` | - |
| `removeFakeEntity` | `bool` | `const char* playerName, int64_t fakeEntityId` | - |
| `raycastBlock` | `bool` | `const char* dimension, double ox, double oy, double oz, double dx, double dy, double dz, double maxDistance, bool includeFluids, bool ignorePassable, MantleBlockRaycastHit* outHit` | Raycast & Thread-Safe ChunkSnapshot (API-21, API-22) |
| `raycastEntity` | `bool` | `const char* dimension, double ox, double oy, double oz, double dx, double dy, double dz, double maxDistance, int64_t ignoreEntityId, MantleEntityRaycastHit* outHit` | - |
| `getChunkSnapshot` | `const MantleChunkSnapshot*` | `const char* dimension, int32_t chunkX, int32_t chunkZ` | - |
| `freeChunkSnapshot` | `void` | `const MantleChunkSnapshot* snapshot` | - |
| `getBiomeAt` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, char* outBiome, size_t bufSize` | World Environment, Light & WorldBorder (API-30) |
| `setBiomeAt` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* biomeId` | - |
| `getLightLevel` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, uint8_t* outSkyLight, uint8_t* outBlockLight` | - |
| `getWorldBorder` | `bool` | `const char* dimension, MantleWorldBorder* outBorder` | - |
| `setWorldBorder` | `bool` | `const char* dimension, const MantleWorldBorder* border` | - |
| `getSpawnLocation` | `bool` | `const char* dimension, double* outX, double* outY, double* outZ` | - |
| `setSpawnLocation` | `bool` | `const char* dimension, double x, double y, double z` | - |
| `saveAll` | `bool` | `bool flush` | - |
| `setPvpEnabled` | `bool` | `const char* dimension, bool enabled` | Batch 1A: PvP Toggle, Dimension Players, Border/Nearest & Height Limits (API-U53, U131, U244, U265) |
| `isPvpEnabled` | `bool` | `const char* dimension` | - |
| `getPlayersInDimension` | `size_t` | `const char* dimension, MantlePlayerState* outArray, size_t maxCount` | - |
| `isInsideWorldBorder` | `bool` | `const char* dimension, double x, double z` | - |
| `getNearestPlayer` | `bool` | `const char* dimension, double x, double y, double z, double maxRadius, MantlePlayerState* outState` | - |
| `getNearestEntity` | `bool` | `const char* dimension, double x, double y, double z, double maxRadius, const char* optionalTypeId, MantleEntitySnapshot* outSnapshot` | - |
| `getMinHeight` | `int32_t` | `const char* dimension` | - |
| `getMaxHeight` | `int32_t` | `const char* dimension` | - |
| `getSeaLevel` | `int32_t` | `const char* dimension` | - |
| `findNearestSafeLocation` | `bool` | `const char* dimension, double x, double y, double z, int32_t maxRadius, double* outX, double* outY, double* outZ` | Batch 1C: Safe RTP / Teleport Landing Finder (API-U437) |
| `getTime` | `bool` | `int64_t* outAbsTick, int32_t* outDayTick` | Batch 2: Bridge @minecraft/server P0 World APIs (API-U44, U50, U117) |
| `getWeather` | `bool` | `const char* dimension, char* outWeather, size_t bufSize` | - |
| `isBlockSolid` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `isBlockPassable` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `isBlockLiquid` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `isBlockWaterlogged` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `getBlockPower` | `int32_t` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `getTopmostBlock` | `bool` | `const char* dimension, int32_t x, int32_t z, int32_t maxY, int32_t* outY` | - |
| `isBlockAir` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `getEntitiesByType` | `size_t` | `const char* dimension, const char* typeId, MantleEntitySnapshot* outArray, size_t maxCount` | Batch 3A: Batch Block Write/Replace/Count, EntitiesByType, NearbyPlayers & AABB (API-U43, U46, U324, U382, U421) |
| `getNearbyPlayers` | `size_t` | `const char* dimension, double x, double y, double z, double radius, MantlePlayerState* outArray, size_t maxCount` | - |
| `getEntitiesInAABB` | `size_t` | `const char* dimension, double minX, double minY, double minZ, double maxX, double maxY, double maxZ, MantleEntitySnapshot* outArray, size_t maxCount` | - |
| `setBlocksBatchSync` | `int32_t` | `const char* dimension, const MantleBlockPlacement* placements, size_t count` | - |
| `setBlocksInChunkSync` | `int32_t` | `const char* dimension, int32_t chunkX, int32_t chunkZ, const MantleBlockPlacement* localPlacements, size_t count` | - |
| `replaceBlocksInBoxSync` | `int32_t` | `const char* dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const char* fromBlockId, const char* toBlockId` | - |
| `countBlocksInBoxSync` | `int32_t` | `const char* dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const char* blockId` | - |
| `getBlockCollisionBoxes` | `size_t` | `const char* dimension, int32_t x, int32_t y, int32_t z, MantleAABB* outBoxes, size_t maxBoxes` | Batch 3B: Block Collision Boxes & BlockEntity NBT (API-U143, API-U146) |
| `getBlockEntityNbt` | `size_t` | `const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize` | - |
| `setBlockEntityNbt` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* nbtBase64` | - |
| `getDimensionList` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | P1 Batch 2: Dimensions, Location Loaded, World Folder & Outside Border (API-U129, API-U285) |
| `isLocationLoaded` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `getWorldFolderName` | `size_t` | `char* outBuf, size_t bufSize` | - |
| `getPlayersOutsideWorldBorder` | `size_t` | `const char* dimension, MantleStringVisitorCallback cb, void* userData` | - |
| `setSpawnLimits` | `bool` | `int32_t perChunkMobCap, int32_t itemCap` | P1 Batch 3: Spawn Limits, AutoSave, BlockDataString & Animated Border (API-U61, U403, U423) |
| `setAutoSave` | `bool` | `bool enabled` | - |
| `getBlockDataString` | `size_t` | `const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize` | - |
| `setBlockDataString` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* dataStr` | - |
| `resizeWorldBorderOverTime` | `bool` | `const char* dimension, double targetSize, int32_t durationSec` | - |
| `getWorldSeed` | `int64_t` | `void` | P1 Native Batch 3: All 25 Remaining MantleWorldApi Native Items (100% MantleWorldApi P1 Done!) (API-U55, U56, U141, U142, U144, U145, U147, U174, U200, U201, U202, U218, U220, U245, U246, U247, U248, U266, U284, U305, U326, U364, U381, U404, U436) |
| `getLoadedChunkCount` | `size_t` | `const char* dimension` | - |
| `forEachLoadedChunk` | `size_t` | `const char* dimension, MantleStringVisitorCallback cb, void* userData` | - |
| `loadChunk` | `bool` | `const char* dimension, int32_t cx, int32_t cz, bool generate` | - |
| `unloadChunk` | `bool` | `const char* dimension, int32_t cx, int32_t cz, bool save` | - |
| `isChunkGenerated` | `bool` | `const char* dimension, int32_t cx, int32_t cz` | - |
| `getBiomeAtSync` | `size_t` | `const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize` | - |
| `setBiomeAtSync` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* biomeId` | - |
| `getLightLevelSync` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, int32_t* outSky, int32_t* outBlock` | - |
| `setSpawnerConfig` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* entityId, int32_t delayTicks, int32_t range, int32_t spawnCount` | - |
| `broadcastLevelEvent` | `bool` | `const char* dimension, int32_t eventId, double x, double y, double z, int32_t data` | - |
| `getBlockPhysicsInfo` | `bool` | `const char* blockId, float* outHardness, float* outBlastResistance, float* outFriction, bool* outFlammable` | - |
| `getExtraBlockSync` | `size_t` | `const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize` | - |
| `setExtraBlockSync` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* blockId` | - |
| `getWeatherDuration` | `int32_t` | `const char* dimension` | - |
| `setWeatherDuration` | `bool` | `const char* dimension, int32_t ticks` | - |
| `isThundering` | `bool` | `const char* dimension` | - |
| `setThundering` | `bool` | `const char* dimension, bool thundering` | - |
| `spawnExperienceOrb` | `bool` | `const char* dimension, double x, double y, double z, int32_t amount` | - |
| `getBlockDrops` | `size_t` | `const char* dimension, int32_t x, int32_t y, int32_t z, const MantleItemStack* toolItem, MantleSlotItem* outItems, size_t maxCount` | - |
| `getHighestBlockYAt` | `bool` | `const char* dimension, int32_t x, int32_t z, int32_t heightMapType, int32_t* outY` | - |
| `createExplosionWithSource` | `bool` | `const char* dimension, double x, double y, double z, float power, bool causesFire, bool breaksBlocks, int64_t sourceEntityId` | - |
| `setBiomeRectSync` | `bool` | `const char* dimension, int32_t minX, int32_t minZ, int32_t maxX, int32_t maxZ, const char* biomeId` | - |
| `isChunkInUse` | `bool` | `const char* dimension, int32_t cx, int32_t cz` | - |
| `getChunkViewerCount` | `int32_t` | `const char* dimension, int32_t cx, int32_t cz` | - |
| `sendBlockAction` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, int32_t actionId, int32_t data` | - |
| `getChunkHeightmapGrid` | `size_t` | `const char* dimension, int32_t cx, int32_t cz, int32_t* out256` | - |
| `getItemFrameItem` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, MantleSlotItem* outItem, int32_t* outRot` | - |
| `setItemFrameItem` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const MantleItemStack* item, int32_t rot` | - |
| `isPositionInStructure` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* structureType` | - |
| `getChunkStructures` | `size_t` | `const char* dimension, int32_t cx, int32_t cz, MantleStringVisitorCallback cb, void* userData` | - |
| `getHighestSolidBlockY` | `bool` | `const char* dimension, int32_t x, int32_t z, int32_t* outY` | - |
| `getLoadedChunkCoords` | `size_t` | `const char* dimension, int32_t* outXZPairs, size_t maxChunks` | - |
| `dropItemNaturally` | `int64_t` | `const char* dimension, double x, double y, double z, const MantleItemStack* item` | - |
| `relightChunk` | `bool` | `const char* dimension, int32_t cx, int32_t cz` | - |
| `isChunkEntitiesLoaded` | `bool` | `const char* dimension, int32_t cx, int32_t cz` | - |
| `getSubChunkSnapshot` | `size_t` | `const char* dimension, int32_t cx, int32_t subChunkY, int32_t cz, char* outBuf, size_t bufSize` | - |
| `addPluginChunkTicket` | `bool` | `const char* pluginName, const char* dimension, int32_t cx, int32_t cz` | P1 Final Batch (Hybrid U54, U57, U203 + Bridge U45, U47, U48, U49, U51, U60, U105, U116, U122, U249) |
| `removePluginChunkTicket` | `bool` | `const char* pluginName, const char* dimension, int32_t cx, int32_t cz` | - |
| `getChunkEntities` | `size_t` | `const char* dimension, int32_t chunkX, int32_t chunkZ, MantleEntitySnapshot* outArray, size_t maxCount` | - |
| `getLoadedEntities` | `size_t` | `const char* dimension, MantleEntitySnapshot* outArray, size_t maxCount` | - |
| `getSpawnRadius` | `int32_t` | `void` | - |
| `setSpawnRadius` | `bool` | `int32_t radius` | - |
| `getDifficulty` | `int32_t` | `void` | - |
| `setDifficulty` | `bool` | `int32_t difficulty` | - |
| `getMoonPhase` | `int32_t` | `void` | - |
| `strikeLightning` | `bool` | `const char* dimension, double x, double y, double z, bool effectOnly` | - |
| `breakBlockNaturally` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `getContainerSize` | `int32_t` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `clearContainer` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `getContainerItems` | `size_t` | `const char* dimension, int32_t x, int32_t y, int32_t z, MantleSlotItem* outItems, size_t maxCount` | - |
| `copyRegion` | `bool` | `const char* srcDim, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const char* dstDim, int32_t dstX, int32_t dstY, int32_t dstZ` | - |
| `rollLootTable` | `size_t` | `const char* lootTableId, MantleSlotItem* outItems, size_t maxCount` | - |
| `getBlocksInVolume` | `size_t` | `const char* dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const char* filterBlockId` | - |
| `containsBlock` | `bool` | `const char* dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const char* blockId` | - |
| `setStorm` | `bool` | `const char* dimension, bool storm` | - |
| `clearWeather` | `bool` | `const char* dimension` | - |
| `getItemTags` | `size_t` | `const char* itemId, MantleStringVisitorCallback cb, void* userData` | Registry Helpers (API-U105, API-U122) |
| `hasItemTag` | `bool` | `const char* itemId, const char* tag` | - |
| `getBlockTags` | `size_t` | `const char* blockId, MantleStringVisitorCallback cb, void* userData` | - |
| `hasBlockTag` | `bool` | `const char* blockId, const char* tag` | - |
| `getItemMaxStackSize` | `int32_t` | `const char* itemId` | - |
| `getRegisteredItems` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `getRegisteredBlocks` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `getRegisteredEntities` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `getRegisteredEffects` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `isSlimeChunk` | `bool` | `int32_t chunkX, int32_t chunkZ` | Extended World, Chunk, BlockActor, Dragon, Raid & Gamerule Helpers |
| `spawnFirework` | `int64_t` | `const char* dimension, double x, double y, double z, const char* configJson` | - |
| `spawnAreaEffectCloud` | `int64_t` | `const char* dimension, double x, double y, double z, const char* effectId, float radius, int32_t durationTicks` | - |
| `spawnFallingBlock` | `int64_t` | `const char* dimension, double x, double y, double z, const char* blockId` | - |
| `locateNearestStructure` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* structureId, int32_t* outX, int32_t* outZ` | - |
| `locateNearestBiome` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* biomeId, int32_t* outX, int32_t* outZ` | - |
| `getDayCount` | `int32_t` | `const char* dimension` | - |
| `isDay` | `bool` | `const char* dimension` | - |
| `isNight` | `bool` | `const char* dimension` | - |
| `getBlockActorStateJson` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize` | - |
| `setBlockActorStateJson` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* stateJson` | - |
| `getDragonBattle` | `bool` | `char* outJson, size_t bufSize` | - |
| `initiateDragonRespawn` | `bool` | `void` | - |
| `getEndPortalLocation` | `bool` | `int32_t* outX, int32_t* outY, int32_t* outZ` | - |
| `locateNearestRaid` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, int32_t* outX, int32_t* outZ` | - |
| `getRaidInfo` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, char* outJson, size_t bufSize` | - |
| `cancelRaid` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `generateTree` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* treeType` | - |
| `placeFeature` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* featureId` | - |
| `getBlockLightEmission` | `int32_t` | `const char* blockId` | - |
| `getBlockOpacity` | `int32_t` | `const char* blockId` | - |
| `getPistonPushReaction` | `size_t` | `const char* blockId, char* outBuf, size_t bufSize` | - |
| `getBiomeTemperature` | `float` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `getBiomeRainfall` | `float` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `setGameRuleBool` | `bool` | `const char* ruleName, bool value` | - |
| `setGameRuleInt` | `bool` | `const char* ruleName, int32_t value` | - |
| `getGameRuleBool` | `bool` | `const char* ruleName, bool* outValue` | - |
| `getGameRuleInt` | `bool` | `const char* ruleName, int32_t* outValue` | - |
| `isHardcore` | `bool` | `void` | - |
| `setHardcore` | `bool` | `bool hardcore` | - |
| `getWorldGeneratorType` | `size_t` | `char* outBuf, size_t bufSize` | - |
| `isBlockOccluding` | `bool` | `const char* blockId` | - |
| `isBlockReplaceable` | `bool` | `const char* blockId` | - |
| `simulateRandomTick` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `isSpawnChunk` | `bool` | `const char* dimension, int32_t chunkX, int32_t chunkZ` | - |
| `getWorldSpawnChunk` | `bool` | `const char* dimension, int32_t* outChunkX, int32_t* outChunkZ` | - |
| `getBlockMapColor` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, uint8_t* outR, uint8_t* outG, uint8_t* outB` | - |
| `getLivingEntityCount` | `size_t` | `const char* dimension` | - |
| `getChunkEntityCount` | `size_t` | `const char* dimension, int32_t chunkX, int32_t chunkZ` | - |
| `getSavedStructures` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `deleteStructure` | `bool` | `const char* name` | - |
| `isChunkForceLoaded` | `bool` | `const char* dimension, int32_t chunkX, int32_t chunkZ` | - |
| `getBlockStatePropertyNames` | `size_t` | `const char* blockId, MantleStringVisitorCallback cb, void* userData` | - |
| `setChunkBiome` | `bool` | `const char* dimension, int32_t chunkX, int32_t chunkZ, const char* biomeId` | - |
| `getGameRulesList` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `isDifficultyLocked` | `bool` | `void` | - |
| `setDifficultyLocked` | `bool` | `bool locked` | - |
| `getChunkInhabitedTime` | `int64_t` | `const char* dimension, int32_t chunkX, int32_t chunkZ` | - |
| `setChunkInhabitedTime` | `bool` | `const char* dimension, int32_t chunkX, int32_t chunkZ, int64_t ticks` | - |
| `getSignLines` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, bool backSide, char* outL1, char* outL2, char* outL3, char* outL4, size_t lineSize` | - |
| `setSignLines` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, bool backSide, const char* l1, const char* l2, const char* l3, const char* l4` | - |
| `getBeaconState` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, int32_t* outPrimary, int32_t* outSecondary, int32_t* outTier` | - |
| `getJukeboxRecord` | `size_t` | `const char* dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize` | - |
| `setJukeboxRecord` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, const char* itemId` | - |
| `getCampfireItem` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, int32_t slot, char* outItemId, size_t itemSize, int32_t* outCookTicks` | - |
| `setCampfireItem` | `bool` | `const char* dimension, int32_t x, int32_t y, int32_t z, int32_t slot, const char* itemId, int32_t cookTicks` | - |
| `getChunkLoadedAtTick` | `int64_t` | `const char* dimension, int32_t chunkX, int32_t chunkZ` | - |
| `registerCustomDimension` | `bool` | `const char* dimensionId, int32_t numericId` | Dynamic Custom Dimension Registry (Mojang 1.26.50+ Custom Dimensions) |
| `unregisterCustomDimension` | `bool` | `const char* dimensionId` | - |
| `getDimensionNumericId` | `int32_t` | `const char* dimensionId` | - |

---

## Wrapper C++17 (`MantleAPI.hpp`)

### `class mantle::sdk::WorldManager`

**Public Methods (67):**
```cpp
explicit WorldManager(const MantleWorldApi* api = nullptr) : api_(api);
bool isNativeBlockAccessAvailable() const;
std::optional<std::string> getBlock(const std::string& dimension, int32_t x, int32_t y, int32_t z) const;
bool setBlock(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& blockId) const;
int32_t fillBlocks(const std::string& dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const std::string& blockId) const;
bool queryBlockAsync(const std::string& dimension, int32_t x, int32_t y, int32_t z, std::function<void(const std::string& dim, int32_t bx, int32_t by, int32_t bz, const std::string& blockId)> cb) const;
std::function<void(const std::string& dim, int32_t bx, int32_t by, int32_t bz, const std::string& blockId)> cb) const;
std::optional<BlockStateResult> getBlockState(const std::string& dimension, int32_t x, int32_t y, int32_t z) const;
bool setBlockState(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& blockId, const std::string& statesJson = "") const;
int32_t setBlocksBatch(const std::string& dimension, const std::vector<MantleBlockPlacement>& placements) const;
int32_t replaceBlocksInBox(const std::string& dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const std::string& fromBlockId, const std::string& toBlockId) const;
int32_t countBlocksInBox(const std::string& dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const std::string& blockId) const;
std::optional<int32_t> getHighestBlockY(const std::string& dimension, int32_t x, int32_t z) const;
bool isNativeChunkQueryAvailable() const;
bool isChunkLoaded(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const;
bool areChunksLoaded(const std::string& dimension, int32_t minChunkX, int32_t minChunkZ, int32_t maxChunkX, int32_t maxChunkZ) const;
bool isLocationLoaded(const std::string& dimension, int32_t x, int32_t y, int32_t z) const;
ScopedChunkSnapshot getChunkSnapshot(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const;
bool addPluginChunkTicket(const std::string& pluginName, const std::string& dimension, int32_t cx, int32_t cz) const;
bool removePluginChunkTicket(const std::string& pluginName, const std::string& dimension, int32_t cx, int32_t cz) const;
std::vector<std::string> getDimensions() const;
std::string getWorldFolderName() const;
int64_t getWorldSeed() const;
bool isSlimeChunk(int32_t chunkX, int32_t chunkZ) const;
std::optional<MantleSlotItem> getContainerItem(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t slot) const;
bool setContainerItem(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t slot, const MantleItemStack* item) const;
bool setContainerItem(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t slot, const ItemStackBuilder& builder) const;
std::vector<MantleSlotItem> getContainerItems(const std::string& dimension, int32_t x, int32_t y, int32_t z, size_t maxCount = 54) const;
std::optional<std::string> getSignText(const std::string& dimension, int32_t x, int32_t y, int32_t z, bool backSide = false) const;
bool setSignText(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& text, bool backSide = false) const;
std::optional<WorldTimeInfo> getTime() const;
bool setTime(int32_t timeTicks) const;
std::optional<std::string> getWeather(const std::string& dimension = "overworld") const;
bool setWeather(const std::string& weather, int32_t durationSec = 0) const;
std::optional<std::string> getGamerule(const std::string& ruleName) const;
bool setGamerule(const std::string& ruleName, const std::string& value) const;
std::optional<std::string> getBiomeAt(const std::string& dimension, int32_t x, int32_t y, int32_t z) const;
std::optional<LightLevelInfo> getLightLevel(const std::string& dimension, int32_t x, int32_t y, int32_t z) const;
std::optional<MantleWorldBorder> getWorldBorder(const std::string& dimension = "overworld") const;
bool setWorldBorder(const std::string& dimension, const MantleWorldBorder& border) const;
std::optional<Vec3d> getSpawnLocation(const std::string& dimension = "overworld") const;
bool setSpawnLocation(const std::string& dimension, double x, double y, double z) const;
std::optional<Vec3d> findNearestSafeLocation(const std::string& dimension, double x, double y, double z, int32_t maxRadius = 16) const;
std::optional<MantleBlockRaycastHit> raycastBlock(const std::string& dimension, double ox, double oy, double oz, double dx, double dy, double dz, double maxDistance, bool includeFluids = false, bool ignorePassable = false) const;
std::optional<MantleEntityRaycastHit> raycastEntity(const std::string& dimension, double ox, double oy, double oz, double dx, double dy, double dz, double maxDistance, int64_t ignoreEntityId = 0) const;
int64_t dropItem(const std::string& dimension, double x, double y, double z, const MantleItemStack& item) const;
int64_t dropItem(const std::string& dimension, double x, double y, double z, const ItemStackBuilder& builder) const;
bool createExplosion(const std::string& dimension, double x, double y, double z, float radius, bool causesFire = false, bool breaksBlocks = true) const;
bool playSoundAt(const std::string& dimension, const std::string& soundId, double x, double y, double z, float volume = 1.0f, float pitch = 1.0f) const;
bool spawnParticle(const std::string& dimension, const std::string& particleId, double x, double y, double z, const std::string& molangVarsJson = {}) const;
bool strikeLightning(const std::string& dimension, double x, double y, double z, bool effectOnly = false) const;
bool saveAll(bool flush = true) const;
bool setPvpEnabled(const std::string& dimension, bool enabled) const;
bool isPvpEnabled(const std::string& dimension = "overworld") const;
std::vector<MantlePlayerState> getPlayersInDimension(const std::string& dimension, size_t maxCount = 256) const;
std::vector<MantlePlayerState> getNearbyPlayers(const std::string& dimension, double x, double y, double z, double radius, size_t maxCount = 64) const;
std::optional<MantlePlayerState> getNearestPlayer(const std::string& dimension, double x, double y, double z, double maxRadius = 128.0) const;
std::vector<MantleEntitySnapshot> getEntitiesInAABB(const std::string& dimension, double minX, double minY, double minZ, double maxX, double maxY, double maxZ, size_t maxCount = 256) const;
std::vector<MantleEntitySnapshot> getEntitiesByType(const std::string& dimension, const std::string& typeId, size_t maxCount = 256) const;
bool sendFakeBlock(const std::string& playerName, int32_t x, int32_t y, int32_t z, const std::string& blockId, const std::string& statesJson = "") const;
bool clearFakeBlocks(const std::string& playerName) const;
int64_t spawnFakeEntity(const std::string& playerName, const std::string& entityTypeId, double x, double y, double z, float yaw = 0.0f, float pitch = 0.0f, const std::string& nameTag = "") const;
bool updateFakeEntity(const std::string& playerName, int64_t fakeEntityId, double x, double y, double z, float yaw = 0.0f, float pitch = 0.0f, const std::string& nameTag = "") const;
bool removeFakeEntity(const std::string& playerName, int64_t fakeEntityId) const;
bool registerCustomDimension(const std::string& dimensionId, int32_t numericId = -1) const;
bool unregisterCustomDimension(const std::string& dimensionId) const;
int32_t getDimensionNumericId(const std::string& dimensionId) const;
const MantleWorldApi* raw() const;
const MantleWorldApi* operator->() const;
explicit operator bool() const;
```

### `class mantle::sdk::ScopedChunkSnapshot`
> RAII Guard untuk thread-safe MantleChunkSnapshot

**Public Methods (10):**
```cpp
ScopedChunkSnapshot() = default;
ScopedChunkSnapshot(const MantleWorldApi* api, const MantleChunkSnapshot* snapshot) : api_(api), snapshot_(snapshot);
ScopedChunkSnapshot(const ScopedChunkSnapshot&) = delete;
ScopedChunkSnapshot& operator=(const ScopedChunkSnapshot&) = delete;
ScopedChunkSnapshot(ScopedChunkSnapshot&& other) noexcept : api_(other.api_), snapshot_(other.snapshot_);
ScopedChunkSnapshot& operator=(ScopedChunkSnapshot&& other) noexcept;
void reset();
const MantleChunkSnapshot* get() const;
const MantleChunkSnapshot* operator->() const;
explicit operator bool() const;
```

### `struct mantle::sdk::BlockStateResult`

**Public Fields:**
```cpp
std::string blockId;
std::string statesJson;
```

### `struct mantle::sdk::WorldTimeInfo`

**Public Fields:**
```cpp
int64_t absTick = 0;
int32_t dayTick = 0;
```

### `struct mantle::sdk::LightLevelInfo`

**Public Fields:**
```cpp
uint8_t skyLight = 0;
uint8_t blockLight = 0;
```

---

[← Kembali ke Indeks](../README.md)
### Cleanup Per-Plugin
- `clearPluginChunkTickets(pluginName)`: melepas seluruh chunk ticket milik plugin.
- `getAntiXrayConfig(outEnabled, outMode)`: membaca status aktif dan mode `AntiXrayEngine` saat ini (pasangan `setAntiXrayConfig`).
- `isAutoSaveEnabled()`: membaca status autosave world saat ini (pasangan `setAutoSave`).


---

## Batch Block Read, Structure NBT I/O & Scoped Fake Blocks (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `getBlocksInBoxSync` | `size_t getBlocksInBoxSync(const char* dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, MantleBlockSample* outBlocks, size_t maxCount)` | Membaca blok secara batch dalam kotak 3D (mendukung two-pass size query; batas aman 262.144 blok). |
| `getBlocksBatchSync` | `size_t getBlocksBatchSync(const char* dimension, const MantleBlockPos* positions, size_t posCount, MantleBlockSample* outBlocks, size_t maxCount)` | Membaca blok pada daftar koordinat `MantleBlockPos` arbitrer. |
| `exportStructureNbt` | `size_t exportStructureNbt(const char* dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, bool includeEntities, uint8_t* outBuf, size_t bufSize)` | Mengekspor wilayah blok ke binary NBT little-endian (`.mcstructure` format) dengan pola two-pass buffer. |
| `importStructureNbt` | `bool importStructureNbt(const char* dimension, int32_t x, int32_t y, int32_t z, const uint8_t* nbtBytes, size_t nbtSize, int32_t rotationDeg, bool mirrorX, bool includeEntities)` | Mengimpor dan menempatkan struktur binary NBT dengan dukungan rotasi (`0/90/180/270`) dan `mirrorX`. |
| `clearFakeBlockAt` | `bool clearFakeBlockAt(const char* playerName, int32_t x, int32_t y, int32_t z)` | Menghapus fake block pada satu koordinat tertentu untuk seorang player. |
| `sendFakeBlocksScoped` | `bool sendFakeBlocksScoped(const char* playerName, const char* groupId, const MantleBlockPlacement* placements, size_t count)` | Mengirim sekumpulan fake block dengan label grup (`groupId`) agar terisolasi antar plugin. |
| `clearFakeBlocksScoped` | `bool clearFakeBlocksScoped(const char* playerName, const char* groupId)` | Menghapus seluruh fake block milik `groupId` tertentu tanpa memengaruhi grup plugin lain. |


---

## Fake Player NPCs, Fake Item Holograms & Appearance Controls (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `spawnFakePlayer` | `int64_t spawnFakePlayer(const char* playerName, double x, double y, double z, float yaw, float pitch, const MantleFakePlayerConfig* config)` | Membuat Fake Player NPC (ID negatif) dengan nama, skin/cape base64, geometri kustom, dan skala. |
| `setFakeEntityEquipment` | `bool setFakeEntityEquipment(const char* playerName, int64_t fakeEntityId, MantleEquipmentSlot slot, const MantleItemStack* item)` | Mengatur item equipment pada slot tertentu untuk fake entity/NPC. |
| `setFakeEntityPose` | `bool setFakeEntityPose(const char* playerName, int64_t fakeEntityId, int32_t poseId)` | Mengubah pose fake entity/NPC. |
| `setFakeEntityScale` | `bool setFakeEntityScale(const char* playerName, int64_t fakeEntityId, float scale)` | Mengubah skala fake entity/NPC (`scale > 0`). |
| `setFakeEntityHeadYaw` | `bool setFakeEntityHeadYaw(const char* playerName, int64_t fakeEntityId, float headYaw)` | Mengatur rotasi kepala (head yaw) fake entity/NPC. |
| `animateFakeEntity` | `bool animateFakeEntity(const char* playerName, int64_t fakeEntityId, int32_t actionId)` | Memicu animasi pada fake entity/NPC. |
| `spawnFakeItemEntity` | `int64_t spawnFakeItemEntity(const char* playerName, double x, double y, double z, const MantleItemStack* item)` | Membuat hologram item melayang (ID negatif) dengan `MantleItemStack`. |


---

## Fast No-Physics Batch Writes, Chunk Regeneration & Viewer Flush (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `setBlocksBatchWithFlags` | `int32_t setBlocksBatchWithFlags(const char* dimension, const MantleBlockPlacement* placements, size_t count, int32_t updateFlags)` | Menulis batch blok (maks 65.536/panggilan) dengan kontrol flag `MantleBlockUpdateFlags` (`NONE=0` / NO_PHYSICS, `NEIGHBORS=1`, `CLIENTS=2`, `ALL=3`). |
| `regenerateChunk` | `bool regenerateChunk(const char* dimension, int32_t chunkX, int32_t chunkZ)` | Me-relight/regenerasi chunk yang sedang loaded (mengembalikan `false` + `setLastError` jika chunk belum loaded). |
| `flushChunkToViewers` | `bool flushChunkToViewers(const char* dimension, int32_t chunkX, int32_t chunkZ)` | Mengirim ulang data chunk ke seluruh viewer di sekitar chunk setelah batch edit. |


---

## Wave 2 Fase W2-1: Block-State/Biome Batch Reads, Schematic Export, Fake Entity Lifecycle & Filtered Audio (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `getBlockStatesInBoxSync` | `size_t getBlockStatesInBoxSync(const char* dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, MantleBlockStateSample* outBlocks, size_t maxCount)` | Batch read `blockId` + `statesJson` + `extraBlockId` dalam kotak 3D (maks 65.536 blok). |
| `getBiomesInChunkSync` | `size_t getBiomesInChunkSync(const char* dimension, int32_t chunkX, int32_t chunkZ, int32_t* outBiomeIds, size_t maxCount)` | Batch read 256 kolom biome ID dalam satu chunk (`16x16`). |
| `exportSchematicBytes` | `size_t exportSchematicBytes(const char* dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const char* format, uint8_t* outBuf, size_t bufSize)` | Mengekspor wilayah blok ke bytes schematic (`mcstructure`, `schem`, `litematic`, `nbt`) dengan two-pass buffer. |
| `setFakePlayerSkin` | `bool setFakePlayerSkin(const char* playerName, int64_t fakeEntityId, const char* skinId, const char* skinDataBase64, const char* geometryName, const char* geometryJson)` | Memperbarui skin/geometri Fake Player NPC secara live tanpa despawn. |
| `setFakeEntityFlags` | `bool setFakeEntityFlags(const char* playerName, int64_t fakeEntityId, uint32_t flagsMask)` | Mengatur bitmask `MantleFakeEntityFlags` pada fake entity. |
| `setFakeEntityPassenger` | `bool setFakeEntityPassenger(const char* playerName, int64_t vehicleFakeId, int64_t passengerFakeId)` | Memasang atau melepas (`0`) passenger fake entity di atas vehicle fake entity. |
| `getFakeEntityIds` | `size_t getFakeEntityIds(const char* playerName, int64_t* outIds, size_t maxCount)` | Mengambil daftar ID fake entity aktif untuk player tertentu (atau semua jika kosong). |
| `clearFakeEntities` | `size_t clearFakeEntities(const char* playerName)` | Menghapus seluruh fake entity milik viewer player tertentu. |
| `clearPluginFakeEntities` | `size_t clearPluginFakeEntities(const char* pluginName)` | Hot-reload cleanup seluruh fake entity yang dimiliki oleh plugin tertentu. |
| `playSoundAtExcept` | `bool playSoundAtExcept(const char* dimension, const char* soundId, double x, double y, double z, float volume, float pitch, const char* const* excludedPlayers, size_t excludedCount)` | Memutar suara di koordinat tertentu untuk semua player di dimensi tersebut kecuali `excludedPlayers`. |


---

## Wave 3: Atomic Container Batch Write, Filtered Particles & Multi-Viewer NPC/Item Updates (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `setContainerItems` | `bool setContainerItems(const char* dimension, int32_t x, int32_t y, int32_t z, const MantleItemStack* items, size_t count)` | Menulis batch isi kontainer secara atomic dalam 1 tick (pasangan simetris `getContainerItems`). |
| `spawnParticleExcept` | `bool spawnParticleExcept(const char* dimension, const char* particleId, double x, double y, double z, const char* molangJson, const char* const* excludedPlayers, size_t excludedCount)` | Menampilkan partikel ke seluruh player di dimensi terkait kecuali `excludedPlayers`. |
| `getFakeEntityInfo` | `bool getFakeEntityInfo(int64_t fakeEntityId, MantleFakeEntityInfo* outInfo)` | Menginspeksi seluruh state fake entity/NPC/hologram (`MantleFakeEntityInfo`, termasuk `viewerCount`). |
| `setFakeEntityNameTag` | `bool setFakeEntityNameTag(const char* playerName, int64_t fakeEntityId, const char* nameTag)` | Mengubah nametag fake entity secara targeted (`SetActorDataPacket` ID 39 tanpa mengirim paket gerak). |
| `setFakePlayerCape` | `bool setFakePlayerCape(const char* playerName, int64_t fakeEntityId, const char* capeId, const char* capeDataBase64)` | Mengatur cape pada Fake Player NPC secara live. |
| `setFakeEntityVelocity` | `bool setFakeEntityVelocity(const char* playerName, int64_t fakeEntityId, float vx, float vy, float vz)` | Mengirim vektor kecepatan ke fake entity (`SetActorMotionPacket` ID 40). |
| `playFakeEntityHurt` | `bool playFakeEntityHurt(const char* playerName, int64_t fakeEntityId)` | Memutar animasi hurt/knockback merah pada fake entity (`ActorEventPacket` ID 27, event `2`). |
| `showFakeEntityTo` | `bool showFakeEntityTo(int64_t fakeEntityId, const char* viewerPlayer)` | Menampilkan fake entity/NPC ke viewer tambahan secara multi-viewer tanpa duplikasi record. |
| `hideFakeEntityFrom` | `bool hideFakeEntityFrom(int64_t fakeEntityId, const char* viewerPlayer)` | Menyembunyikan fake entity/NPC dari satu viewer (`RemoveActorPacket` ID 14). |
| `updateFakeItemEntity` | `bool updateFakeItemEntity(const char* playerName, int64_t fakeEntityId, const MantleItemStack* item)` | Mengganti item/nametag pada fake item hologram tanpa flicker (tanpa despawn). |
