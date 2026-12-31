    bool getRaidInfo(const std::string& dimension, int32_t x, int32_t y, int32_t z, char* outJson, size_t bufSize) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getRaidInfo), &MantleWorldApi::getRaidInfo)) return false;
        return api_->getRaidInfo(dimension.c_str(), x, y, z, outJson, bufSize);
    }

    bool cancelRaid(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, cancelRaid), &MantleWorldApi::cancelRaid)) return false;
        return api_->cancelRaid(dimension.c_str(), x, y, z);
    }

    bool generateTree(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& treeType) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, generateTree), &MantleWorldApi::generateTree)) return false;
        return api_->generateTree(dimension.c_str(), x, y, z, treeType.c_str());
    }

    bool placeFeature(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& featureId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, placeFeature), &MantleWorldApi::placeFeature)) return false;
        return api_->placeFeature(dimension.c_str(), x, y, z, featureId.c_str());
    }

    int32_t getBlockLightEmission(const std::string& blockId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockLightEmission), &MantleWorldApi::getBlockLightEmission)) return 0;
        return api_->getBlockLightEmission(blockId.c_str());
    }

    int32_t getBlockOpacity(const std::string& blockId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockOpacity), &MantleWorldApi::getBlockOpacity)) return 0;
        return api_->getBlockOpacity(blockId.c_str());
    }

    std::string getPistonPushReaction(const std::string& blockId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getPistonPushReaction), &MantleWorldApi::getPistonPushReaction)) return {};
        return detail::readCStringTwoCall([this, &blockId](char* buf, size_t cap) { return api_->getPistonPushReaction(blockId.c_str(), buf, cap); });
    }

    float getBiomeTemperature(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBiomeTemperature), &MantleWorldApi::getBiomeTemperature)) return 0;
        return api_->getBiomeTemperature(dimension.c_str(), x, y, z);
    }

    float getBiomeRainfall(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBiomeRainfall), &MantleWorldApi::getBiomeRainfall)) return 0;
        return api_->getBiomeRainfall(dimension.c_str(), x, y, z);
    }

    bool getGameRuleBool(const std::string& ruleName, bool* outValue) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getGameRuleBool), &MantleWorldApi::getGameRuleBool)) return false;
        return api_->getGameRuleBool(ruleName.c_str(), outValue);
    }

    bool getGameRuleInt(const std::string& ruleName, int32_t* outValue) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getGameRuleInt), &MantleWorldApi::getGameRuleInt)) return false;
        return api_->getGameRuleInt(ruleName.c_str(), outValue);
    }

    bool isHardcore() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isHardcore), &MantleWorldApi::isHardcore)) return false;
        return api_->isHardcore();
    }

    bool setHardcore(bool hardcore) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setHardcore), &MantleWorldApi::setHardcore)) return false;
        return api_->setHardcore(hardcore);
    }

    std::string getWorldGeneratorType() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getWorldGeneratorType), &MantleWorldApi::getWorldGeneratorType)) return {};
        return detail::readCStringTwoCall([this](char* buf, size_t cap) { return api_->getWorldGeneratorType(buf, cap); });
    }

    bool isBlockOccluding(const std::string& blockId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isBlockOccluding), &MantleWorldApi::isBlockOccluding)) return false;
        return api_->isBlockOccluding(blockId.c_str());
    }

    bool isBlockReplaceable(const std::string& blockId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isBlockReplaceable), &MantleWorldApi::isBlockReplaceable)) return false;
        return api_->isBlockReplaceable(blockId.c_str());
    }

    bool simulateRandomTick(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, simulateRandomTick), &MantleWorldApi::simulateRandomTick)) return false;
        return api_->simulateRandomTick(dimension.c_str(), x, y, z);
    }

    bool isSpawnChunk(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isSpawnChunk), &MantleWorldApi::isSpawnChunk)) return false;
        return api_->isSpawnChunk(dimension.c_str(), chunkX, chunkZ);
    }

    bool getWorldSpawnChunk(const std::string& dimension, int32_t* outChunkX, int32_t* outChunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getWorldSpawnChunk), &MantleWorldApi::getWorldSpawnChunk)) return false;
        return api_->getWorldSpawnChunk(dimension.c_str(), outChunkX, outChunkZ);
    }

    bool getBlockMapColor(const std::string& dimension, int32_t x, int32_t y, int32_t z, uint8_t* outR, uint8_t* outG, uint8_t* outB) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockMapColor), &MantleWorldApi::getBlockMapColor)) return false;
        return api_->getBlockMapColor(dimension.c_str(), x, y, z, outR, outG, outB);
    }

    size_t getLivingEntityCount(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getLivingEntityCount), &MantleWorldApi::getLivingEntityCount)) return 0;
        return api_->getLivingEntityCount(dimension.c_str());
    }

    size_t getChunkEntityCount(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getChunkEntityCount), &MantleWorldApi::getChunkEntityCount)) return 0;
        return api_->getChunkEntityCount(dimension.c_str(), chunkX, chunkZ);
    }

    std::vector<std::string> getSavedStructures() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getSavedStructures), &MantleWorldApi::getSavedStructures)) return out;
        api_->getSavedStructures([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool deleteStructure(const std::string& name) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, deleteStructure), &MantleWorldApi::deleteStructure)) return false;
        return api_->deleteStructure(name.c_str());
    }

    bool isChunkForceLoaded(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isChunkForceLoaded), &MantleWorldApi::isChunkForceLoaded)) return false;
        return api_->isChunkForceLoaded(dimension.c_str(), chunkX, chunkZ);
    }

    std::vector<std::string> getBlockStatePropertyNames(const std::string& blockId) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockStatePropertyNames), &MantleWorldApi::getBlockStatePropertyNames)) return out;
        api_->getBlockStatePropertyNames(blockId.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool setChunkBiome(const std::string& dimension, int32_t chunkX, int32_t chunkZ, const std::string& biomeId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setChunkBiome), &MantleWorldApi::setChunkBiome)) return false;
        return api_->setChunkBiome(dimension.c_str(), chunkX, chunkZ, biomeId.c_str());
    }

    std::vector<std::string> getGameRulesList() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getGameRulesList), &MantleWorldApi::getGameRulesList)) return out;
        api_->getGameRulesList([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool isDifficultyLocked() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isDifficultyLocked), &MantleWorldApi::isDifficultyLocked)) return false;
        return api_->isDifficultyLocked();
    }

    bool setDifficultyLocked(bool locked) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setDifficultyLocked), &MantleWorldApi::setDifficultyLocked)) return false;
        return api_->setDifficultyLocked(locked);
    }

    int64_t getChunkInhabitedTime(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getChunkInhabitedTime), &MantleWorldApi::getChunkInhabitedTime)) return 0;
        return api_->getChunkInhabitedTime(dimension.c_str(), chunkX, chunkZ);
    }

    bool setChunkInhabitedTime(const std::string& dimension, int32_t chunkX, int32_t chunkZ, int64_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setChunkInhabitedTime), &MantleWorldApi::setChunkInhabitedTime)) return false;
        return api_->setChunkInhabitedTime(dimension.c_str(), chunkX, chunkZ, ticks);
    }

    bool getSignLines(const std::string& dimension, int32_t x, int32_t y, int32_t z, bool backSide, char* outL1, char* outL2, char* outL3, char* outL4, size_t lineSize) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getSignLines), &MantleWorldApi::getSignLines)) return false;
        return api_->getSignLines(dimension.c_str(), x, y, z, backSide, outL1, outL2, outL3, outL4, lineSize);
    }

    bool setSignLines(const std::string& dimension, int32_t x, int32_t y, int32_t z, bool backSide, const std::string& l1, const std::string& l2, const std::string& l3, const std::string& l4) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setSignLines), &MantleWorldApi::setSignLines)) return false;
        return api_->setSignLines(dimension.c_str(), x, y, z, backSide, l1.c_str(), l2.c_str(), l3.c_str(), l4.c_str());
    }

    bool getBeaconState(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t* outPrimary, int32_t* outSecondary, int32_t* outTier) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBeaconState), &MantleWorldApi::getBeaconState)) return false;
        return api_->getBeaconState(dimension.c_str(), x, y, z, outPrimary, outSecondary, outTier);
    }

    std::string getJukeboxRecord(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getJukeboxRecord), &MantleWorldApi::getJukeboxRecord)) return {};
        return detail::readCStringTwoCall([this, &dimension, x, y, z](char* buf, size_t cap) { return api_->getJukeboxRecord(dimension.c_str(), x, y, z, buf, cap); });
    }

    bool setJukeboxRecord(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& itemId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setJukeboxRecord), &MantleWorldApi::setJukeboxRecord)) return false;
        return api_->setJukeboxRecord(dimension.c_str(), x, y, z, itemId.c_str());
    }

    bool getCampfireItem(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t slot, char* outItemId, size_t itemSize, int32_t* outCookTicks) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getCampfireItem), &MantleWorldApi::getCampfireItem)) return false;
        return api_->getCampfireItem(dimension.c_str(), x, y, z, slot, outItemId, itemSize, outCookTicks);
    }

    bool setCampfireItem(const std::string& dimension, int32_t x, int32_t y, int32_t z, int32_t slot, const std::string& itemId, int32_t cookTicks) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setCampfireItem), &MantleWorldApi::setCampfireItem)) return false;
        return api_->setCampfireItem(dimension.c_str(), x, y, z, slot, itemId.c_str(), cookTicks);
    }

    int64_t getChunkLoadedAtTick(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getChunkLoadedAtTick), &MantleWorldApi::getChunkLoadedAtTick)) return 0;
        return api_->getChunkLoadedAtTick(dimension.c_str(), chunkX, chunkZ);
    }

    size_t clearPluginChunkTickets(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, clearPluginChunkTickets), &MantleWorldApi::clearPluginChunkTickets)) return 0;
        return api_->clearPluginChunkTickets(pluginName.c_str());
    }

    bool getAntiXrayConfig(bool& outEnabled, int32_t& outMode) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getAntiXrayConfig), &MantleWorldApi::getAntiXrayConfig)) return false;
        return api_->getAntiXrayConfig(&outEnabled, &outMode);
    }

    bool isAutoSaveEnabled() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isAutoSaveEnabled), &MantleWorldApi::isAutoSaveEnabled)) return true;
        return api_->isAutoSaveEnabled();
    }

    std::vector<MantleBlockSample> getBlocksInBoxSync(const std::string& dimension,
                                                      int32_t minX, int32_t minY, int32_t minZ,
                                                      int32_t maxX, int32_t maxY, int32_t maxZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlocksInBoxSync), &MantleWorldApi::getBlocksInBoxSync)) return {};
        size_t total = api_->getBlocksInBoxSync(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, nullptr, 0);
        if (total == 0) return {};
        std::vector<MantleBlockSample> out(total);
        for (auto& s : out) s.structSize = sizeof(MantleBlockSample);
        size_t filled = api_->getBlocksInBoxSync(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, out.data(), out.size());
        if (filled < out.size()) out.resize(filled);
        return out;
    }

    std::vector<MantleBlockSample> getBlocksBatchSync(const std::string& dimension,
                                                      const std::vector<MantleBlockPos>& positions) const {
        if (positions.empty() || !detail::hasFn(api_, offsetof(MantleWorldApi, getBlocksBatchSync), &MantleWorldApi::getBlocksBatchSync)) return {};
        std::vector<MantleBlockSample> out(positions.size());
        for (auto& s : out) s.structSize = sizeof(MantleBlockSample);
        size_t filled = api_->getBlocksBatchSync(dimension.c_str(), positions.data(), positions.size(), out.data(), out.size());
        if (filled < out.size()) out.resize(filled);
        return out;
    }

    std::vector<uint8_t> exportStructureNbt(const std::string& dimension,
                                            int32_t minX, int32_t minY, int32_t minZ,
                                            int32_t maxX, int32_t maxY, int32_t maxZ,
                                            bool includeEntities = false) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, exportStructureNbt), &MantleWorldApi::exportStructureNbt)) return {};
        size_t req = api_->exportStructureNbt(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, includeEntities, nullptr, 0);
        if (req == 0) return {};
        std::vector<uint8_t> out(req);
        size_t written = api_->exportStructureNbt(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, includeEntities, out.data(), out.size());
        if (written < out.size()) out.resize(written);
        return out;
    }

    bool importStructureNbt(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                            const std::vector<uint8_t>& nbtBytes,
                            int32_t rotationDeg = 0, bool mirrorX = false, bool includeEntities = false) const {
        if (nbtBytes.empty() || !detail::hasFn(api_, offsetof(MantleWorldApi, importStructureNbt), &MantleWorldApi::importStructureNbt)) return false;
        return api_->importStructureNbt(dimension.c_str(), x, y, z, nbtBytes.data(), nbtBytes.size(), rotationDeg, mirrorX, includeEntities);
    }

    bool clearFakeBlockAt(const std::string& playerName, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, clearFakeBlockAt), &MantleWorldApi::clearFakeBlockAt)) return false;
        return api_->clearFakeBlockAt(playerName.c_str(), x, y, z);
    }

    bool sendFakeBlocksScoped(const std::string& playerName, const std::string& groupId,
                              const std::vector<MantleBlockPlacement>& placements) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, sendFakeBlocksScoped), &MantleWorldApi::sendFakeBlocksScoped)) return false;
        return api_->sendFakeBlocksScoped(playerName.c_str(), groupId.c_str(),
                                          placements.empty() ? nullptr : placements.data(), placements.size());
    }

    bool clearFakeBlocksScoped(const std::string& playerName, const std::string& groupId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, clearFakeBlocksScoped), &MantleWorldApi::clearFakeBlocksScoped)) return false;
        return api_->clearFakeBlocksScoped(playerName.c_str(), groupId.c_str());
    }

    int64_t spawnFakePlayer(const std::string& playerName, double x, double y, double z,
                            float yaw, float pitch, const MantleFakePlayerConfig& config) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, spawnFakePlayer), &MantleWorldApi::spawnFakePlayer)) return 0;
        MantleFakePlayerConfig copy = config;
        if (copy.structSize == 0) copy.structSize = sizeof(MantleFakePlayerConfig);
        return api_->spawnFakePlayer(playerName.c_str(), x, y, z, yaw, pitch, &copy);
    }

    bool setFakeEntityEquipment(const std::string& playerName, int64_t fakeEntityId,
                                MantleEquipmentSlot slot, const MantleItemStack* item) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setFakeEntityEquipment), &MantleWorldApi::setFakeEntityEquipment)) return false;
        return api_->setFakeEntityEquipment(playerName.c_str(), fakeEntityId, slot, item);
    }

    bool setFakeEntityPose(const std::string& playerName, int64_t fakeEntityId, int32_t poseId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setFakeEntityPose), &MantleWorldApi::setFakeEntityPose)) return false;
        return api_->setFakeEntityPose(playerName.c_str(), fakeEntityId, poseId);
    }

    bool setFakeEntityScale(const std::string& playerName, int64_t fakeEntityId, float scale) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setFakeEntityScale), &MantleWorldApi::setFakeEntityScale)) return false;
        return api_->setFakeEntityScale(playerName.c_str(), fakeEntityId, scale);
    }

    bool setFakeEntityHeadYaw(const std::string& playerName, int64_t fakeEntityId, float headYaw) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setFakeEntityHeadYaw), &MantleWorldApi::setFakeEntityHeadYaw)) return false;
        return api_->setFakeEntityHeadYaw(playerName.c_str(), fakeEntityId, headYaw);
    }

    bool animateFakeEntity(const std::string& playerName, int64_t fakeEntityId, int32_t actionId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, animateFakeEntity), &MantleWorldApi::animateFakeEntity)) return false;
        return api_->animateFakeEntity(playerName.c_str(), fakeEntityId, actionId);
    }

    int64_t spawnFakeItemEntity(const std::string& playerName, double x, double y, double z,
                                const MantleItemStack& item) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, spawnFakeItemEntity), &MantleWorldApi::spawnFakeItemEntity)) return 0;
        return api_->spawnFakeItemEntity(playerName.c_str(), x, y, z, &item);
    }

    int32_t setBlocksBatchWithFlags(const std::string& dimension,
                                    const std::vector<MantleBlockPlacement>& placements,
                                    int32_t updateFlags = MANTLE_BLOCK_UPDATE_NONE) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setBlocksBatchWithFlags), &MantleWorldApi::setBlocksBatchWithFlags)) return 0;
        return api_->setBlocksBatchWithFlags(dimension.c_str(),
                                             placements.empty() ? nullptr : placements.data(),
                                             placements.size(), updateFlags);
    }

    bool regenerateChunk(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, regenerateChunk), &MantleWorldApi::regenerateChunk)) return false;
        return api_->regenerateChunk(dimension.c_str(), chunkX, chunkZ);
    }

    bool flushChunkToViewers(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, flushChunkToViewers), &MantleWorldApi::flushChunkToViewers)) return false;
        return api_->flushChunkToViewers(dimension.c_str(), chunkX, chunkZ);
    }

    std::vector<MantleBlockStateSample> getBlockStatesInBoxSync(const std::string& dimension,
                                                                int32_t minX, int32_t minY, int32_t minZ,
                                                                int32_t maxX, int32_t maxY, int32_t maxZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockStatesInBoxSync), &MantleWorldApi::getBlockStatesInBoxSync)) return {};
        size_t need = api_->getBlockStatesInBoxSync(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, nullptr, 0);
        if (need == 0) return {};
        std::vector<MantleBlockStateSample> out(need);
        size_t got = api_->getBlockStatesInBoxSync(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, out.data(), out.size());
        if (got < out.size()) out.resize(got);
        return out;
    }

    std::vector<int32_t> getBiomesInChunkSync(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBiomesInChunkSync), &MantleWorldApi::getBiomesInChunkSync)) return {};
        size_t need = api_->getBiomesInChunkSync(dimension.c_str(), chunkX, chunkZ, nullptr, 0);
        if (need == 0) return {};
        std::vector<int32_t> out(need);
        size_t got = api_->getBiomesInChunkSync(dimension.c_str(), chunkX, chunkZ, out.data(), out.size());
        if (got < out.size()) out.resize(got);
        return out;
    }

    std::vector<uint8_t> exportSchematicBytes(const std::string& dimension,
                                              int32_t minX, int32_t minY, int32_t minZ,
                                              int32_t maxX, int32_t maxY, int32_t maxZ,
                                              const std::string& format = "mcstructure") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, exportSchematicBytes), &MantleWorldApi::exportSchematicBytes)) return {};
        size_t need = api_->exportSchematicBytes(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ,
                                                 format.c_str(), nullptr, 0);
        if (need == 0) return {};
        std::vector<uint8_t> out(need);
        size_t got = api_->exportSchematicBytes(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ,
                                                format.c_str(), out.data(), out.size());
        if (got < out.size()) out.resize(got);
        return out;
    }

    bool setFakePlayerSkin(const std::string& playerName, int64_t fakeEntityId,
                           const std::string& skinId, const std::string& skinDataBase64,
                           const std::string& geometryName = "", const std::string& geometryJson = "") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setFakePlayerSkin), &MantleWorldApi::setFakePlayerSkin)) return false;
        return api_->setFakePlayerSkin(playerName.c_str(), fakeEntityId, skinId.c_str(), skinDataBase64.c_str(),
                                       geometryName.empty() ? nullptr : geometryName.c_str(),
                                       geometryJson.empty() ? nullptr : geometryJson.c_str());
    }

    bool setFakeEntityFlags(const std::string& playerName, int64_t fakeEntityId, uint32_t flagsMask) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setFakeEntityFlags), &MantleWorldApi::setFakeEntityFlags)) return false;
        return api_->setFakeEntityFlags(playerName.c_str(), fakeEntityId, flagsMask);
    }

    bool setFakeEntityPassenger(const std::string& playerName, int64_t vehicleFakeId, int64_t passengerFakeId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setFakeEntityPassenger), &MantleWorldApi::setFakeEntityPassenger)) return false;
        return api_->setFakeEntityPassenger(playerName.c_str(), vehicleFakeId, passengerFakeId);
    }

    std::vector<int64_t> getFakeEntityIds(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getFakeEntityIds), &MantleWorldApi::getFakeEntityIds)) return {};
        size_t need = api_->getFakeEntityIds(playerName.c_str(), nullptr, 0);
        if (need == 0) return {};
        std::vector<int64_t> out(need);
        size_t got = api_->getFakeEntityIds(playerName.c_str(), out.data(), out.size());
        if (got < out.size()) out.resize(got);
        return out;
    }

    size_t clearFakeEntities(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, clearFakeEntities), &MantleWorldApi::clearFakeEntities)) return 0;
        return api_->clearFakeEntities(playerName.c_str());
    }

    size_t clearPluginFakeEntities(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, clearPluginFakeEntities), &MantleWorldApi::clearPluginFakeEntities)) return 0;
        return api_->clearPluginFakeEntities(pluginName.c_str());
    }

    bool playSoundAtExcept(const std::string& dimension, const std::string& soundId,
                           double x, double y, double z, float volume, float pitch,
                           const std::vector<std::string>& excludedPlayers) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, playSoundAtExcept), &MantleWorldApi::playSoundAtExcept)) return false;
        auto ptrs = detail::toCStringPtrs(excludedPlayers);
        return api_->playSoundAtExcept(dimension.c_str(), soundId.c_str(), x, y, z, volume, pitch,
                                       ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    bool setContainerItems(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                           const std::vector<MantleItemStack>& items) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setContainerItems), &MantleWorldApi::setContainerItems)) return false;
        return api_->setContainerItems(dimension.c_str(), x, y, z,
                                       items.empty() ? nullptr : items.data(), items.size());
    }

    bool spawnParticleExcept(const std::string& dimension, const std::string& particleId,
                             double x, double y, double z, const std::string& molangJson,
                             const std::vector<std::string>& excludedPlayers) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, spawnParticleExcept), &MantleWorldApi::spawnParticleExcept)) return false;
        auto ptrs = detail::toCStringPtrs(excludedPlayers);
        return api_->spawnParticleExcept(dimension.c_str(), particleId.c_str(), x, y, z,
                                         molangJson.empty() ? nullptr : molangJson.c_str(),
                                         ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    std::optional<MantleFakeEntityInfo> getFakeEntityInfo(int64_t fakeEntityId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getFakeEntityInfo), &MantleWorldApi::getFakeEntityInfo)) return std::nullopt;
        MantleFakeEntityInfo info{};
        info.structSize = sizeof(MantleFakeEntityInfo);
        if (!api_->getFakeEntityInfo(fakeEntityId, &info)) return std::nullopt;
        return info;
    }

    bool setFakeEntityNameTag(const std::string& playerName, int64_t fakeEntityId, const std::string& nameTag) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setFakeEntityNameTag), &MantleWorldApi::setFakeEntityNameTag)) return false;
        return api_->setFakeEntityNameTag(playerName.empty() ? nullptr : playerName.c_str(), fakeEntityId, nameTag.c_str());
    }

    bool setFakePlayerCape(const std::string& playerName, int64_t fakeEntityId,
                           const std::string& capeId, const std::string& capeDataBase64) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setFakePlayerCape), &MantleWorldApi::setFakePlayerCape)) return false;
        return api_->setFakePlayerCape(playerName.c_str(), fakeEntityId, capeId.c_str(), capeDataBase64.c_str());
    }

    bool setFakeEntityVelocity(const std::string& playerName, int64_t fakeEntityId,
                               float vx, float vy, float vz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setFakeEntityVelocity), &MantleWorldApi::setFakeEntityVelocity)) return false;
        return api_->setFakeEntityVelocity(playerName.empty() ? nullptr : playerName.c_str(), fakeEntityId, vx, vy, vz);
    }

    bool playFakeEntityHurt(const std::string& playerName, int64_t fakeEntityId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, playFakeEntityHurt), &MantleWorldApi::playFakeEntityHurt)) return false;
        return api_->playFakeEntityHurt(playerName.empty() ? nullptr : playerName.c_str(), fakeEntityId);
    }

    bool showFakeEntityTo(int64_t fakeEntityId, const std::string& viewerPlayer) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, showFakeEntityTo), &MantleWorldApi::showFakeEntityTo)) return false;
        return api_->showFakeEntityTo(fakeEntityId, viewerPlayer.c_str());
    }

    bool hideFakeEntityFrom(int64_t fakeEntityId, const std::string& viewerPlayer) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, hideFakeEntityFrom), &MantleWorldApi::hideFakeEntityFrom)) return false;
        return api_->hideFakeEntityFrom(fakeEntityId, viewerPlayer.c_str());
    }

    bool updateFakeItemEntity(const std::string& playerName, int64_t fakeEntityId, const MantleItemStack& item) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, updateFakeItemEntity), &MantleWorldApi::updateFakeItemEntity)) return false;
        return api_->updateFakeItemEntity(playerName.empty() ? nullptr : playerName.c_str(), fakeEntityId, &item);
    }

    const MantleWorldApi* raw() const { return api_; }

    const MantleWorldApi* operator->() const { return api_; }

    explicit operator bool() const { return api_ != nullptr; }
