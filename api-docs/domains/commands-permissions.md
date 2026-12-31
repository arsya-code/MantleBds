# Domain: Commands & Permissions (`MantleCommandApi`, `MantlePermissionApi`)

Mengelola pendaftaran perintah native slash (`/cmd` dengan tab-completion & overload), perintah console, perintah chat (`!cmd`), dispatch perintah BDS, serta mesin permission bergaya Paper (node default, wildcard, children, attachments, dan external provider hook).

---

## MantleCommandApi (`ctx->commands`)

Untuk deklarasi command/subcommand modern dengan parsing argumen otomatis, lihat juga [`cpp-sdk/command-builder.md`](../cpp-sdk/command-builder.md).

**Total Fungsi C ABI:** `25` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 2062)

### Contoh Penggunaan
```cpp
server.commands().registerNative("heal", "Pulihkan darah player", MANTLE_CMD_PERM_ANY, "h");
server.commands().setNativePermission("heal", "myplugin.heal", "§cButuh izin myplugin.heal!");
server.commands().dispatch("say Server MantleBDS aktif!", true);
```

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `isNativeBridgeAvailable` | `bool` | `void` | - |
| `registerNative` | `bool` | `const char* name, const char* description, MantleCmdPermLevel permLevel, const char* alias` | - |
| `registerEnum` | `bool` | `const char* enumName, const char* const* values, size_t count` | - |
| `updateSoftEnum` | `bool` | `const char* enumName, const char* const* values, size_t count` | - |
| `registerOverload` | `bool` | `const char* cmdName, const MantleCmdParam* params, size_t paramCount, MantleNativeCommandHandler handler, void* userData` | - |
| `setNativePermission` | `bool` | `const char* cmdName, const char* permission, const char* denyMessage` | - |
| `registerConsole` | `bool` | `const char* cmdName, const char* description, MantleConsoleCommandHandler handler, void* userData` | - |
| `registerChatCommand` | `bool` | `const char* cmdName, const char* description, MantleChatCommandHandler handler, void* userData` | - |
| `setChatCommandPermission` | `bool` | `const char* cmdName, const char* permission, const char* denyMessage` | - |
| `dispatchCommand` | `bool` | `const char* command, bool silent` | - |
| `unregisterNative` | `bool` | `const char* cmdName` | Batch 1A: Command Lifecycle & Output Capture (API-U79, API-U318) |
| `unregisterChatCommand` | `bool` | `const char* cmdName` | - |
| `syncCommandsToPlayer` | `bool` | `const char* playerName` | - |
| `executeCommandWithOutput` | `size_t` | `const char* command, char* outBuf, size_t bufSize` | - |
| `dispatchCommandAsPlayer` | `bool` | `const char* playerName, const char* command` | Batch 2: Execute Command As Player (API-U80) |
| `getRegisteredCommands` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | P1 Batch 4: Command Registry Inspection & Cooldown (API-U81, API-U258) |
| `getCommandInfo` | `size_t` | `const char* cmdName, char* outBuf, size_t bufSize` | - |
| `setCommandCooldown` | `bool` | `const char* cmdName, int32_t cooldownSec, const char* bypassPerm` | - |
| `setCommandAliases` | `bool` | `const char* cmdName, const char* const* aliases, size_t count` | P1 Batch 5: Command Aliases, Description, Plugin Cleanup & Dynamic Tab Complete (API-U210, API-U432) |
| `setCommandDescription` | `bool` | `const char* cmdName, const char* description` | - |
| `unregisterPluginCommands` | `size_t` | `const char* pluginName` | - |
| `registerDynamicTabComplete` | `bool` | `const char* cmdName, MantleDynamicTabCompleteCallback cb, void* userData` | - |
| `setCommandPermissionMessage` | `bool` | `const char* cmdName, const char* denyMessage` | Command Deny Message & Chat Prefix |
| `setChatCommandPrefix` | `bool` | `char prefixChar` | - |
| `getChatCommandPrefix` | `char` | `void` | - |
| `unregisterConsole` | `bool` | `const char* cmdName` | Menghapus registrasi console command (pasangan `registerConsole`). |
| `unregisterDynamicTabComplete` | `bool` | `const char* cmdName` | Menghapus dynamic tab completer (pasangan `registerDynamicTabComplete`). |
| `getCommandCooldown` | `bool` | `const char* cmdName, int32_t* outCooldownSec, char* outBypassPerm, size_t permBufSize` | Membaca konfigurasi cooldown & bypass permission command. |

