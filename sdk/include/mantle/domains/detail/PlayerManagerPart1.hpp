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
