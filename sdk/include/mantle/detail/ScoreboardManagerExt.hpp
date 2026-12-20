// Auto-generated C++17 SDK parity extension for ScoreboardManager (MantleScoreboardApi)
// Included directly inside class ScoreboardManager in MantleAPI.hpp

    bool setDisplaySlot(const std::string& slotName, const std::string& objective, bool ascending) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, setDisplaySlot) + sizeof(api_->setDisplaySlot) || !api_->setDisplaySlot) return false;
        return api_->setDisplaySlot(slotName.c_str(), objective.c_str(), ascending);
    }
