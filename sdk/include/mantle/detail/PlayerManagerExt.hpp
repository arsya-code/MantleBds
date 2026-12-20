// Auto-generated C++17 SDK parity extension for PlayerManager (MantlePlayerApi)
// Included directly inside class PlayerManager in MantleAPI.hpp

    bool getState(const std::string& nameOrXuid, MantlePlayerState* outState) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getState) + sizeof(api_->getState) || !api_->getState) return false;
        return api_->getState(nameOrXuid.c_str(), outState);
    }

    bool getNetworkInfo(const std::string& nameOrXuid, MantlePlayerNetworkInfo* outInfo) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getNetworkInfo) + sizeof(api_->getNetworkInfo) || !api_->getNetworkInfo) return false;
        return api_->getNetworkInfo(nameOrXuid.c_str(), outInfo);
    }

    bool getMovementFlags(const std::string& nameOrXuid, MantlePlayerMovementFlags* outFlags) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getMovementFlags) + sizeof(api_->getMovementFlags) || !api_->getMovementFlags) return false;
        return api_->getMovementFlags(nameOrXuid.c_str(), outFlags);
    }

    size_t getOnlinePlayers(MantlePlayerState* outArray, size_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getOnlinePlayers) + sizeof(api_->getOnlinePlayers) || !api_->getOnlinePlayers) return 0;
        return api_->getOnlinePlayers(outArray, maxCount);
    }

    bool sendActionBar(const std::string& playerName, const std::string& message) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendActionBar) + sizeof(api_->sendActionBar) || !api_->sendActionBar) return false;
        return api_->sendActionBar(playerName.c_str(), message.c_str());
    }

    bool sendTitle(const std::string& playerName, const std::string& title, const std::string& subtitle, int fadeInTicks, int stayTicks, int fadeOutTicks) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendTitle) + sizeof(api_->sendTitle) || !api_->sendTitle) return false;
        return api_->sendTitle(playerName.c_str(), title.c_str(), subtitle.c_str(), fadeInTicks, stayTicks, fadeOutTicks);
    }

    bool sendToast(const std::string& playerName, const std::string& title, const std::string& body) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendToast) + sizeof(api_->sendToast) || !api_->sendToast) return false;
        return api_->sendToast(playerName.c_str(), title.c_str(), body.c_str());
    }

    bool kick(const std::string& playerName, const std::string& reason) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, kick) + sizeof(api_->kick) || !api_->kick) return false;
        return api_->kick(playerName.c_str(), reason.c_str());
    }

    bool transfer(const std::string& playerName, const std::string& host, uint16_t port) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, transfer) + sizeof(api_->transfer) || !api_->transfer) return false;
        return api_->transfer(playerName.c_str(), host.c_str(), port);
    }

    bool setGamemode(const std::string& playerName, MantleGamemode gamemode) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setGamemode) + sizeof(api_->setGamemode) || !api_->setGamemode) return false;
        return api_->setGamemode(playerName.c_str(), gamemode);
    }

    bool setHealth(const std::string& playerName, float health) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setHealth) + sizeof(api_->setHealth) || !api_->setHealth) return false;
        return api_->setHealth(playerName.c_str(), health);
    }

    bool setHunger(const std::string& playerName, int32_t food, float saturation) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setHunger) + sizeof(api_->setHunger) || !api_->setHunger) return false;
        return api_->setHunger(playerName.c_str(), food, saturation);
    }

    bool setFlight(const std::string& playerName, bool allowFlight, bool isFlying) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setFlight) + sizeof(api_->setFlight) || !api_->setFlight) return false;
        return api_->setFlight(playerName.c_str(), allowFlight, isFlying);
    }

    bool addEffect(const std::string& playerName, const std::string& effectId, int32_t durationSec, int32_t amplifier, bool showParticles) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, addEffect) + sizeof(api_->addEffect) || !api_->addEffect) return false;
        return api_->addEffect(playerName.c_str(), effectId.c_str(), durationSec, amplifier, showParticles);
    }

    bool clearEffects(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, clearEffects) + sizeof(api_->clearEffects) || !api_->clearEffects) return false;
        return api_->clearEffects(playerName.c_str());
    }

    bool addXp(const std::string& playerName, int32_t amount, bool isLevels) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, addXp) + sizeof(api_->addXp) || !api_->addXp) return false;
        return api_->addXp(playerName.c_str(), amount, isLevels);
    }

    bool applyKnockback(const std::string& playerName, float dirX, float dirZ, float horizontalStrength, float verticalStrength) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, applyKnockback) + sizeof(api_->applyKnockback) || !api_->applyKnockback) return false;
        return api_->applyKnockback(playerName.c_str(), dirX, dirZ, horizontalStrength, verticalStrength);
    }

    bool playSound(const std::string& playerName, const std::string& soundId, float volume, float pitch) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, playSound) + sizeof(api_->playSound) || !api_->playSound) return false;
        return api_->playSound(playerName.c_str(), soundId.c_str(), volume, pitch);
    }

    bool queryInventory(const std::string& playerName, MantleInventoryQueryCallback cb, void* userData) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, queryInventory) + sizeof(api_->queryInventory) || !api_->queryInventory) return false;
        return api_->queryInventory(playerName.c_str(), cb, userData);
    }

    bool clearItem(const std::string& playerName, const std::string& itemId, int32_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, clearItem) + sizeof(api_->clearItem) || !api_->clearItem) return false;
        return api_->clearItem(playerName.c_str(), itemId.c_str(), maxCount);
    }

    bool getHeldItem(const std::string& playerName, MantleSlotItem* outItem) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getHeldItem) + sizeof(api_->getHeldItem) || !api_->getHeldItem) return false;
        return api_->getHeldItem(playerName.c_str(), outItem);
    }

    bool getSlotItem(const std::string& playerName, MantleInventorySlotType container, int32_t slot, MantleSlotItem* outItem) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getSlotItem) + sizeof(api_->getSlotItem) || !api_->getSlotItem) return false;
        return api_->getSlotItem(playerName.c_str(), container, slot, outItem);
    }

    bool setSlotItem(const std::string& playerName, MantleInventorySlotType container, int32_t slot, const MantleItemStack* item) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setSlotItem) + sizeof(api_->setSlotItem) || !api_->setSlotItem) return false;
        return api_->setSlotItem(playerName.c_str(), container, slot, item);
    }

    bool clearInventory(const std::string& playerName, bool includeArmor, bool includeOffhand) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, clearInventory) + sizeof(api_->clearInventory) || !api_->clearInventory) return false;
        return api_->clearInventory(playerName.c_str(), includeArmor, includeOffhand);
    }

    bool syncInventory(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, syncInventory) + sizeof(api_->syncInventory) || !api_->syncInventory) return false;
        return api_->syncInventory(playerName.c_str());
    }

    size_t queryInventorySync(const std::string& playerName, MantleSlotItem* outArray, size_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, queryInventorySync) + sizeof(api_->queryInventorySync) || !api_->queryInventorySync) return 0;
        return api_->queryInventorySync(playerName.c_str(), outArray, maxCount);
    }

    bool setImmobile(const std::string& playerName, bool immobile) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setImmobile) + sizeof(api_->setImmobile) || !api_->setImmobile) return false;
        return api_->setImmobile(playerName.c_str(), immobile);
    }

    bool setScale(const std::string& playerName, float scale) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setScale) + sizeof(api_->setScale) || !api_->setScale) return false;
        return api_->setScale(playerName.c_str(), scale);
    }

    bool hidePlayerFrom(const std::string& targetPlayer, const std::string& viewerPlayer, bool hidden) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, hidePlayerFrom) + sizeof(api_->hidePlayerFrom) || !api_->hidePlayerFrom) return false;
        return api_->hidePlayerFrom(targetPlayer.c_str(), viewerPlayer.c_str(), hidden);
    }

    bool setMaxHealth(const std::string& playerName, float maxHealth) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setMaxHealth) + sizeof(api_->setMaxHealth) || !api_->setMaxHealth) return false;
        return api_->setMaxHealth(playerName.c_str(), maxHealth);
    }

    bool setRespawnPos(const std::string& playerName, const std::string& dimension, double x, double y, double z) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setRespawnPos) + sizeof(api_->setRespawnPos) || !api_->setRespawnPos) return false;
        return api_->setRespawnPos(playerName.c_str(), dimension.c_str(), x, y, z);
    }

    bool broadcastMessage(const std::string& message) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, broadcastMessage) + sizeof(api_->broadcastMessage) || !api_->broadcastMessage) return false;
        return api_->broadcastMessage(message.c_str());
    }

    bool getXuidByName(const std::string& playerName, char* outXuid, size_t bufSize) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getXuidByName) + sizeof(api_->getXuidByName) || !api_->getXuidByName) return false;
        return api_->getXuidByName(playerName.c_str(), outXuid, bufSize);
    }

    bool getNameByXuid(const std::string& xuid, char* outName, size_t bufSize) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getNameByXuid) + sizeof(api_->getNameByXuid) || !api_->getNameByXuid) return false;
        return api_->getNameByXuid(xuid.c_str(), outName, bufSize);
    }

    bool banPlayer(const std::string& nameOrXuid, const std::string& reason, int64_t expiresAtEpochSec, const std::string& source) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, banPlayer) + sizeof(api_->banPlayer) || !api_->banPlayer) return false;
        return api_->banPlayer(nameOrXuid.c_str(), reason.c_str(), expiresAtEpochSec, source.c_str());
    }

    bool banIp(const std::string& ipAddress, const std::string& reason, int64_t expiresAtEpochSec, const std::string& source) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, banIp) + sizeof(api_->banIp) || !api_->banIp) return false;
        return api_->banIp(ipAddress.c_str(), reason.c_str(), expiresAtEpochSec, source.c_str());
    }

    bool unbanPlayer(const std::string& nameOrXuidOrIp) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, unbanPlayer) + sizeof(api_->unbanPlayer) || !api_->unbanPlayer) return false;
        return api_->unbanPlayer(nameOrXuidOrIp.c_str());
    }

    bool isBanned(const std::string& nameOrXuidOrIp, char* outReason, size_t bufSize) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isBanned) + sizeof(api_->isBanned) || !api_->isBanned) return false;
        return api_->isBanned(nameOrXuidOrIp.c_str(), outReason, bufSize);
    }

    bool setWhitelistEnabled(bool enabled) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setWhitelistEnabled) + sizeof(api_->setWhitelistEnabled) || !api_->setWhitelistEnabled) return false;
        return api_->setWhitelistEnabled(enabled);
    }

    bool isWhitelistEnabled() const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isWhitelistEnabled) + sizeof(api_->isWhitelistEnabled) || !api_->isWhitelistEnabled) return false;
        return api_->isWhitelistEnabled();
    }

    bool setWhitelisted(const std::string& playerName, const std::string& xuid, bool whitelisted) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setWhitelisted) + sizeof(api_->setWhitelisted) || !api_->setWhitelisted) return false;
        return api_->setWhitelisted(playerName.c_str(), xuid.c_str(), whitelisted);
    }

    bool isWhitelisted(const std::string& nameOrXuid) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isWhitelisted) + sizeof(api_->isWhitelisted) || !api_->isWhitelisted) return false;
        return api_->isWhitelisted(nameOrXuid.c_str());
    }

    bool setItemCooldown(const std::string& playerName, const std::string& category, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setItemCooldown) + sizeof(api_->setItemCooldown) || !api_->setItemCooldown) return false;
        return api_->setItemCooldown(playerName.c_str(), category.c_str(), ticks);
    }

    int32_t getItemCooldown(const std::string& playerName, const std::string& category) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getItemCooldown) + sizeof(api_->getItemCooldown) || !api_->getItemCooldown) return 0;
        return api_->getItemCooldown(playerName.c_str(), category.c_str());
    }

    bool setInputPermissions(const std::string& playerName, uint32_t permissionMask, bool enabled) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setInputPermissions) + sizeof(api_->setInputPermissions) || !api_->setInputPermissions) return false;
        return api_->setInputPermissions(playerName.c_str(), permissionMask, enabled);
    }

    bool getTargetBlockExact(const std::string& playerName, double maxDistance, bool includeFluids, MantleBlockRaycastHit* outHit) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getTargetBlockExact) + sizeof(api_->getTargetBlockExact) || !api_->getTargetBlockExact) return false;
        return api_->getTargetBlockExact(playerName.c_str(), maxDistance, includeFluids, outHit);
    }

    bool getTargetEntity(const std::string& playerName, double maxDistance, MantleEntityRaycastHit* outHit) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getTargetEntity) + sizeof(api_->getTargetEntity) || !api_->getTargetEntity) return false;
        return api_->getTargetEntity(playerName.c_str(), maxDistance, outHit);
    }

    bool giveItemWithFlags(const std::string& playerName, const MantleItemStack* item, const MantleItemAdventureFlags* flags) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, giveItemWithFlags) + sizeof(api_->giveItemWithFlags) || !api_->giveItemWithFlags) return false;
        return api_->giveItemWithFlags(playerName.c_str(), item, flags);
    }

    bool getEquippedItem(const std::string& playerName, MantleEquipmentSlot slot, MantleSlotItem* outItem) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getEquippedItem) + sizeof(api_->getEquippedItem) || !api_->getEquippedItem) return false;
        return api_->getEquippedItem(playerName.c_str(), slot, outItem);
    }

    bool setEquippedItem(const std::string& playerName, MantleEquipmentSlot slot, const MantleItemStack* item) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setEquippedItem) + sizeof(api_->setEquippedItem) || !api_->setEquippedItem) return false;
        return api_->setEquippedItem(playerName.c_str(), slot, item);
    }

    size_t getInventoryContents(const std::string& playerName, MantleSlotItem* out36, size_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getInventoryContents) + sizeof(api_->getInventoryContents) || !api_->getInventoryContents) return 0;
        return api_->getInventoryContents(playerName.c_str(), out36, maxCount);
    }

    bool setInventoryContents(const std::string& playerName, const MantleItemStack* items, size_t count) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setInventoryContents) + sizeof(api_->setInventoryContents) || !api_->setInventoryContents) return false;
        return api_->setInventoryContents(playerName.c_str(), items, count);
    }

    size_t getArmorContents(const std::string& playerName, MantleSlotItem* out4) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getArmorContents) + sizeof(api_->getArmorContents) || !api_->getArmorContents) return 0;
        return api_->getArmorContents(playerName.c_str(), out4);
    }

    bool setArmorContents(const std::string& playerName, const MantleItemStack* armor4) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setArmorContents) + sizeof(api_->setArmorContents) || !api_->setArmorContents) return false;
        return api_->setArmorContents(playerName.c_str(), armor4);
    }

    bool resendChunksInRadius(const std::string& playerName, int32_t chunkRadius) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, resendChunksInRadius) + sizeof(api_->resendChunksInRadius) || !api_->resendChunksInRadius) return false;
        return api_->resendChunksInRadius(playerName.c_str(), chunkRadius);
    }

    bool setItemCooldownNative(const std::string& playerName, const std::string& category, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setItemCooldownNative) + sizeof(api_->setItemCooldownNative) || !api_->setItemCooldownNative) return false;
        return api_->setItemCooldownNative(playerName.c_str(), category.c_str(), ticks);
    }

    int32_t getItemCooldownNative(const std::string& playerName, const std::string& category) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getItemCooldownNative) + sizeof(api_->getItemCooldownNative) || !api_->getItemCooldownNative) return 0;
        return api_->getItemCooldownNative(playerName.c_str(), category.c_str());
    }

    bool setPlayerListed(const std::string& targetPlayer, const std::string& viewerPlayer, bool listed) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPlayerListed) + sizeof(api_->setPlayerListed) || !api_->setPlayerListed) return false;
        return api_->setPlayerListed(targetPlayer.c_str(), viewerPlayer.c_str(), listed);
    }

    bool getAllowFlight(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getAllowFlight) + sizeof(api_->getAllowFlight) || !api_->getAllowFlight) return false;
        return api_->getAllowFlight(playerName.c_str());
    }

    float getWalkSpeed(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getWalkSpeed) + sizeof(api_->getWalkSpeed) || !api_->getWalkSpeed) return 0;
        return api_->getWalkSpeed(playerName.c_str());
    }

    float getFlySpeed(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getFlySpeed) + sizeof(api_->getFlySpeed) || !api_->getFlySpeed) return 0;
        return api_->getFlySpeed(playerName.c_str());
    }

    std::string getClientVersion(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getClientVersion) + sizeof(api_->getClientVersion) || !api_->getClientVersion) return {};
        char buf[4096] = {};
        const size_t n = api_->getClientVersion(playerName.c_str(), buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    int32_t getExpToLevel(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getExpToLevel) + sizeof(api_->getExpToLevel) || !api_->getExpToLevel) return 0;
        return api_->getExpToLevel(playerName.c_str());
    }

    bool giveExpLevels(const std::string& playerName, int32_t levels) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, giveExpLevels) + sizeof(api_->giveExpLevels) || !api_->giveExpLevels) return false;
        return api_->giveExpLevels(playerName.c_str(), levels);
    }

    bool playSoundAtToPlayer(const std::string& playerName, const std::string& soundId, double x, double y, double z, float volume, float pitch) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, playSoundAtToPlayer) + sizeof(api_->playSoundAtToPlayer) || !api_->playSoundAtToPlayer) return false;
        return api_->playSoundAtToPlayer(playerName.c_str(), soundId.c_str(), x, y, z, volume, pitch);
    }

    bool sendFakeExperience(const std::string& playerName, int32_t fakeLevel, float fakeProgress) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendFakeExperience) + sizeof(api_->sendFakeExperience) || !api_->sendFakeExperience) return false;
        return api_->sendFakeExperience(playerName.c_str(), fakeLevel, fakeProgress);
    }

    bool sendFakeHealth(const std::string& playerName, float fakeHealth, float fakeMaxHealth) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendFakeHealth) + sizeof(api_->sendFakeHealth) || !api_->sendFakeHealth) return false;
        return api_->sendFakeHealth(playerName.c_str(), fakeHealth, fakeMaxHealth);
    }

    bool sendEquipmentChange(const std::string& viewerPlayer, int64_t entityUniqueId, MantleEquipmentSlot slot, const MantleItemStack* fakeItem) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendEquipmentChange) + sizeof(api_->sendEquipmentChange) || !api_->sendEquipmentChange) return false;
        return api_->sendEquipmentChange(viewerPlayer.c_str(), entityUniqueId, slot, fakeItem);
    }

    bool sendSignChange(const std::string& viewerPlayer, int32_t x, int32_t y, int32_t z, bool backSide, const std::string& text) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendSignChange) + sizeof(api_->sendSignChange) || !api_->sendSignChange) return false;
        return api_->sendSignChange(viewerPlayer.c_str(), x, y, z, backSide, text.c_str());
    }

    bool attackEntity(const std::string& playerName, int64_t targetUniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, attackEntity) + sizeof(api_->attackEntity) || !api_->attackEntity) return false;
        return api_->attackEntity(playerName.c_str(), targetUniqueId);
    }

    bool breakBlockAsPlayer(const std::string& playerName, const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, breakBlockAsPlayer) + sizeof(api_->breakBlockAsPlayer) || !api_->breakBlockAsPlayer) return false;
        return api_->breakBlockAsPlayer(playerName.c_str(), dimension.c_str(), x, y, z);
    }

    bool dropPlayerItem(const std::string& playerName, bool dropAll) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, dropPlayerItem) + sizeof(api_->dropPlayerItem) || !api_->dropPlayerItem) return false;
        return api_->dropPlayerItem(playerName.c_str(), dropAll);
    }

    bool openEnderChest(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, openEnderChest) + sizeof(api_->openEnderChest) || !api_->openEnderChest) return false;
        return api_->openEnderChest(playerName.c_str());
    }

    int32_t getOpenContainerType(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getOpenContainerType) + sizeof(api_->getOpenContainerType) || !api_->getOpenContainerType) return 0;
        return api_->getOpenContainerType(playerName.c_str());
    }

    bool getCursorItem(const std::string& playerName, MantleSlotItem* outItem) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getCursorItem) + sizeof(api_->getCursorItem) || !api_->getCursorItem) return false;
        return api_->getCursorItem(playerName.c_str(), outItem);
    }

    bool setCursorItem(const std::string& playerName, const MantleItemStack* item) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setCursorItem) + sizeof(api_->setCursorItem) || !api_->setCursorItem) return false;
        return api_->setCursorItem(playerName.c_str(), item);
    }

    bool updateInventorySlot(const std::string& playerName, int32_t slot, const MantleItemStack* item) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, updateInventorySlot) + sizeof(api_->updateInventorySlot) || !api_->updateInventorySlot) return false;
        return api_->updateInventorySlot(playerName.c_str(), slot, item);
    }

    bool getExtendedMovementFlags(const std::string& playerName, bool* outInLava, bool* outInRain, bool* outInPowderSnow, bool* outIsClimbing) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getExtendedMovementFlags) + sizeof(api_->getExtendedMovementFlags) || !api_->getExtendedMovementFlags) return false;
        return api_->getExtendedMovementFlags(playerName.c_str(), outInLava, outInRain, outInPowderSnow, outIsClimbing);
    }

    bool getLastDeathLocation(const std::string& nameOrXuid, char* outDim, size_t dimSize, double* outX, double* outY, double* outZ) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getLastDeathLocation) + sizeof(api_->getLastDeathLocation) || !api_->getLastDeathLocation) return false;
        return api_->getLastDeathLocation(nameOrXuid.c_str(), outDim, dimSize, outX, outY, outZ);
    }

    bool sendPlayerParticle(const std::string& playerName, const std::string& particleId, double x, double y, double z, const std::string& molangVarsJson) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendPlayerParticle) + sizeof(api_->sendPlayerParticle) || !api_->sendPlayerParticle) return false;
        return api_->sendPlayerParticle(playerName.c_str(), particleId.c_str(), x, y, z, molangVarsJson.c_str());
    }

    bool setRespawnPositionEx(const std::string& playerName, const std::string& dimension, double x, double y, double z, bool forced, bool isRespawnAnchor) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setRespawnPositionEx) + sizeof(api_->setRespawnPositionEx) || !api_->setRespawnPositionEx) return false;
        return api_->setRespawnPositionEx(playerName.c_str(), dimension.c_str(), x, y, z, forced, isRespawnAnchor);
    }

    float getAbsorption(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getAbsorption) + sizeof(api_->getAbsorption) || !api_->getAbsorption) return 0;
        return api_->getAbsorption(playerName.c_str());
    }

    bool setAbsorption(const std::string& playerName, float absorption) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setAbsorption) + sizeof(api_->setAbsorption) || !api_->setAbsorption) return false;
        return api_->setAbsorption(playerName.c_str(), absorption);
    }

    int32_t getRemainingAir(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getRemainingAir) + sizeof(api_->getRemainingAir) || !api_->getRemainingAir) return 0;
        return api_->getRemainingAir(playerName.c_str());
    }

    bool setRemainingAir(const std::string& playerName, int32_t airTicks) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setRemainingAir) + sizeof(api_->setRemainingAir) || !api_->setRemainingAir) return false;
        return api_->setRemainingAir(playerName.c_str(), airTicks);
    }

    float getFallDistance(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getFallDistance) + sizeof(api_->getFallDistance) || !api_->getFallDistance) return 0;
        return api_->getFallDistance(playerName.c_str());
    }

    bool setFallDistance(const std::string& playerName, float fallDistance) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setFallDistance) + sizeof(api_->setFallDistance) || !api_->setFallDistance) return false;
        return api_->setFallDistance(playerName.c_str(), fallDistance);
    }

    bool getRespawnPos(const std::string& playerName, char* outDim, size_t dimSize, double* outX, double* outY, double* outZ) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getRespawnPos) + sizeof(api_->getRespawnPos) || !api_->getRespawnPos) return false;
        return api_->getRespawnPos(playerName.c_str(), outDim, dimSize, outX, outY, outZ);
    }

    bool stopSound(const std::string& playerName, const std::string& soundId) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, stopSound) + sizeof(api_->stopSound) || !api_->stopSound) return false;
        return api_->stopSound(playerName.c_str(), soundId.c_str());
    }

    bool stopAllSounds(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, stopAllSounds) + sizeof(api_->stopAllSounds) || !api_->stopAllSounds) return false;
        return api_->stopAllSounds(playerName.c_str());
    }

    bool swapInventorySlots(const std::string& playerName, int32_t slotA, int32_t slotB) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, swapInventorySlots) + sizeof(api_->swapInventorySlots) || !api_->swapInventorySlots) return false;
        return api_->swapInventorySlots(playerName.c_str(), slotA, slotB);
    }

    bool isOnFire(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isOnFire) + sizeof(api_->isOnFire) || !api_->isOnFire) return false;
        return api_->isOnFire(playerName.c_str());
    }

    bool isEmoting(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isEmoting) + sizeof(api_->isEmoting) || !api_->isEmoting) return false;
        return api_->isEmoting(playerName.c_str());
    }

    bool resetLevel(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, resetLevel) + sizeof(api_->resetLevel) || !api_->resetLevel) return false;
        return api_->resetLevel(playerName.c_str());
    }

    int32_t getTotalXp(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getTotalXp) + sizeof(api_->getTotalXp) || !api_->getTotalXp) return 0;
        return api_->getTotalXp(playerName.c_str());
    }

    bool healPlayer(const std::string& playerName, float amount) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, healPlayer) + sizeof(api_->healPlayer) || !api_->healPlayer) return false;
        return api_->healPlayer(playerName.c_str(), amount);
    }

    bool resetPlayerHealth(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, resetPlayerHealth) + sizeof(api_->resetPlayerHealth) || !api_->resetPlayerHealth) return false;
        return api_->resetPlayerHealth(playerName.c_str());
    }

    bool isBlocking(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isBlocking) + sizeof(api_->isBlocking) || !api_->isBlocking) return false;
        return api_->isBlocking(playerName.c_str());
    }

    bool isUsingItem(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isUsingItem) + sizeof(api_->isUsingItem) || !api_->isUsingItem) return false;
        return api_->isUsingItem(playerName.c_str());
    }

    bool getItemInUse(const std::string& playerName, MantleSlotItem* outItem) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getItemInUse) + sizeof(api_->getItemInUse) || !api_->getItemInUse) return false;
        return api_->getItemInUse(playerName.c_str(), outItem);
    }

    bool setCompassTarget(const std::string& playerName, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setCompassTarget) + sizeof(api_->setCompassTarget) || !api_->setCompassTarget) return false;
        return api_->setCompassTarget(playerName.c_str(), x, y, z);
    }

    bool setSleepingIgnored(const std::string& playerName, bool ignored) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setSleepingIgnored) + sizeof(api_->setSleepingIgnored) || !api_->setSleepingIgnored) return false;
        return api_->setSleepingIgnored(playerName.c_str(), ignored);
    }

    bool playMusic(const std::string& playerName, const std::string& trackId, float volume, float fadeSec, bool loop) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, playMusic) + sizeof(api_->playMusic) || !api_->playMusic) return false;
        return api_->playMusic(playerName.c_str(), trackId.c_str(), volume, fadeSec, loop);
    }

    bool queueMusic(const std::string& playerName, const std::string& trackId, float volume, float fadeSec, bool loop) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, queueMusic) + sizeof(api_->queueMusic) || !api_->queueMusic) return false;
        return api_->queueMusic(playerName.c_str(), trackId.c_str(), volume, fadeSec, loop);
    }

    bool stopMusic(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, stopMusic) + sizeof(api_->stopMusic) || !api_->stopMusic) return false;
        return api_->stopMusic(playerName.c_str());
    }

    bool sleep(const std::string& playerName, int32_t x, int32_t y, int32_t z, bool force) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sleep) + sizeof(api_->sleep) || !api_->sleep) return false;
        return api_->sleep(playerName.c_str(), x, y, z, force);
    }

    bool wakeup(const std::string& playerName, bool setSpawn) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, wakeup) + sizeof(api_->wakeup) || !api_->wakeup) return false;
        return api_->wakeup(playerName.c_str(), setSpawn);
    }

    bool sendBlockDamage(const std::string& viewerName, int32_t x, int32_t y, int32_t z, float progress) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendBlockDamage) + sizeof(api_->sendBlockDamage) || !api_->sendBlockDamage) return false;
        return api_->sendBlockDamage(viewerName.c_str(), x, y, z, progress);
    }

    bool setSprinting(const std::string& playerName, bool sprinting) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setSprinting) + sizeof(api_->setSprinting) || !api_->setSprinting) return false;
        return api_->setSprinting(playerName.c_str(), sprinting);
    }

    bool setSneaking(const std::string& playerName, bool sneaking) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setSneaking) + sizeof(api_->setSneaking) || !api_->setSneaking) return false;
        return api_->setSneaking(playerName.c_str(), sneaking);
    }

    bool sendHurtAnimation(const std::string& playerName, float yaw) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendHurtAnimation) + sizeof(api_->sendHurtAnimation) || !api_->sendHurtAnimation) return false;
        return api_->sendHurtAnimation(playerName.c_str(), yaw);
    }

    bool playPickupAnimation(const std::string& viewerName, int64_t itemEntityId, int64_t collectorId) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, playPickupAnimation) + sizeof(api_->playPickupAnimation) || !api_->playPickupAnimation) return false;
        return api_->playPickupAnimation(viewerName.c_str(), itemEntityId, collectorId);
    }

    bool setFreezeTicks(const std::string& playerName, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setFreezeTicks) + sizeof(api_->setFreezeTicks) || !api_->setFreezeTicks) return false;
        return api_->setFreezeTicks(playerName.c_str(), ticks);
    }

    int32_t getFreezeTicks(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getFreezeTicks) + sizeof(api_->getFreezeTicks) || !api_->getFreezeTicks) return 0;
        return api_->getFreezeTicks(playerName.c_str());
    }

    bool setPortalCooldown(const std::string& playerName, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPortalCooldown) + sizeof(api_->setPortalCooldown) || !api_->setPortalCooldown) return false;
        return api_->setPortalCooldown(playerName.c_str(), ticks);
    }

    int32_t getPortalCooldown(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPortalCooldown) + sizeof(api_->getPortalCooldown) || !api_->getPortalCooldown) return 0;
        return api_->getPortalCooldown(playerName.c_str());
    }

    bool swingMainHand(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, swingMainHand) + sizeof(api_->swingMainHand) || !api_->swingMainHand) return false;
        return api_->swingMainHand(playerName.c_str());
    }

    bool isPlayerSleeping(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isPlayerSleeping) + sizeof(api_->isPlayerSleeping) || !api_->isPlayerSleeping) return false;
        return api_->isPlayerSleeping(playerName.c_str());
    }

    bool getBedLocation(const std::string& playerName, char* outDim, size_t dimSize, int32_t* outX, int32_t* outY, int32_t* outZ) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getBedLocation) + sizeof(api_->getBedLocation) || !api_->getBedLocation) return false;
        return api_->getBedLocation(playerName.c_str(), outDim, dimSize, outX, outY, outZ);
    }

    bool setPlayerVisualFire(const std::string& playerName, bool visualFire) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPlayerVisualFire) + sizeof(api_->setPlayerVisualFire) || !api_->setPlayerVisualFire) return false;
        return api_->setPlayerVisualFire(playerName.c_str(), visualFire);
    }

    float getPlayerEyeHeight(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPlayerEyeHeight) + sizeof(api_->getPlayerEyeHeight) || !api_->getPlayerEyeHeight) return 0;
        return api_->getPlayerEyeHeight(playerName.c_str());
    }

    bool showElderGuardian(const std::string& playerName, bool silent) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, showElderGuardian) + sizeof(api_->showElderGuardian) || !api_->showElderGuardian) return false;
        return api_->showElderGuardian(playerName.c_str(), silent);
    }

    bool showWinScreen(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, showWinScreen) + sizeof(api_->showWinScreen) || !api_->showWinScreen) return false;
        return api_->showWinScreen(playerName.c_str());
    }

    bool playTotemEffect(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, playTotemEffect) + sizeof(api_->playTotemEffect) || !api_->playTotemEffect) return false;
        return api_->playTotemEffect(playerName.c_str());
    }

    bool setPlayerFireImmune(const std::string& playerName, bool immune) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPlayerFireImmune) + sizeof(api_->setPlayerFireImmune) || !api_->setPlayerFireImmune) return false;
        return api_->setPlayerFireImmune(playerName.c_str(), immune);
    }

    int32_t getHeldItemCooldown(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getHeldItemCooldown) + sizeof(api_->getHeldItemCooldown) || !api_->getHeldItemCooldown) return 0;
        return api_->getHeldItemCooldown(playerName.c_str());
    }

    bool setCameraTargetEntity(const std::string& playerName, int64_t targetEntityId) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setCameraTargetEntity) + sizeof(api_->setCameraTargetEntity) || !api_->setCameraTargetEntity) return false;
        return api_->setCameraTargetEntity(playerName.c_str(), targetEntityId);
    }

    bool clearCameraTarget(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, clearCameraTarget) + sizeof(api_->clearCameraTarget) || !api_->clearCameraTarget) return false;
        return api_->clearCameraTarget(playerName.c_str());
    }

    int32_t getPlayerClientPort(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPlayerClientPort) + sizeof(api_->getPlayerClientPort) || !api_->getPlayerClientPort) return 0;
        return api_->getPlayerClientPort(playerName.c_str());
    }

    float getEffectiveAttackDamage(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getEffectiveAttackDamage) + sizeof(api_->getEffectiveAttackDamage) || !api_->getEffectiveAttackDamage) return 0;
        return api_->getEffectiveAttackDamage(playerName.c_str());
    }

    int32_t getTimeSinceRest(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getTimeSinceRest) + sizeof(api_->getTimeSinceRest) || !api_->getTimeSinceRest) return 0;
        return api_->getTimeSinceRest(playerName.c_str());
    }

    bool resetTimeSinceRest(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, resetTimeSinceRest) + sizeof(api_->resetTimeSinceRest) || !api_->resetTimeSinceRest) return false;
        return api_->resetTimeSinceRest(playerName.c_str());
    }

    int32_t getPlayerRemainingAir(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPlayerRemainingAir) + sizeof(api_->getPlayerRemainingAir) || !api_->getPlayerRemainingAir) return 0;
        return api_->getPlayerRemainingAir(playerName.c_str());
    }

    bool setPlayerMaxAir(const std::string& playerName, int32_t maxAirTicks) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPlayerMaxAir) + sizeof(api_->setPlayerMaxAir) || !api_->setPlayerMaxAir) return false;
        return api_->setPlayerMaxAir(playerName.c_str(), maxAirTicks);
    }

    size_t getPlayerPingHistory(const std::string& playerName, int32_t* outSamples, size_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPlayerPingHistory) + sizeof(api_->getPlayerPingHistory) || !api_->getPlayerPingHistory) return 0;
        return api_->getPlayerPingHistory(playerName.c_str(), outSamples, maxCount);
    }

    double getPingJitterMs(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPingJitterMs) + sizeof(api_->getPingJitterMs) || !api_->getPingJitterMs) return 0;
        return api_->getPingJitterMs(playerName.c_str());
    }

    bool giveEffectsBatch(const std::string& playerName, const char* const* effectIds, const int32_t* durationsSec, const int32_t* amplifiers, size_t count) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, giveEffectsBatch) + sizeof(api_->giveEffectsBatch) || !api_->giveEffectsBatch) return false;
        return api_->giveEffectsBatch(playerName.c_str(), effectIds, durationsSec, amplifiers, count);
    }

    bool setPlayerFreezeImmune(const std::string& playerName, bool immune) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPlayerFreezeImmune) + sizeof(api_->setPlayerFreezeImmune) || !api_->setPlayerFreezeImmune) return false;
        return api_->setPlayerFreezeImmune(playerName.c_str(), immune);
    }

    bool setPlayerRegenMultiplier(const std::string& playerName, float multiplier) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPlayerRegenMultiplier) + sizeof(api_->setPlayerRegenMultiplier) || !api_->setPlayerRegenMultiplier) return false;
        return api_->setPlayerRegenMultiplier(playerName.c_str(), multiplier);
    }
