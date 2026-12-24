# Domain #27: `MantleNbtApi` (`ctx->nbt` / `mantle::sdk::NbtManager`)

Pure C++17 zero-dependency **Bedrock Little-Endian NBT & JSON Compound** engine with handle-based storage, anti-DoS recursion/length guards (`maxDepth = 64`), and per-plugin owner cleanup.

| C Function (`MantleNbtApi`) | Signature & Behavior |
| --- | --- |
| `createCompound` | `uint64_t createCompound(void)` — Creates a new empty NBT compound owned by the current plugin context and returns its opaque handle. |
| `parseBinary` | `uint64_t parseBinary(const uint8_t* data, size_t len)` — Parses a Bedrock Little-Endian binary NBT compound (supports all 12 tag types) and returns its handle (`0` on invalid/corrupt input). |
| `parseJson` | `uint64_t parseJson(const char* jsonStr)` — Parses a JSON object string into an NBT compound handle (`0` on syntax error). |
| `serializeBinary` | `size_t serializeBinary(uint64_t handle, uint8_t* outBuf, size_t bufSize)` — Two-pass serializer writing Bedrock Little-Endian binary NBT bytes (pass `outBuf = nullptr, bufSize = 0` to query required size). |
| `toJson` | `size_t toJson(uint64_t handle, char* outBuf, size_t bufSize)` — Two-pass serializer converting the NBT compound to a JSON string. |
| `destroy` | `bool destroy(uint64_t handle)` — Frees an NBT compound handle immediately. |
| `hasKey` | `bool hasKey(uint64_t handle, const char* key)` — Returns `true` if `key` exists in the root compound. |
| `removeKey` | `bool removeKey(uint64_t handle, const char* key)` — Removes `key` from the root compound. |
| `getKeyCount` | `size_t getKeyCount(uint64_t handle)` — Returns the number of keys in the root compound. |
| `setInt` | `bool setInt(uint64_t handle, const char* key, int64_t value)` — Stores an integer (`TAG_Int` if fits in `int32_t`, otherwise `TAG_Long`). |
| `getInt` | `int64_t getInt(uint64_t handle, const char* key, int64_t defaultValue)` — Reads an integer tag (or `defaultValue` if absent/incompatible). |
| `setDouble` | `bool setDouble(uint64_t handle, const char* key, double value)` — Stores a `TAG_Double`. |
| `getDouble` | `double getDouble(uint64_t handle, const char* key, double defaultValue)` — Reads a numeric tag as `double` (or `defaultValue`). |
| `setString` | `bool setString(uint64_t handle, const char* key, const char* value)` — Stores a `TAG_String`. |
| `getString` | `size_t getString(uint64_t handle, const char* key, char* outBuf, size_t bufSize)` — Two-pass reader for a `TAG_String` value. |
| `clearPluginTags` | `size_t clearPluginTags(const char* pluginName)` — Frees all NBT handles owned by `pluginName` and returns the count freed. |
