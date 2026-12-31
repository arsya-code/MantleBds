# Domain: UI, Scoreboard & Text (`MantleUiApi`, `MantleScoreboardApi`, `MantleTextApi`)

Menyediakan Native UI Forms (Action, Modal, Message Form) beserta ikon, Virtual Chest GUI (inventory klik interaktif), Scoreboard & Teams, serta pemformatan teks kaya (`MiniText` / warna / gradient).

---

## MantleUiApi (`ctx->ui`)

Mengirim form native langsung lewat paket Bedrock tanpa ketergantungan Behavior Pack (dengan fallback otomatis bila perlu), plus Virtual Chest GUI.

**Total Fungsi C ABI:** `41` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3092)

### Contoh Penggunaan
```cpp
mantle::sdk::ActionFormBuilder form("Menu Server", "Pilih aksi:");
form.button("Spawn", "textures/items/compass_item")
    .button("Shop", "textures/items/emerald");
server.ui().showActionForm("Steve", form, [](const mantle::sdk::FormResponse& res) {
    if (!res.cancelled && res.selectedIndex == 0) {
        // Teleport ke spawn
    }
});
```

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `isNativeUiPacketsAvailable` | `bool` | `void` | - |
| `showActionForm` | `uint64_t` | `const char* playerName, const char* title, const char* body, const MantleActionFormButton* buttons, size_t buttonCount, MantleFormResponseCallback cb, void* userData` | - |
| `showMessageForm` | `uint64_t` | `const char* playerName, const char* title, const char* body, const char* button1, const char* button2, MantleFormResponseCallback cb, void* userData` | - |
| `showModalForm` | `uint64_t` | `const char* playerName, const char* title, const char* fieldsJson, MantleFormResponseCallback cb, void* userData` | - |
| `setBossBar` | `bool` | `const char* playerName, const char* barId, const char* title, float percent, MantleBossBarColor color` | - |
| `removeBossBar` | `bool` | `const char* playerName, const char* barId` | - |
| `setCameraFade` | `bool` | `const char* playerName, float fadeInSec, float holdSec, float fadeOutSec, uint8_t r, uint8_t g, uint8_t b` | Camera, Fog & Virtual Chest GUI (API-13) |
| `setCameraPreset` | `bool` | `const char* playerName, const char* presetId, const char* optionsJson` | - |
| `cameraShake` | `bool` | `const char* playerName, float intensity, float durationSec, const char* shakeType` | - |
| `pushFog` | `bool` | `const char* playerName, const char* fogId, const char* userProvidedId` | - |
| `popFog` | `bool` | `const char* playerName, const char* userProvidedId` | - |
| `openVirtualChest` | `uint64_t` | `const char* playerName, const char* title, int32_t size, const MantleItemStack* initialItems, size_t itemCount, MantleVirtualChestClickCallback onClick, MantleVirtualChestCloseCallback onClose, void* userData` | - |
| `updateVirtualChestSlot` | `bool` | `uint64_t chestId, int32_t slot, const MantleItemStack* item` | - |
| `closeVirtualChest` | `bool` | `uint64_t chestId` | - |
| `showModalFormFields` | `uint64_t` | `const char* playerName, const char* title, const MantleModalFormField* fields, size_t fieldCount, MantleFormResponseCallback cb, void* userData` | Batch 1C: Structured ModalForm Builder (API-U128) |
| `clearCamera` | `bool` | `const char* playerName` | Batch 2: Bridge @minecraft/server P0 UI/Camera/HUD APIs (API-U88, API-U89) |
| `clearTitle` | `bool` | `const char* playerName` | - |
| `setHudVisibility` | `bool` | `const char* playerName, uint32_t hudElementMask, bool visible` | - |
| `setBossBarGlobal` | `bool` | `const char* barId, const char* title, float percent, MantleBossBarColor color` | P1 Batch 3: Global BossBar & DarkenSky (API-U90) |
| `removeBossBarGlobal` | `bool` | `const char* barId` | - |
| `setBossBarDarkenSky` | `bool` | `const char* barId, bool darkenSky` | - |
| `openVirtualContainer` | `uint64_t` | `const char* playerName, const char* containerType, const char* title, int32_t size, const MantleItemStack* initialItems, size_t itemCount, MantleVirtualChestClickCallback onClick, MantleVirtualChestCloseCallback onClose, void* userData` | P1 Native Batch 4: Virtual Containers, Villager Merchant & Editors (API-U92, U153, U167 — 100% UI P1 Done!) |
| `getVillagerRecipes` | `size_t` | `int64_t entityId, char* outBuf, size_t bufSize` | - |
| `setVillagerRecipes` | `bool` | `int64_t entityId, const char* recipesJson` | - |
| `openMerchant` | `bool` | `const char* playerName, int64_t entityId, const char* title` | - |
| `openVirtualWorkbench` | `bool` | `const char* playerName` | - |
| `openVirtualAnvil` | `bool` | `const char* playerName` | - |
| `openSignEditor` | `bool` | `const char* playerName, int32_t x, int32_t y, int32_t z, bool backSide` | - |
| `openNpcDialogue` | `bool` | `const char* playerName, int64_t entityId, const char* scene, const char* title, const char* body, const char* buttonsJson` | P1 Final Batch (Hybrid U91 + Bridge U133, U299) |
| `setCameraEase` | `bool` | `const char* playerName, const char* easeType, float durationSec, double posX, double posY, double posZ, double faceX, double faceY, double faceZ` | - |
| `clearFog` | `bool` | `const char* playerName` | - |
| `resetAllBossBars` | `bool` | `const char* playerName` | - |
| `createMap` | `bool` | `int64_t mapId, int32_t width, int32_t height, const uint8_t* rgbaData, size_t dataSize` | Extended UI: Map Rendering, Subtitle Update, BossBar & Toast Helpers |
| `sendMapData` | `bool` | `const char* playerName, int64_t mapId, const uint8_t* rgbaData, size_t dataSize` | - |
| `updateTitleSubtitle` | `bool` | `const char* playerName, const char* subtitle` | - |
| `showActionFormWithCloseReason` | `uint64_t` | `const char* playerName, const char* title, const char* body, const MantleActionFormButton* buttons, size_t buttonCount, MantleFormResponseCallback cb, void* userData` | - |
| `isFormPending` | `bool` | `const char* playerName` | - |
| `broadcastToast` | `bool` | `const char* title, const char* body` | - |
| `sendMiniActionBar` | `bool` | `const char* playerName, const char* miniText` | - |
| `updateBossBarPercent` | `bool` | `const char* barId, float percent` | - |
| `updateBossBarTitle` | `bool` | `const char* barId, const char* title` | - |

