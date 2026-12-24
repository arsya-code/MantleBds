# Domain: Packets, Messenger & Recipes (`MantlePacketApi`, `MantleMessengerApi`, `MantleRecipeApi`)

Menyediakan intersepsi & pengiriman paket Bedrock mentah (`MantlePacketApi`), komunikasi dua arah Plugin C++ ↔ Behavior Pack (`MantleMessengerApi`), serta pendaftaran resep crafting & smelting kustom (`MantleRecipeApi`).

---

## MantlePacketApi (`ctx->packets`)

Gunakan bersama [`MantleBinaryStream.hpp`](../cpp-sdk/binary-stream.md) untuk decode/encode payload paket Bedrock.

**Total Fungsi C ABI:** `9` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3357)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `onPacketReceive` | `uint64_t` | `int32_t packetId, MantlePacketCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPacketSend` | `uint64_t` | `int32_t packetId, MantlePacketCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `unregister` | `bool` | `uint64_t listenerId` | - |
| `getRegisteredPacketListenerCount` | `size_t` | `int32_t packetId` | P1 Batch 1: Packet Listener Inspection (API-U418) |
| `clearPluginPacketListeners` | `size_t` | `const char* pluginName` | - |
| `sendRawPacket` | `bool` | `const char* playerName, int32_t packetId, const uint8_t* payload, size_t size` | P1 Native Batch 4: Raw Packet Send/Broadcast (API-U104 — 100% Packet P1 Done!) |
| `broadcastRawPacket` | `bool` | `int32_t packetId, const uint8_t* payload, size_t size` | - |
| `flushPlayerNetwork` | `bool` | `const char* playerName` | Network Flush & Per-Packet Statistics |
| `getPacketStats` | `bool` | `int32_t packetId, uint64_t* outInbound, uint64_t* outOutbound` | - |

---

## MantleMessengerApi (`ctx->messenger`)

Jembatan pesan dua arah dengan Behavior Pack (`@minecraft/server`) via `scriptevent` dan channel `[MANTLE_PLUGIN_MSG]`.

**Total Fungsi C ABI:** `6` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3214)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `sendScriptEvent` | `bool` | `const char* eventId, const char* message` | - |
| `registerIncomingChannel` | `uint64_t` | `const char* channel, MantlePluginMessageCallback cb, void* userData` | - |
| `unregisterIncomingChannel` | `bool` | `uint64_t registrationId` | - |
| `sendCrossPluginMessage` | `bool` | `const char* targetPlugin, const char* channel, const char* payload, size_t size` | P1 Batch 4: Cross-Plugin Lightweight Messaging (API-U95) |
| `listRegisteredChannels` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | Messaging Channel Inspection |
| `isChannelRegistered` | `bool` | `const char* channel` | - |

---

## MantleRecipeApi (`ctx->recipes`)

Daftarkan resep shaped, shapeless, dan furnace secara programatis.

**Total Fungsi C ABI:** `17` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3438)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `addShapedRecipe` | `bool` | `const MantleShapedRecipe* recipe` | - |
| `addShapelessRecipe` | `bool` | `const MantleShapelessRecipe* recipe` | - |
| `addFurnaceRecipe` | `bool` | `const MantleFurnaceRecipe* recipe` | - |
| `removeRecipe` | `bool` | `const char* recipeId` | - |
| `syncRecipesToPlayer` | `bool` | `const char* playerName` | - |
| `getRecipesForItem` | `size_t` | `const char* itemId, MantleStringVisitorCallback cb, void* userData` | P1 Batch 2: Recipe Inspection & Clear (API-U187) |
| `getAllRecipes` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `clearCustomRecipes` | `size_t` | `void` | - |
| `addSmithingRecipe` | `bool` | `const char* recipeId, const char* baseItem, const char* additionItem, const char* templateItem, const char* resultItem` | P1 Native Batch 4: Smithing/Stonecutter/Brewing & Vanilla Toggle (API-U186, U416 — 100% Recipe P1 Done!) |
| `addStonecutterRecipe` | `bool` | `const char* recipeId, const char* inputItem, const char* resultItem, int32_t resultCount` | - |
| `addBrewingRecipe` | `bool` | `const char* recipeId, const char* inputItem, const char* reagentItem, const char* outputItem` | - |
| `disableVanillaRecipe` | `bool` | `const char* recipeId` | - |
| `restoreVanillaRecipe` | `bool` | `const char* recipeId` | - |
| `discoverRecipe` | `bool` | `const char* playerName, const char* recipeId` | Recipe Book Discovery & Query Helpers |
| `undiscoverRecipe` | `bool` | `const char* playerName, const char* recipeId` | - |
| `hasRecipe` | `bool` | `const char* recipeId` | - |
| `getCustomRecipeCount` | `size_t` | `void` | - |

---

## Wrapper C++17 (`MantleAPI.hpp`)

### `class mantle::sdk::PacketManager`

**Public Methods (14):**
```cpp
explicit PacketManager(const MantlePacketApi* api = nullptr) : api_(api);
ScopedPacketListener onReceive(int32_t packetId, MantlePacketCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedPacketListener onReceive(int32_t packetId, ScopedPacketListener::Callback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const;
ScopedPacketListener onSend(int32_t packetId, MantlePacketCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedPacketListener onSend(int32_t packetId, ScopedPacketListener::Callback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const;
bool sendRawPacket(const std::string& playerName, int32_t packetId, const std::vector<uint8_t>& payload) const;
bool broadcastRawPacket(int32_t packetId, const std::vector<uint8_t>& payload) const;
bool flushPlayerNetwork(const std::string& playerName) const;
std::optional<PacketStats> getPacketStats(int32_t packetId) const;
size_t registeredListenerCount(int32_t packetId = -1) const;
size_t clearPluginListeners(const std::string& pluginName) const;
const MantlePacketApi* raw() const;
const MantlePacketApi* operator->() const;
explicit operator bool() const;
```

### `class mantle::sdk::ScopedPacketListener`
> RAII Handle untuk Packet Listener (mendukung C callback maupun C++17 lambda)

**Public Methods (9):**
```cpp
ScopedPacketListener() = default;
ScopedPacketListener(const MantlePacketApi* api, uint64_t id, std::unique_ptr<Callback> ownedCb = nullptr) : api_(api), id_(id), ownedCb_(std::move(ownedCb));
ScopedPacketListener(const ScopedPacketListener&) = delete;
ScopedPacketListener& operator=(const ScopedPacketListener&) = delete;
ScopedPacketListener(ScopedPacketListener&& other) noexcept : api_(other.api_), id_(other.id_), ownedCb_(std::move(other.ownedCb_));
ScopedPacketListener& operator=(ScopedPacketListener&& other) noexcept;
void reset();
uint64_t id() const;
explicit operator bool() const;
```

### `class mantle::sdk::MessengerManager`

**Public Methods (10):**
```cpp
explicit MessengerManager(const MantleMessengerApi* api = nullptr) : api_(api);
bool sendScriptEvent(const std::string& eventId, const std::string& message = "") const;
ScopedIncomingChannel registerIncomingChannel(const std::string& channel, MantlePluginMessageCallback cb, void* userData = nullptr) const;
ScopedIncomingChannel registerIncomingChannel(const std::string& channel, ScopedIncomingChannel::Callback cb) const;
bool sendCrossPluginMessage(const std::string& targetPlugin, const std::string& channel, const std::string& payload) const;
std::vector<std::string> listRegisteredChannels() const;
bool isChannelRegistered(const std::string& channel) const;
const MantleMessengerApi* raw() const;
const MantleMessengerApi* operator->() const;
explicit operator bool() const;
```

### `class mantle::sdk::ScopedIncomingChannel`
> RAII Handle untuk Incoming Messenger Channel (BP/Cross-Plugin -> Plugin)

**Public Methods (9):**
```cpp
ScopedIncomingChannel() = default;
ScopedIncomingChannel(const MantleMessengerApi* api, uint64_t id, std::unique_ptr<Callback> ownedCb = nullptr) : api_(api), id_(id), ownedCb_(std::move(ownedCb));
ScopedIncomingChannel(const ScopedIncomingChannel&) = delete;
ScopedIncomingChannel& operator=(const ScopedIncomingChannel&) = delete;
ScopedIncomingChannel(ScopedIncomingChannel&& other) noexcept : api_(other.api_), id_(other.id_), ownedCb_(std::move(other.ownedCb_));
ScopedIncomingChannel& operator=(ScopedIncomingChannel&& other) noexcept;
void reset();
uint64_t id() const;
explicit operator bool() const;
```

### `class mantle::sdk::RecipeManager`

**Public Methods (21):**
```cpp
explicit RecipeManager(const MantleRecipeApi* api = nullptr) : api_(api);
bool addShaped(const MantleShapedRecipe& recipe) const;
bool addShapeless(const MantleShapelessRecipe& recipe) const;
bool addFurnace(const MantleFurnaceRecipe& recipe) const;
bool addSmithing(const std::string& recipeId, const std::string& baseItem, const std::string& additionItem, const std::string& templateItem, const std::string& resultItem) const;
bool addStonecutter(const std::string& recipeId, const std::string& inputItem, const std::string& resultItem, int32_t resultCount = 1) const;
bool addBrewing(const std::string& recipeId, const std::string& inputItem, const std::string& reagentItem, const std::string& outputItem) const;
bool remove(const std::string& recipeId) const;
bool syncToPlayer(const std::string& playerName) const;
std::vector<std::string> getRecipesForItem(const std::string& itemId) const;
std::vector<std::string> getAllRecipes() const;
size_t clearCustomRecipes() const;
bool disableVanilla(const std::string& recipeId) const;
bool restoreVanilla(const std::string& recipeId) const;
bool discover(const std::string& playerName, const std::string& recipeId) const;
bool undiscover(const std::string& playerName, const std::string& recipeId) const;
bool hasRecipe(const std::string& recipeId) const;
size_t customRecipeCount() const;
const MantleRecipeApi* raw() const;
const MantleRecipeApi* operator->() const;
explicit operator bool() const;
```

---

[← Kembali ke Indeks](../README.md)
### Cleanup Per-Plugin
- `clearPluginChannels(pluginName)`: melepas seluruh channel incoming milik plugin (`ctx->messenger`).
- `clearPluginRecipes(pluginName)`: menghapus resep kustom milik plugin (`ctx->recipes`).
