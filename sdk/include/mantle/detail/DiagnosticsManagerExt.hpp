// Auto-generated C++17 SDK parity extension for DiagnosticsManager (MantleDiagnosticsApi)
// Included directly inside class DiagnosticsManager in MantleAPI.hpp

    uint64_t onMsptWarn(MantleMsptWarnCallback cb, void* userData) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, onMsptWarn) + sizeof(api_->onMsptWarn) || !api_->onMsptWarn) return 0;
        return api_->onMsptWarn(cb, userData);
    }

    bool isNativePreDamageAvailable() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, isNativePreDamageAvailable) + sizeof(api_->isNativePreDamageAvailable) || !api_->isNativePreDamageAvailable) return false;
        return api_->isNativePreDamageAvailable();
    }

    bool isNativePreLoginAvailable() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, isNativePreLoginAvailable) + sizeof(api_->isNativePreLoginAvailable) || !api_->isNativePreLoginAvailable) return false;
        return api_->isNativePreLoginAvailable();
    }

    bool isNativeAntiDupeAvailable() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, isNativeAntiDupeAvailable) + sizeof(api_->isNativeAntiDupeAvailable) || !api_->isNativeAntiDupeAvailable) return false;
        return api_->isNativeAntiDupeAvailable();
    }

    std::vector<std::string> getLoadedEntityCountsByType() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getLoadedEntityCountsByType) + sizeof(api_->getLoadedEntityCountsByType) || !api_->getLoadedEntityCountsByType) return out;
        api_->getLoadedEntityCountsByType([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    int32_t getDefaultGamemode() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getDefaultGamemode) + sizeof(api_->getDefaultGamemode) || !api_->getDefaultGamemode) return 0;
        return api_->getDefaultGamemode();
    }

    bool setDefaultGamemode(int32_t gamemode) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, setDefaultGamemode) + sizeof(api_->setDefaultGamemode) || !api_->setDefaultGamemode) return false;
        return api_->setDefaultGamemode(gamemode);
    }

    int32_t getIdleTimeout() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getIdleTimeout) + sizeof(api_->getIdleTimeout) || !api_->getIdleTimeout) return 0;
        return api_->getIdleTimeout();
    }

    bool setIdleTimeout(int32_t minutes) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, setIdleTimeout) + sizeof(api_->setIdleTimeout) || !api_->setIdleTimeout) return false;
        return api_->setIdleTimeout(minutes);
    }

    std::string getServerMotd() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getServerMotd) + sizeof(api_->getServerMotd) || !api_->getServerMotd) return {};
        char buf[4096] = {};
        const size_t n = api_->getServerMotd(buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    std::string getServerSubMotd() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getServerSubMotd) + sizeof(api_->getServerSubMotd) || !api_->getServerSubMotd) return {};
        char buf[4096] = {};
        const size_t n = api_->getServerSubMotd(buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    std::string getServerName() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getServerName) + sizeof(api_->getServerName) || !api_->getServerName) return {};
        char buf[4096] = {};
        const size_t n = api_->getServerName(buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    std::string getMantleConfigSummaryJson() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getMantleConfigSummaryJson) + sizeof(api_->getMantleConfigSummaryJson) || !api_->getMantleConfigSummaryJson) return {};
        char buf[4096] = {};
        const size_t n = api_->getMantleConfigSummaryJson(buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool reloadMantleConfig() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, reloadMantleConfig) + sizeof(api_->reloadMantleConfig) || !api_->reloadMantleConfig) return false;
        return api_->reloadMantleConfig();
    }

    bool getSpawnLimits(int32_t* outMonster, int32_t* outAnimal, int32_t* outWater, int32_t* outAmbient) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getSpawnLimits) + sizeof(api_->getSpawnLimits) || !api_->getSpawnLimits) return false;
        return api_->getSpawnLimits(outMonster, outAnimal, outWater, outAmbient);
    }

    bool getTickTimesSummary(double* outMinMs, double* outP50Ms, double* outP95Ms, double* outP99Ms, double* outMaxMs) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getTickTimesSummary) + sizeof(api_->getTickTimesSummary) || !api_->getTickTimesSummary) return false;
        return api_->getTickTimesSummary(outMinMs, outP50Ms, outP95Ms, outP99Ms, outMaxMs);
    }

    int64_t getWorldTimeMs() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getWorldTimeMs) + sizeof(api_->getWorldTimeMs) || !api_->getWorldTimeMs) return 0;
        return api_->getWorldTimeMs();
    }

    size_t getPluginCount() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getPluginCount) + sizeof(api_->getPluginCount) || !api_->getPluginCount) return 0;
        return api_->getPluginCount();
    }

    double getNativeMemoryRssMb() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getNativeMemoryRssMb) + sizeof(api_->getNativeMemoryRssMb) || !api_->getNativeMemoryRssMb) return 0;
        return api_->getNativeMemoryRssMb();
    }

    size_t getLoadedChunksTotalCount() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getLoadedChunksTotalCount) + sizeof(api_->getLoadedChunksTotalCount) || !api_->getLoadedChunksTotalCount) return 0;
        return api_->getLoadedChunksTotalCount();
    }

    size_t getWorldSavePendingCount() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getWorldSavePendingCount) + sizeof(api_->getWorldSavePendingCount) || !api_->getWorldSavePendingCount) return 0;
        return api_->getWorldSavePendingCount();
    }

    bool triggerAsyncWorldBackupSnapshot() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, triggerAsyncWorldBackupSnapshot) + sizeof(api_->triggerAsyncWorldBackupSnapshot) || !api_->triggerAsyncWorldBackupSnapshot) return false;
        return api_->triggerAsyncWorldBackupSnapshot();
    }

    bool getWorldTimeDeltaStats(double* outAvgDriftMs, double* outMaxDriftMs) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getWorldTimeDeltaStats) + sizeof(api_->getWorldTimeDeltaStats) || !api_->getWorldTimeDeltaStats) return false;
        return api_->getWorldTimeDeltaStats(outAvgDriftMs, outMaxDriftMs);
    }

    size_t getWorldLoadedPlayerCount(const std::string& dimension) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getWorldLoadedPlayerCount) + sizeof(api_->getWorldLoadedPlayerCount) || !api_->getWorldLoadedPlayerCount) return 0;
        return api_->getWorldLoadedPlayerCount(dimension.c_str());
    }

    bool getAobSignatureCacheStats(size_t* outHits, size_t* outMisses) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getAobSignatureCacheStats) + sizeof(api_->getAobSignatureCacheStats) || !api_->getAobSignatureCacheStats) return false;
        return api_->getAobSignatureCacheStats(outHits, outMisses);
    }

    int64_t getServerStartEpochSec() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getServerStartEpochSec) + sizeof(api_->getServerStartEpochSec) || !api_->getServerStartEpochSec) return 0;
        return api_->getServerStartEpochSec();
    }

    uint64_t getTotalPacketsProcessed() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getTotalPacketsProcessed) + sizeof(api_->getTotalPacketsProcessed) || !api_->getTotalPacketsProcessed) return 0;
        return api_->getTotalPacketsProcessed();
    }

    std::vector<std::string> listCapabilities() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, listCapabilities) + sizeof(api_->listCapabilities) || !api_->listCapabilities) return out;
        api_->listCapabilities([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }
