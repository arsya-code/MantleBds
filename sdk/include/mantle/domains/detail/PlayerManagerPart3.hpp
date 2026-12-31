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

    std::optional<uint32_t> getInputPermissions(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getInputPermissions), &MantlePlayerApi::getInputPermissions)) return std::nullopt;
        uint32_t mask = 0;
        if (!api_->getInputPermissions(playerName.c_str(), &mask)) return std::nullopt;
        return mask;
    }

    bool isPlayerFireImmune(const std::string& playerName) const {
        return detail::hasFn(api_, offsetof(MantlePlayerApi, isPlayerFireImmune), &MantlePlayerApi::isPlayerFireImmune) &&
               api_->isPlayerFireImmune(playerName.c_str());
    }

    bool isPlayerFreezeImmune(const std::string& playerName) const {
        return detail::hasFn(api_, offsetof(MantlePlayerApi, isPlayerFreezeImmune), &MantlePlayerApi::isPlayerFreezeImmune) &&
               api_->isPlayerFreezeImmune(playerName.c_str());
    }

    float getPlayerRegenMultiplier(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlayerRegenMultiplier), &MantlePlayerApi::getPlayerRegenMultiplier)) return 1.0f;
        return api_->getPlayerRegenMultiplier(playerName.c_str());
    }

    int32_t getPlayerMaxAir(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlayerMaxAir), &MantlePlayerApi::getPlayerMaxAir)) return 300;
        return api_->getPlayerMaxAir(playerName.c_str());
    }

    int64_t getCameraTargetEntity(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getCameraTargetEntity), &MantlePlayerApi::getCameraTargetEntity)) return 0;
        return api_->getCameraTargetEntity(playerName.c_str());
    }

    bool teleportAsync(const std::string& playerName, const std::string& dimension,
                       double x, double y, double z, float yaw = 0.0f, float pitch = 0.0f,
                       std::function<void(const std::string&, bool)> cb = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, teleportAsync), &MantlePlayerApi::teleportAsync)) return false;
        if (!cb) {
            return api_->teleportAsync(playerName.c_str(), dimension.c_str(), x, y, z, yaw, pitch, nullptr, nullptr, nullptr);
        }
        using FnT = std::function<void(const std::string&, bool)>;
        auto* heapFn = new FnT(std::move(cb));
        bool ok = api_->teleportAsync(
            playerName.c_str(), dimension.c_str(), x, y, z, yaw, pitch,
            [](const char* name, bool success, void* ud) {
                if (ud) (*static_cast<FnT*>(ud))(name ? name : "", success);
            },
            heapFn,
            [](void* ud) { delete static_cast<FnT*>(ud); });
        if (!ok) delete heapFn;
        return ok;
    }

    bool canSeePlayer(const std::string& viewerPlayer, const std::string& targetPlayer) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, canSeePlayer), &MantlePlayerApi::canSeePlayer)) return true;
        return api_->canSeePlayer(viewerPlayer.c_str(), targetPlayer.c_str());
    }

    bool canSeeEntity(const std::string& viewerPlayer, int64_t entityUniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, canSeeEntity), &MantlePlayerApi::canSeeEntity)) return true;
        return api_->canSeeEntity(viewerPlayer.c_str(), entityUniqueId);
    }

    bool isPlayerListed(const std::string& targetPlayer, const std::string& viewerPlayer) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isPlayerListed), &MantlePlayerApi::isPlayerListed)) return true;
        return api_->isPlayerListed(targetPlayer.c_str(), viewerPlayer.c_str());
    }

    bool getOfflinePlayerLocation(const std::string& nameOrXuid, std::string& outDim,
                                  double& outX, double& outY, double& outZ) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOfflinePlayerLocation), &MantlePlayerApi::getOfflinePlayerLocation)) return false;
        std::string dimBuf(64, '\0');
        if (!api_->getOfflinePlayerLocation(nameOrXuid.c_str(), dimBuf.data(), dimBuf.size(), &outX, &outY, &outZ)) {
            return false;
        }
        dimBuf.resize(std::strlen(dimBuf.c_str()));
        outDim = std::move(dimBuf);
        return true;
    }

    std::optional<MantleBanInfo> getBanInfo(const std::string& nameOrXuidOrIp) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getBanInfo), &MantlePlayerApi::getBanInfo)) return std::nullopt;
        MantleBanInfo info{};
        info.structSize = sizeof(MantleBanInfo);
        if (!api_->getBanInfo(nameOrXuidOrIp.c_str(), &info)) return std::nullopt;
        return info;
    }

    std::vector<std::string> getKnownPlayers() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getKnownPlayers), &MantlePlayerApi::getKnownPlayers)) return out;
        api_->getKnownPlayers(&PlayerManager::collectStringVisitor, &out);
        return out;
    }

    bool setNameTagFor(const std::string& targetPlayer, const std::string& viewerPlayer, const std::string& nameTag) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setNameTagFor), &MantlePlayerApi::setNameTagFor)) return false;
        return api_->setNameTagFor(targetPlayer.c_str(), viewerPlayer.c_str(), nameTag.c_str());
    }

    bool clearNameTagFor(const std::string& targetPlayer, const std::string& viewerPlayer) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, clearNameTagFor), &MantlePlayerApi::clearNameTagFor)) return false;
        return api_->clearNameTagFor(targetPlayer.c_str(), viewerPlayer.c_str());
    }

    std::string getNameTagFor(const std::string& targetPlayer, const std::string& viewerPlayer) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getNameTagFor), &MantlePlayerApi::getNameTagFor)) return {};
        return detail::readCStringTwoCall([this, &targetPlayer, &viewerPlayer](char* buf, size_t cap) {
            return api_->getNameTagFor(targetPlayer.c_str(), viewerPlayer.c_str(), buf, cap);
        });
    }

    bool setInventoryHidden(const std::string& playerName, bool hidden) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setInventoryHidden), &MantlePlayerApi::setInventoryHidden)) return false;
        return api_->setInventoryHidden(playerName.c_str(), hidden);
    }

    bool isInventoryHidden(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isInventoryHidden), &MantlePlayerApi::isInventoryHidden)) return false;
        return api_->isInventoryHidden(playerName.c_str());
    }

    std::optional<MantleSlotItem> getEnderChestSlot(const std::string& playerName, int32_t slot) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getEnderChestSlot), &MantlePlayerApi::getEnderChestSlot)) return std::nullopt;
        MantleSlotItem out{};
        if (!api_->getEnderChestSlot(playerName.c_str(), slot, &out)) return std::nullopt;
        return out;
    }

    bool setEnderChestSlot(const std::string& playerName, int32_t slot, const MantleItemStack* item) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setEnderChestSlot), &MantlePlayerApi::setEnderChestSlot)) return false;
        return api_->setEnderChestSlot(playerName.c_str(), slot, item);
    }

    std::vector<MantleSlotItem> getEnderChestContents(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getEnderChestContents), &MantlePlayerApi::getEnderChestContents)) return {};
        std::vector<MantleSlotItem> out(27);
        size_t n = api_->getEnderChestContents(playerName.c_str(), out.data(), out.size());
        if (n < out.size()) out.resize(n);
        return out;
    }

    bool setEnderChestContents(const std::string& playerName, const std::vector<MantleItemStack>& items) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setEnderChestContents), &MantlePlayerApi::setEnderChestContents)) return false;
        return api_->setEnderChestContents(playerName.c_str(), items.empty() ? nullptr : items.data(), items.size());
    }

    bool clearEnderChest(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, clearEnderChest), &MantlePlayerApi::clearEnderChest)) return false;
        return api_->clearEnderChest(playerName.c_str());
    }

    std::vector<MantleSlotItem> getOfflinePlayerInventory(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOfflinePlayerInventory), &MantlePlayerApi::getOfflinePlayerInventory)) return {};
        std::vector<MantleSlotItem> out(36);
        size_t n = api_->getOfflinePlayerInventory(nameOrXuid.c_str(), out.data(), out.size());
        if (n < out.size()) out.resize(n);
        return out;
    }

    bool setOfflinePlayerInventory(const std::string& nameOrXuid, const std::vector<MantleItemStack>& items) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setOfflinePlayerInventory), &MantlePlayerApi::setOfflinePlayerInventory)) return false;
        return api_->setOfflinePlayerInventory(nameOrXuid.c_str(), items.empty() ? nullptr : items.data(), items.size());
    }

    std::vector<MantleSlotItem> getOfflinePlayerEnderChest(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOfflinePlayerEnderChest), &MantlePlayerApi::getOfflinePlayerEnderChest)) return {};
        std::vector<MantleSlotItem> out(27);
        size_t n = api_->getOfflinePlayerEnderChest(nameOrXuid.c_str(), out.data(), out.size());
        if (n < out.size()) out.resize(n);
        return out;
    }

    bool setOfflinePlayerEnderChest(const std::string& nameOrXuid, const std::vector<MantleItemStack>& items) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setOfflinePlayerEnderChest), &MantlePlayerApi::setOfflinePlayerEnderChest)) return false;
        return api_->setOfflinePlayerEnderChest(nameOrXuid.c_str(), items.empty() ? nullptr : items.data(), items.size());
    }

    bool hasPendingOfflineInventory(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, hasPendingOfflineInventory), &MantlePlayerApi::hasPendingOfflineInventory)) return false;
        return api_->hasPendingOfflineInventory(nameOrXuid.c_str());
    }

    std::string getUuidByName(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getUuidByName), &MantlePlayerApi::getUuidByName)) return {};
        return detail::readCStringTwoCall([this, &playerName](char* buf, size_t cap) {
            return api_->getUuidByName(playerName.c_str(), buf, cap);
        });
    }

    std::string getNameByUuid(const std::string& uuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getNameByUuid), &MantlePlayerApi::getNameByUuid)) return {};
        return detail::readCStringTwoCall([this, &uuid](char* buf, size_t cap) {
            return api_->getNameByUuid(uuid.c_str(), buf, cap);
        });
    }

    std::string getXuidByUuid(const std::string& uuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getXuidByUuid), &MantlePlayerApi::getXuidByUuid)) return {};
        return detail::readCStringTwoCall([this, &uuid](char* buf, size_t cap) {
            return api_->getXuidByUuid(uuid.c_str(), buf, cap);
        });
    }

    std::vector<std::string> getIpBanList() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getIpBanList), &MantlePlayerApi::getIpBanList)) return out;
        api_->getIpBanList(&PlayerManager::collectStringVisitor, &out);
        return out;
    }

    bool unbanIp(const std::string& ipAddress) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, unbanIp), &MantlePlayerApi::unbanIp)) return false;
        return api_->unbanIp(ipAddress.c_str());
    }

    std::optional<MantleOfflinePlayerState> getOfflinePlayerState(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOfflinePlayerState), &MantlePlayerApi::getOfflinePlayerState)) return std::nullopt;
        MantleOfflinePlayerState st{};
        st.structSize = sizeof(MantleOfflinePlayerState);
        if (!api_->getOfflinePlayerState(nameOrXuid.c_str(), &st)) return std::nullopt;
        return st;
    }

    std::string getSlotItemLore(const std::string& playerName, MantleInventorySlotType container, int32_t slot) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getSlotItemLore), &MantlePlayerApi::getSlotItemLore)) return {};
        return detail::readCStringTwoCall([this, &playerName, container, slot](char* buf, size_t cap) {
            return api_->getSlotItemLore(playerName.c_str(), container, slot, buf, cap);
        });
    }

    bool setSlotItemLore(const std::string& playerName, MantleInventorySlotType container, int32_t slot,
                         const std::vector<std::string>& loreLines) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setSlotItemLore), &MantlePlayerApi::setSlotItemLore)) return false;
        auto ptrs = detail::toCStringPtrs(loreLines);
        return api_->setSlotItemLore(playerName.c_str(), container, slot, ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    std::string getSlotItemEnchants(const std::string& playerName, MantleInventorySlotType container, int32_t slot) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getSlotItemEnchants), &MantlePlayerApi::getSlotItemEnchants)) return {};
        return detail::readCStringTwoCall([this, &playerName, container, slot](char* buf, size_t cap) {
            return api_->getSlotItemEnchants(playerName.c_str(), container, slot, buf, cap);
        });
    }

    bool setSlotItemEnchants(const std::string& playerName, MantleInventorySlotType container, int32_t slot,
                             const std::vector<MantleItemEnchantment>& enchants) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setSlotItemEnchants), &MantlePlayerApi::setSlotItemEnchants)) return false;
        return api_->setSlotItemEnchants(playerName.c_str(), container, slot,
                                         enchants.empty() ? nullptr : enchants.data(), enchants.size());
    }

    bool setSlotItemDurability(const std::string& playerName, MantleInventorySlotType container,
                               int32_t slot, int32_t damage) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setSlotItemDurability), &MantlePlayerApi::setSlotItemDurability)) return false;
        return api_->setSlotItemDurability(playerName.c_str(), container, slot, damage);
    }

    int32_t getItemMaxDurability(const std::string& itemId) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getItemMaxDurability), &MantlePlayerApi::getItemMaxDurability)) return 0;
        return api_->getItemMaxDurability(itemId.c_str());
    }

    bool getBookContents(const std::string& playerName, int32_t slot,
                         std::string& outTitle, std::string& outAuthor, std::string& outPagesJson) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getBookContents), &MantlePlayerApi::getBookContents)) return false;
        size_t need = api_->getBookContents(playerName.c_str(), slot, nullptr, 0, nullptr, 0, nullptr, 0);
        if (need == 0) return false;
        std::string titleBuf(128, '\0');
        std::string authorBuf(128, '\0');
        std::string pagesBuf(need + 1, '\0');
        size_t got = api_->getBookContents(playerName.c_str(), slot,
                                           titleBuf.data(), titleBuf.size(),
                                           authorBuf.data(), authorBuf.size(),
                                           pagesBuf.data(), pagesBuf.size());
        if (got == 0) return false;
        outTitle = titleBuf.c_str();
        outAuthor = authorBuf.c_str();
        outPagesJson = pagesBuf.c_str();
        return true;
    }

    bool setBookContents(const std::string& playerName, int32_t slot,
                         const std::string& title, const std::string& author, const std::string& pagesJson) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setBookContents), &MantlePlayerApi::setBookContents)) return false;
        return api_->setBookContents(playerName.c_str(), slot, title.c_str(), author.c_str(), pagesJson.c_str());
    }

    std::vector<MantleSlotItem> getShulkerBoxItems(const std::string& playerName, int32_t slot) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getShulkerBoxItems), &MantlePlayerApi::getShulkerBoxItems)) return {};
        std::vector<MantleSlotItem> out(27);
        size_t n = api_->getShulkerBoxItems(playerName.c_str(), slot, out.data(), out.size());
        if (n < out.size()) out.resize(n);
        return out;
    }

    bool setShulkerBoxItems(const std::string& playerName, int32_t slot,
                            const std::vector<MantleItemStack>& items) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setShulkerBoxItems), &MantlePlayerApi::setShulkerBoxItems)) return false;
        return api_->setShulkerBoxItems(playerName.c_str(), slot, items.empty() ? nullptr : items.data(), items.size());
    }

    bool broadcastMessageExcept(const std::string& message, const std::vector<std::string>& excludedPlayers) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, broadcastMessageExcept), &MantlePlayerApi::broadcastMessageExcept)) return false;
        auto ptrs = detail::toCStringPtrs(excludedPlayers);
        return api_->broadcastMessageExcept(message.c_str(), ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    std::vector<std::string> getHiddenPlayersFor(const std::string& viewerPlayer) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getHiddenPlayersFor), &MantlePlayerApi::getHiddenPlayersFor)) return out;
        api_->getHiddenPlayersFor(viewerPlayer.c_str(), &detail::collectStringVisitor, &out);
        return out;
    }

    std::vector<std::string> getViewersHidingPlayer(const std::string& targetPlayer) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getViewersHidingPlayer), &MantlePlayerApi::getViewersHidingPlayer)) return out;
        api_->getViewersHidingPlayer(targetPlayer.c_str(), &detail::collectStringVisitor, &out);
        return out;
    }

    bool broadcastToastExcept(const std::string& title, const std::string& body,
                              const std::vector<std::string>& excludedPlayers) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, broadcastToastExcept), &MantlePlayerApi::broadcastToastExcept)) return false;
        auto ptrs = detail::toCStringPtrs(excludedPlayers);
        return api_->broadcastToastExcept(title.c_str(), body.c_str(), ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    std::vector<MantleSlotItem> getOfflinePlayerArmor(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOfflinePlayerArmor), &MantlePlayerApi::getOfflinePlayerArmor)) return {};
        std::vector<MantleSlotItem> out(4);
        size_t n = api_->getOfflinePlayerArmor(nameOrXuid.c_str(), out.data(), out.size());
        if (n < out.size()) out.resize(n);
        return out;
    }

    bool setOfflinePlayerArmor(const std::string& nameOrXuid, const std::vector<MantleItemStack>& items) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setOfflinePlayerArmor), &MantlePlayerApi::setOfflinePlayerArmor)) return false;
        return api_->setOfflinePlayerArmor(nameOrXuid.c_str(), items.empty() ? nullptr : items.data(), items.size());
    }

    std::optional<MantleSlotItem> getOfflinePlayerOffhand(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOfflinePlayerOffhand), &MantlePlayerApi::getOfflinePlayerOffhand)) return std::nullopt;
        MantleSlotItem out{};
        if (!api_->getOfflinePlayerOffhand(nameOrXuid.c_str(), &out)) return std::nullopt;
        return out;
    }

    bool setOfflinePlayerOffhand(const std::string& nameOrXuid, const MantleItemStack* item) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setOfflinePlayerOffhand), &MantlePlayerApi::setOfflinePlayerOffhand)) return false;
        return api_->setOfflinePlayerOffhand(nameOrXuid.c_str(), item);
    }
