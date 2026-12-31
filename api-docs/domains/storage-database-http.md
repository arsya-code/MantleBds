# Domain: Storage, Database, HTTP & WebSocket (`MantleStorageApi`, `MantleDatabaseApi`, `MantleHttpApi`, `MantleWebSocketApi`)

Menyediakan persistent key-value storage bawaan, driver database SQLite & MySQL (sync & async dengan prepared statement dan WAL checkpoint), klien HTTP/HTTPS asinkron, serta klien WebSocket RFC 6455 (`ws://` & `wss://` via opsional `dlopen` OpenSSL).

---

## MantleStorageApi (`ctx->storage`)

Penyimpanan key-value persisten berbasis scope (`GLOBAL`, `WORLD`, `PLAYER`).

**Total Fungsi C ABI:** `17` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3321)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `setProperty` | `bool` | `MantleStorageScope scope, const char* targetId, const char* key, const char* value` | - |
| `getProperty` | `bool` | `MantleStorageScope scope, const char* targetId, const char* key, char* outBuf, size_t bufSize` | - |
| `removeProperty` | `bool` | `MantleStorageScope scope, const char* targetId, const char* key` | - |
| `hasProperty` | `bool` | `MantleStorageScope scope, const char* targetId, const char* key` | Batch 1A: Prefix Inspection & Typed Persistent Data (API-U100, API-U101) |
| `listProperties` | `size_t` | `MantleStorageScope scope, const char* targetId, const char* prefix, MantleStringVisitorCallback cb, void* userData` | - |
| `clearProperties` | `size_t` | `MantleStorageScope scope, const char* targetId, const char* prefix` | - |
| `setInt64` | `bool` | `MantleStorageScope scope, const char* targetId, const char* key, int64_t value` | - |
| `getInt64` | `bool` | `MantleStorageScope scope, const char* targetId, const char* key, int64_t* outValue` | - |
| `setDouble` | `bool` | `MantleStorageScope scope, const char* targetId, const char* key, double value` | - |
| `getDouble` | `bool` | `MantleStorageScope scope, const char* targetId, const char* key, double* outValue` | - |
| `setBytes` | `bool` | `MantleStorageScope scope, const char* targetId, const char* key, const uint8_t* data, size_t size` | - |
| `getBytes` | `size_t` | `MantleStorageScope scope, const char* targetId, const char* key, uint8_t* outBuf, size_t bufSize` | - |
| `atomicIncrementInt64` | `bool` | `MantleStorageScope scope, const char* targetId, const char* key, int64_t delta, int64_t* outNewValue` | P1 Batch 1: Atomic Int64 Increment (API-U357) |
| `exportScopeJson` | `size_t` | `MantleStorageScope scope, const char* targetId, char* outBuf, size_t bufSize` | Storage Scope Export/Import, Target Listing & Property Copy |
| `importScopeJson` | `bool` | `MantleStorageScope scope, const char* targetId, const char* jsonStr` | - |
| `listPropertyTargets` | `size_t` | `MantleStorageScope scope, MantleStringVisitorCallback cb, void* userData` | - |
| `copyProperties` | `size_t` | `MantleStorageScope scope, const char* srcTargetId, const char* dstTargetId, const char* prefix` | - |

---

## MantleDatabaseApi (`ctx->database`)

Mendukung SQLite bawaan dan MySQL (`openMysql`). Gunakan query asinkron + `setMainThreadCallbacks(handle, true)` agar tidak memblokir TPS server.

**Total Fungsi C ABI:** `14` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3508)

### Contoh Penggunaan
```cpp
auto db = server.database().openSqlite(dataDir + "/economy.db");
db.setMainThreadCallbacks(true);
db.execAsync("CREATE TABLE IF NOT EXISTS balances (xuid TEXT PRIMARY KEY, coins INTEGER)");
```

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `open` | `uint64_t` | `const char* pluginName, const char* fileName` | - |
| `execAsync` | `bool` | `uint64_t handle, const char* sql, MantleDbExecCallback cb, void* userData` | - |
| `queryAsync` | `bool` | `uint64_t handle, const char* sql, MantleDbQueryCallback cb, void* userData` | - |
| `close` | `bool` | `uint64_t handle` | - |
| `isOpen` | `bool` | `uint64_t handle` | - |
| `getLastError` | `size_t` | `uint64_t handle, char* outBuf, size_t bufSize` | - |
| `execParamsAsync` | `bool` | `uint64_t handle, const char* sql, const MantleDbParam* params, size_t paramCount, MantleDbExecCallback cb, void* userData` | Append-Only: Parameterized Queries, Atomic Transactions, Main-Thread Delivery, Maintenance & MySQL Pool |
| `queryParamsAsync` | `bool` | `uint64_t handle, const char* sql, const MantleDbParam* params, size_t paramCount, MantleDbQueryCallback cb, void* userData` | - |
| `runTransactionAsync` | `bool` | `uint64_t handle, const MantleDbStatement* statements, size_t statementCount, MantleDbExecCallback cb, void* userData` | - |
| `setMainThreadCallbacks` | `bool` | `uint64_t handle, bool deliverOnMainThread` | - |
| `checkpoint` | `bool` | `uint64_t handle` | - |
| `getPendingQueryCount` | `size_t` | `uint64_t handle` | - |
| `openMysql` | `uint64_t` | `const MantleMysqlConfig* config` | - |
| `isMysqlDriverAvailable` | `bool` | `void` | - |

