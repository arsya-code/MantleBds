// Auto-generated C++17 SDK parity extension for Scheduler (MantleSchedulerApi)
// Included directly inside class Scheduler in MantleAPI.hpp

    uint64_t runTaskNextTick(MantleTaskCallback cb, void* userData) const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, runTaskNextTick) + sizeof(api_->runTaskNextTick) || !api_->runTaskNextTick) return 0;
        return api_->runTaskNextTick(cb, userData);
    }

    size_t getPendingTasksByPlugin(const std::string& pluginName) const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, getPendingTasksByPlugin) + sizeof(api_->getPendingTasksByPlugin) || !api_->getPendingTasksByPlugin) return 0;
        return api_->getPendingTasksByPlugin(pluginName.c_str());
    }

    uint64_t runEntityTaskAtSync(int64_t entityId, MantleTaskCallback cb, void* userData) const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, runEntityTaskAtSync) + sizeof(api_->runEntityTaskAtSync) || !api_->runEntityTaskAtSync) return 0;
        return api_->runEntityTaskAtSync(entityId, cb, userData);
    }

    size_t getActiveEntityTaskCount() const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, getActiveEntityTaskCount) + sizeof(api_->getActiveEntityTaskCount) || !api_->getActiveEntityTaskCount) return 0;
        return api_->getActiveEntityTaskCount();
    }