---

## MantleScoreboardApi (`ctx->scoreboard`)

Manajemen objective, skor, display slot (`sidebar`/`list`/`belowname`), dan teams.

**Total Fungsi C ABI:** `23` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3172)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `setSidebar` | `bool` | `const char* playerName, const char* title, const char* const* lines, size_t lineCount` | - |
| `clearSidebar` | `bool` | `const char* playerName` | - |
| `queryScore` | `bool` | `const char* objective, const char* target, MantleScoreQueryCallback cb, void* userData` | - |
| `setScore` | `bool` | `const char* objective, const char* target, int32_t score` | - |
| `setBelowName` | `bool` | `const char* objective, const char* displayName` | BelowName & List Display (API-14) |
| `clearBelowName` | `bool` | `void` | - |
| `setListScore` | `bool` | `const char* objective, const char* displayName, bool ascending` | - |
| `createObjective` | `bool` | `const char* objective, const char* displayName` | Batch 2: Bridge @minecraft/server P0 Scoreboard APIs (API-U85) |
| `removeObjective` | `bool` | `const char* objective` | - |
| `addScore` | `bool` | `const char* objective, const char* target, int32_t delta` | - |
| `resetScore` | `bool` | `const char* objective, const char* target` | - |
| `getObjectiveScores` | `size_t` | `const char* objective, MantleScoreEntryVisitorCallback cb, void* userData` | - |
| `getScoreSync` | `bool` | `const char* objective, const char* target, int32_t* outScore` | Batch 3A: Sync Scoreboard Read & Display Slot (API-U226) |
| `getObjectiveList` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `setDisplaySlot` | `bool` | `const char* slotName, const char* objective, bool ascending` | - |
| `updateSidebarLine` | `bool` | `const char* playerName, int32_t lineIndex, const char* text` | P1 Batch 3: Flicker-Free Sidebar Line Diff Update (API-U86) |
| `createTeam` | `bool` | `const char* teamName, const char* prefix, const char* suffix, bool friendlyFire` | P1 Batch 4: Full Team Primitives Lifecycle (API-U87, API-U372) |
| `addTeamEntry` | `bool` | `const char* teamName, const char* entry` | - |
| `removeTeam` | `bool` | `const char* teamName` | - |
| `removeTeamEntry` | `bool` | `const char* teamName, const char* entry` | - |
| `getTeamEntries` | `size_t` | `const char* teamName, MantleStringVisitorCallback cb, void* userData` | - |
| `getTeamInfo` | `bool` | `const char* teamName, char* outPrefix, size_t prefixSize, char* outSuffix, size_t suffixSize, bool* outFriendlyFire` | - |
| `isNativeScoreboardPacketsAvailable` | `bool` | `void` | Native Scoreboard/Sidebar Packet Diagnostics |
| `clearListScore` | `bool` | `void` | Menghapus display scoreboard pada slot `list` (pasangan `setListScore`). |
| `getTeamList` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | Mendaftar seluruh nama team yang aktif. |
| `getPlayerTeam` | `size_t` | `const char* entry, char* outTeamName, size_t bufSize` | Two-pass getter untuk membaca nama team dari suatu entry/player. |