---

## MantleHttpApi (`ctx->http`)

Request HTTP/HTTPS asinkron non-blocking (GET, POST, custom method & headers).

**Total Fungsi C ABI:** `3` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3498)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `requestAsync` | `uint64_t` | `const char* method, const char* url, const char* headersJson, const char* body, int32_t timeoutMs, MantleHttpResponseCallback cb, void* userData` | - |
| `getPendingRequestCount` | `size_t` | `void` | - |
| `cancelRequest` | `bool` | `uint64_t requestId` | - |

> **Dukungan HTTPS (`https://`):** Otomatis aktif bila OpenSSL (`libssl.so.3` atau `libssl.so.1.1`) tersedia di host (dimuat dinamis via `dlopen`, nol dependensi link).

---

## MantleWebSocketApi (`ctx->websocket`)

Klien WebSocket RFC 6455 asinkron non-blocking (`ws://` dan `wss://` via opsional `dlopen` OpenSSL) dengan dukungan text/binary frame, auto-PONG, serta opsi `deliverOnMainThread` agar callback aman memanggil API gameplay.

**Total Fungsi C ABI:** `8` (`@stability stable`, `@backend pure`)

### Contoh Penggunaan (C++17 RAII)
```cpp
auto ws = server.websocket().connectAsync(
    "wss://echo.websocket.events",
    [](const mantle::sdk::WsMessage& msg) {
        if (msg.type == MANTLE_WS_OPEN) {
            // Terhubung!
        } else if (msg.type == MANTLE_WS_TEXT) {
            // Terima teks: msg.text()
        }
    },
    "", 10000, /*deliverOnMainThread=*/true
);
ws.sendText("{\"hello\":\"mantle\"}");
```

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `connectAsync` | `uint64_t` | `const char* url, const char* headersJson, int32_t timeoutMs, bool deliverOnMainThread, MantleWsCallback cb, void* userData` | Membuka koneksi WebSocket `ws://` / `wss://` secara asinkron |
| `sendText` | `bool` | `uint64_t connId, const char* text, size_t len` | Mengirim frame TEXT |
| `sendBinary` | `bool` | `uint64_t connId, const uint8_t* data, size_t len` | Mengirim frame BINARY |
| `ping` | `bool` | `uint64_t connId` | Mengirim frame PING |
| `close` | `bool` | `uint64_t connId, int32_t closeCode, const char* reason` | Menutup koneksi dengan close code RFC 6455 |
| `isConnected` | `bool` | `uint64_t connId` | Mengecek apakah koneksi aktif |
| `getActiveConnectionCount` | `size_t` | `void` | Jumlah koneksi WebSocket aktif saat ini |
| `isTlsAvailable` | `bool` | `void` | Mengecek apakah `libssl.so.3`/`libssl.so.1.1` tersedia untuk `wss://` |

---

## Wrapper C++17 (`MantleAPI.hpp`)

### `class mantle::sdk::StorageManager`