---

## MantlePermissionApi (`ctx->permissions`)

Bekerja *out-of-the-box* dengan membaca `permissions.json` BDS, mendukung wildcard (`plugin.*`, `*`) dan dapat di-override oleh plugin permission eksternal via `registerProvider`.

**Total Fungsi C ABI:** `23` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 2105)

### Contoh Penggunaan
```cpp
server.permissions().registerPermission("myplugin.vip", "Akses fitur VIP", MANTLE_PERM_DEFAULT_OP);
if (server.permissions().hasPermission("Steve", "myplugin.vip")) {
    // Izinkan aksi VIP
}
```

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `registerPermission` | `bool` | `const MantlePermissionDef* def` | - |
| `unregisterPermission` | `bool` | `const char* node` | - |
| `hasPermission` | `bool` | `const char* nameOrXuid, const char* permission` | - |
| `getPermissionValue` | `MantleTriState` | `const char* nameOrXuid, const char* permission` | - |
| `isOp` | `bool` | `const char* nameOrXuid` | - |
| `setOp` | `bool` | `const char* nameOrXuid, bool isOp` | - |
| `addAttachment` | `uint64_t` | `const char* nameOrXuid, const char* pluginName` | - |
| `setAttachmentPermission` | `bool` | `uint64_t attachmentId, const char* permission, bool value` | - |
| `unsetAttachmentPermission` | `bool` | `uint64_t attachmentId, const char* permission` | - |
| `removeAttachment` | `bool` | `uint64_t attachmentId` | - |
| `registerProvider` | `bool` | `const MantlePermissionProvider* provider` | - |
| `unregisterProvider` | `bool` | `const char* providerName` | - |
| `hasAnyPermission` | `bool` | `const char* nameOrXuid, const char* const* perms, size_t count` | P1 Batch 1: Batch Checks, Effective/Registered Inspection & Attachment Lifecycle (API-U82, U124, U373) |
| `hasAllPermissions` | `bool` | `const char* nameOrXuid, const char* const* perms, size_t count` | - |
| `getEffectivePermissions` | `size_t` | `const char* nameOrXuid, MantleStringVisitorCallback cb, void* userData` | - |
| `recalculatePermissions` | `bool` | `const char* nameOrXuid` | - |
| `getRegisteredPermissions` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `clearPluginAttachments` | `size_t` | `const char* pluginName` | - |
| `getActiveAttachmentCount` | `size_t` | `void` | - |
| `getPermissionDef` | `bool` | `const char* node, MantlePermissionDef* outDef` | Permission Definition Inspection, Batch Register, Groups & Wildcard Checks |
| `registerPermissionsBatch` | `size_t` | `const MantlePermissionDef* defs, size_t count` | - |
| `getPlayerGroupsOrProviders` | `size_t` | `const char* nameOrXuid, MantleStringVisitorCallback cb, void* userData` | - |
| `hasWildcardPermission` | `bool` | `const char* nameOrXuid, const char* node` | - |

---

## Wrapper C++17 (`MantleAPI.hpp`)

### `class mantle::sdk::CommandManager`

**Public Methods (18):**
```cpp
explicit CommandManager(const MantleCommandApi* api = nullptr) : api_(api);
bool isNativeBridgeAvailable() const;
bool registerNative(const std::string& name, const std::string& description, MantleCmdPermLevel permLevel = MANTLE_CMD_PERM_ANY, const std::string& alias = "") const;
bool setNativePermission(const std::string& cmdName, const std::string& permission, const std::string& denyMessage = "") const;
bool dispatch(const std::string& command, bool silent = true) const;
bool unregisterNative(const std::string& cmdName) const;
bool unregisterChatCommand(const std::string& cmdName) const;
bool syncCommandsToPlayer(const std::string& playerName) const;
std::string executeWithOutput(const std::string& command) const;
bool dispatchAsPlayer(const std::string& playerName, const std::string& command) const;
std::vector<std::string> getRegisteredCommands() const;
std::string getCommandInfo(const std::string& cmdName) const;
bool setCommandCooldown(const std::string& cmdName, int32_t cooldownSec, const std::string& bypassPerm = "") const;
bool setCommandAliases(const std::string& cmdName, const std::vector<const char*>& aliases) const;
bool setCommandDescription(const std::string& cmdName, const std::string& description) const;
size_t unregisterPluginCommands(const std::string& pluginName) const;
bool registerDynamicTabComplete(const std::string& cmdName, MantleDynamicTabCompleteCallback cb, void* userData = nullptr) const;
const MantleCommandApi* raw() const;
```

### `class mantle::sdk::PermissionManager`

**Public Methods (22):**
```cpp
explicit PermissionManager(const MantlePermissionApi* api = nullptr) : api_(api);
bool registerPermission(const std::string& node, const std::string& description = "", MantlePermDefault defaultVal = MANTLE_PERM_DEFAULT_OP) const;
bool registerPermission(const MantlePermissionDef& def) const;
bool unregisterPermission(const std::string& node) const;
bool hasPermission(const std::string& nameOrXuid, const std::string& permission) const;
MantleTriState getPermissionValue(const std::string& nameOrXuid, const std::string& permission) const;
bool isOp(const std::string& nameOrXuid) const;
bool setOp(const std::string& nameOrXuid, bool op) const;
uint64_t addAttachment(const std::string& nameOrXuid, const std::string& pluginName) const;
bool setAttachmentPermission(uint64_t attachmentId, const std::string& permission, bool value) const;
bool unsetAttachmentPermission(uint64_t attachmentId, const std::string& permission) const;
bool removeAttachment(uint64_t attachmentId) const;
bool registerProvider(const MantlePermissionProvider& provider) const;
bool unregisterProvider(const std::string& providerName) const;
bool hasAnyPermission(const std::string& nameOrXuid, const std::vector<const char*>& perms) const;
bool hasAllPermissions(const std::string& nameOrXuid, const std::vector<const char*>& perms) const;
std::vector<std::string> getEffectivePermissions(const std::string& nameOrXuid) const;
bool recalculatePermissions(const std::string& nameOrXuid) const;
std::vector<std::string> getRegisteredPermissions() const;
size_t clearPluginAttachments(const std::string& pluginName) const;
size_t getActiveAttachmentCount() const;
const MantlePermissionApi* raw() const;
```

### `class mantle::sdk::ScopedAttachment`

**Public Methods (9):**
```cpp
ScopedAttachment() = default;
ScopedAttachment(const MantlePermissionApi* api, uint64_t id) : api_(api), id_(id);
ScopedAttachment(const ScopedAttachment&) = delete;
ScopedAttachment& operator=(const ScopedAttachment&) = delete;
ScopedAttachment(ScopedAttachment&& other) noexcept : api_(other.api_), id_(other.id_);
ScopedAttachment& operator=(ScopedAttachment&& other) noexcept;
void reset();
uint64_t id() const;
explicit operator bool() const;
```

---

[← Kembali ke Indeks](../README.md)


---

## Contextual Permission Check (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `hasPermissionInContext` | `bool hasPermissionInContext(const char* nameOrXuid, const char* permission, const MantlePermissionContext* ctx)` | Mengevaluasi permission dalam konteks dimensi (`@dim:<dim>`), gamemode (`@gm:<id>`), dan key-value JSON (`@<k>:<v>`) sebelum fallback ke permission global. |

| `registerContextualProvider` | `bool registerContextualProvider(const MantleContextualPermissionProvider* provider)` | Mendaftarkan provider permission kontekstual native yang menerima `const MantlePermissionContext*` langsung di `hasPermissionInContext` sebelum fallback string. |


---

## Wave 2 Fase W2-4: Vanilla Command Permission Override & Unregister (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `setVanillaCommandPermission` | `bool setVanillaCommandPermission(const char* cmdName, const char* permission, const char* denyMessage)` | Menetapkan override node permission & pesan penolakan untuk command bawaan BDS (mis. `seed`, `me`, `tp`). |
| `unregisterVanillaCommand` | `bool unregisterVanillaCommand(const char* cmdName)` | Menandai command vanilla agar diblokir/disembunyikan tanpa memutasi internal memory `CommandRegistry` BDS. |
