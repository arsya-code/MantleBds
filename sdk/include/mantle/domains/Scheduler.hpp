#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class ScopedTask {
public:
    ScopedTask() = default;
    ScopedTask(const MantleSchedulerApi* api, uint64_t id) : api_(api), id_(id) {}
    ~ScopedTask() { reset(); }

    ScopedTask(const ScopedTask&) = delete;
    ScopedTask& operator=(const ScopedTask&) = delete;

    ScopedTask(ScopedTask&& other) noexcept : api_(other.api_), id_(other.id_) {
        other.api_ = nullptr;
        other.id_ = 0;
    }

    ScopedTask& operator=(ScopedTask&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            id_ = other.id_;
            other.api_ = nullptr;
            other.id_ = 0;
        }
        return *this;
    }

    void reset() {
        if (api_ && api_->cancelTask && id_ != 0) {
            api_->cancelTask(id_);
        }
        api_ = nullptr;
        id_ = 0;
    }

    uint64_t id() const { return id_; }
    uint64_t release() noexcept {
        uint64_t out = id_;
        api_ = nullptr;
        id_ = 0;
        return out;
    }
    explicit operator bool() const { return id_ != 0; }

private:
    const MantleSchedulerApi* api_ = nullptr;
    uint64_t id_ = 0;
};

class Scheduler {
public:
    explicit Scheduler(const MantleSchedulerApi* api = nullptr) : api_(api) {}

    bool runTask(MantleTaskCallback cb, void* userData = nullptr,
                 MantleDestroyUserDataFn destroyUserData = nullptr) const {
        return api_ && api_->runTask && api_->runTask(cb, userData, destroyUserData);
    }

    ScopedTask runTaskLater(uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr,
                            MantleDestroyUserDataFn destroyUserData = nullptr) const {
        uint64_t id = (api_ && api_->runTaskLater)
            ? api_->runTaskLater(delayTicks, cb, userData, destroyUserData) : 0;
        return ScopedTask(api_, id);
    }

    ScopedTask runTaskTimer(uint64_t delayTicks, uint64_t intervalTicks,
                            MantleTaskCallback cb, void* userData = nullptr,
                            MantleDestroyUserDataFn destroyUserData = nullptr) const {
        uint64_t id = (api_ && api_->runTaskTimer)
            ? api_->runTaskTimer(delayTicks, intervalTicks, cb, userData, destroyUserData) : 0;
        return ScopedTask(api_, id);
    }

    bool cancelTask(uint64_t taskId) const {
        return api_ && api_->cancelTask && api_->cancelTask(taskId);
    }

    ScopedTask runTaskAsync(MantleTaskCallback cb, void* userData = nullptr,
                            MantleDestroyUserDataFn destroyUserData = nullptr) const {
        uint64_t id = (api_ && api_->runTaskAsync)
            ? api_->runTaskAsync(cb, userData, destroyUserData) : 0;
        return ScopedTask(api_, id);
    }