**Public Methods (15):**
```cpp
explicit StorageManager(const MantleStorageApi* api = nullptr) : api_(api);
bool setProperty(MantleStorageScope scope, const std::string& targetId, const std::string& key, const std::string& value) const;
std::string getProperty(MantleStorageScope scope, const std::string& targetId, const std::string& key, const std::string& defVal = "") const;
bool removeProperty(MantleStorageScope scope, const std::string& targetId, const std::string& key) const;
bool hasProperty(MantleStorageScope scope, const std::string& targetId, const std::string& key) const;
std::vector<std::string> listProperties(MantleStorageScope scope, const std::string& targetId, const std::string& prefix = "") const;
size_t clearProperties(MantleStorageScope scope, const std::string& targetId, const std::string& prefix = "") const;
bool setInt64(MantleStorageScope scope, const std::string& targetId, const std::string& key, int64_t val) const;
std::optional<int64_t> getInt64(MantleStorageScope scope, const std::string& targetId, const std::string& key) const;
bool setDouble(MantleStorageScope scope, const std::string& targetId, const std::string& key, double val) const;
std::optional<double> getDouble(MantleStorageScope scope, const std::string& targetId, const std::string& key) const;
bool setBytes(MantleStorageScope scope, const std::string& targetId, const std::string& key, const std::vector<uint8_t>& data) const;
std::vector<uint8_t> getBytes(MantleStorageScope scope, const std::string& targetId, const std::string& key) const;
std::optional<int64_t> atomicIncrementInt64(MantleStorageScope scope, const std::string& targetId, const std::string& key, int64_t delta) const;
const MantleStorageApi* raw() const;
```

### `class mantle::sdk::DatabaseManager`

**Public Methods (14):**
```cpp
explicit DatabaseManager(const MantleDatabaseApi* api = nullptr) : api_(api);
ScopedDatabase open(const std::string& pluginName, const std::string& fileName) const;
ScopedDatabase openMysql(const std::string& host, uint16_t port, const std::string& user, const std::string& password, const std::string& database, uint32_t poolSize = 4, uint32_t timeoutSec = 5) const;
bool isMysqlDriverAvailable() const;
bool execAsync(uint64_t handle, const std::string& sql, std::function<void(const DbExecResult&)> cb = nullptr) const;
std::function<void(const DbExecResult&)> cb = nullptr) const;
bool queryAsync(uint64_t handle, const std::string& sql, std::function<void(const DbQueryResult&)> cb) const;
std::function<void(const DbQueryResult&)> cb) const;
bool close(uint64_t handle) const;
bool isOpen(uint64_t handle) const;
std::string lastError(uint64_t handle) const;
const MantleDatabaseApi* raw() const;
const MantleDatabaseApi* operator->() const;
explicit operator bool() const;
```

### `class mantle::sdk::ScopedDatabase`
> RAII Handle untuk SQLite3 / MySQL Database Connection

**Public Methods (27):**
```cpp
ScopedDatabase() = default;
ScopedDatabase(const MantleDatabaseApi* api, uint64_t handle) : api_(api), handle_(handle);
ScopedDatabase(const ScopedDatabase&) = delete;
ScopedDatabase& operator=(const ScopedDatabase&) = delete;
ScopedDatabase(ScopedDatabase&& other) noexcept : api_(other.api_), handle_(other.handle_);
ScopedDatabase& operator=(ScopedDatabase&& other) noexcept;
bool execAsync(const std::string& sql, MantleDbExecCallback cb = nullptr, void* userData = nullptr) const;
bool execAsync(const std::string& sql, std::function<void(const DbExecResult&)> cb) const;
bool queryAsync(const std::string& sql, MantleDbQueryCallback cb, void* userData = nullptr) const;
bool queryAsync(const std::string& sql, std::function<void(const DbQueryResult&)> cb) const;
bool execParamsAsync(const std::string& sql, const std::vector<DbParam>& params, std::function<void(const DbExecResult&)> cb = nullptr) const;
std::function<void(const DbExecResult&)> cb = nullptr) const;
bool queryParamsAsync(const std::string& sql, const std::vector<DbParam>& params, std::function<void(const DbQueryResult&)> cb) const;
std::function<void(const DbQueryResult&)> cb) const;
bool runTransactionAsync(const std::vector<DbStatement>& statements, std::function<void(const DbExecResult&)> cb = nullptr) const;
std::function<void(const DbExecResult&)> cb = nullptr) const;
bool migrateAsync(int32_t targetVersion, const std::string& migrationSql, std::function<void(const DbExecResult&)> cb = nullptr) const;
std::function<void(const DbExecResult&)> cb = nullptr) const;
bool setMainThreadCallbacks(bool deliverOnMainThread) const;
bool checkpoint() const;
size_t pendingQueryCount() const;
bool isOpen() const;
std::string lastError() const;
void close();
uint64_t release() noexcept;
uint64_t handle() const;
explicit operator bool() const;
```

### `class mantle::sdk::DbParam`
> Owned Parameter & Statement Helpers untuk Parameterized Queries & Transactions

**Public Methods (6):**
```cpp
static DbParam null();
static DbParam i64(int64_t v);
static DbParam f64(double v);
static DbParam text(std::string v);
static DbParam blob(std::vector<uint8_t> v);
MantleDbParam toRaw() const noexcept;
```

