    explicit WorldManager(const MantleWorldApi* api = nullptr) : api_(api) {}

    bool isNativeBlockAccessAvailable() const {
        return api_ && api_->isNativeBlockAccessAvailable && api_->isNativeBlockAccessAvailable();
    }

    std::optional<std::string> getBlock(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || !api_->getBlockSync) return std::nullopt;
        std::string out = detail::readCStringFixed(128, [this, &dimension, x, y, z](char* buf, size_t cap) -> size_t {
            return api_->getBlockSync(dimension.c_str(), x, y, z, buf, cap) ? std::strlen(buf) : 0;
        });
        if (out.empty()) return std::nullopt;
        return out;
    }

    bool setBlock(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& blockId) const {
        return api_ && api_->setBlockSync && api_->setBlockSync(dimension.c_str(), x, y, z, blockId.c_str());
    }

    int32_t fillBlocks(const std::string& dimension,
                       int32_t minX, int32_t minY, int32_t minZ,
                       int32_t maxX, int32_t maxY, int32_t maxZ,
                       const std::string& blockId) const {
        return (api_ && api_->fillBlocksSync)
            ? api_->fillBlocksSync(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, blockId.c_str())
            : 0;
    }

    bool queryBlockAsync(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                         std::function<void(const std::string& dim, int32_t bx, int32_t by, int32_t bz, const std::string& blockId)> cb) const {
        if (!api_ || !api_->queryBlockAsync || !cb) return false;
        auto* heapFn = new detail::BlockQueryCallbackFn(std::move(cb));
        if (!api_->queryBlockAsync(dimension.c_str(), x, y, z, &detail::blockQueryTrampoline, heapFn,
                                   &detail::destroyHeapCallback<detail::BlockQueryCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    std::optional<BlockStateResult> getBlockState(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBlockStateSync), &MantleWorldApi::getBlockStateSync)) {
            return std::nullopt;
        }
        std::string idBuf(128, '\0');
        std::string stBuf(1024, '\0');
        if (!api_->getBlockStateSync(dimension.c_str(), x, y, z, idBuf.data(), idBuf.size(), stBuf.data(), stBuf.size())) {
            return std::nullopt;
        }
        idBuf.resize(std::strlen(idBuf.c_str()));
        stBuf.resize(std::strlen(stBuf.c_str()));
        return BlockStateResult{std::move(idBuf), std::move(stBuf)};
    }

    bool setBlockState(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                       const std::string& blockId, const std::string& statesJson = "") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setBlockStateSync), &MantleWorldApi::setBlockStateSync)) return false;
        return api_->setBlockStateSync(dimension.c_str(), x, y, z, blockId.c_str(),
                                       statesJson.empty() ? nullptr : statesJson.c_str());
    }

    int32_t setBlocksBatch(const std::string& dimension, const std::vector<MantleBlockPlacement>& placements) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setBlocksBatchSync), &MantleWorldApi::setBlocksBatchSync) ||
            placements.empty()) return 0;
        return api_->setBlocksBatchSync(dimension.c_str(), placements.data(), placements.size());
    }

    int32_t replaceBlocksInBox(const std::string& dimension,
                               int32_t minX, int32_t minY, int32_t minZ,
                               int32_t maxX, int32_t maxY, int32_t maxZ,
                               const std::string& fromBlockId, const std::string& toBlockId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, replaceBlocksInBoxSync), &MantleWorldApi::replaceBlocksInBoxSync)) return 0;
        return api_->replaceBlocksInBoxSync(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ,
                                            fromBlockId.c_str(), toBlockId.c_str());
    }

    int32_t countBlocksInBox(const std::string& dimension,
                             int32_t minX, int32_t minY, int32_t minZ,
                             int32_t maxX, int32_t maxY, int32_t maxZ,
                             const std::string& blockId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, countBlocksInBoxSync), &MantleWorldApi::countBlocksInBoxSync)) return 0;
        return api_->countBlocksInBoxSync(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, blockId.c_str());
    }

    std::optional<int32_t> getHighestBlockY(const std::string& dimension, int32_t x, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getHighestBlockY), &MantleWorldApi::getHighestBlockY)) return std::nullopt;
        int32_t y = 0;
        if (!api_->getHighestBlockY(dimension.c_str(), x, z, &y)) return std::nullopt;
        return y;
    }

    bool isNativeChunkQueryAvailable() const {
        return api_ && api_->isNativeChunkQueryAvailable && api_->isNativeChunkQueryAvailable();
    }

    bool isChunkLoaded(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        return api_ && api_->isChunkLoaded && api_->isChunkLoaded(dimension.c_str(), chunkX, chunkZ);
    }

    bool areChunksLoaded(const std::string& dimension,
                         int32_t minChunkX, int32_t minChunkZ,
                         int32_t maxChunkX, int32_t maxChunkZ) const {
        return api_ && api_->areChunksLoaded &&
               api_->areChunksLoaded(dimension.c_str(), minChunkX, minChunkZ, maxChunkX, maxChunkZ);
    }

    bool isLocationLoaded(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isLocationLoaded), &MantleWorldApi::isLocationLoaded)) return false;
        return api_->isLocationLoaded(dimension.c_str(), x, y, z);
    }

    ScopedChunkSnapshot getChunkSnapshot(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getChunkSnapshot), &MantleWorldApi::getChunkSnapshot)) return ScopedChunkSnapshot();
        return ScopedChunkSnapshot(api_, api_->getChunkSnapshot(dimension.c_str(), chunkX, chunkZ));
    }

    bool addPluginChunkTicket(const std::string& pluginName, const std::string& dimension,
                              int32_t cx, int32_t cz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, addPluginChunkTicket), &MantleWorldApi::addPluginChunkTicket)) return false;
        return api_->addPluginChunkTicket(pluginName.c_str(), dimension.c_str(), cx, cz);
    }

    bool removePluginChunkTicket(const std::string& pluginName, const std::string& dimension,
                                 int32_t cx, int32_t cz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, removePluginChunkTicket), &MantleWorldApi::removePluginChunkTicket)) return false;
        return api_->removePluginChunkTicket(pluginName.c_str(), dimension.c_str(), cx, cz);
    }

    std::vector<std::string> getDimensions() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getDimensionList), &MantleWorldApi::getDimensionList)) return out;
        api_->getDimensionList(&detail::collectStringVisitor, &out);
        return out;
    }

    std::string getWorldFolderName() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getWorldFolderName), &MantleWorldApi::getWorldFolderName)) {
            return {};
        }
        return detail::readCStringTwoCall([this](char* buf, size_t cap) {
            return api_->getWorldFolderName(buf, cap);
        });
    }

    int64_t getWorldSeed() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getWorldSeed), &MantleWorldApi::getWorldSeed)) return 0;
        return api_->getWorldSeed();
    }

    bool isSlimeChunk(int32_t chunkX, int32_t chunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isSlimeChunk), &MantleWorldApi::isSlimeChunk)) return false;
        return api_->isSlimeChunk(chunkX, chunkZ);
    }

    std::optional<MantleSlotItem> getContainerItem(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                                                   int32_t slot) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getContainerItem), &MantleWorldApi::getContainerItem)) return std::nullopt;
        MantleSlotItem item{};
        item.structSize = sizeof(MantleSlotItem);
        if (!api_->getContainerItem(dimension.c_str(), x, y, z, slot, &item)) return std::nullopt;
        return item;
    }

    bool setContainerItem(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                          int32_t slot, const MantleItemStack* item) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setContainerItem), &MantleWorldApi::setContainerItem)) return false;
        return api_->setContainerItem(dimension.c_str(), x, y, z, slot, item);
    }

    bool setContainerItem(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                          int32_t slot, const ItemStackBuilder& builder) const {
        return builder.withRaw([this, &dimension, x, y, z, slot](const MantleItemStack& st) {
            return setContainerItem(dimension, x, y, z, slot, &st);
        });
    }

    std::vector<MantleSlotItem> getContainerItems(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                                                  size_t maxCount = 54) const {
        std::vector<MantleSlotItem> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getContainerItems), &MantleWorldApi::getContainerItems) ||
            maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getContainerItems(dimension.c_str(), x, y, z, out.data(), out.size());
        out.resize(n);
        return out;
    }

    std::optional<std::string> getSignText(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                                           bool backSide = false) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getSignText), &MantleWorldApi::getSignText)) {
            return std::nullopt;
        }
        std::string out = detail::readCStringFixed(512, [this, &dimension, x, y, z, backSide](char* buf, size_t cap) -> size_t {
            return api_->getSignText(dimension.c_str(), x, y, z, backSide, buf, cap) ? std::strlen(buf) : 0;
        });
        if (out.empty()) return std::nullopt;
        return out;
    }

    bool setSignText(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                     const std::string& text, bool backSide = false) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setSignText), &MantleWorldApi::setSignText)) return false;
        return api_->setSignText(dimension.c_str(), x, y, z, backSide, text.c_str());
    }

    std::optional<WorldTimeInfo> getTime() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getTime), &MantleWorldApi::getTime)) return std::nullopt;
        WorldTimeInfo info{};
        if (!api_->getTime(&info.absTick, &info.dayTick)) return std::nullopt;
        return info;
    }

    bool setTime(int32_t timeTicks) const {
        return api_ && api_->setTime && api_->setTime(timeTicks);
    }

    std::optional<std::string> getWeather(const std::string& dimension = "overworld") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getWeather), &MantleWorldApi::getWeather)) {
            return std::nullopt;
        }
        std::string out = detail::readCStringFixed(64, [this, &dimension](char* buf, size_t cap) -> size_t {
            return api_->getWeather(dimension.c_str(), buf, cap) ? std::strlen(buf) : 0;
        });
        if (out.empty()) return std::nullopt;
        return out;
    }

    bool setWeather(const std::string& weather, int32_t durationSec = 0) const {
        return api_ && api_->setWeather && api_->setWeather(weather.c_str(), durationSec);
    }

    std::optional<bool> getGameRuleBool(const std::string& ruleName) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getGameRuleBool), &MantleWorldApi::getGameRuleBool)) return std::nullopt;
        bool val = false;
        if (!api_->getGameRuleBool(ruleName.c_str(), &val)) return std::nullopt;
        return val;
    }

    std::optional<int32_t> getGameRuleInt(const std::string& ruleName) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getGameRuleInt), &MantleWorldApi::getGameRuleInt)) return std::nullopt;
        int32_t val = 0;
        if (!api_->getGameRuleInt(ruleName.c_str(), &val)) return std::nullopt;
        return val;
    }

    bool setGameRuleBool(const std::string& ruleName, bool value) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setGameRuleBool), &MantleWorldApi::setGameRuleBool)) return false;
        return api_->setGameRuleBool(ruleName.c_str(), value);
    }

    bool setGameRuleInt(const std::string& ruleName, int32_t value) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setGameRuleInt), &MantleWorldApi::setGameRuleInt)) return false;
        return api_->setGameRuleInt(ruleName.c_str(), value);
    }

    std::optional<std::string> getBiomeAt(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getBiomeAt), &MantleWorldApi::getBiomeAt)) {
            return std::nullopt;
        }
        std::string out = detail::readCStringFixed(128, [this, &dimension, x, y, z](char* buf, size_t cap) -> size_t {
            return api_->getBiomeAt(dimension.c_str(), x, y, z, buf, cap) ? std::strlen(buf) : 0;
        });
        if (out.empty()) return std::nullopt;
        return out;
    }

    std::optional<LightLevelInfo> getLightLevel(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getLightLevel), &MantleWorldApi::getLightLevel)) return std::nullopt;
        LightLevelInfo info{};
        if (!api_->getLightLevel(dimension.c_str(), x, y, z, &info.skyLight, &info.blockLight)) return std::nullopt;
        return info;
    }

    std::optional<MantleWorldBorder> getWorldBorder(const std::string& dimension = "overworld") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getWorldBorder), &MantleWorldApi::getWorldBorder)) return std::nullopt;
        MantleWorldBorder b{};
        if (!api_->getWorldBorder(dimension.c_str(), &b)) return std::nullopt;
        return b;
    }

    bool setWorldBorder(const std::string& dimension, const MantleWorldBorder& border) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setWorldBorder), &MantleWorldApi::setWorldBorder)) return false;
        return api_->setWorldBorder(dimension.c_str(), &border);
    }

    std::optional<Vec3d> getSpawnLocation(const std::string& dimension = "overworld") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getSpawnLocation), &MantleWorldApi::getSpawnLocation)) return std::nullopt;
        Vec3d pos{};
        if (!api_->getSpawnLocation(dimension.c_str(), &pos.x, &pos.y, &pos.z)) return std::nullopt;
        return pos;
    }

    bool setSpawnLocation(const std::string& dimension, double x, double y, double z) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setSpawnLocation), &MantleWorldApi::setSpawnLocation)) return false;
        return api_->setSpawnLocation(dimension.c_str(), x, y, z);
    }

    std::optional<Vec3d> findNearestSafeLocation(const std::string& dimension, double x, double y, double z,
                                                 int32_t maxRadius = 16) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, findNearestSafeLocation), &MantleWorldApi::findNearestSafeLocation)) return std::nullopt;
        Vec3d pos{};
        if (!api_->findNearestSafeLocation(dimension.c_str(), x, y, z, maxRadius, &pos.x, &pos.y, &pos.z)) {
            return std::nullopt;
        }
        return pos;
    }

    std::optional<MantleBlockRaycastHit> raycastBlock(const std::string& dimension,
                                                      double ox, double oy, double oz,
                                                      double dx, double dy, double dz,
                                                      double maxDistance, bool includeFluids = false,
                                                      bool ignorePassable = false) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, raycastBlock), &MantleWorldApi::raycastBlock)) return std::nullopt;
        MantleBlockRaycastHit hit{};
        if (!api_->raycastBlock(dimension.c_str(), ox, oy, oz, dx, dy, dz, maxDistance, includeFluids, ignorePassable, &hit) || !hit.hit) {
            return std::nullopt;
        }
        return hit;
    }

    std::optional<MantleEntityRaycastHit> raycastEntity(const std::string& dimension,
                                                        double ox, double oy, double oz,
                                                        double dx, double dy, double dz,
                                                        double maxDistance, int64_t ignoreEntityId = 0) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, raycastEntity), &MantleWorldApi::raycastEntity)) return std::nullopt;
        MantleEntityRaycastHit hit{};
        if (!api_->raycastEntity(dimension.c_str(), ox, oy, oz, dx, dy, dz, maxDistance, ignoreEntityId, &hit) || !hit.hit) {
            return std::nullopt;
        }
        return hit;
    }

    int64_t dropItemNaturally(const std::string& dimension, double x, double y, double z, const MantleItemStack& item) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, dropItemNaturally), &MantleWorldApi::dropItemNaturally)) return 0;
        return api_->dropItemNaturally(dimension.c_str(), x, y, z, &item);
    }

    int64_t dropItemNaturally(const std::string& dimension, double x, double y, double z, const ItemStackBuilder& builder) const {
        return builder.withRaw([this, &dimension, x, y, z](const MantleItemStack& st) {
            return dropItemNaturally(dimension, x, y, z, st);
        });
    }

    bool createExplosion(const std::string& dimension, double x, double y, double z,
                         float radius, bool causesFire = false, bool breaksBlocks = true) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, createExplosion), &MantleWorldApi::createExplosion)) return false;
        return api_->createExplosion(dimension.c_str(), x, y, z, radius, causesFire, breaksBlocks);
    }

    bool playSoundAt(const std::string& dimension, const std::string& soundId,
                     double x, double y, double z, float volume = 1.0f, float pitch = 1.0f) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, playSoundAt), &MantleWorldApi::playSoundAt)) return false;
        return api_->playSoundAt(dimension.c_str(), soundId.c_str(), x, y, z, volume, pitch);
    }

    bool spawnParticle(const std::string& dimension, const std::string& particleId,
                       double x, double y, double z,
                       const std::string& molangVarsJson = {}) const {
        return api_ && api_->spawnParticle &&
               api_->spawnParticle(dimension.c_str(), particleId.c_str(), x, y, z,
                                   molangVarsJson.empty() ? nullptr : molangVarsJson.c_str());
    }

    bool strikeLightning(const std::string& dimension, double x, double y, double z, bool effectOnly = false) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, strikeLightning), &MantleWorldApi::strikeLightning)) return false;
        return api_->strikeLightning(dimension.c_str(), x, y, z, effectOnly);
    }

    bool saveAll(bool flush = true) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, saveAll), &MantleWorldApi::saveAll)) return false;
        return api_->saveAll(flush);
    }

    bool setPvpEnabled(const std::string& dimension, bool enabled) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setPvpEnabled), &MantleWorldApi::setPvpEnabled)) return false;
        return api_->setPvpEnabled(dimension.c_str(), enabled);
    }

    bool isPvpEnabled(const std::string& dimension = "overworld") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isPvpEnabled), &MantleWorldApi::isPvpEnabled)) return true;
        return api_->isPvpEnabled(dimension.c_str());
    }

    std::vector<MantlePlayerState> getPlayersInDimension(const std::string& dimension, size_t maxCount = 256) const {
        std::vector<MantlePlayerState> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getPlayersInDimension), &MantleWorldApi::getPlayersInDimension) ||
            maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getPlayersInDimension(dimension.c_str(), out.data(), out.size());
        out.resize(n);
        return out;
    }

    std::vector<MantlePlayerState> getNearbyPlayers(const std::string& dimension, double x, double y, double z,
                                                    double radius, size_t maxCount = 64) const {
        std::vector<MantlePlayerState> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getNearbyPlayers), &MantleWorldApi::getNearbyPlayers) ||
            maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getNearbyPlayers(dimension.c_str(), x, y, z, radius, out.data(), out.size());
        out.resize(n);
        return out;
    }

    std::optional<MantlePlayerState> getNearestPlayer(const std::string& dimension, double x, double y, double z,
                                                      double maxRadius = 128.0) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getNearestPlayer), &MantleWorldApi::getNearestPlayer)) return std::nullopt;
        MantlePlayerState st{};
        if (!api_->getNearestPlayer(dimension.c_str(), x, y, z, maxRadius, &st)) return std::nullopt;
        return st;
    }

    std::vector<MantleEntitySnapshot> getEntitiesInAABB(const std::string& dimension,
                                                        double minX, double minY, double minZ,
                                                        double maxX, double maxY, double maxZ,
                                                        size_t maxCount = 256) const {
        std::vector<MantleEntitySnapshot> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getEntitiesInAABB), &MantleWorldApi::getEntitiesInAABB) ||
            maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getEntitiesInAABB(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, out.data(), out.size());
        out.resize(n);
        return out;
    }

    std::vector<MantleEntitySnapshot> getEntitiesByType(const std::string& dimension, const std::string& typeId,
                                                        size_t maxCount = 256) const {
        std::vector<MantleEntitySnapshot> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getEntitiesByType), &MantleWorldApi::getEntitiesByType) ||
            maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getEntitiesByType(dimension.c_str(), typeId.c_str(), out.data(), out.size());
        out.resize(n);
        return out;
    }

    bool sendFakeBlock(const std::string& playerName, int32_t x, int32_t y, int32_t z,
                       const std::string& blockId, const std::string& statesJson = "") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, sendFakeBlock), &MantleWorldApi::sendFakeBlock)) return false;
        return api_->sendFakeBlock(playerName.c_str(), x, y, z, blockId.c_str(),
                                   statesJson.empty() ? nullptr : statesJson.c_str());
    }

    bool clearFakeBlocks(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, clearFakeBlocks), &MantleWorldApi::clearFakeBlocks)) return false;
        return api_->clearFakeBlocks(playerName.c_str());
    }

    int64_t spawnFakeEntity(const std::string& playerName, const std::string& entityTypeId,
                            double x, double y, double z, float yaw = 0.0f, float pitch = 0.0f,
                            const std::string& nameTag = "") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, spawnFakeEntity), &MantleWorldApi::spawnFakeEntity)) return 0;
        return api_->spawnFakeEntity(playerName.c_str(), entityTypeId.c_str(), x, y, z, yaw, pitch,
                                     nameTag.empty() ? nullptr : nameTag.c_str());
    }

    bool updateFakeEntity(const std::string& playerName, int64_t fakeEntityId,
                          double x, double y, double z, float yaw = 0.0f, float pitch = 0.0f,
                          const std::string& nameTag = "") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, updateFakeEntity), &MantleWorldApi::updateFakeEntity)) return false;
        return api_->updateFakeEntity(playerName.c_str(), fakeEntityId, x, y, z, yaw, pitch,
                                      nameTag.empty() ? nullptr : nameTag.c_str());
    }

    bool removeFakeEntity(const std::string& playerName, int64_t fakeEntityId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, removeFakeEntity), &MantleWorldApi::removeFakeEntity)) return false;
        return api_->removeFakeEntity(playerName.c_str(), fakeEntityId);
    }

    bool registerCustomDimension(const std::string& dimensionId, int32_t numericId = -1) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, registerCustomDimension), &MantleWorldApi::registerCustomDimension)) return false;
        return api_->registerCustomDimension(dimensionId.c_str(), numericId);
    }

    bool unregisterCustomDimension(const std::string& dimensionId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, unregisterCustomDimension), &MantleWorldApi::unregisterCustomDimension)) return false;
        return api_->unregisterCustomDimension(dimensionId.c_str());
    }

    int32_t getDimensionNumericId(const std::string& dimensionId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getDimensionNumericId), &MantleWorldApi::getDimensionNumericId)) return -1;
        return api_->getDimensionNumericId(dimensionId.c_str());
    }

    bool isFakeSeedAvailable() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isFakeSeedAvailable), &MantleWorldApi::isFakeSeedAvailable)) return false;
        return api_->isFakeSeedAvailable();
    }

    bool setFakeSeed(bool enabled, int64_t fakeSeed) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, setFakeSeed), &MantleWorldApi::setFakeSeed)) return false;
        return api_->setFakeSeed(enabled, fakeSeed);
    }

    bool getFakeSeed(bool* outEnabled, int64_t* outFakeSeed) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, getFakeSeed), &MantleWorldApi::getFakeSeed)) return false;
        return api_->getFakeSeed(outEnabled, outFakeSeed);
    }

    bool isAntiXrayAvailable() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldApi, isAntiXrayAvailable), &MantleWorldApi::isAntiXrayAvailable)) return false;
        return api_->isAntiXrayAvailable();
    }