---

## MantleTextApi (`ctx->text`)

Parser & formatter MiniText (`<green>`, `<bold>`, `<gradient:#ff0000:#00ff00>`) ke kode warna Bedrock (`§`).

**Total Fungsi C ABI:** `16` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 3467)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `formatMiniText` | `size_t` | `const char* miniText, char* outBuf, size_t bufSize` | - |
| `stripFormatting` | `size_t` | `const char* text, char* outBuf, size_t bufSize` | - |
| `toRawTextJson` | `size_t` | `const char* miniText, char* outBuf, size_t bufSize` | Batch 1C: RawText JSON & Escape Helpers (API-U94) |
| `escapeMiniText` | `size_t` | `const char* plainText, char* outBuf, size_t bufSize` | - |
| `sendRawTextJson` | `bool` | `const char* playerName, const char* rawJson` | - |
| `ampersandToSection` | `size_t` | `const char* text, char* outBuf, size_t bufSize` | P1 Batch 1: Legacy Ampersand Codes & Batch Placeholders (API-U395, API-U449) |
| `replacePlaceholders` | `size_t` | `const char* text, const char* const* keys, const char* const* vals, size_t count, char* outBuf, size_t bufSize` | - |
| `truncateFormatted` | `size_t` | `const char* text, size_t maxVisibleChars, char* outBuf, size_t bufSize` | Formatting Width, Duration/Compact Number, Wrapping & Raw Translation Helpers |
| `padCenterFormatted` | `size_t` | `const char* text, size_t width, char* outBuf, size_t bufSize` | - |
| `formatDurationMs` | `size_t` | `int64_t durationMs, char* outBuf, size_t bufSize` | - |
| `formatNumberCompact` | `size_t` | `double value, char* outBuf, size_t bufSize` | - |
| `parseMiniColor` | `size_t` | `const char* text, char* outBuf, size_t bufSize` | - |
| `formatBedrockRawTranslation` | `size_t` | `const char* transKey, const char* const* args, size_t argCount, char* outBuf, size_t bufSize` | - |
| `splitMiniTextLines` | `size_t` | `const char* miniText, size_t maxLineWidth, MantleStringVisitorCallback cb, void* userData` | - |
| `centerChatLine` | `size_t` | `const char* text, int32_t lineWidthPx, char* outBuf, size_t bufSize` | - |
| `stripAmpersand` | `size_t` | `const char* text, char* outBuf, size_t bufSize` | - |

---

## Wrapper C++17 (`MantleAPI.hpp`)

### `class mantle::sdk::UiManager`

**Public Methods (37):**
```cpp
explicit UiManager(const MantleUiApi* api = nullptr) : api_(api);
bool isNativeUiPacketsAvailable() const;
uint64_t showActionForm(const std::string& playerName, const ActionFormBuilder& builder, std::function<void(const FormResponse&)> cb) const;
std::function<void(const FormResponse&)> cb) const;
uint64_t showActionForm(const std::string& playerName, const ActionFormBuilder& builder, MantleFormResponseCallback cb, void* userData = nullptr) const;
uint64_t showMessageForm(const std::string& playerName, const std::string& title, const std::string& body, const std::string& button1, const std::string& button2, std::function<void(const FormResponse&)> cb) const;
std::function<void(const FormResponse&)> cb) const;
uint64_t showModalForm(const std::string& playerName, const ModalFormBuilder& builder, std::function<void(const FormResponse&)> cb) const;
std::function<void(const FormResponse&)> cb) const;
uint64_t showModalForm(const std::string& playerName, const std::string& title, const std::string& fieldsJson, std::function<void(const FormResponse&)> cb) const;
std::function<void(const FormResponse&)> cb) const;
bool isFormPending(const std::string& playerName) const;
bool setBossBar(const std::string& playerName, const std::string& barId, const std::string& title, float percent, MantleBossBarColor color = MANTLE_BOSSBAR_PURPLE) const;
bool removeBossBar(const std::string& playerName, const std::string& barId) const;
bool setBossBarGlobal(const std::string& barId, const std::string& title, float percent, MantleBossBarColor color = MANTLE_BOSSBAR_PURPLE) const;
bool removeBossBarGlobal(const std::string& barId) const;
bool updateBossBarPercent(const std::string& barId, float percent) const;
bool updateBossBarTitle(const std::string& barId, const std::string& title) const;
bool setCameraFade(const std::string& playerName, float fadeInSec, float holdSec, float fadeOutSec, uint8_t r, uint8_t g, uint8_t b) const;
bool setCameraPreset(const std::string& playerName, const std::string& presetId, const std::string& optionsJson = "") const;
bool cameraShake(const std::string& playerName, float intensity, float durationSec, const std::string& shakeType = "positional") const;
bool clearCamera(const std::string& playerName) const;
bool pushFog(const std::string& playerName, const std::string& fogId, const std::string& userProvidedId) const;
bool popFog(const std::string& playerName, const std::string& userProvidedId) const;
bool clearFog(const std::string& playerName) const;
bool setHudVisibility(const std::string& playerName, uint32_t hudElementMask, bool visible) const;
bool broadcastToast(const std::string& title, const std::string& body) const;
bool sendMiniActionBar(const std::string& playerName, const std::string& miniText) const;
ScopedVirtualChest openVirtualChest(const std::string& playerName, const std::string& title, int32_t size, const std::vector<ItemStackBuilder>& initialItems, ScopedVirtualChest::ClickCallback onClick, ScopedVirtualChest::CloseCallback onClose = nullptr) const;
ScopedVirtualChest openVirtualContainer(const std::string& playerName, const std::string& containerType, const std::string& title, int32_t size, const std::vector<ItemStackBuilder>& initialItems, ScopedVirtualChest::ClickCallback onClick, ScopedVirtualChest::CloseCallback onClose = nullptr) const;
bool openVirtualWorkbench(const std::string& playerName) const;
bool openVirtualAnvil(const std::string& playerName) const;
bool openSignEditor(const std::string& playerName, int32_t x, int32_t y, int32_t z, bool backSide = false) const;
bool openNpcDialogue(const std::string& playerName, int64_t entityId, const std::string& scene, const std::string& title, const std::string& body, const std::string& buttonsJson = "[]") const;
const MantleUiApi* raw() const;
const MantleUiApi* operator->() const;
explicit operator bool() const;
```

