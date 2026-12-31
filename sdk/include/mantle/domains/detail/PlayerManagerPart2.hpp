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
