#pragma once

#include "Core.hpp"

namespace mantle::sdk {

// RAII Guard untuk Spark Profile Span (API-U96 / API-U108)
class ScopedProfileSpan {
public:
    ScopedProfileSpan(const MantleDiagnosticsApi* api, const std::string& pluginName, const std::string& spanName)
        : api_(api) {
        if (detail::hasFn(api_, offsetof(MantleDiagnosticsApi, beginProfileSpan), &MantleDiagnosticsApi::beginProfileSpan)) {
            spanId_ = api_->beginProfileSpan(pluginName.c_str(), spanName.c_str());
        }
    }
    ~ScopedProfileSpan() { finish(); }

    ScopedProfileSpan(const ScopedProfileSpan&) = delete;
    ScopedProfileSpan& operator=(const ScopedProfileSpan&) = delete;

    double finish() {
        if (spanId_ != 0 &&
            detail::hasFn(api_, offsetof(MantleDiagnosticsApi, endProfileSpan), &MantleDiagnosticsApi::endProfileSpan)) {
            const double ms = api_->endProfileSpan(spanId_);
            spanId_ = 0;
            return ms;
        }
        spanId_ = 0;
        return 0.0;
    }

private:
    const MantleDiagnosticsApi* api_ = nullptr;
    uint64_t spanId_ = 0;
};

class DiagnosticsManager {
public:
    explicit DiagnosticsManager(const MantleDiagnosticsApi* api = nullptr) : api_(api) {}

