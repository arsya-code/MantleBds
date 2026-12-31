    bool isEntityMoving(int64_t uniqueId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, isEntityMoving), &MantleEntityApi::isEntityMoving)) return false;
        return api_->isEntityMoving(uniqueId);
    }

    std::vector<std::string> getScoreboardTags(int64_t uniqueId) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getScoreboardTags), &MantleEntityApi::getScoreboardTags)) return out;
        api_->getScoreboardTags(uniqueId, &detail::collectStringVisitor, &out);
        return out;
    }

    bool moveFloatingText(int64_t holoId, const std::string& dimension, double x, double y, double z) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, moveFloatingText), &MantleEntityApi::moveFloatingText)) return false;
        return api_->moveFloatingText(holoId, dimension.c_str(), x, y, z);
    }

    bool showFloatingTextTo(int64_t holoId, const std::string& viewerPlayer) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, showFloatingTextTo), &MantleEntityApi::showFloatingTextTo)) return false;
        return api_->showFloatingTextTo(holoId, viewerPlayer.c_str());
    }

    bool hideFloatingTextFrom(int64_t holoId, const std::string& viewerPlayer) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, hideFloatingTextFrom), &MantleEntityApi::hideFloatingTextFrom)) return false;
        return api_->hideFloatingTextFrom(holoId, viewerPlayer.c_str());
    }

    bool updateFloatingTextFor(int64_t holoId, const std::string& viewerPlayer, const std::string& text) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, updateFloatingTextFor), &MantleEntityApi::updateFloatingTextFor)) return false;
        return api_->updateFloatingTextFor(holoId, viewerPlayer.c_str(), text.c_str());
    }

    std::optional<MantleFloatingTextInfo> getFloatingTextInfo(int64_t holoId) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, getFloatingTextInfo), &MantleEntityApi::getFloatingTextInfo)) return std::nullopt;
        MantleFloatingTextInfo info{};
        info.structSize = sizeof(MantleFloatingTextInfo);
        if (!api_->getFloatingTextInfo(holoId, &info)) return std::nullopt;
        return info;
    }

    std::vector<int64_t> listFloatingTexts() const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, listFloatingTexts), &MantleEntityApi::listFloatingTexts)) return {};
        size_t need = api_->listFloatingTexts(nullptr, 0);
        if (need == 0) return {};
        std::vector<int64_t> out(need);
        size_t got = api_->listFloatingTexts(out.data(), out.size());
        if (got < out.size()) out.resize(got);
        return out;
    }

    size_t clearPluginFloatingTexts(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, clearPluginFloatingTexts), &MantleEntityApi::clearPluginFloatingTexts)) return 0;
        return api_->clearPluginFloatingTexts(pluginName.c_str());
    }

    bool setFloatingTextScale(int64_t holoId, float scale) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setFloatingTextScale), &MantleEntityApi::setFloatingTextScale)) return false;
        return api_->setFloatingTextScale(holoId, scale);
    }

    bool setFloatingTextClickable(int64_t holoId, float hitboxWidth, float hitboxHeight) const {
        if (!detail::hasFn(api_, offsetof(MantleEntityApi, setFloatingTextClickable), &MantleEntityApi::setFloatingTextClickable)) return false;
        return api_->setFloatingTextClickable(holoId, hitboxWidth, hitboxHeight);
    }

    const MantleEntityApi* raw() const { return api_; }

    const MantleEntityApi* operator->() const { return api_; }

    explicit operator bool() const { return api_ != nullptr; }