### `struct mantle::sdk::DbStatement`

**Public Fields:**
```cpp
std::string sql;
std::vector<DbParam> params;
```

### `struct mantle::sdk::DbExecResult`

**Public Fields:**
```cpp
bool ok = false;
int64_t rowsAffected = 0;
int64_t lastInsertId = 0;
std::string error;
```

### `struct mantle::sdk::DbQueryResult`

**Public Fields:**
```cpp
bool ok = false;
std::string rowsJson;
size_t rowCount = 0;
std::string error;
```

### `class mantle::sdk::HttpClient`

**Public Methods (14):**
```cpp
explicit HttpClient(const MantleHttpApi* api = nullptr) : api_(api);
uint64_t requestAsync(const std::string& method, const std::string& url, std::function<void(const HttpResponse&)> cb, const std::string& headersJson = "", const std::string& body = "", int32_t timeoutMs = 10000) const;
std::function<void(const HttpResponse&)> cb, const std::string& headersJson = "", const std::string& body = "", int32_t timeoutMs = 10000) const;
uint64_t getAsync(const std::string& url, std::function<void(const HttpResponse&)> cb, const std::string& headersJson = "", int32_t timeoutMs = 10000) const;
uint64_t postAsync(const std::string& url, const std::string& body, std::function<void(const HttpResponse&)> cb, const std::string& headersJson = "", int32_t timeoutMs = 10000) const;
std::function<void(const HttpResponse&)> cb, const std::string& headersJson = "", int32_t timeoutMs = 10000) const;
uint64_t putAsync(const std::string& url, const std::string& body, std::function<void(const HttpResponse&)> cb, const std::string& headersJson = "", int32_t timeoutMs = 10000) const;
std::function<void(const HttpResponse&)> cb, const std::string& headersJson = "", int32_t timeoutMs = 10000) const;
uint64_t deleteAsync(const std::string& url, std::function<void(const HttpResponse&)> cb, const std::string& headersJson = "", int32_t timeoutMs = 10000) const;
size_t pendingRequestCount() const;
bool cancelRequest(uint64_t requestId) const;
const MantleHttpApi* raw() const;
const MantleHttpApi* operator->() const;
explicit operator bool() const;
```

### `struct mantle::sdk::HttpResponse`

**Public Fields:**
```cpp
uint64_t requestId = 0;
int32_t statusCode = 0;
std::string headersJson;
std::string body;
std::string error;
bool ok = false;
```

### `class mantle::sdk::WebSocketManager` & `class mantle::sdk::ScopedWebSocket`

```cpp
// WebSocketManager (server.websocket())
ScopedWebSocket connectAsync(const std::string& url, ScopedWebSocket::Callback cb,
                             const std::string& headersJson = "", int32_t timeoutMs = 10000,
                             bool deliverOnMainThread = true) const;
bool sendText(uint64_t connId, const std::string& text) const;
bool sendBinary(uint64_t connId, const std::vector<uint8_t>& data) const;
bool ping(uint64_t connId) const;
bool close(uint64_t connId, int32_t closeCode = 1000, const std::string& reason = "") const;
bool isConnected(uint64_t connId) const;
size_t activeConnectionCount() const;
bool isTlsAvailable() const;

// ScopedWebSocket (RAII — otomatis menutup koneksi saat hancur)
bool sendText(const std::string& text) const;
bool sendBinary(const std::vector<uint8_t>& data) const;
bool ping() const;
bool isConnected() const;
void close(int32_t code = 1000, const std::string& reason = "");
```

---

## Domain #23: `ctx->httpServer` (`MantleHttpServerApi`)

**Stability:** `stable` | **Backend:** `pure` (POSIX HTTP/1.1 standalone & WebProfiler shared router) | **Capability:** `MANTLE_CAP_HTTP_SERVER` (`"http_server"`)

Memungkinkan plugin komunitas mengekspos endpoint HTTP/REST dan penerima **Webhook** (mis. Saweria, Trakteer, Tebex, Midtrans, Discord bot dua arah, live web map, atau web admin panel per-plugin). Route yang didaftarkan otomatis bekerja baik pada **standalone HTTP server** (`start()`/`stop()`) maupun terintegrasi ke **WebProfiler** bila aktif, serta otomatis dibersihkan oleh `PluginOwnershipRegistry` saat plugin di-unload/reload.

### C ABI (`MantleHttpServerApi` — 12 fungsi)

