#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class ScoreboardManager {
public:
    explicit ScoreboardManager(const MantleScoreboardApi* api = nullptr) : api_(api) {}

    bool isNativePacketsAvailable() const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, isNativeScoreboardPacketsAvailable), &MantleScoreboardApi::isNativeScoreboardPacketsAvailable)) return false;
        return api_->isNativeScoreboardPacketsAvailable();
    }

    bool setSidebar(const std::string& playerName, const std::string& title,
                    const std::vector<std::string>& lines) const {
        if (!api_ || !api_->setSidebar) return false;
        std::vector<const char*> ptrs;
        ptrs.reserve(lines.size());
        for (const auto& l : lines) ptrs.push_back(l.c_str());
        return api_->setSidebar(playerName.c_str(), title.c_str(),
                                ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    bool updateSidebarLine(const std::string& playerName, int32_t lineIndex, const std::string& text) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, updateSidebarLine), &MantleScoreboardApi::updateSidebarLine)) return false;
        return api_->updateSidebarLine(playerName.c_str(), lineIndex, text.c_str());
    }

    bool clearSidebar(const std::string& playerName) const {
        return api_ && api_->clearSidebar && api_->clearSidebar(playerName.c_str());
    }

    bool setBelowName(const std::string& objective, const std::string& displayName) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, setBelowName), &MantleScoreboardApi::setBelowName)) return false;
        return api_->setBelowName(objective.c_str(), displayName.c_str());
    }

    bool clearBelowName() const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, clearBelowName), &MantleScoreboardApi::clearBelowName)) return false;
        return api_->clearBelowName();
    }

    bool setListScore(const std::string& objective, const std::string& displayName, bool ascending = false) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, setListScore), &MantleScoreboardApi::setListScore)) return false;
        return api_->setListScore(objective.c_str(), displayName.c_str(), ascending);
    }

    bool createObjective(const std::string& objective, const std::string& displayName = "") const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, createObjective), &MantleScoreboardApi::createObjective)) return false;
        return api_->createObjective(objective.c_str(),
                                     displayName.empty() ? objective.c_str() : displayName.c_str());
    }

    bool removeObjective(const std::string& objective) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, removeObjective), &MantleScoreboardApi::removeObjective)) return false;
        return api_->removeObjective(objective.c_str());
    }

    std::vector<std::string> getObjectives() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, getObjectiveList), &MantleScoreboardApi::getObjectiveList)) return out;
        api_->getObjectiveList(&detail::collectStringVisitor, &out);
        return out;
    }

    bool setScore(const std::string& objective, const std::string& target, int32_t score) const {
        return api_ && api_->setScore && api_->setScore(objective.c_str(), target.c_str(), score);
    }

    bool addScore(const std::string& objective, const std::string& target, int32_t delta) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, addScore), &MantleScoreboardApi::addScore)) return false;
        return api_->addScore(objective.c_str(), target.c_str(), delta);
    }

    bool resetScore(const std::string& objective, const std::string& target) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, resetScore), &MantleScoreboardApi::resetScore)) return false;
        return api_->resetScore(objective.c_str(), target.c_str());
    }

    std::optional<int32_t> getScore(const std::string& objective, const std::string& target) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, getScoreSync), &MantleScoreboardApi::getScoreSync)) return std::nullopt;
        int32_t val = 0;
        if (!api_->getScoreSync(objective.c_str(), target.c_str(), &val)) return std::nullopt;
        return val;
    }

    bool queryScoreAsync(const std::string& objective, const std::string& target,
                         std::function<void(const std::string& obj, const std::string& tgt, bool found, int32_t score)> cb) const {
        if (!api_ || !api_->queryScore || !cb) return false;
        auto* heapFn = new detail::ScoreQueryCallbackFn(std::move(cb));
        if (!api_->queryScore(objective.c_str(), target.c_str(), &detail::scoreQueryTrampoline, heapFn,
                              &detail::destroyHeapCallback<detail::ScoreQueryCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    std::vector<ScoreEntry> getObjectiveScores(const std::string& objective) const {
        std::vector<ScoreEntry> out;
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, getObjectiveScores), &MantleScoreboardApi::getObjectiveScores)) return out;
        api_->getObjectiveScores(objective.c_str(), &detail::collectScoreEntryVisitor, &out);
        return out;
    }

    bool createTeam(const std::string& teamName, const std::string& prefix = "",
                    const std::string& suffix = "", bool friendlyFire = true) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, createTeam), &MantleScoreboardApi::createTeam)) return false;
        return api_->createTeam(teamName.c_str(), prefix.c_str(), suffix.c_str(), friendlyFire);
    }

    bool removeTeam(const std::string& teamName) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, removeTeam), &MantleScoreboardApi::removeTeam)) return false;
        return api_->removeTeam(teamName.c_str());
    }

    bool addTeamEntry(const std::string& teamName, const std::string& entry) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, addTeamEntry), &MantleScoreboardApi::addTeamEntry)) return false;
        return api_->addTeamEntry(teamName.c_str(), entry.c_str());
    }

    bool removeTeamEntry(const std::string& teamName, const std::string& entry) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, removeTeamEntry), &MantleScoreboardApi::removeTeamEntry)) return false;
        return api_->removeTeamEntry(teamName.c_str(), entry.c_str());
    }

    std::vector<std::string> getTeamEntries(const std::string& teamName) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, getTeamEntries), &MantleScoreboardApi::getTeamEntries)) return out;
        api_->getTeamEntries(teamName.c_str(), &detail::collectStringVisitor, &out);
        return out;
    }

    std::optional<TeamInfo> getTeamInfo(const std::string& teamName) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, getTeamInfo), &MantleScoreboardApi::getTeamInfo)) {
            return std::nullopt;
        }
        std::string prefixBuf(128, '\0');
        std::string suffixBuf(128, '\0');
        bool ff = true;
        if (!api_->getTeamInfo(teamName.c_str(), prefixBuf.data(), prefixBuf.size(),
                               suffixBuf.data(), suffixBuf.size(), &ff)) {
            return std::nullopt;
        }
        prefixBuf.resize(std::strlen(prefixBuf.c_str()));
        suffixBuf.resize(std::strlen(suffixBuf.c_str()));
        return TeamInfo{std::move(prefixBuf), std::move(suffixBuf), ff};
    }

    
    bool setDisplaySlot(const std::string& slotName, const std::string& objective, bool ascending) const {
        if (!detail::hasFn(api_, offsetof(MantleScoreboardApi, setDisplaySlot), &MantleScoreboardApi::setDisplaySlot)) return false;
        return api_->setDisplaySlot(slotName.c_str(), objective.c_str(), ascending);
    }

    const MantleScoreboardApi* raw() const { return api_; }
    const MantleScoreboardApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleScoreboardApi* api_ = nullptr;
};

} // namespace mantle::sdk
