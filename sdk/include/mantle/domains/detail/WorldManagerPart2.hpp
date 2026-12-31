    bool setAntiXrayConfig(const MantleAntiXrayConfig* config) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setAntiXrayConfig), &MantleWorldApi::setAntiXrayConfig)) return false;
        return api_->setAntiXrayConfig(config);
    }

    bool addTickingArea(const std::string& dimension, const std::string& name, int32_t minX, int32_t minZ, int32_t maxX, int32_t maxZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, addTickingArea), &MantleWorldApi::addTickingArea)) return false;
        return api_->addTickingArea(dimension.c_str(), name.c_str(), minX, minZ, maxX, maxZ);
    }

    bool removeTickingArea(const std::string& name) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, removeTickingArea), &MantleWorldApi::removeTickingArea)) return false;
        return api_->removeTickingArea(name.c_str());
    }

    bool saveStructure(const std::string& name, const std::string& dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, bool includeEntities) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, saveStructure), &MantleWorldApi::saveStructure)) return false;
        return api_->saveStructure(name.c_str(), dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, includeEntities);
    }

    bool loadStructure(const std::string& name, const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t rotationDeg, bool mirrorX, bool includeEntities) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, loadStructure), &MantleWorldApi::loadStructure)) return false;
        return api_->loadStructure(name.c_str(), dimension.c_str(), x, y, z, rotationDeg, mirrorX, includeEntities);
    }

    bool setBiomeAt(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& biomeId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setBiomeAt), &MantleWorldApi::setBiomeAt)) return false;
        return api_->setBiomeAt(dimension.c_str(), x, y, z, biomeId.c_str());
    }

    bool isInsideWorldBorder(const std::string& dimension, double x, double z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isInsideWorldBorder), &MantleWorldApi::isInsideWorldBorder)) return false;
        return api_->isInsideWorldBorder(dimension.c_str(), x, z);
    }

    bool getNearestEntity(const std::string& dimension, double x, double y, double z, double maxRadius, const std::string& optionalTypeId, MantleEntitySnapshot* outSnapshot) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getNearestEntity), &MantleWorldApi::getNearestEntity)) return false;
        return api_->getNearestEntity(dimension.c_str(), x, y, z, maxRadius, optionalTypeId.c_str(), outSnapshot);
    }

    int32_t getMinHeight(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getMinHeight), &MantleWorldApi::getMinHeight)) return 0;
        return api_->getMinHeight(dimension.c_str());
    }

    int32_t getMaxHeight(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getMaxHeight), &MantleWorldApi::getMaxHeight)) return 0;
        return api_->getMaxHeight(dimension.c_str());
    }

    int32_t getSeaLevel(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getSeaLevel), &MantleWorldApi::getSeaLevel)) return 0;
        return api_->getSeaLevel(dimension.c_str());
    }

    bool isBlockSolid(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isBlockSolid), &MantleWorldApi::isBlockSolid)) return false;
        return api_->isBlockSolid(dimension.c_str(), x, y, z);
    }

    bool isBlockPassable(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isBlockPassable), &MantleWorldApi::isBlockPassable)) return false;
        return api_->isBlockPassable(dimension.c_str(), x, y, z);
    }

    bool isBlockLiquid(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isBlockLiquid), &MantleWorldApi::isBlockLiquid)) return false;
        return api_->isBlockLiquid(dimension.c_str(), x, y, z);
    }

    bool isBlockWaterlogged(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isBlockWaterlogged), &MantleWorldApi::isBlockWaterlogged)) return false;
        return api_->isBlockWaterlogged(dimension.c_str(), x, y, z);
    }

    int32_t getBlockPower(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockPower), &MantleWorldApi::getBlockPower)) return 0;
        return api_->getBlockPower(dimension.c_str(), x, y, z);
    }

    bool isBlockAir(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isBlockAir), &MantleWorldApi::isBlockAir)) return false;
        return api_->isBlockAir(dimension.c_str(), x, y, z);
    }

    int32_t setBlocksInChunkSync(const std::string& dimension, int32_t chunkX, int32_t chunkZ, const MantleBlockPlacement* localPlacements, size_t count) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setBlocksInChunkSync), &MantleWorldApi::setBlocksInChunkSync)) return 0;
        return api_->setBlocksInChunkSync(dimension.c_str(), chunkX, chunkZ, localPlacements, count);
    }

    size_t getBlockCollisionBoxes(const std::string& dimension, int32_t x, int32_t y, int32_t z, MantleAABB* outBoxes, size_t maxBoxes) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockCollisionBoxes), &MantleWorldApi::getBlockCollisionBoxes)) return 0;
        return api_->getBlockCollisionBoxes(dimension.c_str(), x, y, z, outBoxes, maxBoxes);
    }

    std::string getBlockEntityNbt(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockEntityNbt), &MantleWorldApi::getBlockEntityNbt)) return {};
        return detail::readCStringTwoCall([this, &dimension, x, y, z](char* buf, size_t cap) { return api_->getBlockEntityNbt(dimension.c_str(), x, y, z, buf, cap); });
    }

    bool setBlockEntityNbt(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& nbtBase64) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setBlockEntityNbt), &MantleWorldApi::setBlockEntityNbt)) return false;
        return api_->setBlockEntityNbt(dimension.c_str(), x, y, z, nbtBase64.c_str());
    }

    std::vector<std::string> getPlayersOutsideWorldBorder(const std::string& dimension) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getPlayersOutsideWorldBorder), &MantleWorldApi::getPlayersOutsideWorldBorder)) return out;
        api_->getPlayersOutsideWorldBorder(dimension.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool setSpawnLimits(int32_t perChunkMobCap, int32_t itemCap) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setSpawnLimits), &MantleWorldApi::setSpawnLimits)) return false;
        return api_->setSpawnLimits(perChunkMobCap, itemCap);
    }

    bool setAutoSave(bool enabled) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setAutoSave), &MantleWorldApi::setAutoSave)) return false;
        return api_->setAutoSave(enabled);
    }

    std::string getBlockDataString(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockDataString), &MantleWorldApi::getBlockDataString)) return {};
        return detail::readCStringTwoCall([this, &dimension, x, y, z](char* buf, size_t cap) { return api_->getBlockDataString(dimension.c_str(), x, y, z, buf, cap); });
    }

    bool setBlockDataString(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& dataStr) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setBlockDataString), &MantleWorldApi::setBlockDataString)) return false;
        return api_->setBlockDataString(dimension.c_str(), x, y, z, dataStr.c_str());
    }

    bool resizeWorldBorderOverTime(const std::string& dimension, double targetSize, int32_t durationSec) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, resizeWorldBorderOverTime), &MantleWorldApi::resizeWorldBorderOverTime)) return false;
        return api_->resizeWorldBorderOverTime(dimension.c_str(), targetSize, durationSec);
    }

    size_t getLoadedChunkCount(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getLoadedChunkCount), &MantleWorldApi::getLoadedChunkCount)) return 0;
        return api_->getLoadedChunkCount(dimension.c_str());
    }

    std::vector<std::string> forEachLoadedChunk(const std::string& dimension) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, forEachLoadedChunk), &MantleWorldApi::forEachLoadedChunk)) return out;
        api_->forEachLoadedChunk(dimension.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool loadChunk(const std::string& dimension, int32_t cx, int32_t cz, bool generate) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, loadChunk), &MantleWorldApi::loadChunk)) return false;
        return api_->loadChunk(dimension.c_str(), cx, cz, generate);
    }

    bool unloadChunk(const std::string& dimension, int32_t cx, int32_t cz, bool save) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, unloadChunk), &MantleWorldApi::unloadChunk)) return false;
        return api_->unloadChunk(dimension.c_str(), cx, cz, save);
    }

    bool isChunkGenerated(const std::string& dimension, int32_t cx, int32_t cz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isChunkGenerated), &MantleWorldApi::isChunkGenerated)) return false;
        return api_->isChunkGenerated(dimension.c_str(), cx, cz);
    }

    bool setSpawnerConfig(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& entityId, int32_t delayTicks, int32_t range, int32_t spawnCount) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setSpawnerConfig), &MantleWorldApi::setSpawnerConfig)) return false;
        return api_->setSpawnerConfig(dimension.c_str(), x, y, z, entityId.c_str(), delayTicks, range, spawnCount);
    }

    bool broadcastLevelEvent(const std::string& dimension, int32_t eventId, double x, double y, double z, int32_t data) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, broadcastLevelEvent), &MantleWorldApi::broadcastLevelEvent)) return false;
        return api_->broadcastLevelEvent(dimension.c_str(), eventId, x, y, z, data);
    }

    bool getBlockPhysicsInfo(const std::string& blockId, float* outHardness, float* outBlastResistance, float* outFriction, bool* outFlammable) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockPhysicsInfo), &MantleWorldApi::getBlockPhysicsInfo)) return false;
        return api_->getBlockPhysicsInfo(blockId.c_str(), outHardness, outBlastResistance, outFriction, outFlammable);
    }

    std::string getExtraBlockSync(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getExtraBlockSync), &MantleWorldApi::getExtraBlockSync)) return {};
        return detail::readCStringTwoCall([this, &dimension, x, y, z](char* buf, size_t cap) { return api_->getExtraBlockSync(dimension.c_str(), x, y, z, buf, cap); });
    }

    bool setExtraBlockSync(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& blockId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setExtraBlockSync), &MantleWorldApi::setExtraBlockSync)) return false;
        return api_->setExtraBlockSync(dimension.c_str(), x, y, z, blockId.c_str());
    }

    int32_t getWeatherDuration(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getWeatherDuration), &MantleWorldApi::getWeatherDuration)) return 0;
        return api_->getWeatherDuration(dimension.c_str());
    }

    bool setWeatherDuration(const std::string& dimension, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setWeatherDuration), &MantleWorldApi::setWeatherDuration)) return false;
        return api_->setWeatherDuration(dimension.c_str(), ticks);
    }

    bool isThundering(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isThundering), &MantleWorldApi::isThundering)) return false;
        return api_->isThundering(dimension.c_str());
    }

    bool setThundering(const std::string& dimension, bool thundering) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setThundering), &MantleWorldApi::setThundering)) return false;
        return api_->setThundering(dimension.c_str(), thundering);
    }

    bool spawnExperienceOrb(const std::string& dimension, double x, double y, double z, int32_t amount) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, spawnExperienceOrb), &MantleWorldApi::spawnExperienceOrb)) return false;
        return api_->spawnExperienceOrb(dimension.c_str(), x, y, z, amount);
    }

    size_t getBlockDrops(const std::string& dimension, int32_t x, int32_t y, int32_t z, const MantleItemStack* toolItem, MantleSlotItem* outItems, size_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockDrops), &MantleWorldApi::getBlockDrops)) return 0;
        return api_->getBlockDrops(dimension.c_str(), x, y, z, toolItem, outItems, maxCount);
    }

    bool getHighestBlockYAt(const std::string& dimension, int32_t x, int32_t z, MantleHeightmapType heightMapType, int32_t* outY) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getHighestBlockYAt), &MantleWorldApi::getHighestBlockYAt)) return false;
        return api_->getHighestBlockYAt(dimension.c_str(), x, z, heightMapType, outY);
    }

    bool createExplosionWithSource(const std::string& dimension, double x, double y, double z, float power, bool causesFire, bool breaksBlocks, int64_t sourceEntityId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, createExplosionWithSource), &MantleWorldApi::createExplosionWithSource)) return false;
        return api_->createExplosionWithSource(dimension.c_str(), x, y, z, power, causesFire, breaksBlocks, sourceEntityId);
    }

    bool setBiomeRectSync(const std::string& dimension, int32_t minX, int32_t minZ, int32_t maxX, int32_t maxZ, const std::string& biomeId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setBiomeRectSync), &MantleWorldApi::setBiomeRectSync)) return false;
        return api_->setBiomeRectSync(dimension.c_str(), minX, minZ, maxX, maxZ, biomeId.c_str());
    }

    bool isChunkInUse(const std::string& dimension, int32_t cx, int32_t cz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isChunkInUse), &MantleWorldApi::isChunkInUse)) return false;
        return api_->isChunkInUse(dimension.c_str(), cx, cz);
    }

    int32_t getChunkViewerCount(const std::string& dimension, int32_t cx, int32_t cz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getChunkViewerCount), &MantleWorldApi::getChunkViewerCount)) return 0;
        return api_->getChunkViewerCount(dimension.c_str(), cx, cz);
    }

    bool sendBlockAction(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t actionId, int32_t data) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, sendBlockAction), &MantleWorldApi::sendBlockAction)) return false;
        return api_->sendBlockAction(dimension.c_str(), x, y, z, actionId, data);
    }

    size_t getChunkHeightmapGrid(const std::string& dimension, int32_t cx, int32_t cz, int32_t* out256) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getChunkHeightmapGrid), &MantleWorldApi::getChunkHeightmapGrid)) return 0;
        return api_->getChunkHeightmapGrid(dimension.c_str(), cx, cz, out256);
    }

    bool getItemFrameItem(const std::string& dimension, int32_t x, int32_t y, int32_t z, MantleSlotItem* outItem, int32_t* outRot) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getItemFrameItem), &MantleWorldApi::getItemFrameItem)) return false;
        return api_->getItemFrameItem(dimension.c_str(), x, y, z, outItem, outRot);
    }

    bool setItemFrameItem(const std::string& dimension, int32_t x, int32_t y, int32_t z, const MantleItemStack* item, int32_t rot) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setItemFrameItem), &MantleWorldApi::setItemFrameItem)) return false;
        return api_->setItemFrameItem(dimension.c_str(), x, y, z, item, rot);
    }

    bool isPositionInStructure(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& structureType) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isPositionInStructure), &MantleWorldApi::isPositionInStructure)) return false;
        return api_->isPositionInStructure(dimension.c_str(), x, y, z, structureType.c_str());
    }

    std::vector<std::string> getChunkStructures(const std::string& dimension, int32_t cx, int32_t cz) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getChunkStructures), &MantleWorldApi::getChunkStructures)) return out;
        api_->getChunkStructures(dimension.c_str(), cx, cz, [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool raycastBlock(const std::string& dimension, double ox, double oy, double oz, double dx, double dy, double dz, double maxDist, bool includeFluids, bool ignorePassable, MantleBlockRaycastHit* outHit) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, raycastBlock), &MantleWorldApi::raycastBlock)) return false;
        return api_->raycastBlock(dimension.c_str(), ox, oy, oz, dx, dy, dz, maxDist, includeFluids, ignorePassable, outHit);
    }

    size_t getLoadedChunkCoords(const std::string& dimension, int32_t* outXZPairs, size_t maxChunks) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getLoadedChunkCoords), &MantleWorldApi::getLoadedChunkCoords)) return 0;
        return api_->getLoadedChunkCoords(dimension.c_str(), outXZPairs, maxChunks);
    }

    int64_t dropItemNaturally(const std::string& dimension, double x, double y, double z, const MantleItemStack* item) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, dropItemNaturally), &MantleWorldApi::dropItemNaturally)) return 0;
        return api_->dropItemNaturally(dimension.c_str(), x, y, z, item);
    }

    bool relightChunk(const std::string& dimension, int32_t cx, int32_t cz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, relightChunk), &MantleWorldApi::relightChunk)) return false;
        return api_->relightChunk(dimension.c_str(), cx, cz);
    }

    bool isChunkEntitiesLoaded(const std::string& dimension, int32_t cx, int32_t cz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isChunkEntitiesLoaded), &MantleWorldApi::isChunkEntitiesLoaded)) return false;
        return api_->isChunkEntitiesLoaded(dimension.c_str(), cx, cz);
    }

    std::string getSubChunkSnapshot(const std::string& dimension, int32_t cx, int32_t subChunkY, int32_t cz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getSubChunkSnapshot), &MantleWorldApi::getSubChunkSnapshot)) return {};
        return detail::readCStringTwoCall([this, &dimension, cx, subChunkY, cz](char* buf, size_t cap) { return api_->getSubChunkSnapshot(dimension.c_str(), cx, subChunkY, cz, buf, cap); });
    }

    size_t getChunkEntities(const std::string& dimension, int32_t chunkX, int32_t chunkZ, MantleEntitySnapshot* outArray, size_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getChunkEntities), &MantleWorldApi::getChunkEntities)) return 0;
        return api_->getChunkEntities(dimension.c_str(), chunkX, chunkZ, outArray, maxCount);
    }

    size_t getLoadedEntities(const std::string& dimension, MantleEntitySnapshot* outArray, size_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getLoadedEntities), &MantleWorldApi::getLoadedEntities)) return 0;
        return api_->getLoadedEntities(dimension.c_str(), outArray, maxCount);
    }

    int32_t getSpawnRadius() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getSpawnRadius), &MantleWorldApi::getSpawnRadius)) return 0;
        return api_->getSpawnRadius();
    }

    bool setSpawnRadius(int32_t radius) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setSpawnRadius), &MantleWorldApi::setSpawnRadius)) return false;
        return api_->setSpawnRadius(radius);
    }

    int32_t getDifficulty() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getDifficulty), &MantleWorldApi::getDifficulty)) return 0;
        return api_->getDifficulty();
    }

    bool setDifficulty(int32_t difficulty) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setDifficulty), &MantleWorldApi::setDifficulty)) return false;
        return api_->setDifficulty(difficulty);
    }

    int32_t getMoonPhase() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getMoonPhase), &MantleWorldApi::getMoonPhase)) return 0;
        return api_->getMoonPhase();
    }

    bool breakBlockNaturally(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, breakBlockNaturally), &MantleWorldApi::breakBlockNaturally)) return false;
        return api_->breakBlockNaturally(dimension.c_str(), x, y, z);
    }

    int32_t getContainerSize(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getContainerSize), &MantleWorldApi::getContainerSize)) return 0;
        return api_->getContainerSize(dimension.c_str(), x, y, z);
    }

    bool clearContainer(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, clearContainer), &MantleWorldApi::clearContainer)) return false;
        return api_->clearContainer(dimension.c_str(), x, y, z);
    }

    bool copyRegion(const std::string& srcDim, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const std::string& dstDim, int32_t dstX, int32_t dstY, int32_t dstZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, copyRegion), &MantleWorldApi::copyRegion)) return false;
        return api_->copyRegion(srcDim.c_str(), minX, minY, minZ, maxX, maxY, maxZ, dstDim.c_str(), dstX, dstY, dstZ);
    }

    size_t rollLootTable(const std::string& lootTableId, MantleSlotItem* outItems, size_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, rollLootTable), &MantleWorldApi::rollLootTable)) return 0;
        return api_->rollLootTable(lootTableId.c_str(), outItems, maxCount);
    }

    bool containsBlock(const std::string& dimension, int32_t minX, int32_t minY, int32_t minZ, int32_t maxX, int32_t maxY, int32_t maxZ, const std::string& blockId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, containsBlock), &MantleWorldApi::containsBlock)) return false;
        return api_->containsBlock(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, blockId.c_str());
    }

    bool setStorm(const std::string& dimension, bool storm) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setStorm), &MantleWorldApi::setStorm)) return false;
        return api_->setStorm(dimension.c_str(), storm);
    }

    bool clearWeather(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, clearWeather), &MantleWorldApi::clearWeather)) return false;
        return api_->clearWeather(dimension.c_str());
    }

    std::vector<std::string> getItemTags(const std::string& itemId) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getItemTags), &MantleWorldApi::getItemTags)) return out;
        api_->getItemTags(itemId.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool hasItemTag(const std::string& itemId, const std::string& tag) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, hasItemTag), &MantleWorldApi::hasItemTag)) return false;
        return api_->hasItemTag(itemId.c_str(), tag.c_str());
    }

    std::vector<std::string> getBlockTags(const std::string& blockId) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockTags), &MantleWorldApi::getBlockTags)) return out;
        api_->getBlockTags(blockId.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool hasBlockTag(const std::string& blockId, const std::string& tag) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, hasBlockTag), &MantleWorldApi::hasBlockTag)) return false;
        return api_->hasBlockTag(blockId.c_str(), tag.c_str());
    }

    int32_t getItemMaxStackSize(const std::string& itemId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getItemMaxStackSize), &MantleWorldApi::getItemMaxStackSize)) return 0;
        return api_->getItemMaxStackSize(itemId.c_str());
    }

    std::vector<std::string> getRegisteredItems() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getRegisteredItems), &MantleWorldApi::getRegisteredItems)) return out;
        api_->getRegisteredItems([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::vector<std::string> getRegisteredBlocks() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getRegisteredBlocks), &MantleWorldApi::getRegisteredBlocks)) return out;
        api_->getRegisteredBlocks([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::vector<std::string> getRegisteredEntities() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getRegisteredEntities), &MantleWorldApi::getRegisteredEntities)) return out;
        api_->getRegisteredEntities([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::vector<std::string> getRegisteredEffects() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getRegisteredEffects), &MantleWorldApi::getRegisteredEffects)) return out;
        api_->getRegisteredEffects([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    int64_t spawnFirework(const std::string& dimension, double x, double y, double z, const std::string& configJson) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, spawnFirework), &MantleWorldApi::spawnFirework)) return 0;
        return api_->spawnFirework(dimension.c_str(), x, y, z, configJson.c_str());
    }

    int64_t spawnAreaEffectCloud(const std::string& dimension, double x, double y, double z, const std::string& effectId, float radius, int32_t durationTicks) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, spawnAreaEffectCloud), &MantleWorldApi::spawnAreaEffectCloud)) return 0;
        return api_->spawnAreaEffectCloud(dimension.c_str(), x, y, z, effectId.c_str(), radius, durationTicks);
    }

    int64_t spawnFallingBlock(const std::string& dimension, double x, double y, double z, const std::string& blockId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, spawnFallingBlock), &MantleWorldApi::spawnFallingBlock)) return 0;
        return api_->spawnFallingBlock(dimension.c_str(), x, y, z, blockId.c_str());
    }

    bool locateNearestStructure(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& structureId, int32_t* outX, int32_t* outZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, locateNearestStructure), &MantleWorldApi::locateNearestStructure)) return false;
        return api_->locateNearestStructure(dimension.c_str(), x, y, z, structureId.c_str(), outX, outZ);
    }

    bool locateNearestBiome(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& biomeId, int32_t* outX, int32_t* outZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, locateNearestBiome), &MantleWorldApi::locateNearestBiome)) return false;
        return api_->locateNearestBiome(dimension.c_str(), x, y, z, biomeId.c_str(), outX, outZ);
    }

    int32_t getDayCount(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getDayCount), &MantleWorldApi::getDayCount)) return 0;
        return api_->getDayCount(dimension.c_str());
    }

    bool isDay(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isDay), &MantleWorldApi::isDay)) return false;
        return api_->isDay(dimension.c_str());
    }

    bool isNight(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isNight), &MantleWorldApi::isNight)) return false;
        return api_->isNight(dimension.c_str());
    }

    bool getBlockActorStateJson(const std::string& dimension, int32_t x, int32_t y, int32_t z, char* outBuf, size_t bufSize) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockActorStateJson), &MantleWorldApi::getBlockActorStateJson)) return false;
        return api_->getBlockActorStateJson(dimension.c_str(), x, y, z, outBuf, bufSize);
    }

    bool setBlockActorStateJson(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& stateJson) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setBlockActorStateJson), &MantleWorldApi::setBlockActorStateJson)) return false;
        return api_->setBlockActorStateJson(dimension.c_str(), x, y, z, stateJson.c_str());
    }

    bool getDragonBattle(char* outJson, size_t bufSize) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getDragonBattle), &MantleWorldApi::getDragonBattle)) return false;
        return api_->getDragonBattle(outJson, bufSize);
    }

    bool initiateDragonRespawn() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, initiateDragonRespawn), &MantleWorldApi::initiateDragonRespawn)) return false;
        return api_->initiateDragonRespawn();
    }

    bool getEndPortalLocation(int32_t* outX, int32_t* outY, int32_t* outZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getEndPortalLocation), &MantleWorldApi::getEndPortalLocation)) return false;
        return api_->getEndPortalLocation(outX, outY, outZ);
    }

    bool locateNearestRaid(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t* outX, int32_t* outZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, locateNearestRaid), &MantleWorldApi::locateNearestRaid)) return false;
        return api_->locateNearestRaid(dimension.c_str(), x, y, z, outX, outZ);
    }
