#pragma once

#include "Core.hpp"

namespace mantle::sdk {

 // namespace detail

// RAII Guard untuk thread-safe MantleChunkSnapshot
class ScopedChunkSnapshot {
public:
    ScopedChunkSnapshot() = default;
    ScopedChunkSnapshot(const MantleWorldApi* api, const MantleChunkSnapshot* snapshot)
        : api_(api), snapshot_(snapshot) {}
    ~ScopedChunkSnapshot() { reset(); }

    ScopedChunkSnapshot(const ScopedChunkSnapshot&) = delete;
    ScopedChunkSnapshot& operator=(const ScopedChunkSnapshot&) = delete;

    ScopedChunkSnapshot(ScopedChunkSnapshot&& other) noexcept
        : api_(other.api_), snapshot_(other.snapshot_) {
        other.api_ = nullptr;
        other.snapshot_ = nullptr;
    }

    ScopedChunkSnapshot& operator=(ScopedChunkSnapshot&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            snapshot_ = other.snapshot_;
            other.api_ = nullptr;
            other.snapshot_ = nullptr;
        }
        return *this;
    }

    void reset() {
        if (snapshot_ &&
            detail::hasFn(api_, offsetof(MantleWorldApi, freeChunkSnapshot), &MantleWorldApi::freeChunkSnapshot)) {
            api_->freeChunkSnapshot(snapshot_);
        }
        api_ = nullptr;
        snapshot_ = nullptr;
    }

    const MantleChunkSnapshot* get() const { return snapshot_; }
    const MantleChunkSnapshot* operator->() const { return snapshot_; }
    explicit operator bool() const { return snapshot_ != nullptr; }

private:
    const MantleWorldApi* api_ = nullptr;
    const MantleChunkSnapshot* snapshot_ = nullptr;
};

// ============================================================================
// 10 Modular Domain Wrappers (World, Entity, Ui, Scoreboard, Messenger,
// Diagnostics, Packet, Recipe, Http, Database)
// ============================================================================

class WorldManager {
public:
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
    const MantleWorldApi* raw() const { return api_; }
    const MantleWorldApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleWorldApi* api_ = nullptr;
};

} // namespace mantle::sdk