### `class mantle::sdk::ActionFormBuilder`
> Fluent C++17 ActionForm Builder

**Public Methods (7):**
```cpp
explicit ActionFormBuilder(std::string title, std::string body = "") : title_(std::move(title)), body_(std::move(body));
ActionFormBuilder& title(std::string v);
ActionFormBuilder& body(std::string v);
ActionFormBuilder& addButton(std::string text, std::string iconPath = "");
uint64_t show(const MantleUiApi* ui, const std::string& playerName, MantleFormResponseCallback cb, void* userData = nullptr) const;
uint64_t show(const MantleUiApi* ui, const std::string& playerName, std::function<void(const FormResponse&)> cb) const;
std::function<void(const FormResponse&)> cb) const;
```

### `class mantle::sdk::ModalFormBuilder`
> Fluent C++17 ModalForm Builder (API-U128 / API-U108)

**Public Methods (10):**
```cpp
explicit ModalFormBuilder(std::string title) : title_(std::move(title));
ModalFormBuilder& addInput(std::string label, std::string placeholder = "", std::string defaultText = "");
ModalFormBuilder& addToggle(std::string label, bool defaultVal = false);
ModalFormBuilder& addSlider(std::string label, float minVal, float maxVal, float step = 1.0f, float defaultVal = 0.0f);
ModalFormBuilder& addDropdown(std::string label, std::vector<std::string> options, int32_t defaultIdx = 0);
ModalFormBuilder& addHeader(std::string text);
ModalFormBuilder& addLabel(std::string text);
ModalFormBuilder& addDivider();
uint64_t show(const MantleUiApi* ui, const std::string& playerName, MantleFormResponseCallback cb, void* userData = nullptr) const;
const std::string& title() const;
```

### `class mantle::sdk::ScopedVirtualChest`
> RAII Handle untuk Virtual Chest / Virtual Container GUI

**Public Methods (12):**
```cpp
ScopedVirtualChest() = default;
ScopedVirtualChest(const MantleUiApi* api, uint64_t chestId, std::unique_ptr<CallbackState> state = nullptr) : api_(api), chestId_(chestId), state_(std::move(state));
ScopedVirtualChest(const ScopedVirtualChest&) = delete;
ScopedVirtualChest& operator=(const ScopedVirtualChest&) = delete;
ScopedVirtualChest(ScopedVirtualChest&& other) noexcept : api_(other.api_), chestId_(other.chestId_), state_(std::move(other.state_));
ScopedVirtualChest& operator=(ScopedVirtualChest&& other) noexcept;
bool updateSlot(int32_t slot, const MantleItemStack* item) const;
bool updateSlot(int32_t slot, const ItemStackBuilder& builder) const;
bool clearSlot(int32_t slot) const;
void close();
uint64_t id() const;
explicit operator bool() const;
```

### `struct mantle::sdk::FormResponse`

**Public Fields:**
```cpp
std::string playerName;
bool cancelled = true;
int32_t selection = -1;
std::string responseJson;
```

### `class mantle::sdk::ScoreboardManager`

