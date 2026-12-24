#pragma once

#include "Core.hpp"

#include <optional>
#include <string>
#include <vector>

namespace mantle::sdk {

// ============================================================================
// Domain #25: WorldGenManager & RAII Handles (MantleWorldGenApi)
// ============================================================================

class ScopedWorldGenerator {
public:
    ScopedWorldGenerator() = default;
    ScopedWorldGenerator(const MantleWorldGenApi* api, uint64_t id) : api_(api), id_(id) {}
    ~ScopedWorldGenerator() { reset(); }

    ScopedWorldGenerator(const ScopedWorldGenerator&) = delete;
    ScopedWorldGenerator& operator=(const ScopedWorldGenerator&) = delete;

    ScopedWorldGenerator(ScopedWorldGenerator&& other) noexcept
        : api_(other.api_), id_(other.id_) {
        other.api_ = nullptr;
        other.id_ = 0;
    }
    ScopedWorldGenerator& operator=(ScopedWorldGenerator&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            id_ = other.id_;
            other.api_ = nullptr;
            other.id_ = 0;
        }
        return *this;
    }

    void reset() {
        if (id_ != 0 &&
            detail::hasFn(api_, offsetof(MantleWorldGenApi, unregisterGenerator), &MantleWorldGenApi::unregisterGenerator)) {
            api_->unregisterGenerator(id_);
        }
        id_ = 0;
        api_ = nullptr;
    }

    uint64_t id() const { return id_; }
    explicit operator bool() const { return id_ != 0; }

private:
    const MantleWorldGenApi* api_ = nullptr;
    uint64_t id_ = 0;
};

class ScopedStructureTemplate {
public:
    ScopedStructureTemplate() = default;
    ScopedStructureTemplate(const MantleWorldGenApi* api, uint64_t id) : api_(api), id_(id) {}
    ~ScopedStructureTemplate() { reset(); }

    ScopedStructureTemplate(const ScopedStructureTemplate&) = delete;
    ScopedStructureTemplate& operator=(const ScopedStructureTemplate&) = delete;

    ScopedStructureTemplate(ScopedStructureTemplate&& other) noexcept
        : api_(other.api_), id_(other.id_) {
        other.api_ = nullptr;
        other.id_ = 0;
    }
    ScopedStructureTemplate& operator=(ScopedStructureTemplate&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            id_ = other.id_;
            other.api_ = nullptr;
            other.id_ = 0;
        }
        return *this;
    }

    void reset() {
        if (id_ != 0 &&
            detail::hasFn(api_, offsetof(MantleWorldGenApi, unregisterStructureTemplate), &MantleWorldGenApi::unregisterStructureTemplate)) {
            api_->unregisterStructureTemplate(id_);
        }
        id_ = 0;
        api_ = nullptr;
    }

    uint64_t id() const { return id_; }
    explicit operator bool() const { return id_ != 0; }

private:
    const MantleWorldGenApi* api_ = nullptr;
    uint64_t id_ = 0;
};

class WorldGenManager {
public:
    explicit WorldGenManager(const MantleWorldGenApi* api = nullptr) : api_(api) {}

    bool isNativeAvailable() const {
        return detail::hasFn(api_, offsetof(MantleWorldGenApi, isNativeWorldGenAvailable), &MantleWorldGenApi::isNativeWorldGenAvailable) &&
               api_->isNativeWorldGenAvailable();
    }

