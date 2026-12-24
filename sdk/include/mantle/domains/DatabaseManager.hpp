#pragma once

#include "Core.hpp"

namespace mantle::sdk {

// Owned Parameter & Statement Helpers untuk Parameterized Queries & Transactions
class DbParam {
public:
    static DbParam null() { return DbParam(); }
    static DbParam i64(int64_t v) {
        DbParam p;
        p.type_ = MANTLE_DB_PARAM_INT64;
        p.intVal_ = v;
        return p;
    }
    static DbParam f64(double v) {
        DbParam p;
        p.type_ = MANTLE_DB_PARAM_DOUBLE;
        p.doubleVal_ = v;
        return p;
    }
    static DbParam text(std::string v) {
        DbParam p;
        p.type_ = MANTLE_DB_PARAM_TEXT;
        p.textVal_ = std::move(v);
        return p;
    }
    static DbParam blob(std::vector<uint8_t> v) {
        DbParam p;
        p.type_ = MANTLE_DB_PARAM_BLOB;
        p.blobVal_ = std::move(v);
        return p;
    }

    MantleDbParam toRaw() const noexcept {
        MantleDbParam raw{};
        raw.type = type_;
        raw.intVal = intVal_;
        raw.doubleVal = doubleVal_;
        raw.textVal = (type_ == MANTLE_DB_PARAM_TEXT) ? textVal_.c_str() : nullptr;
        raw.blobVal = (type_ == MANTLE_DB_PARAM_BLOB && !blobVal_.empty()) ? blobVal_.data() : nullptr;
        raw.blobSize = (type_ == MANTLE_DB_PARAM_BLOB) ? blobVal_.size() : 0;
        return raw;
    }

private:
    MantleDbParamType type_ = MANTLE_DB_PARAM_NULL;
    int64_t intVal_ = 0;
    double doubleVal_ = 0.0;
    std::string textVal_;
    std::vector<uint8_t> blobVal_;
};

struct DbStatement {
    std::string sql;
    std::vector<DbParam> params;
};

// RAII Handle untuk SQLite3 / MySQL Database Connection
class ScopedDatabase {
public:
    ScopedDatabase() = default;
    ScopedDatabase(const MantleDatabaseApi* api, uint64_t handle)
        : api_(api), handle_(handle) {}
    ~ScopedDatabase() { close(); }

    ScopedDatabase(const ScopedDatabase&) = delete;
    ScopedDatabase& operator=(const ScopedDatabase&) = delete;

    ScopedDatabase(ScopedDatabase&& other) noexcept
        : api_(other.api_), handle_(other.handle_) {
        other.api_ = nullptr;
        other.handle_ = 0;
    }

    ScopedDatabase& operator=(ScopedDatabase&& other) noexcept {
        if (this != &other) {
            close();
            api_ = other.api_;
            handle_ = other.handle_;
            other.api_ = nullptr;
            other.handle_ = 0;
        }
        return *this;
    }

    bool execAsync(const std::string& sql, MantleDbExecCallback cb = nullptr, void* userData = nullptr,
                   MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (handle_ == 0 || !api_ || !api_->execAsync) return false;
        return api_->execAsync(handle_, sql.c_str(), cb, userData, destroyUserData);
    }