**Public Methods (27):**
```cpp
explicit ScoreboardManager(const MantleScoreboardApi* api = nullptr) : api_(api);
bool isNativePacketsAvailable() const;
bool setSidebar(const std::string& playerName, const std::string& title, const std::vector<std::string>& lines) const;
bool updateSidebarLine(const std::string& playerName, int32_t lineIndex, const std::string& text) const;
bool clearSidebar(const std::string& playerName) const;
bool setBelowName(const std::string& objective, const std::string& displayName) const;
bool clearBelowName() const;
bool setListScore(const std::string& objective, const std::string& displayName, bool ascending = false) const;
bool createObjective(const std::string& objective, const std::string& displayName = "") const;
bool removeObjective(const std::string& objective) const;
std::vector<std::string> getObjectives() const;
bool setScore(const std::string& objective, const std::string& target, int32_t score) const;
bool addScore(const std::string& objective, const std::string& target, int32_t delta) const;
bool resetScore(const std::string& objective, const std::string& target) const;
std::optional<int32_t> getScore(const std::string& objective, const std::string& target) const;
bool queryScoreAsync(const std::string& objective, const std::string& target, std::function<void(const std::string& obj, const std::string& tgt, bool found, int32_t score)> cb) const;
std::function<void(const std::string& obj, const std::string& tgt, bool found, int32_t score)> cb) const;
std::vector<ScoreEntry> getObjectiveScores(const std::string& objective) const;
bool createTeam(const std::string& teamName, const std::string& prefix = "", const std::string& suffix = "", bool friendlyFire = true) const;
bool removeTeam(const std::string& teamName) const;
bool addTeamEntry(const std::string& teamName, const std::string& entry) const;
bool removeTeamEntry(const std::string& teamName, const std::string& entry) const;
std::vector<std::string> getTeamEntries(const std::string& teamName) const;
std::optional<TeamInfo> getTeamInfo(const std::string& teamName) const;
const MantleScoreboardApi* raw() const;
const MantleScoreboardApi* operator->() const;
explicit operator bool() const;
```

### `struct mantle::sdk::ScoreEntry`

**Public Fields:**
```cpp
std::string target;
int32_t score = 0;
```

### `struct mantle::sdk::TeamInfo`

**Public Fields:**
```cpp
std::string prefix;
std::string suffix;
bool friendlyFire = true;
```

### `class mantle::sdk::TextFormatter`

**Public Methods (9):**
```cpp
explicit TextFormatter(const MantleTextApi* api = nullptr) : api_(api);
std::string format(const std::string& miniText) const;
std::string strip(const std::string& text) const;
std::string escape(const std::string& plainText) const;
std::string toRawTextJson(const std::string& miniText) const;
bool sendRawTextJson(const std::string& playerName, const std::string& rawJson) const;
std::string ampersandToSection(const std::string& text) const;
std::string replacePlaceholders(const std::string& text, const std::vector<const char*>& keys, const std::vector<const char*>& vals) const;
const MantleTextApi* raw() const;
```

---

[← Kembali ke Indeks](../README.md)
### Cleanup Per-Plugin
- `clearPluginUi(pluginName)`: menutup seluruh virtual chest / UI milik plugin (`ctx->ui`).


---

## VirtualChest Batch/Mirror & Team Options / Custom-Score Sidebar (Append-Only)

### `MantleUiApi`
| Fungsi | Signature | Deskripsi |
|---|---|---|
| `updateVirtualChestSlots` | `bool updateVirtualChestSlots(uint64_t chestId, const int32_t* slots, const MantleItemStack* items, size_t count)` | Memperbarui banyak slot VirtualChest sekaligus dalam satu operasi anti-flicker. |
| `updateVirtualChestTitle` | `bool updateVirtualChestTitle(uint64_t chestId, const char* newTitle)` | Mengubah judul VirtualChest yang sedang aktif. |
| `getVirtualChestSlot` | `bool getVirtualChestSlot(uint64_t chestId, int32_t slot, MantleSlotItem* outItem)` | Membaca isi slot VirtualChest saat ini. |
| `openContainerSilently` | `uint64_t openContainerSilently(const char* playerName, const char* dimension, int32_t x, int32_t y, int32_t z, bool readOnly)` | Membuka tampilan virtual mirror dari kontainer dunia tanpa animasi/suara peti. |
| `openPlayerInventory` | `uint64_t openPlayerInventory(const char* viewerPlayer, const char* targetPlayer, bool readOnly)` | Membuka virtual mirror inventori player lain (untuk plugin InvSee). |
| `openPlayerEnderChest` | `uint64_t openPlayerEnderChest(const char* viewerPlayer, const char* targetPlayer, bool readOnly)` | Membuka virtual mirror EnderChest player lain. |