    bool isEnabled() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, isApiDebugEnabled), &MantleDiagnosticsApi::isApiDebugEnabled)) {
            return false;
        }
        return api_->isApiDebugEnabled();
    }

    std::string lastError() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getLastApiError), &MantleDiagnosticsApi::getLastApiError)) {
            return {};
        }
        return detail::readCStringTwoCall([this](char* buf, size_t cap) {
            return api_->getLastApiError(buf, cap);
        });
    }

    void trace(const std::string& pluginName, const std::string& tag, const std::string& detail = {}) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, traceCustom), &MantleDiagnosticsApi::traceCustom)) {
            return;
        }
        api_->traceCustom(pluginName.c_str(), tag.c_str(), detail.c_str());
    }

    std::string snapshotJson() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getApiDebugSnapshotJson), &MantleDiagnosticsApi::getApiDebugSnapshotJson)) {
            return "{}";
        }
        return detail::readCStringTwoCall([this](char* buf, size_t cap) {
            return api_->getApiDebugSnapshotJson(buf, cap);
        }, "{}");
    }

    MantleStatsSnapshot getStats() const {
        MantleStatsSnapshot st{};
        if (api_ && api_->getStats) api_->getStats(&st);
        return st;
    }

    bool triggerMemoryTrim() const {
        return api_ && api_->triggerMemoryTrim && api_->triggerMemoryTrim();
    }

    std::string latestWorldJson() const {
        if (!api_ || !api_->getLatestWorldJson) return "";
        return detail::readCStringFixed(65536, [this](char* buf, size_t cap) {
            return api_->getLatestWorldJson(buf, cap);
        });
    }

    bool setServerMotd(const std::string& motd, const std::string& subMotd = "") const {
        return api_ && api_->setServerMotd &&
               api_->setServerMotd(motd.c_str(), subMotd.empty() ? nullptr : subMotd.c_str());
    }

    bool setMaxPlayers(int32_t maxPlayers) const {
        return api_ && api_->setMaxPlayers && api_->setMaxPlayers(maxPlayers);
    }

    int32_t maxPlayers() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getMaxPlayers), &MantleDiagnosticsApi::getMaxPlayers)) {
            return 0;
        }
        return api_->getMaxPlayers();
    }

    std::string getPluginDataDir(const std::string& pluginName) const {
        if (!api_ || !api_->getPluginDataDir) return "";
        std::string buf(512, '\0');
        const char* p = api_->getPluginDataDir(pluginName.c_str(), buf.data(), buf.size());
        return p ? std::string(p) : std::string();
    }

    std::string resolveSafePluginPath(const std::string& pluginName, const std::string& relPath) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, resolveSafePluginPath), &MantleDiagnosticsApi::resolveSafePluginPath)) {
            return "";
        }
        std::string buf(512, '\0');
        const char* p = api_->resolveSafePluginPath(pluginName.c_str(), relPath.c_str(), buf.data(), buf.size());
        return p ? std::string(p) : std::string();
    }

    std::string ensurePluginSubDir(const std::string& pluginName, const std::string& relSubDir) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, ensurePluginSubDir), &MantleDiagnosticsApi::ensurePluginSubDir)) {
            return "";
        }
        std::string buf(512, '\0');
        const char* p = api_->ensurePluginSubDir(pluginName.c_str(), relSubDir.c_str(), buf.data(), buf.size());
        return p ? std::string(p) : std::string();
    }

    bool hasCapability(MantleCapability cap) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, hasCapability), &MantleDiagnosticsApi::hasCapability)) {
            return false;
        }
        return api_->hasCapability(cap);
    }

    bool shutdown(const std::string& reason = "") const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, shutdown), &MantleDiagnosticsApi::shutdown)) {
            return false;
        }
        return api_->shutdown(reason.empty() ? nullptr : reason.c_str());
    }

    std::string bdsVersion() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getBdsVersion), &MantleDiagnosticsApi::getBdsVersion)) {
            return "";
        }
        return detail::readCStringFixed(128, [this](char* buf, size_t cap) {
            return api_->getBdsVersion(buf, cap);
        });
    }

    uint64_t beginProfileSpan(const std::string& pluginName, const std::string& spanName) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, beginProfileSpan), &MantleDiagnosticsApi::beginProfileSpan)) {
            return 0;
        }
        return api_->beginProfileSpan(pluginName.c_str(), spanName.c_str());
    }

    double endProfileSpan(uint64_t spanId) const {
        if (spanId == 0 || !detail::hasFn(api_, offsetof(MantleDiagnosticsApi, endProfileSpan), &MantleDiagnosticsApi::endProfileSpan)) {
            return 0.0;
        }
        return api_->endProfileSpan(spanId);
    }

    ScopedProfileSpan profileSpan(const std::string& pluginName, const std::string& spanName) const {
        return ScopedProfileSpan(api_, pluginName, spanName);
    }

    std::optional<TpsHistory> tpsHistory() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getTpsHistory), &MantleDiagnosticsApi::getTpsHistory)) {
            return std::nullopt;
        }
        TpsHistory h{};
        if (!api_->getTpsHistory(&h.tps10s, &h.tps1m, &h.tps5m)) return std::nullopt;
        return h;
    }

    bool getTpsHistory(double& out10s, double& out1m, double& out5m) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getTpsHistory), &MantleDiagnosticsApi::getTpsHistory)) {
            return false;
        }
        return api_->getTpsHistory(&out10s, &out1m, &out5m);
    }

    std::vector<uint64_t> getTickTimesNs(size_t maxCount = 120) const {
        std::vector<uint64_t> out(maxCount, 0);
        if (maxCount == 0 || !detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getTickTimesNs), &MantleDiagnosticsApi::getTickTimesNs)) {
            out.clear();
            return out;
        }
        const size_t n = api_->getTickTimesNs(out.data(), out.size());
        out.resize(n < out.size() ? n : out.size());
        return out;
    }

    std::optional<std::string> serverProperty(const std::string& key) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getServerProperty), &MantleDiagnosticsApi::getServerProperty)) {
            return std::nullopt;
        }
        std::string out = detail::readCStringFixed(512, [this, &key](char* buf, size_t cap) {
            return api_->getServerProperty(key.c_str(), buf, cap);
        });
        if (out.empty()) return std::nullopt;
        return out;
    }

    int32_t viewDistance() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getViewDistance), &MantleDiagnosticsApi::getViewDistance)) {
            return 0;
        }
        return api_->getViewDistance();
    }

    int32_t simulationDistance() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getSimulationDistance), &MantleDiagnosticsApi::getSimulationDistance)) {
            return 0;
        }
        return api_->getSimulationDistance();
    }

    int32_t serverPort() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getServerPort), &MantleDiagnosticsApi::getServerPort)) {
            return 0;
        }
        return api_->getServerPort();
    }

    std::string serverIp() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getServerIp), &MantleDiagnosticsApi::getServerIp)) {
            return {};
        }
        return detail::readCStringFixed(128, [this](char* buf, size_t cap) {
            return api_->getServerIp(buf, cap);
        });
    }

    int32_t onlinePlayerCount() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getOnlinePlayerCount), &MantleDiagnosticsApi::getOnlinePlayerCount)) {
            return 0;
        }
        return api_->getOnlinePlayerCount();
    }

    int32_t loadedDimensionsCount() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getLoadedDimensionsCount), &MantleDiagnosticsApi::getLoadedDimensionsCount)) {
            return 0;
        }
        return api_->getLoadedDimensionsCount();
    }

    bool isServerStopping() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, isServerStopping), &MantleDiagnosticsApi::isServerStopping)) {
            return false;
        }
        return api_->isServerStopping();
    }

    bool reloadWhitelist() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, reloadWhitelist), &MantleDiagnosticsApi::reloadWhitelist)) {
            return false;
        }
        return api_->reloadWhitelist();
    }

    bool reloadPermissions() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, reloadPermissions), &MantleDiagnosticsApi::reloadPermissions)) {
            return false;
        }
        return api_->reloadPermissions();
    }

    bool reloadRecipes() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, reloadRecipes), &MantleDiagnosticsApi::reloadRecipes)) {
            return false;
        }
        return api_->reloadRecipes();
    }

    std::optional<MemoryBreakdown> memoryBreakdown() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getMemoryBreakdown), &MantleDiagnosticsApi::getMemoryBreakdown)) {
            return std::nullopt;
        }
        MemoryBreakdown m{};
        if (!api_->getMemoryBreakdown(&m.privateMb, &m.rssMb, &m.peakMb, &m.systemTotalMb)) return std::nullopt;
        return m;
    }

    bool getMemoryBreakdown(double& outPrivateMb, double& outRssMb, double& outPeakMb, double& outSystemTotalMb) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getMemoryBreakdown), &MantleDiagnosticsApi::getMemoryBreakdown)) {
            return false;
        }
        return api_->getMemoryBreakdown(&outPrivateMb, &outRssMb, &outPeakMb, &outSystemTotalMb);
    }

    std::string getAobHookStatus(const std::string& hookName) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getAobHookStatus), &MantleDiagnosticsApi::getAobHookStatus)) {
            return {};
        }
        std::string buf(256, '\0');
        if (!api_->getAobHookStatus(hookName.c_str(), buf.data(), buf.size())) return {};
        buf.resize(std::strlen(buf.c_str()));
        return buf;
    }

    std::vector<std::string> listActiveHooks() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, listActiveHooks), &MantleDiagnosticsApi::listActiveHooks)) {
            return out;
        }
        api_->listActiveHooks(&detail::collectStringVisitor, &out);
        return out;
    }

    bool isProfilerRunning() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, isProfilerRunning), &MantleDiagnosticsApi::isProfilerRunning)) {
            return false;
        }
        return api_->isProfilerRunning();
    }

    bool isAntiXrayEnabled() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, isAntiXrayEnabled), &MantleDiagnosticsApi::isAntiXrayEnabled)) {
            return false;
        }
        return api_->isAntiXrayEnabled();
    }

    
    uint64_t onMsptWarn(MantleMsptWarnCallback cb, void* userData) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, onMsptWarn), &MantleDiagnosticsApi::onMsptWarn)) return 0;
        return api_->onMsptWarn(cb, userData);
    }

    bool isNativePreDamageAvailable() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, isNativePreDamageAvailable), &MantleDiagnosticsApi::isNativePreDamageAvailable)) return false;
        return api_->isNativePreDamageAvailable();
    }

    bool isNativePreLoginAvailable() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, isNativePreLoginAvailable), &MantleDiagnosticsApi::isNativePreLoginAvailable)) return false;
        return api_->isNativePreLoginAvailable();
    }

    bool isNativeAntiDupeAvailable() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, isNativeAntiDupeAvailable), &MantleDiagnosticsApi::isNativeAntiDupeAvailable)) return false;
        return api_->isNativeAntiDupeAvailable();
    }

    std::vector<std::string> getLoadedEntityCountsByType() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getLoadedEntityCountsByType), &MantleDiagnosticsApi::getLoadedEntityCountsByType)) return out;
        api_->getLoadedEntityCountsByType([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    int32_t getDefaultGamemode() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getDefaultGamemode), &MantleDiagnosticsApi::getDefaultGamemode)) return 0;
        return api_->getDefaultGamemode();
    }

    bool setDefaultGamemode(int32_t gamemode) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, setDefaultGamemode), &MantleDiagnosticsApi::setDefaultGamemode)) return false;
        return api_->setDefaultGamemode(gamemode);
    }

    int32_t getIdleTimeout() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getIdleTimeout), &MantleDiagnosticsApi::getIdleTimeout)) return 0;
        return api_->getIdleTimeout();
    }

    bool setIdleTimeout(int32_t minutes) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, setIdleTimeout), &MantleDiagnosticsApi::setIdleTimeout)) return false;
        return api_->setIdleTimeout(minutes);
    }

    std::string getServerMotd() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getServerMotd), &MantleDiagnosticsApi::getServerMotd)) return {};
        return detail::readCStringTwoCall([this](char* buf, size_t cap) { return api_->getServerMotd(buf, cap); });
    }

    std::string getServerSubMotd() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getServerSubMotd), &MantleDiagnosticsApi::getServerSubMotd)) return {};
        return detail::readCStringTwoCall([this](char* buf, size_t cap) { return api_->getServerSubMotd(buf, cap); });
    }

    std::string getServerName() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getServerName), &MantleDiagnosticsApi::getServerName)) return {};
        return detail::readCStringTwoCall([this](char* buf, size_t cap) { return api_->getServerName(buf, cap); });
    }

    std::string getMantleConfigSummaryJson() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getMantleConfigSummaryJson), &MantleDiagnosticsApi::getMantleConfigSummaryJson)) return {};
        return detail::readCStringTwoCall([this](char* buf, size_t cap) { return api_->getMantleConfigSummaryJson(buf, cap); });
    }

    bool reloadMantleConfig() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, reloadMantleConfig), &MantleDiagnosticsApi::reloadMantleConfig)) return false;
        return api_->reloadMantleConfig();
    }

    bool getSpawnLimits(int32_t* outMonster, int32_t* outAnimal, int32_t* outWater, int32_t* outAmbient) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getSpawnLimits), &MantleDiagnosticsApi::getSpawnLimits)) return false;
        return api_->getSpawnLimits(outMonster, outAnimal, outWater, outAmbient);
    }

    bool getTickTimesSummary(double* outMinMs, double* outP50Ms, double* outP95Ms, double* outP99Ms, double* outMaxMs) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getTickTimesSummary), &MantleDiagnosticsApi::getTickTimesSummary)) return false;
        return api_->getTickTimesSummary(outMinMs, outP50Ms, outP95Ms, outP99Ms, outMaxMs);
    }

    int64_t getWorldTimeMs() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getWorldTimeMs), &MantleDiagnosticsApi::getWorldTimeMs)) return 0;
        return api_->getWorldTimeMs();
    }

    size_t getPluginCount() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getPluginCount), &MantleDiagnosticsApi::getPluginCount)) return 0;
        return api_->getPluginCount();
    }

    double getNativeMemoryRssMb() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getNativeMemoryRssMb), &MantleDiagnosticsApi::getNativeMemoryRssMb)) return 0;
        return api_->getNativeMemoryRssMb();
    }

    size_t getLoadedChunksTotalCount() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getLoadedChunksTotalCount), &MantleDiagnosticsApi::getLoadedChunksTotalCount)) return 0;
        return api_->getLoadedChunksTotalCount();
    }

    size_t getWorldSavePendingCount() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getWorldSavePendingCount), &MantleDiagnosticsApi::getWorldSavePendingCount)) return 0;
        return api_->getWorldSavePendingCount();
    }

    bool triggerAsyncWorldBackupSnapshot() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, triggerAsyncWorldBackupSnapshot), &MantleDiagnosticsApi::triggerAsyncWorldBackupSnapshot)) return false;
        return api_->triggerAsyncWorldBackupSnapshot();
    }

    bool getWorldTimeDeltaStats(double* outAvgDriftMs, double* outMaxDriftMs) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getWorldTimeDeltaStats), &MantleDiagnosticsApi::getWorldTimeDeltaStats)) return false;
        return api_->getWorldTimeDeltaStats(outAvgDriftMs, outMaxDriftMs);
    }

    size_t getWorldLoadedPlayerCount(const std::string& dimension) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getWorldLoadedPlayerCount), &MantleDiagnosticsApi::getWorldLoadedPlayerCount)) return 0;
        return api_->getWorldLoadedPlayerCount(dimension.c_str());
    }

    bool getAobSignatureCacheStats(size_t* outHits, size_t* outMisses) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getAobSignatureCacheStats), &MantleDiagnosticsApi::getAobSignatureCacheStats)) return false;
        return api_->getAobSignatureCacheStats(outHits, outMisses);
    }

    int64_t getServerStartEpochSec() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getServerStartEpochSec), &MantleDiagnosticsApi::getServerStartEpochSec)) return 0;
        return api_->getServerStartEpochSec();
    }

    uint64_t getTotalPacketsProcessed() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getTotalPacketsProcessed), &MantleDiagnosticsApi::getTotalPacketsProcessed)) return 0;
        return api_->getTotalPacketsProcessed();
    }

    std::vector<std::string> listCapabilities() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, listCapabilities), &MantleDiagnosticsApi::listCapabilities)) return out;
        api_->listCapabilities([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::string getMantleBuildInfo() const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, getMantleBuildInfo), &MantleDiagnosticsApi::getMantleBuildInfo)) {
            return {};
        }
        return detail::readCStringTwoCall([this](char* buf, size_t cap) {
            return api_->getMantleBuildInfo(buf, cap);
        });
    }
    bool unregisterMsptWarn(uint64_t listenerId) const {
        if (!detail::hasFn(api_, offsetof(MantleDiagnosticsApi, unregisterMsptWarn), &MantleDiagnosticsApi::unregisterMsptWarn)) {
            return false;
        }
        return api_->unregisterMsptWarn(listenerId);
    }
    const MantleDiagnosticsApi* raw() const { return api_; }
    const MantleDiagnosticsApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleDiagnosticsApi* api_ = nullptr;
};

} // namespace mantle::sdk
