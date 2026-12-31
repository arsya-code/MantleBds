    std::vector<MantleEffectInfo> getEffects(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getEffects), &MantlePlayerApi::getEffects)) return {};
        const size_t total = api_->getEffects(playerName.c_str(), nullptr, 0);
        if (total == 0) return {};
        std::vector<MantleEffectInfo> out(total);
        const size_t n = api_->getEffects(playerName.c_str(), out.data(), out.size());
        if (n < out.size()) out.resize(n);
        return out;
    }

    bool isOnline(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isOnline), &MantlePlayerApi::isOnline)) return false;
        return api_->isOnline(nameOrXuid.c_str());
    }

    size_t getOnlinePlayerCount() const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getOnlinePlayerCount), &MantlePlayerApi::getOnlinePlayerCount)) return 0;
        return api_->getOnlinePlayerCount();
    }

    int32_t getViewDistance(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getViewDistance), &MantlePlayerApi::getViewDistance)) return 10;
        return api_->getViewDistance(playerName.c_str());
    }

    float getScale(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getScale), &MantlePlayerApi::getScale)) return 1.0f;
        return api_->getScale(playerName.c_str());
    }

    bool isImmobile(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isImmobile), &MantlePlayerApi::isImmobile)) return false;
        return api_->isImmobile(playerName.c_str());
    }

    bool isInvisible(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isInvisible), &MantlePlayerApi::isInvisible)) return false;
        return api_->isInvisible(playerName.c_str());
    }

    bool getCompassTarget(const std::string& playerName, int32_t& outX, int32_t& outY, int32_t& outZ) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getCompassTarget), &MantlePlayerApi::getCompassTarget)) return false;
        return api_->getCompassTarget(playerName.c_str(), &outX, &outY, &outZ);
    }

    bool isSleepingIgnored(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isSleepingIgnored), &MantlePlayerApi::isSleepingIgnored)) return false;
        return api_->isSleepingIgnored(playerName.c_str());
    }

    bool isPlayerVisualFire(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, isPlayerVisualFire), &MantlePlayerApi::isPlayerVisualFire)) return false;
        return api_->isPlayerVisualFire(playerName.c_str());
    }

    bool addTag(const std::string& playerName, const std::string& tag) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, addTag), &MantlePlayerApi::addTag)) return false;
        return api_->addTag(playerName.c_str(), tag.c_str());
    }

    bool removeTag(const std::string& playerName, const std::string& tag) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, removeTag), &MantlePlayerApi::removeTag)) return false;
        return api_->removeTag(playerName.c_str(), tag.c_str());
    }

    bool hasTag(const std::string& playerName, const std::string& tag) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, hasTag), &MantlePlayerApi::hasTag)) return false;
        return api_->hasTag(playerName.c_str(), tag.c_str());
    }

    std::vector<std::string> getTags(const std::string& playerName) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getTags), &MantlePlayerApi::getTags)) return out;
        api_->getTags(playerName.c_str(), &detail::collectStringVisitor, &out);
        return out;
    }

    bool setVelocity(const std::string& playerName, float vx, float vy, float vz) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setVelocity), &MantlePlayerApi::setVelocity)) return false;
        return api_->setVelocity(playerName.c_str(), vx, vy, vz);
    }

    bool setRotation(const std::string& playerName, float yaw, float pitch) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setRotation), &MantlePlayerApi::setRotation)) return false;
        return api_->setRotation(playerName.c_str(), yaw, pitch);
    }

    bool damage(const std::string& playerName, float amount, const std::string& cause = "none",
                const std::string& attackerName = "") const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, damage), &MantlePlayerApi::damage)) return false;
        return api_->damage(playerName.c_str(), amount, cause.empty() ? nullptr : cause.c_str(),
                            attackerName.empty() ? nullptr : attackerName.c_str());
    }

    bool kill(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, kill), &MantlePlayerApi::kill)) return false;
        return api_->kill(playerName.c_str());
    }

    bool setOnFire(const std::string& playerName, int32_t seconds, bool useEffects = true) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, setOnFire), &MantlePlayerApi::setOnFire)) return false;
        return api_->setOnFire(playerName.c_str(), seconds, useEffects);
    }

    bool extinguishFire(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, extinguishFire), &MantlePlayerApi::extinguishFire)) return false;
        return api_->extinguishFire(playerName.c_str());
    }

    std::vector<MantlePlayerState> getPlayersInRadius(const std::string& dimension, double x, double y, double z,
                                                      double radius) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getPlayersInRadius), &MantlePlayerApi::getPlayersInRadius)) return {};
        const size_t total = api_->getPlayersInRadius(dimension.c_str(), x, y, z, radius, nullptr, 0);
        if (total == 0) return {};
        std::vector<MantlePlayerState> out(total);
        const size_t n = api_->getPlayersInRadius(dimension.c_str(), x, y, z, radius, out.data(), out.size());
        if (n < out.size()) out.resize(n);
        return out;
    }

    std::optional<MantlePlayerState> getNearestPlayer(const std::string& dimension, double x, double y, double z,
                                                      double maxRadius = 0.0) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, getNearestPlayer), &MantlePlayerApi::getNearestPlayer)) return std::nullopt;
        MantlePlayerState st{};
        if (!api_->getNearestPlayer(dimension.c_str(), x, y, z, maxRadius, &st)) return std::nullopt;
        return st;
    }

    bool broadcastActionBarExcept(const std::string& message, const std::vector<std::string>& excludedPlayers) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, broadcastActionBarExcept), &MantlePlayerApi::broadcastActionBarExcept)) return false;
        auto ptrs = detail::toCStringPtrs(excludedPlayers);
        return api_->broadcastActionBarExcept(message.c_str(), ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    bool broadcastTitleExcept(const std::string& title, const std::string& subtitle,
                              int fadeInTicks, int stayTicks, int fadeOutTicks,
                              const std::vector<std::string>& excludedPlayers) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, broadcastTitleExcept), &MantlePlayerApi::broadcastTitleExcept)) return false;
        auto ptrs = detail::toCStringPtrs(excludedPlayers);
        return api_->broadcastTitleExcept(title.c_str(), subtitle.c_str(), fadeInTicks, stayTicks, fadeOutTicks,
                                          ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    bool broadcastSoundExcept(const std::string& soundId, float volume, float pitch,
                              const std::vector<std::string>& excludedPlayers) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, broadcastSoundExcept), &MantlePlayerApi::broadcastSoundExcept)) return false;
        auto ptrs = detail::toCStringPtrs(excludedPlayers);
        return api_->broadcastSoundExcept(soundId.c_str(), volume, pitch,
                                          ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    size_t kickAll(const std::string& reason = "") const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, kickAll), &MantlePlayerApi::kickAll)) return 0;
        return api_->kickAll(reason.empty() ? nullptr : reason.c_str());
    }

    size_t transferAll(const std::string& host, uint16_t port) const {
        if (!detail::hasFn(api_, offsetof(MantlePlayerApi, transferAll), &MantlePlayerApi::transferAll)) return 0;
        return api_->transferAll(host.c_str(), port);
    }

    const MantlePlayerApi* raw() const { return api_; }