    std::optional<MantleWorldGenStats> stats() const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getStats), &MantleWorldGenApi::getStats)) {
            return std::nullopt;
        }
        MantleWorldGenStats st{};
        if (!api_->getStats(&st)) return std::nullopt;
        return st;
    }

    MantleBlockHandle resolveBlock(const std::string& blockId, const std::string& statesJson = "") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, resolveBlockHandle), &MantleWorldGenApi::resolveBlockHandle)) {
            return 0;
        }
        return api_->resolveBlockHandle(blockId.c_str(), statesJson.empty() ? nullptr : statesJson.c_str());
    }

    std::string blockId(MantleBlockHandle handle) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getBlockIdFromHandle), &MantleWorldGenApi::getBlockIdFromHandle)) {
            return {};
        }
        return detail::readCStringTwoCall([this, handle](char* buf, size_t cap) {
            return api_->getBlockIdFromHandle(handle, buf, cap);
        });
    }

    MantleBiomeHandle resolveBiome(const std::string& biomeId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, resolveBiomeHandle), &MantleWorldGenApi::resolveBiomeHandle)) {
            return 0xFFFFu;
        }
        return api_->resolveBiomeHandle(biomeId.c_str());
    }

    std::string biomeId(MantleBiomeHandle handle) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getBiomeIdFromHandle), &MantleWorldGenApi::getBiomeIdFromHandle)) {
            return {};
        }
        return detail::readCStringTwoCall([this, handle](char* buf, size_t cap) {
            return api_->getBiomeIdFromHandle(handle, buf, cap);
        });
    }

    MantleBuiltinBlocks builtinBlocks() const {
        MantleBuiltinBlocks out{};
        if (detail::hasFn(api_, offsetof(MantleWorldGenApi, getBuiltinBlocks), &MantleWorldGenApi::getBuiltinBlocks)) {
            api_->getBuiltinBlocks(&out);
        }
        return out;
    }

    ScopedWorldGenerator registerGenerator(const MantleWorldGenDescriptor& desc) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, registerGenerator), &MantleWorldGenApi::registerGenerator)) {
            return {};
        }
        MantleWorldGenDescriptor copy = desc;
        if (copy.structSize == 0) copy.structSize = sizeof(MantleWorldGenDescriptor);
        const uint64_t id = api_->registerGenerator(&copy);
        return id != 0 ? ScopedWorldGenerator(api_, id) : ScopedWorldGenerator{};
    }

    size_t registeredGeneratorCount(const std::string& dimension = "") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getRegisteredGeneratorCount), &MantleWorldGenApi::getRegisteredGeneratorCount)) {
            return 0;
        }
        return api_->getRegisteredGeneratorCount(dimension.empty() ? nullptr : dimension.c_str());
    }

    ScopedStructureTemplate loadStructureFile(const std::string& name, const std::string& path,
                                              MantleStructureFormat fmt = MANTLE_STRUCT_FMT_AUTO) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, loadStructureTemplateFromFile), &MantleWorldGenApi::loadStructureTemplateFromFile)) {
            return {};
        }
        const uint64_t id = api_->loadStructureTemplateFromFile(name.c_str(), path.c_str(), fmt);
        return id != 0 ? ScopedStructureTemplate(api_, id) : ScopedStructureTemplate{};
    }

    ScopedStructureTemplate loadStructureBytes(const std::string& name, const uint8_t* data, size_t len,
                                               MantleStructureFormat fmt = MANTLE_STRUCT_FMT_AUTO) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, loadStructureTemplateFromBytes), &MantleWorldGenApi::loadStructureTemplateFromBytes)) {
            return {};
        }
        const uint64_t id = api_->loadStructureTemplateFromBytes(name.c_str(), data, len, fmt);
        return id != 0 ? ScopedStructureTemplate(api_, id) : ScopedStructureTemplate{};
    }

    ScopedStructureTemplate createStructureTemplate(const std::string& name, int32_t sx, int32_t sy, int32_t sz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, createStructureTemplate), &MantleWorldGenApi::createStructureTemplate)) {
            return {};
        }
        const uint64_t id = api_->createStructureTemplate(name.c_str(), sx, sy, sz);
        return id != 0 ? ScopedStructureTemplate(api_, id) : ScopedStructureTemplate{};
    }

    bool setTemplateBlock(uint64_t templateId, int32_t x, int32_t y, int32_t z, MantleBlockHandle block) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, setStructureTemplateBlock), &MantleWorldGenApi::setStructureTemplateBlock)) {
            return false;
        }
        return api_->setStructureTemplateBlock(templateId, x, y, z, block);
    }

    bool setTemplateBlockEntity(uint64_t templateId, int32_t x, int32_t y, int32_t z, const std::string& nbtBase64) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, setStructureTemplateBlockEntity), &MantleWorldGenApi::setStructureTemplateBlockEntity)) {
            return false;
        }
        return api_->setStructureTemplateBlockEntity(templateId, x, y, z, nbtBase64.c_str());
    }

    bool structureTemplateSize(uint64_t templateId, int32_t& outX, int32_t& outY, int32_t& outZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getStructureTemplateSize), &MantleWorldGenApi::getStructureTemplateSize)) {
            return false;
        }
        return api_->getStructureTemplateSize(templateId, &outX, &outY, &outZ);
    }

    uint64_t planStructurePlacement(const std::string& dimension, const std::string& structureTypeId,
                                    uint64_t templateId, const MantleStructurePlaceOptions& opts) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, planStructurePlacement), &MantleWorldGenApi::planStructurePlacement)) {
            return 0;
        }
        MantleStructurePlaceOptions copy = opts;
        if (copy.structSize == 0) copy.structSize = sizeof(MantleStructurePlaceOptions);
        return api_->planStructurePlacement(dimension.c_str(), structureTypeId.c_str(), templateId, &copy);
    }

    bool cancelStructurePlacement(uint64_t placementId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, cancelStructurePlacement), &MantleWorldGenApi::cancelStructurePlacement)) {
            return false;
        }
        return api_->cancelStructurePlacement(placementId);
    }

    bool computeStructureGrid(int64_t worldSeed, uint32_t salt,
                              int32_t spacingChunks, int32_t separationChunks,
                              int32_t chunkX, int32_t chunkZ,
                              int32_t& outOriginCx, int32_t& outOriginCz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, computeStructureGrid), &MantleWorldGenApi::computeStructureGrid)) {
            return false;
        }
        return api_->computeStructureGrid(worldSeed, salt, spacingChunks, separationChunks,
                                          chunkX, chunkZ, &outOriginCx, &outOriginCz);
    }

    bool registerCustomStructureType(const std::string& id, const std::string& displayName = "") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, registerCustomStructureType), &MantleWorldGenApi::registerCustomStructureType)) {
            return false;
        }
        return api_->registerCustomStructureType(id.c_str(), displayName.empty() ? id.c_str() : displayName.c_str());
    }

    std::optional<MantleBlockPos> locateCustomStructure(const std::string& dimension, const std::string& typeId,
                                                        int32_t originX, int32_t originZ,
                                                        int32_t maxRadiusBlocks = 4096) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, locateCustomStructure), &MantleWorldGenApi::locateCustomStructure)) {
            return std::nullopt;
        }
        int32_t ox = 0, oy = 0, oz = 0;
        if (!api_->locateCustomStructure(dimension.c_str(), typeId.c_str(), originX, originZ, maxRadiusBlocks, &ox, &oy, &oz)) {
            return std::nullopt;
        }
        return MantleBlockPos{ox, oy, oz};
    }

    // --- v1.4: Block flags, tags & state variants ---
    uint32_t getBlockFlags(MantleBlockHandle handle) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getBlockFlags), &MantleWorldGenApi::getBlockFlags)) {
            return 0;
        }
        return api_->getBlockFlags(handle);
    }

    MantleBlockHandle withBlockState(MantleBlockHandle handle, const std::string& statesJson) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, withBlockState), &MantleWorldGenApi::withBlockState)) {
            return 0;
        }
        return api_->withBlockState(handle, statesJson.c_str());
    }

    MantleBlockHandle rotateBlockHandle(MantleBlockHandle handle, int32_t quarterTurns) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, rotateBlockHandle), &MantleWorldGenApi::rotateBlockHandle)) {
            return 0;
        }
        return api_->rotateBlockHandle(handle, quarterTurns);
    }

    uint64_t getBlockStateHash(MantleBlockHandle handle) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getBlockStateHash), &MantleWorldGenApi::getBlockStateHash)) {
            return 0;
        }
        return api_->getBlockStateHash(handle);
    }

    bool registerBlockTag(const std::string& tagId, const std::vector<MantleBlockHandle>& members) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, registerBlockTag), &MantleWorldGenApi::registerBlockTag)) {
            return false;
        }
        return api_->registerBlockTag(tagId.c_str(), members.data(), members.size());
    }

    bool blockHasTag(MantleBlockHandle handle, const std::string& tagId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, blockHasTag), &MantleWorldGenApi::blockHasTag)) {
            return false;
        }
        return api_->blockHasTag(handle, tagId.c_str());
    }

    std::vector<MantleBlockHandle> getTagMembers(const std::string& tagId) const {
        std::vector<MantleBlockHandle> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getTagMembers), &MantleWorldGenApi::getTagMembers)) {
            return out;
        }
        const size_t n = api_->getTagMembers(tagId.c_str(), nullptr, 0);
        out.resize(n);
        if (n > 0) {
            api_->getTagMembers(tagId.c_str(), out.data(), n);
        }
        return out;
    }

    // --- v1.4: Post-process loot / spawner / helpers (require an active post-process ctx) ---
    bool setChestLootWorld(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz,
                           const std::string& lootTableId) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, setChestLootWorld), &MantleWorldGenApi::setChestLootWorld)) {
            return false;
        }
        return api_->setChestLootWorld(ctx, wx, wy, wz, lootTableId.c_str());
    }

    bool setSpawnerWorld(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz,
                         const std::string& entityTypeId, int16_t maxNearbyEntities = 6,
                         int16_t requiredPlayerRange = 16, int16_t spawnRange = 4, int16_t delay = -1) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, setSpawnerWorld), &MantleWorldGenApi::setSpawnerWorld)) {
            return false;
        }
        return api_->setSpawnerWorld(ctx, wx, wy, wz, entityTypeId.c_str(), maxNearbyEntities,
                                     requiredPlayerRange, spawnRange, delay);
    }

    bool setRandomTickSpeedWorld(MantlePostProcessContext* ctx, int32_t value) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, setRandomTickSpeedWorld),
                           &MantleWorldGenApi::setRandomTickSpeedWorld)) {
            return false;
        }
        return api_->setRandomTickSpeedWorld(ctx, value);
    }

    bool fillBlocksWorld(MantlePostProcessContext* ctx, MantleBlockPos min, MantleBlockPos max,
                         MantleBlockHandle block) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, fillBlocksWorld), &MantleWorldGenApi::fillBlocksWorld)) {
            return false;
        }
        return api_->fillBlocksWorld(ctx, min.x, min.y, min.z, max.x, max.y, max.z, block);
    }

    int64_t getWorldSeed(const MantlePostProcessContext* ctx) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getWorldSeed), &MantleWorldGenApi::getWorldSeed)) {
            return 0;
        }
        return api_->getWorldSeed(ctx);
    }

    std::string getChunkBiomeName(const MantlePostProcessContext* ctx, int32_t wx, int32_t wz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getChunkBiomeName),
                           &MantleWorldGenApi::getChunkBiomeName)) {
            return {};
        }
        return detail::readCStringTwoCall([this, ctx, wx, wz](char* buf, size_t cap) {
            return api_->getChunkBiomeName(ctx, wx, wz, buf, cap);
        });
    }
    // MANTLE_STACKBUF_OK: bounded single-line name read backed by two-pass size query;
    // documented exception per CI guardrail (see AI_RULES.md section 7).

    int32_t getSurfaceHeightWorld(const MantlePostProcessContext* ctx, int32_t wx, int32_t wz) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getSurfaceHeightWorld),
                           &MantleWorldGenApi::getSurfaceHeightWorld)) {
            return 0;
        }
        return api_->getSurfaceHeightWorld(ctx, wx, wz);
    }

    bool isChunkGenerated(const MantlePostProcessContext* ctx, int32_t chunkX, int32_t chunkZ) const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, isChunkGenerated),
                           &MantleWorldGenApi::isChunkGenerated)) {
            return false;
        }
        return api_->isChunkGenerated(ctx, chunkX, chunkZ);
    }

    // --- v1.4: Structure query ---
    bool hasStructureInBox(const std::string& dimension, MantleBlockPos min, MantleBlockPos max,
                           const std::string& optionalTypeId = "") const {
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, hasStructureInBox), &MantleWorldGenApi::hasStructureInBox)) {
            return false;
        }
        return api_->hasStructureInBox(dimension.c_str(), min.x, min.y, min.z, max.x, max.y, max.z,
                                       optionalTypeId.empty() ? nullptr : optionalTypeId.c_str());
    }

    struct PlannedStructureBox {
        std::string typeId;
        int32_t minX = 0, minY = 0, minZ = 0;
        int32_t maxX = 0, maxY = 0, maxZ = 0;
    };

    std::vector<PlannedStructureBox> getPlannedStructuresInChunk(const std::string& dimension,
                                                                int32_t chunkX, int32_t chunkZ) const {
        std::vector<PlannedStructureBox> out;
        if (!detail::hasFn(api_, offsetof(MantleWorldGenApi, getPlannedStructuresInChunk),
                           &MantleWorldGenApi::getPlannedStructuresInChunk) ||
            !detail::hasFn(api_, offsetof(MantleWorldGenApi, getPlannedStructureTypeId),
                           &MantleWorldGenApi::getPlannedStructureTypeId)) {
            return out;
        }
        const size_t n = api_->getPlannedStructuresInChunk(dimension.c_str(), chunkX, chunkZ, nullptr, 0);
        if (n == 0) return out;
        std::vector<int32_t> boxes(n * 9, 0);
        api_->getPlannedStructuresInChunk(dimension.c_str(), chunkX, chunkZ, boxes.data(), n);
        out.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            PlannedStructureBox b;
            const int32_t* e = boxes.data() + i * 9;
            const size_t idLen = static_cast<size_t>(e[0]);
            b.typeId.resize(idLen + 1, '\0');
            api_->getPlannedStructureTypeId(i, b.typeId.data(), idLen + 1);
            b.typeId.resize(idLen);
            b.minX = e[1]; b.minY = e[2]; b.minZ = e[3];
            b.maxX = e[4]; b.maxY = e[5]; b.maxZ = e[6];
            out.push_back(std::move(b));
        }
        return out;
    }

    const MantleWorldGenApi* raw() const { return api_; }
    const MantleWorldGenApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleWorldGenApi* api_ = nullptr;
};

} // namespace mantle::sdk