| Fungsi | Deskripsi |
|---|---|
| `start(bindAddress, port)` | Menjalankan HTTP/1.1 listener mandiri (`bindAddress` default `"127.0.0.1"`; `port = 0` untuk port ephemeral OS). |
| `stop()` | Menghentikan HTTP/1.1 listener mandiri secara bersih. |
| `isRunning()` | Mengecek apakah standalone HTTP server sedang berjalan. |
| `getPort()` | Mengembalikan port TCP aktual yang sedang di-listen. |
| `registerRoute(method, pathPattern, requireAuth, runOnMainThread, cb, userData)` | Mendaftarkan route (`"GET"`, `"POST"`, `"PUT"`, `"DELETE"`, `"PATCH"`, atau `"*"`). Mendukung exact match (`/api/shop/webhook`) dan prefix wildcard (`/api/map/*`). Mengembalikan `routeId` (`0` jika gagal atau path reserved seperti `/api/metrics`, `/api/debug`, `/api/ingest`). |
| `unregisterRoute(routeId)` | Melepas route berdasarkan `routeId`. |
| `getRegisteredRouteCount()` | Jumlah route plugin yang sedang aktif. |
| `listRoutes(cb, userData)` | Mengenumerasi seluruh route terdaftar. |
| `setAuthToken(token)` | Menetapkan token autentikasi (`X-Mantle-Token`, `Authorization: Bearer <token>`, atau `?token=...`) untuk route dengan `requireAuth = true` (default fallback ke token `WebProfiler`). |
| `setResponseText(res, statusCode, contentType, body)` | Helper aman untuk menulis response teks/JSON/HTML ke `MantleHttpServerResponse`. |
| `setResponseBytes(res, statusCode, contentType, data, len)` | Helper aman untuk menulis response biner (mis. PNG tile map) ke `MantleHttpServerResponse`. |
| `setResponseHeader(res, name, value)` | Menambahkan header HTTP tambahan (dengan proteksi anti-CRLF injection). |

### C++17 RAII Wrapper (`HttpServerManager` & `ScopedHttpRoute`)

```cpp
// Contoh penerima Webhook donasi (Saweria/Trakteer/Tebex) & admin endpoint terproteksi
auto hs = g_server.httpServer();
hs.start("127.0.0.1", 8085);
hs.setAuthToken("super_secret_token");

// 1. Public webhook (plugin verifikasi HMAC sendiri dari req.headersJson)
auto webhookRoute = hs.post("/api/store/webhook",
    [](const mantle::sdk::HttpRequestView& req, mantle::sdk::HttpResponseWriter& res) {
        g_server.logger().info("Store", ("Webhook dari " + req.remoteIp + ": " + req.bodyText()).c_str());
        res.header("X-Store-Processed", "true");
        res.json(200, "{\"ok\":true}");
    }, /*requireAuth=*/false, /*runOnMainThread=*/true);

// 2. Endpoint admin terproteksi X-Mantle-Token / Bearer token
auto adminRoute = hs.get("/api/store/status/*",
    [](const mantle::sdk::HttpRequestView& req, mantle::sdk::HttpResponseWriter& res) {
        res.json(200, "{\"target\":\"" + req.pathSuffix + "\"}");
    }, /*requireAuth=*/true);
```

---

[← Kembali ke Indeks](../README.md)
### Cleanup Per-Plugin, Driver Check & Async HTTP Server
- `cancelPluginRequests(pluginName)`: membatalkan request HTTP tertunda milik plugin (`ctx->http`).
- `closePluginDatabases(pluginName)`: menutup seluruh koneksi database milik plugin (`ctx->database`).
- `isSqliteDriverAvailable()`: mengecek ketersediaan driver SQLite (`ctx->database`).
- `closePluginConnections(pluginName)`: menutup seluruh koneksi WebSocket milik plugin (`ctx->websocket`).
- `registerAsyncRoute(method, pathPattern, requireAuth, runOnMainThread, cb, userData)`: mendaftarkan route HTTP async (`ctx->httpServer`).
- `completeAsyncResponse(responseHandle, statusCode, contentType, data, len, headersJson)`: menyelesaikan respons HTTP async (`ctx->httpServer`).
- `unregisterPluginRoutes(pluginName)`: melepas seluruh route milik plugin (`ctx->httpServer`).
- `setAuthCallback(cb, userData)`: mendaftarkan callback otorisasi custom untuk route `requireAuth` (`ctx->httpServer`).
- `getBindAddress(outBuf, bufSize)`: two-pass getter alamat bind aktif `HttpServer` (`ctx->httpServer`).
- `isAuthEnabled()`: mengembalikan `true` bila token atau callback otorisasi HTTP sedang aktif (`ctx->httpServer`).
