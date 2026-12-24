#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// Built-in Async SQLite3 & Optional MySQL/MariaDB Database Domain
// @stability stable @backend pure (dlopen SQLite3 + optional MySQL)
typedef struct MantleDatabaseApi {
    uint32_t structSize;
    uint64_t (*open)(const char* pluginName, const char* fileName);
    bool (*execAsync)(uint64_t handle, const char* sql, MantleDbExecCallback cb, void* userData,
                      MantleDestroyUserDataFn destroyUserData);
    bool (*queryAsync)(uint64_t handle, const char* sql, MantleDbQueryCallback cb, void* userData,
                       MantleDestroyUserDataFn destroyUserData);
    bool (*close)(uint64_t handle);
    bool (*isOpen)(uint64_t handle);
    size_t (*getLastError)(uint64_t handle, char* outBuf, size_t bufSize);

    // Parameterized Queries, Atomic Transactions, Main-Thread Delivery, Maintenance & MySQL Pool
    bool (*execParamsAsync)(uint64_t handle, const char* sql,
                            const MantleDbParam* params, size_t paramCount,
                            MantleDbExecCallback cb, void* userData,
                            MantleDestroyUserDataFn destroyUserData);
    bool (*queryParamsAsync)(uint64_t handle, const char* sql,
                             const MantleDbParam* params, size_t paramCount,
                             MantleDbQueryCallback cb, void* userData,
                             MantleDestroyUserDataFn destroyUserData);
    bool (*runTransactionAsync)(uint64_t handle, const MantleDbStatement* statements, size_t statementCount,
                                MantleDbExecCallback cb, void* userData,
                                MantleDestroyUserDataFn destroyUserData);
    bool (*setMainThreadCallbacks)(uint64_t handle, bool deliverOnMainThread);
    bool (*checkpoint)(uint64_t handle);
    size_t (*getPendingQueryCount)(uint64_t handle);
    uint64_t (*openMysql)(const MantleMysqlConfig* config);
    bool (*isMysqlDriverAvailable)(void);
    // Hot-Reload Per-Plugin Cleanup
    size_t (*closePluginDatabases)(const char* pluginName);
    //: pasangan simetris dari isMysqlDriverAvailable
    bool (*isSqliteDriverAvailable)(void);
} MantleDatabaseApi;

#ifdef __cplusplus
}
#endif