    // One-shot C++17 lambda overloads
    bool runTask(std::function<void()> fn) const {
        if (!api_ || !api_->runTask || !fn) return false;
        auto* heapFn = new std::function<void()>(std::move(fn));
        if (!api_->runTask(&oneShotTrampoline, heapFn,
                           &detail::destroyHeapCallback<std::function<void()>>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    ScopedTask runTaskLater(uint64_t delayTicks, std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runTaskLater(delayTicks, &oneShotTrampoline, heapFn,
                                 &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    ScopedTask runTaskTimer(uint64_t delayTicks, uint64_t intervalTicks, std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runTaskTimer(delayTicks, intervalTicks, &oneShotTrampoline, heapFn,
                                 &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    ScopedTask runTaskAsync(std::function<void()> fn) const {
        if (!api_ || !api_->runTaskAsync || !fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        uint64_t id = api_->runTaskAsync(&oneShotTrampoline, heapFn,
                                         &detail::destroyHeapCallback<std::function<void()>>);
        if (id == 0) {
            delete heapFn;
            return ScopedTask();
        }
        return ScopedTask(api_, id);
    }

    bool isPrimaryThread() const {
        return api_ && api_->isPrimaryThread && api_->isPrimaryThread();
    }

    ScopedTask runEntityTaskLater(int64_t entityUniqueId, uint64_t delayTicks,
                                  MantleTaskCallback cb, void* userData = nullptr,
                                  MantleDestroyUserDataFn destroyUserData = nullptr) const {
        uint64_t id = (api_ && api_->runEntityTaskLater)
            ? api_->runEntityTaskLater(entityUniqueId, delayTicks, cb, userData, destroyUserData) : 0;
        return ScopedTask(api_, id);
    }

    ScopedTask runEntityTaskLater(int64_t entityUniqueId, uint64_t delayTicks,
                                  std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runEntityTaskLater(entityUniqueId, delayTicks, &oneShotTrampoline, heapFn,
                                       &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    ScopedTask runEntityTaskTimer(int64_t entityUniqueId, uint64_t delayTicks, uint64_t intervalTicks,
                                  MantleTaskCallback cb, void* userData = nullptr,
                                  MantleDestroyUserDataFn destroyUserData = nullptr) const {
        uint64_t id = (api_ && api_->runEntityTaskTimer)
            ? api_->runEntityTaskTimer(entityUniqueId, delayTicks, intervalTicks, cb, userData,
                                       destroyUserData) : 0;
        return ScopedTask(api_, id);
    }

    ScopedTask runEntityTaskTimer(int64_t entityUniqueId, uint64_t delayTicks, uint64_t intervalTicks,
                                  std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runEntityTaskTimer(entityUniqueId, delayTicks, intervalTicks, &oneShotTrampoline,
                                       heapFn, &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    ScopedTask runRegionTaskLater(const std::string& dimension, int32_t chunkX, int32_t chunkZ,
                                  uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr,
                                  MantleDestroyUserDataFn destroyUserData = nullptr) const {
        uint64_t id = (api_ && api_->runRegionTaskLater)
            ? api_->runRegionTaskLater(dimension.c_str(), chunkX, chunkZ, delayTicks, cb, userData,
                                       destroyUserData) : 0;
        return ScopedTask(api_, id);
    }

    ScopedTask runRegionTaskLater(const std::string& dimension, int32_t chunkX, int32_t chunkZ,
                                  uint64_t delayTicks, std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runRegionTaskLater(dimension, chunkX, chunkZ, delayTicks, &oneShotTrampoline, heapFn,
                                       &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    ScopedTask runTaskLaterAsync(uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr,
                                 MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, runTaskLaterAsync), &MantleSchedulerApi::runTaskLaterAsync)) return ScopedTask();
        return ScopedTask(api_, api_->runTaskLaterAsync(delayTicks, cb, userData, destroyUserData));
    }

    ScopedTask runTaskLaterAsync(uint64_t delayTicks, std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runTaskLaterAsync(delayTicks, &oneShotTrampoline, heapFn,
                                      &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    ScopedTask runTaskTimerAsync(uint64_t delayTicks, uint64_t intervalTicks,
                                 MantleTaskCallback cb, void* userData = nullptr,
                                 MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, runTaskTimerAsync), &MantleSchedulerApi::runTaskTimerAsync)) return ScopedTask();
        return ScopedTask(api_, api_->runTaskTimerAsync(delayTicks, intervalTicks, cb, userData,
                                                        destroyUserData));
    }

    ScopedTask runTaskTimerAsync(uint64_t delayTicks, uint64_t intervalTicks,
                                 std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runTaskTimerAsync(delayTicks, intervalTicks, &oneShotTrampoline, heapFn,
                                      &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    size_t cancelPluginTasks(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, cancelPluginTasks), &MantleSchedulerApi::cancelPluginTasks)) return 0;
        return api_->cancelPluginTasks(pluginName.c_str());
    }

    ScopedTask runRegionTaskTimer(const std::string& dimension, int32_t chunkX, int32_t chunkZ,
                                  uint64_t delayTicks, uint64_t intervalTicks,
                                  MantleTaskCallback cb, void* userData = nullptr,
                                  MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, runRegionTaskTimer), &MantleSchedulerApi::runRegionTaskTimer)) return ScopedTask();
        return ScopedTask(api_, api_->runRegionTaskTimer(dimension.c_str(), chunkX, chunkZ, delayTicks,
                                                         intervalTicks, cb, userData, destroyUserData));
    }

    ScopedTask runRegionTaskTimer(const std::string& dimension, int32_t chunkX, int32_t chunkZ,
                                  uint64_t delayTicks, uint64_t intervalTicks,
                                  std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runRegionTaskTimer(dimension, chunkX, chunkZ, delayTicks, intervalTicks,
                                       &oneShotTrampoline, heapFn,
                                       &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    uint64_t currentTick() const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, getCurrentTick), &MantleSchedulerApi::getCurrentTick)) return 0;
        return api_->getCurrentTick();
    }

    uint64_t serverUptimeMs() const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, getServerUptimeMs), &MantleSchedulerApi::getServerUptimeMs)) return 0;
        return api_->getServerUptimeMs();
    }