### `MantleScoreboardApi`
| Fungsi | Signature | Deskripsi |
|---|---|---|
| `setTeamPrefix` | `bool setTeamPrefix(const char* teamName, const char* prefix)` | Mengubah prefix team. |
| `setTeamSuffix` | `bool setTeamSuffix(const char* teamName, const char* suffix)` | Mengubah suffix team. |
| `setTeamFriendlyFire` | `bool setTeamFriendlyFire(const char* teamName, bool friendlyFire)` | Mengubah status friendly-fire team. |
| `setTeamOptions` | `bool setTeamOptions(const char* teamName, const MantleTeamOptions* options)` | Mengatur opsi warna, visibilitas nametag, collision rule, dan `seeFriendlyInvisibles` team. |
| `getTeamOptions` | `bool getTeamOptions(const char* teamName, MantleTeamOptions* outOptions)` | Membaca opsi `MantleTeamOptions` team saat ini. |
| `setSidebarWithScores` | `bool setSidebarWithScores(const char* playerName, const char* title, const MantleSidebarEntry* entries, size_t entryCount, bool ascending)` | Menampilkan sidebar dengan angka skor kustom dan urutan ascending/descending. |


---

## Wave 2 Fase W2-1: Sidebar Title, Per-Viewer BelowName/ListScore & VirtualChest/BossBar Symmetry (Append-Only)

### Scoreboard (`ctx->scoreboard`)
| Fungsi | Signature | Deskripsi |
|---|---|---|
| `updateSidebarTitle` | `bool updateSidebarTitle(const char* playerName, const char* newTitle)` | Memperbarui judul sidebar player tanpa mengirim ulang baris secara manual. |
| `setBelowNameFor` | `bool setBelowNameFor(const char* viewerPlayer, const char* objective, const char* displayName)` | Mengatur tampilan BelowName khusus per-viewer. |
| `clearBelowNameFor` | `bool clearBelowNameFor(const char* viewerPlayer)` | Menghapus override BelowName per-viewer. |
| `setListScoreFor` | `bool setListScoreFor(const char* viewerPlayer, const char* objective, const char* displayName, bool ascending)` | Mengatur tampilan ListScore khusus per-viewer. |
| `clearListScoreFor` | `bool clearListScoreFor(const char* viewerPlayer)` | Menghapus override ListScore per-viewer. |

### UI (`ctx->ui`)
| Fungsi | Signature | Deskripsi |
|---|---|---|
| `getOpenVirtualChestId` | `uint64_t getOpenVirtualChestId(const char* playerName)` | Mengembalikan ID VirtualChest yang sedang dibuka oleh player (`0` jika tidak ada). |
| `isVirtualChestOpen` | `bool isVirtualChestOpen(const char* playerName)` | Memeriksa apakah player sedang membuka VirtualChest. |
| `hasBossBar` | `bool hasBossBar(const char* playerName, const char* barId)` | Memeriksa apakah player memiliki BossBar aktif dengan `barId` tersebut. |
| `getPlayerBossBars` | `size_t getPlayerBossBars(const char* playerName, MantleStringVisitorCallback cb, void* userData)` | Mengenumerasi seluruh ID BossBar aktif untuk player. |
| `setBossBarOverlay` | `bool setBossBarOverlay(const char* playerName, const char* barId, int32_t overlay)` | Mengatur gaya overlay/notches (`MantleBossBarOverlay`) BossBar player. |
| `openAnvilInput` | `uint64_t openAnvilInput(const char* playerName, const char* title, const char* defaultText, MantleAnvilInputCallback onSubmit, void* userData, MantleDestroyUserDataFn destroyUserData)` | Membuka Virtual Anvil text-input GUI (`ContainerOpenPacket` tipe `ANVIL = 5`) dengan callback submit teks. |
| `openPlayerArmorView` | `uint64_t openPlayerArmorView(const char* viewerPlayer, const char* targetPlayer, bool readOnly)` | Membuka virtual mirror 27-slot untuk inspeksi armor (slot 0..3) & offhand (slot 4) milik player target. |
