#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// @stability stable @backend pure
typedef struct MantleSchedulerApi {
    uint32_t structSize;
    bool (*runTask)(MantleTaskCallback cb, void* userData, MantleDestroyUserDataFn destroyUserData);
    uint64_t (*runTaskLater)(uint64_t delayTicks, MantleTaskCallback cb, void* userData,
                             MantleDestroyUserDataFn destroyUserData);
    uint64_t (*runTaskTimer)(uint64_t delayTicks, uint64_t intervalTicks,
                             MantleTaskCallback cb, void* userData,
                             MantleDestroyUserDataFn destroyUserData);
    bool (*cancelTask)(uint64_t taskId);

    // Async Worker Pool & Main-Thread Guard (API-02)
    uint64_t (*runTaskAsync)(MantleTaskCallback cb, void* userData,
                             MantleDestroyUserDataFn destroyUserData);
    bool (*isPrimaryThread)(void);

    // Lifecycle-Bound Scheduler (API-24)
    uint64_t (*runEntityTaskLater)(int64_t entityUniqueId, uint64_t delayTicks,
                                   MantleTaskCallback cb, void* userData,
                                   MantleDestroyUserDataFn destroyUserData);
    uint64_t (*runEntityTaskTimer)(int64_t entityUniqueId, uint64_t delayTicks, uint64_t intervalTicks,
                                   MantleTaskCallback cb, void* userData,
                                   MantleDestroyUserDataFn destroyUserData);
    uint64_t (*runRegionTaskLater)(const char* dimension, int32_t chunkX, int32_t chunkZ,
                                   uint64_t delayTicks, MantleTaskCallback cb, void* userData,
                                   MantleDestroyUserDataFn destroyUserData);

    // Async Timers, Plugin Cancel & Tick/Uptime Getters (API-U83, API-U84)
    uint64_t (*runTaskLaterAsync)(uint64_t delayTicks, MantleTaskCallback cb, void* userData,
                                  MantleDestroyUserDataFn destroyUserData);
    uint64_t (*runTaskTimerAsync)(uint64_t delayTicks, uint64_t intervalTicks,
                                  MantleTaskCallback cb, void* userData,
                                  MantleDestroyUserDataFn destroyUserData);
    size_t (*cancelPluginTasks)(const char* pluginName);
    uint64_t (*runRegionTaskTimer)(const char* dimension, int32_t chunkX, int32_t chunkZ,
                                   uint64_t delayTicks, uint64_t intervalTicks,
                                   MantleTaskCallback cb, void* userData,
                                   MantleDestroyUserDataFn destroyUserData);
    uint64_t (*getCurrentTick)(void);
    uint64_t (*getServerUptimeMs)(void);

    // Bounded Timer & Pos-Based Region Task (API-U276, API-U396)
    uint64_t (*runTaskTimerBounded)(uint64_t delayTicks, uint64_t intervalTicks, uint64_t maxRuns,
                                    MantleTaskCallback cb, void* userData,
                                    MantleDestroyUserDataFn destroyUserData);
    uint64_t (*runRegionTaskAtPos)(const char* dimension, int32_t x, int32_t y, int32_t z,
                                   uint64_t delayTicks, MantleTaskCallback cb, void* userData,
                                   MantleDestroyUserDataFn destroyUserData);

    // Task Queue & Active Count Inspection (API-U125)
    bool (*isTaskQueued)(uint64_t taskId);
    size_t (*getActiveTaskCount)(const char* pluginName);

    // Next-Tick, Plugin Pending Count & Entity Sync Tasks
    uint64_t (*runTaskNextTick)(MantleTaskCallback cb, void* userData,
                                MantleDestroyUserDataFn destroyUserData);
    size_t (*getPendingTasksByPlugin)(const char* pluginName);
    uint64_t (*runEntityTaskAtSync)(int64_t entityId, MantleTaskCallback cb, void* userData,
                                    MantleDestroyUserDataFn destroyUserData);
    size_t (*getActiveEntityTaskCount)(void);
} MantleSchedulerApi;

#ifdef __cplusplus
}
#endif
