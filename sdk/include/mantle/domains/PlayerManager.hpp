#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class PlayerManager {
public:
    explicit PlayerManager(const MantlePlayerApi* api = nullptr) : api_(api) {}

    bool sendMessage(const std::string& playerName, const std::string& msg) const {
        return api_ && api_->sendMessage &&
               api_->sendMessage(playerName.empty() ? nullptr : playerName.c_str(), msg.c_str());
    }

    bool giveItem(const std::string& playerName, const ItemStackBuilder& builder) const {
        if (!api_ || !api_->giveItem) return false;
        return builder.withRaw([this, &playerName](const MantleItemStack& st) {
            return api_->giveItem(playerName.c_str(), &st);
        });
    }

    bool giveItem(const std::string& playerName, const MantleItemStack& item) const {
        return api_ && api_->giveItem && api_->giveItem(playerName.c_str(), &item);
    }

    size_t broadcastPermission(const std::string& message, const std::string& permission) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, broadcastPermission), &MantlePlayerApi::broadcastPermission)) return 0;
        return api_->broadcastPermission(message.c_str(), permission.c_str());
    }

    bool setNoDamageTicks(const std::string& playerName, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setNoDamageTicks), &MantlePlayerApi::setNoDamageTicks)) return false;
        return api_->setNoDamageTicks(playerName.c_str(), ticks);
    }

    int32_t getNoDamageTicks(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getNoDamageTicks), &MantlePlayerApi::getNoDamageTicks)) return 0;
        return api_->getNoDamageTicks(playerName.c_str());
    }

    bool setCollidable(const std::string& playerName, bool collidable) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPlayerCollidable), &MantlePlayerApi::setPlayerCollidable)) return false;
        return api_->setPlayerCollidable(playerName.c_str(), collidable);
    }

    bool isCollidable(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isPlayerCollidable), &MantlePlayerApi::isPlayerCollidable)) return true;
        return api_->isPlayerCollidable(playerName.c_str());
    }

    bool setInvulnerable(const std::string& playerName, bool invulnerable) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPlayerInvulnerable), &MantlePlayerApi::setPlayerInvulnerable)) return false;
        return api_->setPlayerInvulnerable(playerName.c_str(), invulnerable);
    }

    bool isInvulnerable(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isPlayerInvulnerable), &MantlePlayerApi::isPlayerInvulnerable)) return false;
        return api_->isPlayerInvulnerable(playerName.c_str());
    }

    std::string serializeItemToBase64(const MantleItemStack& item) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, serializeItemToBase64), &MantlePlayerApi::serializeItemToBase64)) {
            return {};
        }
        return detail::readCStringTwoCall([this, &item](char* buf, size_t cap) {
            return api_->serializeItemToBase64(&item, buf, cap);
        });
    }

    std::string serializeItemToBase64(const ItemStackBuilder& builder) const {
        return builder.withRaw([this](const MantleItemStack& st) {
            return serializeItemToBase64(st);
        });
    }

    std::optional<MantleSlotItem> deserializeItemFromBase64(const std::string& base64) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, deserializeItemFromBase64), &MantlePlayerApi::deserializeItemFromBase64)) {
            return std::nullopt;
        }
        MantleSlotItem item{};
        item.structSize = sizeof(MantleSlotItem);
        if (!api_->deserializeItemFromBase64(base64.c_str(), &item)) return std::nullopt;
        return item;
    }

    bool giveOrDropItem(const std::string& playerName, const MantleItemStack& item) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, giveOrDropItem), &MantlePlayerApi::giveOrDropItem)) {
            return giveItem(playerName, item);
        }
        return api_->giveOrDropItem(playerName.c_str(), &item);
    }

    bool giveOrDropItem(const std::string& playerName, const ItemStackBuilder& builder) const {
        return builder.withRaw([this, &playerName](const MantleItemStack& st) {
            return giveOrDropItem(playerName, st);
        });
    }

    int32_t takeItem(const std::string& playerName, const std::string& itemId,
                     int32_t count, const std::string& optionalCustomTag = "") const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, takeItem), &MantlePlayerApi::takeItem)) return 0;
        return api_->takeItem(playerName.c_str(), itemId.c_str(), count,
                              optionalCustomTag.empty() ? nullptr : optionalCustomTag.c_str());
    }

    bool getHunger(const std::string& playerName, int32_t& outFood, float& outSaturation) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getHunger), &MantlePlayerApi::getHunger)) return false;
        return api_->getHunger(playerName.c_str(), &outFood, &outSaturation);
    }

    bool getXp(const std::string& playerName, int32_t& outLevel, float& outProgress, int32_t& outTotal) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getXp), &MantlePlayerApi::getXp)) return false;
        return api_->getXp(playerName.c_str(), &outLevel, &outProgress, &outTotal);
    }

    bool setXp(const std::string& playerName, int32_t level, float progress = 0.0f) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setXp), &MantlePlayerApi::setXp)) return false;
        return api_->setXp(playerName.c_str(), level, progress);
    }

    bool removeEffect(const std::string& playerName, const std::string& effectId) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, removeEffect), &MantlePlayerApi::removeEffect)) return false;
        return api_->removeEffect(playerName.c_str(), effectId.c_str());
    }

    bool hasEffect(const std::string& playerName, const std::string& effectId) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, hasEffect), &MantlePlayerApi::hasEffect)) return false;
        return api_->hasEffect(playerName.c_str(), effectId.c_str());
    }

    int32_t selectedSlot(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getSelectedSlot), &MantlePlayerApi::getSelectedSlot)) return -1;
        return api_->getSelectedSlot(playerName.c_str());
    }

    bool setSelectedSlot(const std::string& playerName, int32_t slot) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setSelectedSlot), &MantlePlayerApi::setSelectedSlot)) return false;
        return api_->setSelectedSlot(playerName.c_str(), slot);
    }

    MantleInputMode clientInputMode(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getClientInputMode), &MantlePlayerApi::getClientInputMode)) return MANTLE_INPUT_MODE_UNKNOWN;
        return api_->getClientInputMode(playerName.c_str());
    }

    int32_t clientMemoryTier(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getClientMemoryTier), &MantlePlayerApi::getClientMemoryTier)) return -1;
        return api_->getClientMemoryTier(playerName.c_str());
    }

    bool addItem(const std::string& playerName, const MantleItemStack& item, int32_t* outOverflow = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, addItem), &MantlePlayerApi::addItem)) return false;
        return api_->addItem(playerName.c_str(), &item, outOverflow);
    }

    int32_t emptySlotCount(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getEmptySlotCount), &MantlePlayerApi::getEmptySlotCount)) return 0;
        return api_->getEmptySlotCount(playerName.c_str());
    }

    bool containsItem(const std::string& playerName, const std::string& itemId, int32_t minCount = 1) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, containsItem), &MantlePlayerApi::containsItem)) return false;
        return api_->containsItem(playerName.c_str(), itemId.c_str(), minCount);
    }

    bool closeContainer(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, closeContainer), &MantlePlayerApi::closeContainer)) return false;
        return api_->closeContainer(playerName.c_str());
    }

    bool sendMultiBlockChange(const std::string& viewer, const std::vector<MantleBlockPlacement>& placements) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendMultiBlockChange), &MantlePlayerApi::sendMultiBlockChange)) return false;
        return api_->sendMultiBlockChange(viewer.c_str(), placements.empty() ? nullptr : placements.data(), placements.size());
    }

    bool setCanPickupItems(const std::string& playerName, bool canPickup) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPlayerCanPickupItems), &MantlePlayerApi::setPlayerCanPickupItems)) return false;
        return api_->setPlayerCanPickupItems(playerName.c_str(), canPickup);
    }

    bool canPickupItems(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isPlayerCanPickupItems), &MantlePlayerApi::isPlayerCanPickupItems)) return true;
        return api_->isPlayerCanPickupItems(playerName.c_str());
    }

    bool broadcastActionBar(const std::string& message) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, broadcastActionBar), &MantlePlayerApi::broadcastActionBar)) return false;
        return api_->broadcastActionBar(message.c_str());
    }

    bool broadcastTitle(const std::string& title, const std::string& subtitle = "",
                        int fadeInTicks = 10, int stayTicks = 70, int fadeOutTicks = 20) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, broadcastTitle), &MantlePlayerApi::broadcastTitle)) return false;
        return api_->broadcastTitle(title.c_str(), subtitle.c_str(), fadeInTicks, stayTicks, fadeOutTicks);
    }

    bool broadcastSound(const std::string& soundId, float volume = 1.0f, float pitch = 1.0f) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, broadcastSound), &MantlePlayerApi::broadcastSound)) return false;
        return api_->broadcastSound(soundId.c_str(), volume, pitch);
    }

    std::vector<std::string> getBanList() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getBanList), &MantlePlayerApi::getBanList)) return out;
        api_->getBanList(collectStringVisitor, &out);
        return out;
    }

    std::vector<std::string> getWhitelist() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getWhitelist), &MantlePlayerApi::getWhitelist)) return out;
        api_->getWhitelist(collectStringVisitor, &out);
        return out;
    }

    std::vector<std::string> getOperators() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOperators), &MantlePlayerApi::getOperators)) return out;
        api_->getOperators(collectStringVisitor, &out);
        return out;
    }

    bool setDisplayName(const std::string& playerName, const std::string& displayName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setDisplayName), &MantlePlayerApi::setDisplayName)) return false;
        return api_->setDisplayName(playerName.c_str(), displayName.c_str());
    }

    std::string getDisplayName(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getDisplayName), &MantlePlayerApi::getDisplayName)) {
            return playerName;
        }
        return detail::readCStringTwoCall([this, &playerName](char* buf, size_t cap) {
            return api_->getDisplayName(playerName.c_str(), buf, cap);
        }, playerName);
    }

    bool getPlayerTime(const std::string& playerName, int32_t& outTimeTicks, bool& outRelative) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlayerTime), &MantlePlayerApi::getPlayerTime)) return false;
        return api_->getPlayerTime(playerName.c_str(), &outTimeTicks, &outRelative);
    }

    bool resetTitle(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, resetTitle), &MantlePlayerApi::resetTitle)) return false;
        return api_->resetTitle(playerName.c_str());
    }

    bool kickAsync(const std::string& playerName, const std::string& reason = "") const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, kickAsync), &MantlePlayerApi::kickAsync)) return false;
        return api_->kickAsync(playerName.c_str(), reason.c_str());
    }

    bool sendTitleTimings(const std::string& playerName, int fadeInTicks, int stayTicks, int fadeOutTicks) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendTitleTimings), &MantlePlayerApi::sendTitleTimings)) return false;
        return api_->sendTitleTimings(playerName.c_str(), fadeInTicks, stayTicks, fadeOutTicks);
    }

    size_t resetAllItemCooldowns(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, resetAllItemCooldowns), &MantlePlayerApi::resetAllItemCooldowns)) return 0;
        return api_->resetAllItemCooldowns(playerName.c_str());
    }

    std::string getLastKnownIp(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getLastKnownIp), &MantlePlayerApi::getLastKnownIp)) {
            return {};
        }
        return detail::readCStringFixed(128, [this, &nameOrXuid](char* buf, size_t cap) -> size_t {
            return api_->getLastKnownIp(nameOrXuid.c_str(), buf, cap) ? std::strlen(buf) : 0;
        });
    }

    int32_t countItem(const std::string& playerName, const std::string& itemId,
                      const std::string& customTagJson = "") const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, countItem), &MantlePlayerApi::countItem)) return 0;
        return api_->countItem(playerName.c_str(), itemId.c_str(),
                               customTagJson.empty() ? nullptr : customTagJson.c_str());
    }

    std::string getPlayerFacing(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlayerFacing), &MantlePlayerApi::getPlayerFacing)) {
            return {};
        }
        return detail::readCStringTwoCall([this, &playerName](char* buf, size_t cap) {
            return api_->getPlayerFacing(playerName.c_str(), buf, cap);
        });
    }

    uint64_t getLastActivityTick(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlayerLastActivityTick), &MantlePlayerApi::getPlayerLastActivityTick)) return 0;
        return api_->getPlayerLastActivityTick(playerName.c_str());
    }

    bool getCombatStats(const std::string& nameOrXuid, int32_t& outKills, int32_t& outDeaths, int32_t& outMobKills) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlayerCombatStats), &MantlePlayerApi::getPlayerCombatStats)) return false;
        return api_->getPlayerCombatStats(nameOrXuid.c_str(), &outKills, &outDeaths, &outMobKills);
    }

    bool hasInventorySpaceFor(const std::string& playerName, const MantleItemStack& item) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, hasInventorySpaceFor), &MantlePlayerApi::hasInventorySpaceFor)) return false;
        return api_->hasInventorySpaceFor(playerName.c_str(), &item);
    }

    uint64_t getSessionDurationSec(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getSessionDurationSec), &MantlePlayerApi::getSessionDurationSec)) return 0;
        return api_->getSessionDurationSec(playerName.c_str());
    }

    int64_t getLastSeenEpoch(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getLastSeenEpoch), &MantlePlayerApi::getLastSeenEpoch)) return 0;
        return api_->getLastSeenEpoch(nameOrXuid.c_str());
    }

    bool getMainHandItem(const std::string& playerName, MantleSlotItem& outItem) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getMainHandItem), &MantlePlayerApi::getMainHandItem)) return false;
        return api_->getMainHandItem(playerName.c_str(), &outItem);
    }

    bool getOffhandItem(const std::string& playerName, MantleSlotItem& outItem) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOffhandItem), &MantlePlayerApi::getOffhandItem)) return false;
        return api_->getOffhandItem(playerName.c_str(), &outItem);
    }

    bool getOfflinePlayerInfo(const std::string& nameOrXuid, int64_t& outFirstPlayedEpoch,
                              int64_t& outLastPlayedEpoch, uint64_t& outTotalPlaytimeTicks) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOfflinePlayerInfo), &MantlePlayerApi::getOfflinePlayerInfo)) return false;
        return api_->getOfflinePlayerInfo(nameOrXuid.c_str(), &outFirstPlayedEpoch, &outLastPlayedEpoch, &outTotalPlaytimeTicks);
    }

    uint64_t getPlaytimeTicks(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlaytimeTicks), &MantlePlayerApi::getPlaytimeTicks)) return 0;
        return api_->getPlaytimeTicks(nameOrXuid.c_str());
    }

    std::string getLocale(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getLocale), &MantlePlayerApi::getLocale)) {
            return "en_US";
        }
        return detail::readCStringTwoCall([this, &playerName](char* buf, size_t cap) {
            return api_->getLocale(playerName.c_str(), buf, cap);
        }, "en_US");
    }

    bool setViewDistance(const std::string& playerName, int32_t chunkRadius) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setViewDistance), &MantlePlayerApi::setViewDistance)) return false;
        return api_->setViewDistance(playerName.c_str(), chunkRadius);
    }

    bool setWalkSpeed(const std::string& playerName, float speed) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setWalkSpeed), &MantlePlayerApi::setWalkSpeed)) return false;
        return api_->setWalkSpeed(playerName.c_str(), speed);
    }

    bool setFlySpeed(const std::string& playerName, float speed) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setFlySpeed), &MantlePlayerApi::setFlySpeed)) return false;
        return api_->setFlySpeed(playerName.c_str(), speed);
    }

    bool hideEntityFrom(int64_t entityUniqueId, const std::string& viewerPlayer, bool hidden) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, hideEntityFrom), &MantlePlayerApi::hideEntityFrom)) return false;
        return api_->hideEntityFrom(entityUniqueId, viewerPlayer.c_str(), hidden);
    }

    bool getNetworkTelemetry(const std::string& playerName, float& outPacketLoss, float& outJitterMs, int32_t& outAvgPingMs) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getNetworkTelemetry), &MantlePlayerApi::getNetworkTelemetry)) return false;
        return api_->getNetworkTelemetry(playerName.c_str(), &outPacketLoss, &outJitterMs, &outAvgPingMs);
    }

    bool setAbilityFlags(const std::string& playerName, uint32_t abilityMask, bool value) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setAbilityFlags), &MantlePlayerApi::setAbilityFlags)) return false;
        return api_->setAbilityFlags(playerName.c_str(), abilityMask, value);
    }

    bool getAbilityFlags(const std::string& playerName, uint32_t& outAbilityMask) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getAbilityFlags), &MantlePlayerApi::getAbilityFlags)) return false;
        return api_->getAbilityFlags(playerName.c_str(), &outAbilityMask);
    }

    bool setCommandPermissionLevel(const std::string& playerName, int32_t level) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setCommandPermissionLevel), &MantlePlayerApi::setCommandPermissionLevel)) return false;
        return api_->setCommandPermissionLevel(playerName.c_str(), level);
    }

    int32_t getCommandPermissionLevel(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getCommandPermissionLevel), &MantlePlayerApi::getCommandPermissionLevel)) return 0;
        return api_->getCommandPermissionLevel(playerName.c_str());
    }

    std::string getSkinData(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getSkinData), &MantlePlayerApi::getSkinData)) return {};
        return detail::readCStringTwoCall([this, &playerName](char* buf, size_t cap) {
            return api_->getSkinData(playerName.c_str(), buf, cap);
        });
    }

    bool setSkinData(const std::string& playerName, const std::string& skinJson) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setSkinData), &MantlePlayerApi::setSkinData)) return false;
        return api_->setSkinData(playerName.c_str(), skinJson.c_str());
    }

    bool resetSkin(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, resetSkin), &MantlePlayerApi::resetSkin)) return false;
        return api_->resetSkin(playerName.c_str());
    }

    float getExhaustion(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getExhaustion), &MantlePlayerApi::getExhaustion)) return 0.0f;
        return api_->getExhaustion(playerName.c_str());
    }

    bool setExhaustion(const std::string& playerName, float exhaustion) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setExhaustion), &MantlePlayerApi::setExhaustion)) return false;
        return api_->setExhaustion(playerName.c_str(), exhaustion);
    }

    bool setFoodLevel(const std::string& playerName, int32_t foodLevel) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setFoodLevel), &MantlePlayerApi::setFoodLevel)) return false;
        return api_->setFoodLevel(playerName.c_str(), foodLevel);
    }

    bool setSaturation(const std::string& playerName, float saturation) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setSaturation), &MantlePlayerApi::setSaturation)) return false;
        return api_->setSaturation(playerName.c_str(), saturation);
    }

    bool setLastDeathLocation(const std::string& nameOrXuid, const std::string& dim, double x, double y, double z) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setLastDeathLocation), &MantlePlayerApi::setLastDeathLocation)) return false;
        return api_->setLastDeathLocation(nameOrXuid.c_str(), dim.c_str(), x, y, z);
    }

    bool getCurrentInputVector(const std::string& playerName, float& outMoveX, float& outMoveZ,
                               bool& outJump, bool& outSneak) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getCurrentInputVector), &MantlePlayerApi::getCurrentInputVector)) return false;
        return api_->getCurrentInputVector(playerName.c_str(), &outMoveX, &outMoveZ, &outJump, &outSneak);
    }

    bool isInVehicle(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isInVehicle), &MantlePlayerApi::isInVehicle)) return false;
        return api_->isInVehicle(playerName.c_str());
    }

    int64_t getVehicleId(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getVehicleId), &MantlePlayerApi::getVehicleId)) return 0;
        return api_->getVehicleId(playerName.c_str());
    }

    bool ejectFromVehicle(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, ejectFromVehicle), &MantlePlayerApi::ejectFromVehicle)) return false;
        return api_->ejectFromVehicle(playerName.c_str());
    }

    bool setPlayerTime(const std::string& playerName, int32_t timeTicks, bool relative = false) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPlayerTime), &MantlePlayerApi::setPlayerTime)) return false;
        return api_->setPlayerTime(playerName.c_str(), timeTicks, relative);
    }

    bool resetPlayerTime(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, resetPlayerTime), &MantlePlayerApi::resetPlayerTime)) return false;
        return api_->resetPlayerTime(playerName.c_str());
    }

    bool setPlayerWeather(const std::string& playerName, const std::string& weather) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPlayerWeather), &MantlePlayerApi::setPlayerWeather)) return false;
        return api_->setPlayerWeather(playerName.c_str(), weather.c_str());
    }

    bool resetPlayerWeather(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, resetPlayerWeather), &MantlePlayerApi::resetPlayerWeather)) return false;
        return api_->resetPlayerWeather(playerName.c_str());
    }

    std::optional<std::string> getPlayerWeather(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlayerWeather), &MantlePlayerApi::getPlayerWeather)) {
            return std::nullopt;
        }
        std::string out = detail::readCStringFixed(32, [this, &playerName](char* buf, size_t cap) -> size_t {
            return api_->getPlayerWeather(playerName.c_str(), buf, cap) ? std::strlen(buf) : 0;
        });
        if (out.empty()) return std::nullopt;
        return out;
    }

    bool isPerPlayerEnvironmentAvailable() const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isPerPlayerEnvironmentAvailable), &MantlePlayerApi::isPerPlayerEnvironmentAvailable)) return false;
        return api_->isPerPlayerEnvironmentAvailable();
    }

    bool setSlotItemJson(const std::string& playerName, MantleInventorySlotType container, int32_t slot,
                         const std::string& itemMetaJson) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setSlotItemJson), &MantlePlayerApi::setSlotItemJson)) return false;
        return api_->setSlotItemJson(playerName.c_str(), container, slot,
                                     itemMetaJson.empty() ? nullptr : itemMetaJson.c_str());
    }

    
    bool getState(const std::string& nameOrXuid, MantlePlayerState* outState) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getState), &MantlePlayerApi::getState)) return false;
        return api_->getState(nameOrXuid.c_str(), outState);
    }

    bool getNetworkInfo(const std::string& nameOrXuid, MantlePlayerNetworkInfo* outInfo) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getNetworkInfo), &MantlePlayerApi::getNetworkInfo)) return false;
        return api_->getNetworkInfo(nameOrXuid.c_str(), outInfo);
    }

    bool getMovementFlags(const std::string& nameOrXuid, MantlePlayerMovementFlags* outFlags) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getMovementFlags), &MantlePlayerApi::getMovementFlags)) return false;
        return api_->getMovementFlags(nameOrXuid.c_str(), outFlags);
    }

    size_t getOnlinePlayers(MantlePlayerState* outArray, size_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOnlinePlayers), &MantlePlayerApi::getOnlinePlayers)) return 0;
        return api_->getOnlinePlayers(outArray, maxCount);
    }

    bool sendActionBar(const std::string& playerName, const std::string& message) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendActionBar), &MantlePlayerApi::sendActionBar)) return false;
        return api_->sendActionBar(playerName.c_str(), message.c_str());
    }

    bool sendTitle(const std::string& playerName, const std::string& title, const std::string& subtitle, int fadeInTicks, int stayTicks, int fadeOutTicks) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendTitle), &MantlePlayerApi::sendTitle)) return false;
        return api_->sendTitle(playerName.c_str(), title.c_str(), subtitle.c_str(), fadeInTicks, stayTicks, fadeOutTicks);
    }

    bool sendToast(const std::string& playerName, const std::string& title, const std::string& body) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendToast), &MantlePlayerApi::sendToast)) return false;
        return api_->sendToast(playerName.c_str(), title.c_str(), body.c_str());
    }

    bool kick(const std::string& playerName, const std::string& reason) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, kick), &MantlePlayerApi::kick)) return false;
        return api_->kick(playerName.c_str(), reason.c_str());
    }

    bool transfer(const std::string& playerName, const std::string& host, uint16_t port) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, transfer), &MantlePlayerApi::transfer)) return false;
        return api_->transfer(playerName.c_str(), host.c_str(), port);
    }

    bool setGamemode(const std::string& playerName, MantleGamemode gamemode) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setGamemode), &MantlePlayerApi::setGamemode)) return false;
        return api_->setGamemode(playerName.c_str(), gamemode);
    }

    bool setHealth(const std::string& playerName, float health) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setHealth), &MantlePlayerApi::setHealth)) return false;
        return api_->setHealth(playerName.c_str(), health);
    }

    bool setFlight(const std::string& playerName, bool allowFlight, bool isFlying) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setFlight), &MantlePlayerApi::setFlight)) return false;
        return api_->setFlight(playerName.c_str(), allowFlight, isFlying);
    }

    bool addEffect(const std::string& playerName, const std::string& effectId, int32_t durationSec, int32_t amplifier, bool showParticles) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, addEffect), &MantlePlayerApi::addEffect)) return false;
        return api_->addEffect(playerName.c_str(), effectId.c_str(), durationSec, amplifier, showParticles);
    }

    bool clearEffects(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, clearEffects), &MantlePlayerApi::clearEffects)) return false;
        return api_->clearEffects(playerName.c_str());
    }

    bool addXp(const std::string& playerName, int32_t amount, bool isLevels) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, addXp), &MantlePlayerApi::addXp)) return false;
        return api_->addXp(playerName.c_str(), amount, isLevels);
    }

    bool applyKnockback(const std::string& playerName, float dirX, float dirZ, float horizontalStrength, float verticalStrength) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, applyKnockback), &MantlePlayerApi::applyKnockback)) return false;
        return api_->applyKnockback(playerName.c_str(), dirX, dirZ, horizontalStrength, verticalStrength);
    }

    bool playSound(const std::string& playerName, const std::string& soundId, float volume, float pitch) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, playSound), &MantlePlayerApi::playSound)) return false;
        return api_->playSound(playerName.c_str(), soundId.c_str(), volume, pitch);
    }

    bool queryInventory(const std::string& playerName, MantleInventoryQueryCallback cb, void* userData = nullptr,
                        MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, queryInventory), &MantlePlayerApi::queryInventory)) return false;
        return api_->queryInventory(playerName.c_str(), cb, userData, destroyUserData);
    }

    bool queryInventory(const std::string& playerName,
                        std::function<void(const std::string&, const std::string&)> cb) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, queryInventory), &MantlePlayerApi::queryInventory) || !cb) {
            return false;
        }
        auto* heapFn = new detail::InventoryQueryCallbackFn(std::move(cb));
        if (!api_->queryInventory(playerName.c_str(), &detail::inventoryQueryTrampoline, heapFn,
                                  &detail::destroyHeapCallback<detail::InventoryQueryCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool clearItem(const std::string& playerName, const std::string& itemId, int32_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, clearItem), &MantlePlayerApi::clearItem)) return false;
        return api_->clearItem(playerName.c_str(), itemId.c_str(), maxCount);
    }

    bool getSlotItem(const std::string& playerName, MantleInventorySlotType container, int32_t slot, MantleSlotItem* outItem) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getSlotItem), &MantlePlayerApi::getSlotItem)) return false;
        return api_->getSlotItem(playerName.c_str(), container, slot, outItem);
    }

    bool setSlotItem(const std::string& playerName, MantleInventorySlotType container, int32_t slot, const MantleItemStack* item) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setSlotItem), &MantlePlayerApi::setSlotItem)) return false;
        return api_->setSlotItem(playerName.c_str(), container, slot, item);
    }

    bool clearInventory(const std::string& playerName, bool includeArmor, bool includeOffhand) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, clearInventory), &MantlePlayerApi::clearInventory)) return false;
        return api_->clearInventory(playerName.c_str(), includeArmor, includeOffhand);
    }

    bool syncInventory(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, syncInventory), &MantlePlayerApi::syncInventory)) return false;
        return api_->syncInventory(playerName.c_str());
    }

    size_t queryInventorySync(const std::string& playerName, MantleSlotItem* outArray, size_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, queryInventorySync), &MantlePlayerApi::queryInventorySync)) return 0;
        return api_->queryInventorySync(playerName.c_str(), outArray, maxCount);
    }

    bool setImmobile(const std::string& playerName, bool immobile) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setImmobile), &MantlePlayerApi::setImmobile)) return false;
        return api_->setImmobile(playerName.c_str(), immobile);
    }

    bool setScale(const std::string& playerName, float scale) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setScale), &MantlePlayerApi::setScale)) return false;
        return api_->setScale(playerName.c_str(), scale);
    }

    bool hidePlayerFrom(const std::string& targetPlayer, const std::string& viewerPlayer, bool hidden) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, hidePlayerFrom), &MantlePlayerApi::hidePlayerFrom)) return false;
        return api_->hidePlayerFrom(targetPlayer.c_str(), viewerPlayer.c_str(), hidden);
    }

    bool setMaxHealth(const std::string& playerName, float maxHealth) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setMaxHealth), &MantlePlayerApi::setMaxHealth)) return false;
        return api_->setMaxHealth(playerName.c_str(), maxHealth);
    }

    bool setRespawnPos(const std::string& playerName, const std::string& dimension, double x, double y, double z) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setRespawnPos), &MantlePlayerApi::setRespawnPos)) return false;
        return api_->setRespawnPos(playerName.c_str(), dimension.c_str(), x, y, z);
    }

    bool broadcastMessage(const std::string& message) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, broadcastMessage), &MantlePlayerApi::broadcastMessage)) return false;
        return api_->broadcastMessage(message.c_str());
    }

    bool getXuidByName(const std::string& playerName, char* outXuid, size_t bufSize) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getXuidByName), &MantlePlayerApi::getXuidByName)) return false;
        return api_->getXuidByName(playerName.c_str(), outXuid, bufSize);
    }

    bool getNameByXuid(const std::string& xuid, char* outName, size_t bufSize) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getNameByXuid), &MantlePlayerApi::getNameByXuid)) return false;
        return api_->getNameByXuid(xuid.c_str(), outName, bufSize);
    }

    bool banPlayer(const std::string& nameOrXuid, const std::string& reason, int64_t expiresAtEpochSec, const std::string& source) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, banPlayer), &MantlePlayerApi::banPlayer)) return false;
        return api_->banPlayer(nameOrXuid.c_str(), reason.c_str(), expiresAtEpochSec, source.c_str());
    }

    bool banIp(const std::string& ipAddress, const std::string& reason, int64_t expiresAtEpochSec, const std::string& source) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, banIp), &MantlePlayerApi::banIp)) return false;
        return api_->banIp(ipAddress.c_str(), reason.c_str(), expiresAtEpochSec, source.c_str());
    }

    bool unbanPlayer(const std::string& nameOrXuidOrIp) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, unbanPlayer), &MantlePlayerApi::unbanPlayer)) return false;
        return api_->unbanPlayer(nameOrXuidOrIp.c_str());
    }

    bool isBanned(const std::string& nameOrXuidOrIp, char* outReason, size_t bufSize) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isBanned), &MantlePlayerApi::isBanned)) return false;
        return api_->isBanned(nameOrXuidOrIp.c_str(), outReason, bufSize);
    }

    bool setWhitelistEnabled(bool enabled) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setWhitelistEnabled), &MantlePlayerApi::setWhitelistEnabled)) return false;
        return api_->setWhitelistEnabled(enabled);
    }

    bool isWhitelistEnabled() const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isWhitelistEnabled), &MantlePlayerApi::isWhitelistEnabled)) return false;
        return api_->isWhitelistEnabled();
    }

    bool setWhitelisted(const std::string& playerName, const std::string& xuid, bool whitelisted) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setWhitelisted), &MantlePlayerApi::setWhitelisted)) return false;
        return api_->setWhitelisted(playerName.c_str(), xuid.c_str(), whitelisted);
    }

    bool isWhitelisted(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isWhitelisted), &MantlePlayerApi::isWhitelisted)) return false;
        return api_->isWhitelisted(nameOrXuid.c_str());
    }

    bool setItemCooldown(const std::string& playerName, const std::string& category, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setItemCooldown), &MantlePlayerApi::setItemCooldown)) return false;
        return api_->setItemCooldown(playerName.c_str(), category.c_str(), ticks);
    }

    int32_t getItemCooldown(const std::string& playerName, const std::string& category) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getItemCooldown), &MantlePlayerApi::getItemCooldown)) return 0;
        return api_->getItemCooldown(playerName.c_str(), category.c_str());
    }

    bool setInputPermissions(const std::string& playerName, uint32_t permissionMask, bool enabled) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setInputPermissions), &MantlePlayerApi::setInputPermissions)) return false;
        return api_->setInputPermissions(playerName.c_str(), permissionMask, enabled);
    }

    bool getTargetBlockExact(const std::string& playerName, double maxDistance, bool includeFluids, MantleBlockRaycastHit* outHit) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getTargetBlockExact), &MantlePlayerApi::getTargetBlockExact)) return false;
        return api_->getTargetBlockExact(playerName.c_str(), maxDistance, includeFluids, outHit);
    }

    bool getTargetEntity(const std::string& playerName, double maxDistance, MantleEntityRaycastHit* outHit) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getTargetEntity), &MantlePlayerApi::getTargetEntity)) return false;
        return api_->getTargetEntity(playerName.c_str(), maxDistance, outHit);
    }

    bool giveItemWithFlags(const std::string& playerName, const MantleItemStack* item, const MantleItemAdventureFlags* flags) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, giveItemWithFlags), &MantlePlayerApi::giveItemWithFlags)) return false;
        return api_->giveItemWithFlags(playerName.c_str(), item, flags);
    }

    bool getEquippedItem(const std::string& playerName, MantleEquipmentSlot slot, MantleSlotItem* outItem) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getEquippedItem), &MantlePlayerApi::getEquippedItem)) return false;
        return api_->getEquippedItem(playerName.c_str(), slot, outItem);
    }

    bool setEquippedItem(const std::string& playerName, MantleEquipmentSlot slot, const MantleItemStack* item) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setEquippedItem), &MantlePlayerApi::setEquippedItem)) return false;
        return api_->setEquippedItem(playerName.c_str(), slot, item);
    }

    size_t getInventoryContents(const std::string& playerName, MantleSlotItem* out36, size_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getInventoryContents), &MantlePlayerApi::getInventoryContents)) return 0;
        return api_->getInventoryContents(playerName.c_str(), out36, maxCount);
    }

    bool setInventoryContents(const std::string& playerName, const MantleItemStack* items, size_t count) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setInventoryContents), &MantlePlayerApi::setInventoryContents)) return false;
        return api_->setInventoryContents(playerName.c_str(), items, count);
    }

    size_t getArmorContents(const std::string& playerName, MantleSlotItem* out4) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getArmorContents), &MantlePlayerApi::getArmorContents)) return 0;
        return api_->getArmorContents(playerName.c_str(), out4);
    }

    bool setArmorContents(const std::string& playerName, const MantleItemStack* armor4) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setArmorContents), &MantlePlayerApi::setArmorContents)) return false;
        return api_->setArmorContents(playerName.c_str(), armor4);
    }

    bool resendChunksInRadius(const std::string& playerName, int32_t chunkRadius) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, resendChunksInRadius), &MantlePlayerApi::resendChunksInRadius)) return false;
        return api_->resendChunksInRadius(playerName.c_str(), chunkRadius);
    }

    bool setPlayerListed(const std::string& targetPlayer, const std::string& viewerPlayer, bool listed) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPlayerListed), &MantlePlayerApi::setPlayerListed)) return false;
        return api_->setPlayerListed(targetPlayer.c_str(), viewerPlayer.c_str(), listed);
    }

    bool getAllowFlight(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getAllowFlight), &MantlePlayerApi::getAllowFlight)) return false;
        return api_->getAllowFlight(playerName.c_str());
    }

    float getWalkSpeed(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getWalkSpeed), &MantlePlayerApi::getWalkSpeed)) return 0;
        return api_->getWalkSpeed(playerName.c_str());
    }

    float getFlySpeed(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getFlySpeed), &MantlePlayerApi::getFlySpeed)) return 0;
        return api_->getFlySpeed(playerName.c_str());
    }

    std::string getClientVersion(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getClientVersion), &MantlePlayerApi::getClientVersion)) return {};
        return detail::readCStringTwoCall([this, &playerName](char* buf, size_t cap) { return api_->getClientVersion(playerName.c_str(), buf, cap); });
    }

    int32_t getExpToLevel(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getExpToLevel), &MantlePlayerApi::getExpToLevel)) return 0;
        return api_->getExpToLevel(playerName.c_str());
    }

    bool playSoundAtToPlayer(const std::string& playerName, const std::string& soundId, double x, double y, double z, float volume, float pitch) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, playSoundAtToPlayer), &MantlePlayerApi::playSoundAtToPlayer)) return false;
        return api_->playSoundAtToPlayer(playerName.c_str(), soundId.c_str(), x, y, z, volume, pitch);
    }

    bool sendFakeExperience(const std::string& playerName, int32_t fakeLevel, float fakeProgress) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendFakeExperience), &MantlePlayerApi::sendFakeExperience)) return false;
        return api_->sendFakeExperience(playerName.c_str(), fakeLevel, fakeProgress);
    }

    bool sendFakeHealth(const std::string& playerName, float fakeHealth, float fakeMaxHealth) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendFakeHealth), &MantlePlayerApi::sendFakeHealth)) return false;
        return api_->sendFakeHealth(playerName.c_str(), fakeHealth, fakeMaxHealth);
    }

    bool sendEquipmentChange(const std::string& viewerPlayer, int64_t entityUniqueId, MantleEquipmentSlot slot, const MantleItemStack* fakeItem) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendEquipmentChange), &MantlePlayerApi::sendEquipmentChange)) return false;
        return api_->sendEquipmentChange(viewerPlayer.c_str(), entityUniqueId, slot, fakeItem);
    }

    bool sendSignChange(const std::string& viewerPlayer, int32_t x, int32_t y, int32_t z, bool backSide, const std::string& text) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendSignChange), &MantlePlayerApi::sendSignChange)) return false;
        return api_->sendSignChange(viewerPlayer.c_str(), x, y, z, backSide, text.c_str());
    }

    bool attackEntity(const std::string& playerName, int64_t targetUniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, attackEntity), &MantlePlayerApi::attackEntity)) return false;
        return api_->attackEntity(playerName.c_str(), targetUniqueId);
    }

    bool breakBlockAsPlayer(const std::string& playerName, const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, breakBlockAsPlayer), &MantlePlayerApi::breakBlockAsPlayer)) return false;
        return api_->breakBlockAsPlayer(playerName.c_str(), dimension.c_str(), x, y, z);
    }

    bool dropPlayerItem(const std::string& playerName, bool dropAll) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, dropPlayerItem), &MantlePlayerApi::dropPlayerItem)) return false;
        return api_->dropPlayerItem(playerName.c_str(), dropAll);
    }

    bool openEnderChest(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, openEnderChest), &MantlePlayerApi::openEnderChest)) return false;
        return api_->openEnderChest(playerName.c_str());
    }

    int32_t getOpenContainerType(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOpenContainerType), &MantlePlayerApi::getOpenContainerType)) return 0;
        return api_->getOpenContainerType(playerName.c_str());
    }

    bool getCursorItem(const std::string& playerName, MantleSlotItem* outItem) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getCursorItem), &MantlePlayerApi::getCursorItem)) return false;
        return api_->getCursorItem(playerName.c_str(), outItem);
    }

    bool setCursorItem(const std::string& playerName, const MantleItemStack* item) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setCursorItem), &MantlePlayerApi::setCursorItem)) return false;
        return api_->setCursorItem(playerName.c_str(), item);
    }

    bool getExtendedMovementFlags(const std::string& playerName, bool* outInLava, bool* outInRain, bool* outInPowderSnow, bool* outIsClimbing) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getExtendedMovementFlags), &MantlePlayerApi::getExtendedMovementFlags)) return false;
        return api_->getExtendedMovementFlags(playerName.c_str(), outInLava, outInRain, outInPowderSnow, outIsClimbing);
    }

    bool getLastDeathLocation(const std::string& nameOrXuid, char* outDim, size_t dimSize, double* outX, double* outY, double* outZ) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getLastDeathLocation), &MantlePlayerApi::getLastDeathLocation)) return false;
        return api_->getLastDeathLocation(nameOrXuid.c_str(), outDim, dimSize, outX, outY, outZ);
    }

    bool sendPlayerParticle(const std::string& playerName, const std::string& particleId, double x, double y, double z, const std::string& molangVarsJson) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendPlayerParticle), &MantlePlayerApi::sendPlayerParticle)) return false;
        return api_->sendPlayerParticle(playerName.c_str(), particleId.c_str(), x, y, z, molangVarsJson.c_str());
    }

    bool setRespawnPosition(const std::string& playerName, const std::string& dimension, double x, double y, double z, bool forced, bool isRespawnAnchor) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setRespawnPosition), &MantlePlayerApi::setRespawnPosition)) return false;
        return api_->setRespawnPosition(playerName.c_str(), dimension.c_str(), x, y, z, forced, isRespawnAnchor);
    }

    float getAbsorption(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getAbsorption), &MantlePlayerApi::getAbsorption)) return 0;
        return api_->getAbsorption(playerName.c_str());
    }

    bool setAbsorption(const std::string& playerName, float absorption) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setAbsorption), &MantlePlayerApi::setAbsorption)) return false;
        return api_->setAbsorption(playerName.c_str(), absorption);
    }

    int32_t getRemainingAir(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getRemainingAir), &MantlePlayerApi::getRemainingAir)) return 0;
        return api_->getRemainingAir(playerName.c_str());
    }

    bool setRemainingAir(const std::string& playerName, int32_t airTicks) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setRemainingAir), &MantlePlayerApi::setRemainingAir)) return false;
        return api_->setRemainingAir(playerName.c_str(), airTicks);
    }

    float getFallDistance(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getFallDistance), &MantlePlayerApi::getFallDistance)) return 0;
        return api_->getFallDistance(playerName.c_str());
    }

    bool setFallDistance(const std::string& playerName, float fallDistance) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setFallDistance), &MantlePlayerApi::setFallDistance)) return false;
        return api_->setFallDistance(playerName.c_str(), fallDistance);
    }

    bool getRespawnPos(const std::string& playerName, char* outDim, size_t dimSize, double* outX, double* outY, double* outZ) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getRespawnPos), &MantlePlayerApi::getRespawnPos)) return false;
        return api_->getRespawnPos(playerName.c_str(), outDim, dimSize, outX, outY, outZ);
    }

    bool stopSound(const std::string& playerName, const std::string& soundId) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, stopSound), &MantlePlayerApi::stopSound)) return false;
        return api_->stopSound(playerName.c_str(), soundId.c_str());
    }

    bool stopAllSounds(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, stopAllSounds), &MantlePlayerApi::stopAllSounds)) return false;
        return api_->stopAllSounds(playerName.c_str());
    }

    bool swapInventorySlots(const std::string& playerName, int32_t slotA, int32_t slotB) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, swapInventorySlots), &MantlePlayerApi::swapInventorySlots)) return false;
        return api_->swapInventorySlots(playerName.c_str(), slotA, slotB);
    }

    bool isOnFire(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isOnFire), &MantlePlayerApi::isOnFire)) return false;
        return api_->isOnFire(playerName.c_str());
    }

    bool isEmoting(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isEmoting), &MantlePlayerApi::isEmoting)) return false;
        return api_->isEmoting(playerName.c_str());
    }

    bool resetLevel(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, resetLevel), &MantlePlayerApi::resetLevel)) return false;
        return api_->resetLevel(playerName.c_str());
    }

    int32_t getTotalXp(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getTotalXp), &MantlePlayerApi::getTotalXp)) return 0;
        return api_->getTotalXp(playerName.c_str());
    }

    bool healPlayer(const std::string& playerName, float amount) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, healPlayer), &MantlePlayerApi::healPlayer)) return false;
        return api_->healPlayer(playerName.c_str(), amount);
    }

    bool resetPlayerHealth(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, resetPlayerHealth), &MantlePlayerApi::resetPlayerHealth)) return false;
        return api_->resetPlayerHealth(playerName.c_str());
    }

    bool isBlocking(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isBlocking), &MantlePlayerApi::isBlocking)) return false;
        return api_->isBlocking(playerName.c_str());
    }

    bool isUsingItem(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isUsingItem), &MantlePlayerApi::isUsingItem)) return false;
        return api_->isUsingItem(playerName.c_str());
    }

    bool getItemInUse(const std::string& playerName, MantleSlotItem* outItem) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getItemInUse), &MantlePlayerApi::getItemInUse)) return false;
        return api_->getItemInUse(playerName.c_str(), outItem);
    }

    bool setCompassTarget(const std::string& playerName, int32_t x, int32_t y, int32_t z) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setCompassTarget), &MantlePlayerApi::setCompassTarget)) return false;
        return api_->setCompassTarget(playerName.c_str(), x, y, z);
    }

    bool setSleepingIgnored(const std::string& playerName, bool ignored) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setSleepingIgnored), &MantlePlayerApi::setSleepingIgnored)) return false;
        return api_->setSleepingIgnored(playerName.c_str(), ignored);
    }

    bool playMusic(const std::string& playerName, const std::string& trackId, float volume, float fadeSec, bool loop) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, playMusic), &MantlePlayerApi::playMusic)) return false;
        return api_->playMusic(playerName.c_str(), trackId.c_str(), volume, fadeSec, loop);
    }

    bool queueMusic(const std::string& playerName, const std::string& trackId, float volume, float fadeSec, bool loop) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, queueMusic), &MantlePlayerApi::queueMusic)) return false;
        return api_->queueMusic(playerName.c_str(), trackId.c_str(), volume, fadeSec, loop);
    }

    bool stopMusic(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, stopMusic), &MantlePlayerApi::stopMusic)) return false;
        return api_->stopMusic(playerName.c_str());
    }

    bool sleep(const std::string& playerName, int32_t x, int32_t y, int32_t z, bool force) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sleep), &MantlePlayerApi::sleep)) return false;
        return api_->sleep(playerName.c_str(), x, y, z, force);
    }

    bool wakeup(const std::string& playerName, bool setSpawn) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, wakeup), &MantlePlayerApi::wakeup)) return false;
        return api_->wakeup(playerName.c_str(), setSpawn);
    }

    bool sendBlockDamage(const std::string& viewerName, int32_t x, int32_t y, int32_t z, float progress) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendBlockDamage), &MantlePlayerApi::sendBlockDamage)) return false;
        return api_->sendBlockDamage(viewerName.c_str(), x, y, z, progress);
    }

    bool setSprinting(const std::string& playerName, bool sprinting) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setSprinting), &MantlePlayerApi::setSprinting)) return false;
        return api_->setSprinting(playerName.c_str(), sprinting);
    }

    bool setSneaking(const std::string& playerName, bool sneaking) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setSneaking), &MantlePlayerApi::setSneaking)) return false;
        return api_->setSneaking(playerName.c_str(), sneaking);
    }

    bool sendHurtAnimation(const std::string& playerName, float yaw) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, sendHurtAnimation), &MantlePlayerApi::sendHurtAnimation)) return false;
        return api_->sendHurtAnimation(playerName.c_str(), yaw);
    }

    bool playPickupAnimation(const std::string& viewerName, int64_t itemEntityId, int64_t collectorId) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, playPickupAnimation), &MantlePlayerApi::playPickupAnimation)) return false;
        return api_->playPickupAnimation(viewerName.c_str(), itemEntityId, collectorId);
    }

    bool setFreezeTicks(const std::string& playerName, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setFreezeTicks), &MantlePlayerApi::setFreezeTicks)) return false;
        return api_->setFreezeTicks(playerName.c_str(), ticks);
    }

    int32_t getFreezeTicks(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getFreezeTicks), &MantlePlayerApi::getFreezeTicks)) return 0;
        return api_->getFreezeTicks(playerName.c_str());
    }

    bool setPortalCooldown(const std::string& playerName, int32_t ticks) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPortalCooldown), &MantlePlayerApi::setPortalCooldown)) return false;
        return api_->setPortalCooldown(playerName.c_str(), ticks);
    }

    int32_t getPortalCooldown(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPortalCooldown), &MantlePlayerApi::getPortalCooldown)) return 0;
        return api_->getPortalCooldown(playerName.c_str());
    }

    bool swingMainHand(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, swingMainHand), &MantlePlayerApi::swingMainHand)) return false;
        return api_->swingMainHand(playerName.c_str());
    }

    bool isPlayerSleeping(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isPlayerSleeping), &MantlePlayerApi::isPlayerSleeping)) return false;
        return api_->isPlayerSleeping(playerName.c_str());
    }

    bool getBedLocation(const std::string& playerName, char* outDim, size_t dimSize, int32_t* outX, int32_t* outY, int32_t* outZ) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getBedLocation), &MantlePlayerApi::getBedLocation)) return false;
        return api_->getBedLocation(playerName.c_str(), outDim, dimSize, outX, outY, outZ);
    }

    bool setPlayerVisualFire(const std::string& playerName, bool visualFire) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPlayerVisualFire), &MantlePlayerApi::setPlayerVisualFire)) return false;
        return api_->setPlayerVisualFire(playerName.c_str(), visualFire);
    }

    float getPlayerEyeHeight(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlayerEyeHeight), &MantlePlayerApi::getPlayerEyeHeight)) return 0;
        return api_->getPlayerEyeHeight(playerName.c_str());
    }

    bool showElderGuardian(const std::string& playerName, bool silent) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, showElderGuardian), &MantlePlayerApi::showElderGuardian)) return false;
        return api_->showElderGuardian(playerName.c_str(), silent);
    }

    bool showWinScreen(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, showWinScreen), &MantlePlayerApi::showWinScreen)) return false;
        return api_->showWinScreen(playerName.c_str());
    }

    bool playTotemEffect(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, playTotemEffect), &MantlePlayerApi::playTotemEffect)) return false;
        return api_->playTotemEffect(playerName.c_str());
    }

    bool setPlayerFireImmune(const std::string& playerName, bool immune) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPlayerFireImmune), &MantlePlayerApi::setPlayerFireImmune)) return false;
        return api_->setPlayerFireImmune(playerName.c_str(), immune);
    }

    bool setCameraTargetEntity(const std::string& playerName, int64_t targetEntityId) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setCameraTargetEntity), &MantlePlayerApi::setCameraTargetEntity)) return false;
        return api_->setCameraTargetEntity(playerName.c_str(), targetEntityId);
    }

    bool clearCameraTarget(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, clearCameraTarget), &MantlePlayerApi::clearCameraTarget)) return false;
        return api_->clearCameraTarget(playerName.c_str());
    }

    int32_t getPlayerClientPort(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlayerClientPort), &MantlePlayerApi::getPlayerClientPort)) return 0;
        return api_->getPlayerClientPort(playerName.c_str());
    }

    float getEffectiveAttackDamage(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getEffectiveAttackDamage), &MantlePlayerApi::getEffectiveAttackDamage)) return 0;
        return api_->getEffectiveAttackDamage(playerName.c_str());
    }

    int32_t getTimeSinceRest(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getTimeSinceRest), &MantlePlayerApi::getTimeSinceRest)) return 0;
        return api_->getTimeSinceRest(playerName.c_str());
    }

    bool resetTimeSinceRest(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, resetTimeSinceRest), &MantlePlayerApi::resetTimeSinceRest)) return false;
        return api_->resetTimeSinceRest(playerName.c_str());
    }

    bool setPlayerMaxAir(const std::string& playerName, int32_t maxAirTicks) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPlayerMaxAir), &MantlePlayerApi::setPlayerMaxAir)) return false;
        return api_->setPlayerMaxAir(playerName.c_str(), maxAirTicks);
    }

    size_t getPlayerPingHistory(const std::string& playerName, int32_t* outSamples, size_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlayerPingHistory), &MantlePlayerApi::getPlayerPingHistory)) return 0;
        return api_->getPlayerPingHistory(playerName.c_str(), outSamples, maxCount);
    }

    double getPingJitterMs(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPingJitterMs), &MantlePlayerApi::getPingJitterMs)) return 0;
        return api_->getPingJitterMs(playerName.c_str());
    }

    bool giveEffectsBatch(const std::string& playerName, const char* const* effectIds, const int32_t* durationsSec, const int32_t* amplifiers, size_t count) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, giveEffectsBatch), &MantlePlayerApi::giveEffectsBatch)) return false;
        return api_->giveEffectsBatch(playerName.c_str(), effectIds, durationsSec, amplifiers, count);
    }

    bool setPlayerFreezeImmune(const std::string& playerName, bool immune) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPlayerFreezeImmune), &MantlePlayerApi::setPlayerFreezeImmune)) return false;
        return api_->setPlayerFreezeImmune(playerName.c_str(), immune);
    }

    bool setPlayerRegenMultiplier(const std::string& playerName, float multiplier) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setPlayerRegenMultiplier), &MantlePlayerApi::setPlayerRegenMultiplier)) return false;
        return api_->setPlayerRegenMultiplier(playerName.c_str(), multiplier);
    }

    std::string getSlotItemMetadataJson(const std::string& playerName, MantleInventorySlotType container, int32_t slot) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getSlotItemMetadataJson), &MantlePlayerApi::getSlotItemMetadataJson)) {
            return {};
        }
        return detail::readCStringTwoCall([this, &playerName, container, slot](char* buf, size_t cap) {
            return api_->getSlotItemMetadataJson(playerName.c_str(), container, slot, buf, cap);
        });
    }
    std::string getSlotItemCustomTagJson(const std::string& playerName, MantleInventorySlotType container, int32_t slot) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getSlotItemCustomTagJson), &MantlePlayerApi::getSlotItemCustomTagJson)) {
            return {};
        }
        return detail::readCStringTwoCall([this, &playerName, container, slot](char* buf, size_t cap) {
            return api_->getSlotItemCustomTagJson(playerName.c_str(), container, slot, buf, cap);
        });
    }
    std::string getSlotItemNbtBase64(const std::string& playerName, MantleInventorySlotType container, int32_t slot) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getSlotItemNbtBase64), &MantlePlayerApi::getSlotItemNbtBase64)) {
            return {};
        }
        return detail::readCStringTwoCall([this, &playerName, container, slot](char* buf, size_t cap) {
            return api_->getSlotItemNbtBase64(playerName.c_str(), container, slot, buf, cap);
        });
    }
    const MantlePlayerApi* raw() const { return api_; }

private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantlePlayerApi* api_ = nullptr;
};

} // namespace mantle::sdk