    bool execAsync(const std::string& sql, std::function<void(const DbExecResult&)> cb) const {
        if (handle_ == 0 || !api_ || !api_->execAsync) return false;
        if (!cb) return api_->execAsync(handle_, sql.c_str(), nullptr, nullptr, nullptr);
        auto* heapFn = new detail::DbExecCallbackFn(std::move(cb));
        if (!api_->execAsync(handle_, sql.c_str(), &detail::dbExecTrampoline, heapFn,
                             &detail::destroyHeapCallback<detail::DbExecCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool queryAsync(const std::string& sql, MantleDbQueryCallback cb, void* userData = nullptr,
                    MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (handle_ == 0 || !api_ || !api_->queryAsync) return false;
        return api_->queryAsync(handle_, sql.c_str(), cb, userData, destroyUserData);
    }

    bool queryAsync(const std::string& sql, std::function<void(const DbQueryResult&)> cb) const {
        if (handle_ == 0 || !api_ || !api_->queryAsync || !cb) return false;
        auto* heapFn = new detail::DbQueryCallbackFn(std::move(cb));
        if (!api_->queryAsync(handle_, sql.c_str(), &detail::dbQueryTrampoline, heapFn,
                              &detail::destroyHeapCallback<detail::DbQueryCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool execParamsAsync(const std::string& sql, const std::vector<DbParam>& params,
                         std::function<void(const DbExecResult&)> cb = nullptr) const {
        if (handle_ == 0 || !detail::hasFn(api_, offsetof(MantleDatabaseApi, execParamsAsync), &MantleDatabaseApi::execParamsAsync)) return false;
        std::vector<MantleDbParam> rawParams;
        rawParams.reserve(params.size());
        for (const auto& p : params) rawParams.push_back(p.toRaw());
        if (!cb) {
            return api_->execParamsAsync(handle_, sql.c_str(),
                                         rawParams.empty() ? nullptr : rawParams.data(), rawParams.size(),
                                         nullptr, nullptr, nullptr);
        }
        auto* heapFn = new detail::DbExecCallbackFn(std::move(cb));
        if (!api_->execParamsAsync(handle_, sql.c_str(),
                                   rawParams.empty() ? nullptr : rawParams.data(), rawParams.size(),
                                   &detail::dbExecTrampoline, heapFn,
                                   &detail::destroyHeapCallback<detail::DbExecCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool queryParamsAsync(const std::string& sql, const std::vector<DbParam>& params,
                          std::function<void(const DbQueryResult&)> cb) const {
        if (handle_ == 0 || !cb ||
            !detail::hasFn(api_, offsetof(MantleDatabaseApi, queryParamsAsync), &MantleDatabaseApi::queryParamsAsync)) return false;
        std::vector<MantleDbParam> rawParams;
        rawParams.reserve(params.size());
        for (const auto& p : params) rawParams.push_back(p.toRaw());
        auto* heapFn = new detail::DbQueryCallbackFn(std::move(cb));
        if (!api_->queryParamsAsync(handle_, sql.c_str(),
                                    rawParams.empty() ? nullptr : rawParams.data(), rawParams.size(),
                                    &detail::dbQueryTrampoline, heapFn,
                                    &detail::destroyHeapCallback<detail::DbQueryCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool runTransactionAsync(const std::vector<DbStatement>& statements,
                             std::function<void(const DbExecResult&)> cb = nullptr) const {
        if (handle_ == 0 || statements.empty() ||
            !detail::hasFn(api_, offsetof(MantleDatabaseApi, runTransactionAsync), &MantleDatabaseApi::runTransactionAsync)) return false;
        std::vector<std::vector<MantleDbParam>> paramStorage(statements.size());
        std::vector<MantleDbStatement> rawStmts;
        rawStmts.reserve(statements.size());
        for (size_t i = 0; i < statements.size(); ++i) {
            paramStorage[i].reserve(statements[i].params.size());
            for (const auto& p : statements[i].params) paramStorage[i].push_back(p.toRaw());
            rawStmts.push_back({statements[i].sql.c_str(),
                                paramStorage[i].empty() ? nullptr : paramStorage[i].data(),
                                paramStorage[i].size()});
        }
        if (!cb) {
            return api_->runTransactionAsync(handle_, rawStmts.data(), rawStmts.size(), nullptr, nullptr, nullptr);
        }
        auto* heapFn = new detail::DbExecCallbackFn(std::move(cb));
        if (!api_->runTransactionAsync(handle_, rawStmts.data(), rawStmts.size(),
                                       &detail::dbExecTrampoline, heapFn,
                                       &detail::destroyHeapCallback<detail::DbExecCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool setMainThreadCallbacks(bool deliverOnMainThread) const {
        if (handle_ == 0 || !detail::hasFn(api_, offsetof(MantleDatabaseApi, setMainThreadCallbacks), &MantleDatabaseApi::setMainThreadCallbacks)) {
            return false;
        }
        return api_->setMainThreadCallbacks(handle_, deliverOnMainThread);
    }

    bool checkpoint() const {
        if (handle_ == 0 || !detail::hasFn(api_, offsetof(MantleDatabaseApi, checkpoint), &MantleDatabaseApi::checkpoint)) {
            return false;
        }
        return api_->checkpoint(handle_);
    }

    size_t pendingQueryCount() const {
        if (handle_ == 0 || !detail::hasFn(api_, offsetof(MantleDatabaseApi, getPendingQueryCount), &MantleDatabaseApi::getPendingQueryCount)) {
            return 0;
        }
        return api_->getPendingQueryCount(handle_);
    }

    bool isOpen() const {
        return handle_ != 0 && api_ && api_->isOpen && api_->isOpen(handle_);
    }

    std::string lastError() const {
        if (handle_ == 0 || !api_ || !api_->getLastError) return "";
        return detail::readCStringFixed(512, [this](char* buf, size_t cap) {
            return api_->getLastError(handle_, buf, cap);
        });
    }

    void close() {
        if (handle_ != 0 && api_ && api_->close) {
            api_->close(handle_);
        }
        api_ = nullptr;
        handle_ = 0;
    }

    uint64_t release() noexcept {
        uint64_t h = handle_;
        api_ = nullptr;
        handle_ = 0;
        return h;
    }

    uint64_t handle() const { return handle_; }
    const MantleDatabaseApi* raw() const { return api_; }
    explicit operator bool() const { return handle_ != 0; }

private:
    const MantleDatabaseApi* api_ = nullptr;
    uint64_t handle_ = 0;
};

// Schema Migration Utility separated from ScopedDatabase RAII connection handle
class DatabaseMigrator {
public:
    explicit DatabaseMigrator(const ScopedDatabase& db)
        : api_(db.raw()), handle_(db.handle()) {}
    DatabaseMigrator(const MantleDatabaseApi* api, uint64_t handle)
        : api_(api), handle_(handle) {}

    bool migrateAsync(int32_t targetVersion, const std::string& migrationSql,
                      std::function<void(const DbExecResult&)> cb = nullptr,
                      bool isMysql = false) const {
        if (handle_ == 0 || !api_ || targetVersion <= 0 || migrationSql.empty()) return false;
        const MantleDatabaseApi* apiCopy = api_;
        const uint64_t hCopy = handle_;

        auto sharedCb = std::make_shared<std::function<void(const DbExecResult&)>>(std::move(cb));
        auto notify = [sharedCb](const DbExecResult& res) {
            if (sharedCb && *sharedCb) (*sharedCb)(res);
        };

        auto runMigration = [apiCopy, hCopy, targetVersion, migrationSql, isMysql, notify](const DbQueryResult& q) {
            if (!q.ok) {
                notify(DbExecResult{false, 0, 0, q.error});
                return;
            }
            const int32_t currentVer = parseFirstJsonInt(q.rowsJson);
            if (currentVer >= targetVersion) {
                notify(DbExecResult{true, 0, 0, ""});
                return;
            }
            if (isMysql) {
                const bool queued = execAsyncRaw(apiCopy, hCopy, migrationSql,
                    [apiCopy, hCopy, targetVersion, notify](const DbExecResult& res) {
                        if (!res.ok) {
                            notify(res);
                            return;
                        }
                        const std::string verSql =
                            "REPLACE INTO _mantle_schema_version (id, version) VALUES (1, " +
                            std::to_string(targetVersion) + ");";
                        if (!execAsyncRaw(apiCopy, hCopy, verSql, notify)) {
                            notify(DbExecResult{false, 0, 0, "Failed to queue MySQL schema version update"});
                        }
                    });
                if (!queued) {
                    notify(DbExecResult{false, 0, 0, "Failed to queue MySQL migration DDL"});
                }
                return;
            }
            std::vector<DbStatement> stmts;
            stmts.push_back({migrationSql, {}});
            stmts.push_back({"PRAGMA user_version = " + std::to_string(targetVersion) + ";", {}});
            if (!runTransactionAsyncRaw(apiCopy, hCopy, stmts, notify)) {
                notify(DbExecResult{false, 0, 0, "Failed to queue migration transaction"});
            }
        };

        if (isMysql) {
            return execAsyncRaw(
                apiCopy, hCopy,
                "CREATE TABLE IF NOT EXISTS _mantle_schema_version (id INT PRIMARY KEY, version INT NOT NULL);",
                [apiCopy, hCopy, runMigration = std::move(runMigration), notify](const DbExecResult& createRes) mutable {
                    if (!createRes.ok) {
                        notify(DbExecResult{false, 0, 0, createRes.error});
                        return;
                    }
                    if (!queryAsyncRaw(apiCopy, hCopy,
                                       "SELECT version FROM _mantle_schema_version WHERE id = 1;",
                                       std::move(runMigration))) {
                        notify(DbExecResult{false, 0, 0, "Failed to queue MySQL schema version query"});
                    }
                });
        }
        return queryAsyncRaw(apiCopy, hCopy, "PRAGMA user_version;", std::move(runMigration));
    }

private:
    static int32_t parseFirstJsonInt(const std::string& json) {
        size_t objStart = json.find('{');
        if (objStart == std::string::npos) return 0;
        size_t objEnd = json.find('}', objStart);
        if (objEnd == std::string::npos) objEnd = json.size();
        size_t keyEnd = json.find('"', objStart + 1);
        if (keyEnd == std::string::npos || keyEnd >= objEnd) return 0;
        keyEnd = json.find('"', keyEnd + 1);
        if (keyEnd == std::string::npos || keyEnd >= objEnd) return 0;
        size_t colon = json.find(':', keyEnd + 1);
        if (colon == std::string::npos || colon >= objEnd) return 0;
        size_t p = colon + 1;
        while (p < objEnd && (json[p] == ' ' || json[p] == '\t' || json[p] == '\r' || json[p] == '\n' || json[p] == '"')) ++p;
        bool neg = false;
        if (p < objEnd && json[p] == '-') { neg = true; ++p; }
        int64_t val = 0;
        bool hasDigit = false;
        while (p < objEnd && json[p] >= '0' && json[p] <= '9') {
            hasDigit = true;
            val = val * 10 + (json[p] - '0');
            ++p;
        }
        if (!hasDigit) return 0;
        return static_cast<int32_t>(neg ? -val : val);
    }

    static bool execAsyncRaw(const MantleDatabaseApi* api, uint64_t handle, const std::string& sql,
                             std::function<void(const DbExecResult&)> cb) {
        if (handle == 0 || !api || !api->execAsync) return false;
        if (!cb) return api->execAsync(handle, sql.c_str(), nullptr, nullptr, nullptr);
        auto* heapFn = new detail::DbExecCallbackFn(std::move(cb));
        if (!api->execAsync(handle, sql.c_str(), &detail::dbExecTrampoline, heapFn,
                            &detail::destroyHeapCallback<detail::DbExecCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    static bool queryAsyncRaw(const MantleDatabaseApi* api, uint64_t handle, const std::string& sql,
                              std::function<void(const DbQueryResult&)> cb) {
        if (handle == 0 || !api || !api->queryAsync || !cb) return false;
        auto* heapFn = new detail::DbQueryCallbackFn(std::move(cb));
        if (!api->queryAsync(handle, sql.c_str(), &detail::dbQueryTrampoline, heapFn,
                             &detail::destroyHeapCallback<detail::DbQueryCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    static bool runTransactionAsyncRaw(const MantleDatabaseApi* api, uint64_t handle,
                                       const std::vector<DbStatement>& statements,
                                       std::function<void(const DbExecResult&)> cb) {
        if (handle == 0 || statements.empty() ||
            !detail::hasFn(api, offsetof(MantleDatabaseApi, runTransactionAsync), &MantleDatabaseApi::runTransactionAsync)) {
            return false;
        }
        std::vector<std::vector<MantleDbParam>> paramStorage(statements.size());
        std::vector<MantleDbStatement> rawStmts;
        rawStmts.reserve(statements.size());
        for (size_t i = 0; i < statements.size(); ++i) {
            paramStorage[i].reserve(statements[i].params.size());
            for (const auto& p : statements[i].params) paramStorage[i].push_back(p.toRaw());
            rawStmts.push_back({statements[i].sql.c_str(),
                                paramStorage[i].empty() ? nullptr : paramStorage[i].data(),
                                paramStorage[i].size()});
        }
        if (!cb) {
            return api->runTransactionAsync(handle, rawStmts.data(), rawStmts.size(), nullptr, nullptr, nullptr);
        }
        auto* heapFn = new detail::DbExecCallbackFn(std::move(cb));
        if (!api->runTransactionAsync(handle, rawStmts.data(), rawStmts.size(),
                                      &detail::dbExecTrampoline, heapFn,
                                      &detail::destroyHeapCallback<detail::DbExecCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    const MantleDatabaseApi* api_ = nullptr;
    uint64_t handle_ = 0;
};

class DatabaseManager {
public:
    explicit DatabaseManager(const MantleDatabaseApi* api = nullptr) : api_(api) {}

    ScopedDatabase open(const std::string& pluginName, const std::string& fileName) const {
        if (!api_ || !api_->open) return ScopedDatabase();
        uint64_t h = api_->open(pluginName.c_str(), fileName.c_str());
        return ScopedDatabase(api_, h);
    }

    ScopedDatabase openMysql(const std::string& host, uint16_t port,
                             const std::string& user, const std::string& password,
                             const std::string& database, uint32_t poolSize = 4,
                             uint32_t timeoutSec = 5) const {
        if (!detail::hasFn(api_, offsetof(MantleDatabaseApi, openMysql), &MantleDatabaseApi::openMysql)) return ScopedDatabase();
        MantleMysqlConfig cfg{};
        cfg.host = host.c_str();
        cfg.port = port;
        cfg.user = user.c_str();
        cfg.password = password.c_str();
        cfg.database = database.c_str();
        cfg.poolSize = poolSize;
        cfg.timeoutSec = timeoutSec;
        return ScopedDatabase(api_, api_->openMysql(&cfg));
    }

    bool isMysqlDriverAvailable() const {
        if (!detail::hasFn(api_, offsetof(MantleDatabaseApi, isMysqlDriverAvailable), &MantleDatabaseApi::isMysqlDriverAvailable)) return false;
        return api_->isMysqlDriverAvailable();
    }

    bool execAsync(uint64_t handle, const std::string& sql,
                   std::function<void(const DbExecResult&)> cb = nullptr) const {
        if (handle == 0 || !api_ || !api_->execAsync) return false;
        if (!cb) return api_->execAsync(handle, sql.c_str(), nullptr, nullptr, nullptr);
        auto* heapFn = new detail::DbExecCallbackFn(std::move(cb));
        if (!api_->execAsync(handle, sql.c_str(), &detail::dbExecTrampoline, heapFn,
                             &detail::destroyHeapCallback<detail::DbExecCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool queryAsync(uint64_t handle, const std::string& sql,
                    std::function<void(const DbQueryResult&)> cb) const {
        if (handle == 0 || !api_ || !api_->queryAsync || !cb) return false;
        auto* heapFn = new detail::DbQueryCallbackFn(std::move(cb));
        if (!api_->queryAsync(handle, sql.c_str(), &detail::dbQueryTrampoline, heapFn,
                              &detail::destroyHeapCallback<detail::DbQueryCallbackFn>)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool close(uint64_t handle) const {
        return api_ && api_->close && api_->close(handle);
    }

    bool isOpen(uint64_t handle) const {
        return api_ && api_->isOpen && api_->isOpen(handle);
    }

    std::string lastError(uint64_t handle) const {
        if (handle == 0 || !api_ || !api_->getLastError) return "";
        return detail::readCStringTwoCall([this, handle](char* buf, size_t cap) {
            return api_->getLastError(handle, buf, cap);
        });
    }

    bool isSqliteDriverAvailable() const {
        if (!detail::hasFn(api_, offsetof(MantleDatabaseApi, isSqliteDriverAvailable), &MantleDatabaseApi::isSqliteDriverAvailable)) return true;
        return api_->isSqliteDriverAvailable();
    }
    size_t closePluginDatabases(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleDatabaseApi, closePluginDatabases), &MantleDatabaseApi::closePluginDatabases)) return 0;
        return api_->closePluginDatabases(pluginName.c_str());
    }
    const MantleDatabaseApi* raw() const { return api_; }
    const MantleDatabaseApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleDatabaseApi* api_ = nullptr;
};

} // namespace mantle::sdk
