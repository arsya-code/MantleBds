// Auto-generated C++17 SDK parity extension for WorldManager (MantleWorldApi)
// Included directly inside class WorldManager in MantleAPI.hpp

    bool isFakeSeedAvailable() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isFakeSeedAvailable) + sizeof(api_->isFakeSeedAvailable) || !api_->isFakeSeedAvailable) return false;
        return api_->isFakeSeedAvailable();
    }

    bool setFakeSeed(bool enabled, int64_t fakeSeed) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setFakeSeed) + sizeof(api_->setFakeSeed) || !api_->setFakeSeed) return false;
        return api_->setFakeSeed(enabled, fakeSeed);
    }

    bool getFakeSeed(bool* outEnabled, int64_t* outFakeSeed) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getFakeSeed) + sizeof(api_->getFakeSeed) || !api_->getFakeSeed) return false;
        return api_->getFakeSeed(outEnabled, outFakeSeed);
    }

    bool isAntiXrayAvailable() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isAntiXrayAvailable) + sizeof(api_->isAntiXrayAvailable) || !api_->isAntiXrayAvailable) return false;
        return api_->isAntiXrayAvailable();
    }

    bool setAntiXrayConfig(const MantleAntiXrayConfig* config) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setAntiXrayConfig) + sizeof(api_->setAntiXrayConfig) || !api_->setAntiXrayConfig) return false;
        return api_->setAntiXrayConfig(config);
    }

    bool addTickingArea(const std::string& dimension, const std::string& name, int32_t minX, int32_t minZ, int32_t maxX, int32_t maxZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, addTickingArea) + sizeof(api_->addTickingArea) || !api_->addTickingArea) return false;
        return api_->addTickingArea(dimension.c_str(), name.c_str(), minX, minZ, maxX, maxZ);
    }

    bool removeTickingArea(const std::string& name) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, removeTickingArea) + sizeof(api_->removeTickingArea) || !api_->removeTickingArea) return false;
        return api_->removeTickingArea(name.c_str());
    }

    bool saveStructure(const std::string& name, const std::string& dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, bool includeEntities) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, saveStructure) + sizeof(api_->saveStructure) || !api_->saveStructure) return false;
        return api_->saveStructure(name.c_str(), dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, includeEntities);
    }

    bool loadStructure(const std::string& name, const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t rotationDeg, bool mirrorX, bool includeEntities) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, loadStructure) + sizeof(api_->loadStructure) || !api_->loadStructure) return false;
        return api_->loadStructure(name.c_str(), dimension.c_str(), x, y, z, rotationDeg, mirrorX, includeEntities);
    }

    bool setBiomeAt(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& biomeId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setBiomeAt) + sizeof(api_->setBiomeAt) || !api_->setBiomeAt) return false;
        return api_->setBiomeAt(dimension.c_str(), x, y, z, biomeId.c_str());
    }

    bool isInsideWorldBorder(const std::string& dimension, double x, double z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isInsideWorldBorder) + sizeof(api_->isInsideWorldBorder) || !api_->isInsideWorldBorder) return false;
        return api_->isInsideWorldBorder(dimension.c_str(), x, z);
    }

    bool getNearestEntity(const std::string& dimension, double x, double y, double z, double maxRadius, const std::string& optionalTypeId, MantleEntitySnapshot* outSnapshot) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getNearestEntity) + sizeof(api_->getNearestEntity) || !api_->getNearestEntity) return false;
        return api_->getNearestEntity(dimension.c_str(), x, y, z, maxRadius, optionalTypeId.c_str(), outSnapshot);
    }

    int32_t getMinHeight(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getMinHeight) + sizeof(api_->getMinHeight) || !api_->getMinHeight) return 0;
        return api_->getMinHeight(dimension.c_str());
    }

    int32_t getMaxHeight(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getMaxHeight) + sizeof(api_->getMaxHeight) || !api_->getMaxHeight) return 0;
        return api_->getMaxHeight(dimension.c_str());
    }

    int32_t getSeaLevel(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getSeaLevel) + sizeof(api_->getSeaLevel) || !api_->getSeaLevel) return 0;
        return api_->getSeaLevel(dimension.c_str());
    }

    bool isBlockSolid(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isBlockSolid) + sizeof(api_->isBlockSolid) || !api_->isBlockSolid) return false;
        return api_->isBlockSolid(dimension.c_str(), x, y, z);
    }

    bool isBlockPassable(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isBlockPassable) + sizeof(api_->isBlockPassable) || !api_->isBlockPassable) return false;
        return api_->isBlockPassable(dimension.c_str(), x, y, z);
    }

    bool isBlockLiquid(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isBlockLiquid) + sizeof(api_->isBlockLiquid) || !api_->isBlockLiquid) return false;
        return api_->isBlockLiquid(dimension.c_str(), x, y, z);
    }

    bool isBlockWaterlogged(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isBlockWaterlogged) + sizeof(api_->isBlockWaterlogged) || !api_->isBlockWaterlogged) return false;
        return api_->isBlockWaterlogged(dimension.c_str(), x, y, z);
    }

    int32_t getBlockPower(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockPower) + sizeof(api_->getBlockPower) || !api_->getBlockPower) return 0;
        return api_->getBlockPower(dimension.c_str(), x, y, z);
    }

    bool getTopmostBlock(const std::string& dimension, int32_t x, int32_t z, int32_t maxY, int32_t* outY) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getTopmostBlock) + sizeof(api_->getTopmostBlock) || !api_->getTopmostBlock) return false;
        return api_->getTopmostBlock(dimension.c_str(), x, z, maxY, outY);
    }

    bool isBlockAir(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isBlockAir) + sizeof(api_->isBlockAir) || !api_->isBlockAir) return false;
        return api_->isBlockAir(dimension.c_str(), x, y, z);
    }

    int32_t setBlocksInChunkSync(const std::string& dimension, int32_t chunkX, int32_t chunkZ, const MantleBlockPlacement* localPlacements, size_t count) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setBlocksInChunkSync) + sizeof(api_->setBlocksInChunkSync) || !api_->setBlocksInChunkSync) return 0;
        return api_->setBlocksInChunkSync(dimension.c_str(), chunkX, chunkZ, localPlacements, count);
    }

    size_t getBlockCollisionBoxes(const std::string& dimension, int32_t x, int32_t y, int32_t z, MantleAABB* outBoxes, size_t maxBoxes) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockCollisionBoxes) + sizeof(api_->getBlockCollisionBoxes) || !api_->getBlockCollisionBoxes) return 0;
        return api_->getBlockCollisionBoxes(dimension.c_str(), x, y, z, outBoxes, maxBoxes);
    }

    std::string getBlockEntityNbt(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockEntityNbt) + sizeof(api_->getBlockEntityNbt) || !api_->getBlockEntityNbt) return {};
        char buf[4096] = {};
        const size_t n = api_->getBlockEntityNbt(dimension.c_str(), x, y, z, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool setBlockEntityNbt(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& nbtBase64) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setBlockEntityNbt) + sizeof(api_->setBlockEntityNbt) || !api_->setBlockEntityNbt) return false;
        return api_->setBlockEntityNbt(dimension.c_str(), x, y, z, nbtBase64.c_str());
    }

    std::vector<std::string> getPlayersOutsideWorldBorder(const std::string& dimension) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getPlayersOutsideWorldBorder) + sizeof(api_->getPlayersOutsideWorldBorder) || !api_->getPlayersOutsideWorldBorder) return out;
        api_->getPlayersOutsideWorldBorder(dimension.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool setSpawnLimits(int32_t perChunkMobCap, int32_t itemCap) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setSpawnLimits) + sizeof(api_->setSpawnLimits) || !api_->setSpawnLimits) return false;
        return api_->setSpawnLimits(perChunkMobCap, itemCap);
    }

    bool setAutoSave(bool enabled) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setAutoSave) + sizeof(api_->setAutoSave) || !api_->setAutoSave) return false;
        return api_->setAutoSave(enabled);
    }

    std::string getBlockDataString(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockDataString) + sizeof(api_->getBlockDataString) || !api_->getBlockDataString) return {};
        char buf[4096] = {};
        const size_t n = api_->getBlockDataString(dimension.c_str(), x, y, z, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool setBlockDataString(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& dataStr) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setBlockDataString) + sizeof(api_->setBlockDataString) || !api_->setBlockDataString) return false;
        return api_->setBlockDataString(dimension.c_str(), x, y, z, dataStr.c_str());
    }

    bool resizeWorldBorderOverTime(const std::string& dimension, double targetSize, int32_t durationSec) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, resizeWorldBorderOverTime) + sizeof(api_->resizeWorldBorderOverTime) || !api_->resizeWorldBorderOverTime) return false;
        return api_->resizeWorldBorderOverTime(dimension.c_str(), targetSize, durationSec);
    }

    size_t getLoadedChunkCount(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getLoadedChunkCount) + sizeof(api_->getLoadedChunkCount) || !api_->getLoadedChunkCount) return 0;
        return api_->getLoadedChunkCount(dimension.c_str());
    }

    std::vector<std::string> forEachLoadedChunk(const std::string& dimension) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, forEachLoadedChunk) + sizeof(api_->forEachLoadedChunk) || !api_->forEachLoadedChunk) return out;
        api_->forEachLoadedChunk(dimension.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool loadChunk(const std::string& dimension, int32_t cx, int32_t cz, bool generate) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, loadChunk) + sizeof(api_->loadChunk) || !api_->loadChunk) return false;
        return api_->loadChunk(dimension.c_str(), cx, cz, generate);
    }

    bool unloadChunk(const std::string& dimension, int32_t cx, int32_t cz, bool save) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, unloadChunk) + sizeof(api_->unloadChunk) || !api_->unloadChunk) return false;
        return api_->unloadChunk(dimension.c_str(), cx, cz, save);
    }

    bool isChunkGenerated(const std::string& dimension, int32_t cx, int32_t cz) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isChunkGenerated) + sizeof(api_->isChunkGenerated) || !api_->isChunkGenerated) return false;
        return api_->isChunkGenerated(dimension.c_str(), cx, cz);
    }

    std::string getBiomeAtSync(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBiomeAtSync) + sizeof(api_->getBiomeAtSync) || !api_->getBiomeAtSync) return {};
        char buf[4096] = {};
        const size_t n = api_->getBiomeAtSync(dimension.c_str(), x, y, z, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool setBiomeAtSync(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& biomeId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setBiomeAtSync) + sizeof(api_->setBiomeAtSync) || !api_->setBiomeAtSync) return false;
        return api_->setBiomeAtSync(dimension.c_str(), x, y, z, biomeId.c_str());
    }

    bool getLightLevelSync(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t* outSky, int32_t* outBlock) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getLightLevelSync) + sizeof(api_->getLightLevelSync) || !api_->getLightLevelSync) return false;
        return api_->getLightLevelSync(dimension.c_str(), x, y, z, outSky, outBlock);
    }

    bool setSpawnerConfig(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& entityId, int32_t delayTicks, int32_t range, int32_t spawnCount) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setSpawnerConfig) + sizeof(api_->setSpawnerConfig) || !api_->setSpawnerConfig) return false;
        return api_->setSpawnerConfig(dimension.c_str(), x, y, z, entityId.c_str(), delayTicks, range, spawnCount);
    }

    bool broadcastLevelEvent(const std::string& dimension, int32_t eventId, double x, double y, double z, int32_t data) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, broadcastLevelEvent) + sizeof(api_->broadcastLevelEvent) || !api_->broadcastLevelEvent) return false;
        return api_->broadcastLevelEvent(dimension.c_str(), eventId, x, y, z, data);
    }

    bool getBlockPhysicsInfo(const std::string& blockId, float* outHardness, float* outBlastResistance, float* outFriction, bool* outFlammable) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockPhysicsInfo) + sizeof(api_->getBlockPhysicsInfo) || !api_->getBlockPhysicsInfo) return false;
        return api_->getBlockPhysicsInfo(blockId.c_str(), outHardness, outBlastResistance, outFriction, outFlammable);
    }

    std::string getExtraBlockSync(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getExtraBlockSync) + sizeof(api_->getExtraBlockSync) || !api_->getExtraBlockSync) return {};
        char buf[4096] = {};
        const size_t n = api_->getExtraBlockSync(dimension.c_str(), x, y, z, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool setExtraBlockSync(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& blockId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setExtraBlockSync) + sizeof(api_->setExtraBlockSync) || !api_->setExtraBlockSync) return false;
        return api_->setExtraBlockSync(dimension.c_str(), x, y, z, blockId.c_str());
    }

    int32_t getWeatherDuration(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getWeatherDuration) + sizeof(api_->getWeatherDuration) || !api_->getWeatherDuration) return 0;
        return api_->getWeatherDuration(dimension.c_str());
    }

    bool setWeatherDuration(const std::string& dimension, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setWeatherDuration) + sizeof(api_->setWeatherDuration) || !api_->setWeatherDuration) return false;
        return api_->setWeatherDuration(dimension.c_str(), ticks);
    }

    bool isThundering(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isThundering) + sizeof(api_->isThundering) || !api_->isThundering) return false;
        return api_->isThundering(dimension.c_str());
    }

    bool setThundering(const std::string& dimension, bool thundering) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setThundering) + sizeof(api_->setThundering) || !api_->setThundering) return false;
        return api_->setThundering(dimension.c_str(), thundering);
    }

    bool spawnExperienceOrb(const std::string& dimension, double x, double y, double z, int32_t amount) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, spawnExperienceOrb) + sizeof(api_->spawnExperienceOrb) || !api_->spawnExperienceOrb) return false;
        return api_->spawnExperienceOrb(dimension.c_str(), x, y, z, amount);
    }

    size_t getBlockDrops(const std::string& dimension, int32_t x, int32_t y, int32_t z, const MantleItemStack* toolItem, MantleSlotItem* outItems, size_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockDrops) + sizeof(api_->getBlockDrops) || !api_->getBlockDrops) return 0;
        return api_->getBlockDrops(dimension.c_str(), x, y, z, toolItem, outItems, maxCount);
    }

    bool getHighestBlockYAt(const std::string& dimension, int32_t x, int32_t z, int32_t heightMapType, int32_t* outY) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getHighestBlockYAt) + sizeof(api_->getHighestBlockYAt) || !api_->getHighestBlockYAt) return false;
        return api_->getHighestBlockYAt(dimension.c_str(), x, z, heightMapType, outY);
    }

    bool createExplosionWithSource(const std::string& dimension, double x, double y, double z, float power, bool causesFire, bool breaksBlocks, int64_t sourceEntityId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, createExplosionWithSource) + sizeof(api_->createExplosionWithSource) || !api_->createExplosionWithSource) return false;
        return api_->createExplosionWithSource(dimension.c_str(), x, y, z, power, causesFire, breaksBlocks, sourceEntityId);
    }

    bool setBiomeRectSync(const std::string& dimension, int32_t minX, int32_t minZ, int32_t maxX, int32_t maxZ, const std::string& biomeId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setBiomeRectSync) + sizeof(api_->setBiomeRectSync) || !api_->setBiomeRectSync) return false;
        return api_->setBiomeRectSync(dimension.c_str(), minX, minZ, maxX, maxZ, biomeId.c_str());
    }

    bool isChunkInUse(const std::string& dimension, int32_t cx, int32_t cz) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isChunkInUse) + sizeof(api_->isChunkInUse) || !api_->isChunkInUse) return false;
        return api_->isChunkInUse(dimension.c_str(), cx, cz);
    }

    int32_t getChunkViewerCount(const std::string& dimension, int32_t cx, int32_t cz) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getChunkViewerCount) + sizeof(api_->getChunkViewerCount) || !api_->getChunkViewerCount) return 0;
        return api_->getChunkViewerCount(dimension.c_str(), cx, cz);
    }

    bool sendBlockAction(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t actionId, int32_t data) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, sendBlockAction) + sizeof(api_->sendBlockAction) || !api_->sendBlockAction) return false;
        return api_->sendBlockAction(dimension.c_str(), x, y, z, actionId, data);
    }

    size_t getChunkHeightmapGrid(const std::string& dimension, int32_t cx, int32_t cz, int32_t* out256) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getChunkHeightmapGrid) + sizeof(api_->getChunkHeightmapGrid) || !api_->getChunkHeightmapGrid) return 0;
        return api_->getChunkHeightmapGrid(dimension.c_str(), cx, cz, out256);
    }

    bool getItemFrameItem(const std::string& dimension, int32_t x, int32_t y, int32_t z, MantleSlotItem* outItem, int32_t* outRot) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getItemFrameItem) + sizeof(api_->getItemFrameItem) || !api_->getItemFrameItem) return false;
        return api_->getItemFrameItem(dimension.c_str(), x, y, z, outItem, outRot);
    }

    bool setItemFrameItem(const std::string& dimension, int32_t x, int32_t y, int32_t z, const MantleItemStack* item, int32_t rot) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setItemFrameItem) + sizeof(api_->setItemFrameItem) || !api_->setItemFrameItem) return false;
        return api_->setItemFrameItem(dimension.c_str(), x, y, z, item, rot);
    }

    bool isPositionInStructure(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& structureType) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isPositionInStructure) + sizeof(api_->isPositionInStructure) || !api_->isPositionInStructure) return false;
        return api_->isPositionInStructure(dimension.c_str(), x, y, z, structureType.c_str());
    }

    std::vector<std::string> getChunkStructures(const std::string& dimension, int32_t cx, int32_t cz) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getChunkStructures) + sizeof(api_->getChunkStructures) || !api_->getChunkStructures) return out;
        api_->getChunkStructures(dimension.c_str(), cx, cz, [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool raycastBlockEx(const std::string& dimension, double ox, double oy, double oz, double dx, double dy, double dz, double maxDist, bool includeFluids, bool ignorePassable, MantleBlockRaycastHit* outHit) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, raycastBlockEx) + sizeof(api_->raycastBlockEx) || !api_->raycastBlockEx) return false;
        return api_->raycastBlockEx(dimension.c_str(), ox, oy, oz, dx, dy, dz, maxDist, includeFluids, ignorePassable, outHit);
    }

    bool getHighestSolidBlockY(const std::string& dimension, int32_t x, int32_t z, int32_t* outY) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getHighestSolidBlockY) + sizeof(api_->getHighestSolidBlockY) || !api_->getHighestSolidBlockY) return false;
        return api_->getHighestSolidBlockY(dimension.c_str(), x, z, outY);
    }

    size_t getLoadedChunkCoords(const std::string& dimension, int32_t* outXZPairs, size_t maxChunks) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getLoadedChunkCoords) + sizeof(api_->getLoadedChunkCoords) || !api_->getLoadedChunkCoords) return 0;
        return api_->getLoadedChunkCoords(dimension.c_str(), outXZPairs, maxChunks);
    }

    int64_t dropItemNaturally(const std::string& dimension, double x, double y, double z, const MantleItemStack* item) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, dropItemNaturally) + sizeof(api_->dropItemNaturally) || !api_->dropItemNaturally) return 0;
        return api_->dropItemNaturally(dimension.c_str(), x, y, z, item);
    }

    bool relightChunk(const std::string& dimension, int32_t cx, int32_t cz) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, relightChunk) + sizeof(api_->relightChunk) || !api_->relightChunk) return false;
        return api_->relightChunk(dimension.c_str(), cx, cz);
    }

    bool isChunkEntitiesLoaded(const std::string& dimension, int32_t cx, int32_t cz) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isChunkEntitiesLoaded) + sizeof(api_->isChunkEntitiesLoaded) || !api_->isChunkEntitiesLoaded) return false;
        return api_->isChunkEntitiesLoaded(dimension.c_str(), cx, cz);
    }

    std::string getSubChunkSnapshot(const std::string& dimension, int32_t cx, int32_t subChunkY, int32_t cz) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getSubChunkSnapshot) + sizeof(api_->getSubChunkSnapshot) || !api_->getSubChunkSnapshot) return {};
        char buf[4096] = {};
        const size_t n = api_->getSubChunkSnapshot(dimension.c_str(), cx, subChunkY, cz, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    size_t getChunkEntities(const std::string& dimension, int32_t chunkX, int32_t chunkZ, MantleEntitySnapshot* outArray, size_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getChunkEntities) + sizeof(api_->getChunkEntities) || !api_->getChunkEntities) return 0;
        return api_->getChunkEntities(dimension.c_str(), chunkX, chunkZ, outArray, maxCount);
    }

    size_t getLoadedEntities(const std::string& dimension, MantleEntitySnapshot* outArray, size_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getLoadedEntities) + sizeof(api_->getLoadedEntities) || !api_->getLoadedEntities) return 0;
        return api_->getLoadedEntities(dimension.c_str(), outArray, maxCount);
    }

    int32_t getSpawnRadius() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getSpawnRadius) + sizeof(api_->getSpawnRadius) || !api_->getSpawnRadius) return 0;
        return api_->getSpawnRadius();
    }

    bool setSpawnRadius(int32_t radius) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setSpawnRadius) + sizeof(api_->setSpawnRadius) || !api_->setSpawnRadius) return false;
        return api_->setSpawnRadius(radius);
    }

    int32_t getDifficulty() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getDifficulty) + sizeof(api_->getDifficulty) || !api_->getDifficulty) return 0;
        return api_->getDifficulty();
    }

    bool setDifficulty(int32_t difficulty) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setDifficulty) + sizeof(api_->setDifficulty) || !api_->setDifficulty) return false;
        return api_->setDifficulty(difficulty);
    }

    int32_t getMoonPhase() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getMoonPhase) + sizeof(api_->getMoonPhase) || !api_->getMoonPhase) return 0;
        return api_->getMoonPhase();
    }

    bool breakBlockNaturally(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, breakBlockNaturally) + sizeof(api_->breakBlockNaturally) || !api_->breakBlockNaturally) return false;
        return api_->breakBlockNaturally(dimension.c_str(), x, y, z);
    }

    int32_t getContainerSize(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getContainerSize) + sizeof(api_->getContainerSize) || !api_->getContainerSize) return 0;
        return api_->getContainerSize(dimension.c_str(), x, y, z);
    }

    bool clearContainer(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, clearContainer) + sizeof(api_->clearContainer) || !api_->clearContainer) return false;
        return api_->clearContainer(dimension.c_str(), x, y, z);
    }

    bool spawnParticleEx(const std::string& dimension, const std::string& particleId, double x, double y, double z, const std::string& molangVarsJson) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, spawnParticleEx) + sizeof(api_->spawnParticleEx) || !api_->spawnParticleEx) return false;
        return api_->spawnParticleEx(dimension.c_str(), particleId.c_str(), x, y, z, molangVarsJson.c_str());
    }

    bool copyRegion(const std::string& srcDim, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const std::string& dstDim, int32_t dstX, int32_t dstY, int32_t dstZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, copyRegion) + sizeof(api_->copyRegion) || !api_->copyRegion) return false;
        return api_->copyRegion(srcDim.c_str(), minX, minY, minZ, maxX, maxY, maxZ, dstDim.c_str(), dstX, dstY, dstZ);
    }

    size_t rollLootTable(const std::string& lootTableId, MantleSlotItem* outItems, size_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, rollLootTable) + sizeof(api_->rollLootTable) || !api_->rollLootTable) return 0;
        return api_->rollLootTable(lootTableId.c_str(), outItems, maxCount);
    }

    size_t getBlocksInVolume(const std::string& dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const std::string& filterBlockId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlocksInVolume) + sizeof(api_->getBlocksInVolume) || !api_->getBlocksInVolume) return 0;
        return api_->getBlocksInVolume(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, filterBlockId.c_str());
    }

    bool containsBlock(const std::string& dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const std::string& blockId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, containsBlock) + sizeof(api_->containsBlock) || !api_->containsBlock) return false;
        return api_->containsBlock(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, blockId.c_str());
    }

    bool setStorm(const std::string& dimension, bool storm) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setStorm) + sizeof(api_->setStorm) || !api_->setStorm) return false;
        return api_->setStorm(dimension.c_str(), storm);
    }

    bool clearWeather(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, clearWeather) + sizeof(api_->clearWeather) || !api_->clearWeather) return false;
        return api_->clearWeather(dimension.c_str());
    }

    std::vector<std::string> getItemTags(const std::string& itemId) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getItemTags) + sizeof(api_->getItemTags) || !api_->getItemTags) return out;
        api_->getItemTags(itemId.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool hasItemTag(const std::string& itemId, const std::string& tag) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, hasItemTag) + sizeof(api_->hasItemTag) || !api_->hasItemTag) return false;
        return api_->hasItemTag(itemId.c_str(), tag.c_str());
    }

    std::vector<std::string> getBlockTags(const std::string& blockId) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockTags) + sizeof(api_->getBlockTags) || !api_->getBlockTags) return out;
        api_->getBlockTags(blockId.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool hasBlockTag(const std::string& blockId, const std::string& tag) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, hasBlockTag) + sizeof(api_->hasBlockTag) || !api_->hasBlockTag) return false;
        return api_->hasBlockTag(blockId.c_str(), tag.c_str());
    }

    int32_t getItemMaxStackSize(const std::string& itemId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getItemMaxStackSize) + sizeof(api_->getItemMaxStackSize) || !api_->getItemMaxStackSize) return 0;
        return api_->getItemMaxStackSize(itemId.c_str());
    }

    std::vector<std::string> getRegisteredItems() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getRegisteredItems) + sizeof(api_->getRegisteredItems) || !api_->getRegisteredItems) return out;
        api_->getRegisteredItems([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::vector<std::string> getRegisteredBlocks() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getRegisteredBlocks) + sizeof(api_->getRegisteredBlocks) || !api_->getRegisteredBlocks) return out;
        api_->getRegisteredBlocks([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::vector<std::string> getRegisteredEntities() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getRegisteredEntities) + sizeof(api_->getRegisteredEntities) || !api_->getRegisteredEntities) return out;
        api_->getRegisteredEntities([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::vector<std::string> getRegisteredEffects() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getRegisteredEffects) + sizeof(api_->getRegisteredEffects) || !api_->getRegisteredEffects) return out;
        api_->getRegisteredEffects([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    int64_t spawnFirework(const std::string& dimension, double x, double y, double z, const std::string& configJson) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, spawnFirework) + sizeof(api_->spawnFirework) || !api_->spawnFirework) return 0;
        return api_->spawnFirework(dimension.c_str(), x, y, z, configJson.c_str());
    }

    int64_t spawnAreaEffectCloud(const std::string& dimension, double x, double y, double z, const std::string& effectId, float radius, int32_t durationTicks) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, spawnAreaEffectCloud) + sizeof(api_->spawnAreaEffectCloud) || !api_->spawnAreaEffectCloud) return 0;
        return api_->spawnAreaEffectCloud(dimension.c_str(), x, y, z, effectId.c_str(), radius, durationTicks);
    }

    int64_t spawnFallingBlock(const std::string& dimension, double x, double y, double z, const std::string& blockId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, spawnFallingBlock) + sizeof(api_->spawnFallingBlock) || !api_->spawnFallingBlock) return 0;
        return api_->spawnFallingBlock(dimension.c_str(), x, y, z, blockId.c_str());
    }

    bool locateNearestStructure(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& structureId, int32_t* outX, int32_t* outZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, locateNearestStructure) + sizeof(api_->locateNearestStructure) || !api_->locateNearestStructure) return false;
        return api_->locateNearestStructure(dimension.c_str(), x, y, z, structureId.c_str(), outX, outZ);
    }

    bool locateNearestBiome(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& biomeId, int32_t* outX, int32_t* outZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, locateNearestBiome) + sizeof(api_->locateNearestBiome) || !api_->locateNearestBiome) return false;
        return api_->locateNearestBiome(dimension.c_str(), x, y, z, biomeId.c_str(), outX, outZ);
    }

    int32_t getDayCount(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getDayCount) + sizeof(api_->getDayCount) || !api_->getDayCount) return 0;
        return api_->getDayCount(dimension.c_str());
    }

    bool isDay(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isDay) + sizeof(api_->isDay) || !api_->isDay) return false;
        return api_->isDay(dimension.c_str());
    }

    bool isNight(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isNight) + sizeof(api_->isNight) || !api_->isNight) return false;
        return api_->isNight(dimension.c_str());
    }

    bool getBlockActorStateJson(const std::string& dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockActorStateJson) + sizeof(api_->getBlockActorStateJson) || !api_->getBlockActorStateJson) return false;
        return api_->getBlockActorStateJson(dimension.c_str(), x, y, z, outBuf, bufSize);
    }

    bool setBlockActorStateJson(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& stateJson) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setBlockActorStateJson) + sizeof(api_->setBlockActorStateJson) || !api_->setBlockActorStateJson) return false;
        return api_->setBlockActorStateJson(dimension.c_str(), x, y, z, stateJson.c_str());
    }

    bool getDragonBattle(char* outJson, size_t bufSize) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getDragonBattle) + sizeof(api_->getDragonBattle) || !api_->getDragonBattle) return false;
        return api_->getDragonBattle(outJson, bufSize);
    }

    bool initiateDragonRespawn() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, initiateDragonRespawn) + sizeof(api_->initiateDragonRespawn) || !api_->initiateDragonRespawn) return false;
        return api_->initiateDragonRespawn();
    }

    bool getEndPortalLocation(int32_t* outX, int32_t* outY, int32_t* outZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getEndPortalLocation) + sizeof(api_->getEndPortalLocation) || !api_->getEndPortalLocation) return false;
        return api_->getEndPortalLocation(outX, outY, outZ);
    }

    bool locateNearestRaid(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t* outX, int32_t* outZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, locateNearestRaid) + sizeof(api_->locateNearestRaid) || !api_->locateNearestRaid) return false;
        return api_->locateNearestRaid(dimension.c_str(), x, y, z, outX, outZ);
    }

    bool getRaidInfo(const std::string& dimension, int32_t x, int32_t y, int32_t z, char* outJson, size_t bufSize) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getRaidInfo) + sizeof(api_->getRaidInfo) || !api_->getRaidInfo) return false;
        return api_->getRaidInfo(dimension.c_str(), x, y, z, outJson, bufSize);
    }

    bool cancelRaid(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, cancelRaid) + sizeof(api_->cancelRaid) || !api_->cancelRaid) return false;
        return api_->cancelRaid(dimension.c_str(), x, y, z);
    }

    bool generateTree(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& treeType) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, generateTree) + sizeof(api_->generateTree) || !api_->generateTree) return false;
        return api_->generateTree(dimension.c_str(), x, y, z, treeType.c_str());
    }

    bool placeFeature(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& featureId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, placeFeature) + sizeof(api_->placeFeature) || !api_->placeFeature) return false;
        return api_->placeFeature(dimension.c_str(), x, y, z, featureId.c_str());
    }

    int32_t getBlockLightEmission(const std::string& blockId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockLightEmission) + sizeof(api_->getBlockLightEmission) || !api_->getBlockLightEmission) return 0;
        return api_->getBlockLightEmission(blockId.c_str());
    }

    int32_t getBlockOpacity(const std::string& blockId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockOpacity) + sizeof(api_->getBlockOpacity) || !api_->getBlockOpacity) return 0;
        return api_->getBlockOpacity(blockId.c_str());
    }

    std::string getPistonPushReaction(const std::string& blockId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getPistonPushReaction) + sizeof(api_->getPistonPushReaction) || !api_->getPistonPushReaction) return {};
        char buf[4096] = {};
        const size_t n = api_->getPistonPushReaction(blockId.c_str(), buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    float getBiomeTemperature(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBiomeTemperature) + sizeof(api_->getBiomeTemperature) || !api_->getBiomeTemperature) return 0;
        return api_->getBiomeTemperature(dimension.c_str(), x, y, z);
    }

    float getBiomeRainfall(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBiomeRainfall) + sizeof(api_->getBiomeRainfall) || !api_->getBiomeRainfall) return 0;
        return api_->getBiomeRainfall(dimension.c_str(), x, y, z);
    }

    bool setGameRuleBool(const std::string& ruleName, bool value) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setGameRuleBool) + sizeof(api_->setGameRuleBool) || !api_->setGameRuleBool) return false;
        return api_->setGameRuleBool(ruleName.c_str(), value);
    }

    bool setGameRuleInt(const std::string& ruleName, int32_t value) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setGameRuleInt) + sizeof(api_->setGameRuleInt) || !api_->setGameRuleInt) return false;
        return api_->setGameRuleInt(ruleName.c_str(), value);
    }

    bool getGameRuleBool(const std::string& ruleName, bool* outValue) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getGameRuleBool) + sizeof(api_->getGameRuleBool) || !api_->getGameRuleBool) return false;
        return api_->getGameRuleBool(ruleName.c_str(), outValue);
    }

    bool getGameRuleInt(const std::string& ruleName, int32_t* outValue) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getGameRuleInt) + sizeof(api_->getGameRuleInt) || !api_->getGameRuleInt) return false;
        return api_->getGameRuleInt(ruleName.c_str(), outValue);
    }

    bool isHardcore() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isHardcore) + sizeof(api_->isHardcore) || !api_->isHardcore) return false;
        return api_->isHardcore();
    }

    bool setHardcore(bool hardcore) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setHardcore) + sizeof(api_->setHardcore) || !api_->setHardcore) return false;
        return api_->setHardcore(hardcore);
    }

    std::string getWorldGeneratorType() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getWorldGeneratorType) + sizeof(api_->getWorldGeneratorType) || !api_->getWorldGeneratorType) return {};
        char buf[4096] = {};
        const size_t n = api_->getWorldGeneratorType(buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool isBlockOccluding(const std::string& blockId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isBlockOccluding) + sizeof(api_->isBlockOccluding) || !api_->isBlockOccluding) return false;
        return api_->isBlockOccluding(blockId.c_str());
    }

    bool isBlockReplaceable(const std::string& blockId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isBlockReplaceable) + sizeof(api_->isBlockReplaceable) || !api_->isBlockReplaceable) return false;
        return api_->isBlockReplaceable(blockId.c_str());
    }

    bool simulateRandomTick(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, simulateRandomTick) + sizeof(api_->simulateRandomTick) || !api_->simulateRandomTick) return false;
        return api_->simulateRandomTick(dimension.c_str(), x, y, z);
    }

    bool isSpawnChunk(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isSpawnChunk) + sizeof(api_->isSpawnChunk) || !api_->isSpawnChunk) return false;
        return api_->isSpawnChunk(dimension.c_str(), chunkX, chunkZ);
    }

    bool getWorldSpawnChunk(const std::string& dimension, int32_t* outChunkX, int32_t* outChunkZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getWorldSpawnChunk) + sizeof(api_->getWorldSpawnChunk) || !api_->getWorldSpawnChunk) return false;
        return api_->getWorldSpawnChunk(dimension.c_str(), outChunkX, outChunkZ);
    }

    bool getBlockMapColor(const std::string& dimension, int32_t x, int32_t y, int32_t z, uint8_t* outR, uint8_t* outG, uint8_t* outB) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockMapColor) + sizeof(api_->getBlockMapColor) || !api_->getBlockMapColor) return false;
        return api_->getBlockMapColor(dimension.c_str(), x, y, z, outR, outG, outB);
    }

    size_t getLivingEntityCount(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getLivingEntityCount) + sizeof(api_->getLivingEntityCount) || !api_->getLivingEntityCount) return 0;
        return api_->getLivingEntityCount(dimension.c_str());
    }

    size_t getChunkEntityCount(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getChunkEntityCount) + sizeof(api_->getChunkEntityCount) || !api_->getChunkEntityCount) return 0;
        return api_->getChunkEntityCount(dimension.c_str(), chunkX, chunkZ);
    }

    std::vector<std::string> getSavedStructures() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getSavedStructures) + sizeof(api_->getSavedStructures) || !api_->getSavedStructures) return out;
        api_->getSavedStructures([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool deleteStructure(const std::string& name) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, deleteStructure) + sizeof(api_->deleteStructure) || !api_->deleteStructure) return false;
        return api_->deleteStructure(name.c_str());
    }

    bool isChunkForceLoaded(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isChunkForceLoaded) + sizeof(api_->isChunkForceLoaded) || !api_->isChunkForceLoaded) return false;
        return api_->isChunkForceLoaded(dimension.c_str(), chunkX, chunkZ);
    }

    std::vector<std::string> getBlockStatePropertyNames(const std::string& blockId) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockStatePropertyNames) + sizeof(api_->getBlockStatePropertyNames) || !api_->getBlockStatePropertyNames) return out;
        api_->getBlockStatePropertyNames(blockId.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool setChunkBiome(const std::string& dimension, int32_t chunkX, int32_t chunkZ, const std::string& biomeId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setChunkBiome) + sizeof(api_->setChunkBiome) || !api_->setChunkBiome) return false;
        return api_->setChunkBiome(dimension.c_str(), chunkX, chunkZ, biomeId.c_str());
    }

    std::vector<std::string> getGameRulesList() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getGameRulesList) + sizeof(api_->getGameRulesList) || !api_->getGameRulesList) return out;
        api_->getGameRulesList([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool isDifficultyLocked() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isDifficultyLocked) + sizeof(api_->isDifficultyLocked) || !api_->isDifficultyLocked) return false;
        return api_->isDifficultyLocked();
    }

    bool setDifficultyLocked(bool locked) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setDifficultyLocked) + sizeof(api_->setDifficultyLocked) || !api_->setDifficultyLocked) return false;
        return api_->setDifficultyLocked(locked);
    }

    int64_t getChunkInhabitedTime(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getChunkInhabitedTime) + sizeof(api_->getChunkInhabitedTime) || !api_->getChunkInhabitedTime) return 0;
        return api_->getChunkInhabitedTime(dimension.c_str(), chunkX, chunkZ);
    }

    bool setChunkInhabitedTime(const std::string& dimension, int32_t chunkX, int32_t chunkZ, int64_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setChunkInhabitedTime) + sizeof(api_->setChunkInhabitedTime) || !api_->setChunkInhabitedTime) return false;
        return api_->setChunkInhabitedTime(dimension.c_str(), chunkX, chunkZ, ticks);
    }

    bool getSignLines(const std::string& dimension, int32_t x, int32_t y, int32_t z, bool backSide, char* outL1, char* outL2, char* outL3, char* outL4, size_t lineSize) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getSignLines) + sizeof(api_->getSignLines) || !api_->getSignLines) return false;
        return api_->getSignLines(dimension.c_str(), x, y, z, backSide, outL1, outL2, outL3, outL4, lineSize);
    }

    bool setSignLines(const std::string& dimension, int32_t x, int32_t y, int32_t z, bool backSide, const std::string& l1, const std::string& l2, const std::string& l3, const std::string& l4) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setSignLines) + sizeof(api_->setSignLines) || !api_->setSignLines) return false;
        return api_->setSignLines(dimension.c_str(), x, y, z, backSide, l1.c_str(), l2.c_str(), l3.c_str(), l4.c_str());
    }

    bool getBeaconState(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t* outPrimary, int32_t* outSecondary, int32_t* outTier) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBeaconState) + sizeof(api_->getBeaconState) || !api_->getBeaconState) return false;
        return api_->getBeaconState(dimension.c_str(), x, y, z, outPrimary, outSecondary, outTier);
    }

    std::string getJukeboxRecord(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getJukeboxRecord) + sizeof(api_->getJukeboxRecord) || !api_->getJukeboxRecord) return {};
        char buf[4096] = {};
        const size_t n = api_->getJukeboxRecord(dimension.c_str(), x, y, z, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool setJukeboxRecord(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& itemId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setJukeboxRecord) + sizeof(api_->setJukeboxRecord) || !api_->setJukeboxRecord) return false;
        return api_->setJukeboxRecord(dimension.c_str(), x, y, z, itemId.c_str());
    }

    bool getCampfireItem(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t slot, char* outItemId, size_t itemSize, int32_t* outCookTicks) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getCampfireItem) + sizeof(api_->getCampfireItem) || !api_->getCampfireItem) return false;
        return api_->getCampfireItem(dimension.c_str(), x, y, z, slot, outItemId, itemSize, outCookTicks);
    }

    bool setCampfireItem(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t slot, const std::string& itemId, int32_t cookTicks) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setCampfireItem) + sizeof(api_->setCampfireItem) || !api_->setCampfireItem) return false;
        return api_->setCampfireItem(dimension.c_str(), x, y, z, slot, itemId.c_str(), cookTicks);
    }

    int64_t getChunkLoadedAtTick(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getChunkLoadedAtTick) + sizeof(api_->getChunkLoadedAtTick) || !api_->getChunkLoadedAtTick) return 0;
        return api_->getChunkLoadedAtTick(dimension.c_str(), chunkX, chunkZ);
    }