    ScopedTask runTaskTimerBounded(uint64_t delayTicks, uint64_t intervalTicks, uint64_t maxRuns,
                                   MantleTaskCallback cb, void* userData = nullptr,
                                   MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, runTaskTimerBounded), &MantleSchedulerApi::runTaskTimerBounded)) return ScopedTask();
        return ScopedTask(api_, api_->runTaskTimerBounded(delayTicks, intervalTicks, maxRuns, cb, userData,
                                                          destroyUserData));
    }

    ScopedTask runTaskTimerBounded(uint64_t delayTicks, uint64_t intervalTicks, uint64_t maxRuns,
                                   std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runTaskTimerBounded(delayTicks, intervalTicks, maxRuns, &oneShotTrampoline, heapFn,
                                        &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    ScopedTask runRegionTaskAtPos(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                                  uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr,
                                  MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, runRegionTaskAtPos), &MantleSchedulerApi::runRegionTaskAtPos)) return ScopedTask();
        return ScopedTask(api_, api_->runRegionTaskAtPos(dimension.c_str(), x, y, z, delayTicks, cb,
                                                         userData, destroyUserData));
    }

    ScopedTask runRegionTaskAtPos(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                                  uint64_t delayTicks, std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runRegionTaskAtPos(dimension, x, y, z, delayTicks, &oneShotTrampoline, heapFn,
                                       &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    bool isTaskQueued(uint64_t taskId) const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, isTaskQueued), &MantleSchedulerApi::isTaskQueued)) return false;
        return api_->isTaskQueued(taskId);
    }

    size_t getActiveTaskCount(const std::string& pluginName = "") const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, getActiveTaskCount), &MantleSchedulerApi::getActiveTaskCount)) return 0;
        return api_->getActiveTaskCount(pluginName.empty() ? nullptr : pluginName.c_str());
    }

    ScopedTask runTaskNextTick(MantleTaskCallback cb, void* userData = nullptr,
                               MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, runTaskNextTick), &MantleSchedulerApi::runTaskNextTick)) return ScopedTask();
        return ScopedTask(api_, api_->runTaskNextTick(cb, userData, destroyUserData));
    }

    ScopedTask runTaskNextTick(std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runTaskNextTick(&oneShotTrampoline, heapFn,
                                    &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    size_t getPendingTasksByPlugin(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, getPendingTasksByPlugin), &MantleSchedulerApi::getPendingTasksByPlugin)) return 0;
        return api_->getPendingTasksByPlugin(pluginName.c_str());
    }

    ScopedTask runEntityTaskAtSync(int64_t entityId, MantleTaskCallback cb, void* userData = nullptr,
                                   MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, runEntityTaskAtSync), &MantleSchedulerApi::runEntityTaskAtSync)) return ScopedTask();
        return ScopedTask(api_, api_->runEntityTaskAtSync(entityId, cb, userData, destroyUserData));
    }

    ScopedTask runEntityTaskAtSync(int64_t entityId, std::function<void()> fn) const {
        if (!fn) return ScopedTask();
        auto* heapFn = new std::function<void()>(std::move(fn));
        auto task = runEntityTaskAtSync(entityId, &oneShotTrampoline, heapFn,
                                        &detail::destroyHeapCallback<std::function<void()>>);
        if (!task) delete heapFn;
        return task;
    }

    size_t getActiveEntityTaskCount() const {
        if (!detail::hasFn(api_, offsetof(MantleSchedulerApi, getActiveEntityTaskCount), &MantleSchedulerApi::getActiveEntityTaskCount)) return 0;
        return api_->getActiveEntityTaskCount();
    }

    const MantleSchedulerApi* raw() const { return api_; }

private:
    static void oneShotTrampoline(void* ud) {
        auto* fn = static_cast<std::function<void()>*>(ud);
        if (fn && *fn) (*fn)();
    }

    const MantleSchedulerApi* api_ = nullptr;
};

} // namespace mantle::sdk
