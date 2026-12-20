# C++17 SDK: Command Builder (`MantleCommandBuilder.hpp`)

`sdk/include/mantle/MantleCommandBuilder.hpp` menyediakan API *fluent* untuk mendaftarkan native slash command beserta subcommand, argumen bertipe otomatis (`string`, `int`, `float`, `bool`, `player`, `blockPos`, `rawText`), permission per subcommand, dan pembersihan otomatis via `ScopedCommand`.

## Contoh Penggunaan
```cpp
#include "mantle/MantleAPI.hpp"
#include "mantle/MantleCommandBuilder.hpp"

auto cmd = mantle::sdk::CommandBuilder("eco", "Manajemen ekonomi server")
    .alias("money")
    .permission("eco.use")
    .subcommand("pay", "Transfer koin ke player lain", [](mantle::sdk::SubcommandBuilder& sub) {
        sub.argPlayer("target")
           .argInt("amount")
           .permission("eco.pay")
           .executes([](const mantle::sdk::CommandContext& ctx) {
               auto target = ctx.getString("target");
               auto amount = ctx.getInt("amount");
               ctx.reply("§aMengirim " + std::to_string(amount) + " koin ke " + target);
           });
    })
    .registerTo(server); // Mengembalikan ScopedCommand (RAII)
```

---

## Referensi Kelas & Struct (`MantleCommandBuilder.hpp`)

### `class mantle::sdk::CommandBuilder`

**Public Methods (18):**
```cpp
CommandBuilder(std::string name, std::string description = "") : name_(std::move(name)), description_(std::move(description));
CommandBuilder& alias(std::string v);
CommandBuilder& permLevel(MantleCmdPermLevel level);
CommandBuilder& permission(std::string perm, std::string denyMsg = "");
CommandBuilder& playerOnly(std::string msg = "§cPerintah ini hanya dapat dijalankan oleh player.");
CommandBuilder& consoleOnly(std::string msg = "§cPerintah ini hanya dapat dijalankan dari console.");
CommandBuilder& chatFallback(bool enabled = true);
CommandBuilder& argString(std::string name, bool optional = false);
CommandBuilder& argInt(std::string name, bool optional = false);
CommandBuilder& argFloat(std::string name, bool optional = false);
CommandBuilder& argBool(std::string name, bool optional = false);
CommandBuilder& argPlayer(std::string name, bool optional = false);
CommandBuilder& argRawText(std::string name, bool optional = false);
CommandBuilder& argEnum(std::string name, std::string enumName, std::vector<std::string> values, bool optional = false);
CommandBuilder& executes(CommandHandlerFn fn);
CommandBuilder& subcommand(std::string subName, std::string subDesc, const std::function<void(SubcommandBuilder&)>& configure);
ScopedCommand registerTo(const Server& server) const;
```

### `class mantle::sdk::SubcommandBuilder`

**Public Methods (16):**
```cpp
SubcommandBuilder(std::string name, std::string description = "");
SubcommandBuilder& permission(std::string perm, std::string denyMsg = "");
SubcommandBuilder& playerOnly(std::string msg = "§cPerintah ini hanya dapat dijalankan oleh player.");
SubcommandBuilder& consoleOnly(std::string msg = "§cPerintah ini hanya dapat dijalankan dari console.");
SubcommandBuilder& argString(std::string name, bool optional = false);
SubcommandBuilder& argInt(std::string name, bool optional = false);
SubcommandBuilder& argFloat(std::string name, bool optional = false);
SubcommandBuilder& argBool(std::string name, bool optional = false);
SubcommandBuilder& argPlayer(std::string name, bool optional = false);
SubcommandBuilder& argEntity(std::string name, bool optional = false);
SubcommandBuilder& argRawText(std::string name, bool optional = false);
SubcommandBuilder& argEnum(std::string name, std::string enumName, std::vector<std::string> values, bool optional = false);
SubcommandBuilder& argSoftEnum(std::string name, std::string enumName, bool optional = false);
SubcommandBuilder& executes(CommandHandlerFn fn);
const SubcommandDef& def() const noexcept;
SubcommandDef takeDef() noexcept;
```

### `class mantle::sdk::CommandContext`

**Public Methods (24):**
```cpp
CommandContext(Server server, std::string commandName, std::string senderName, std::string senderXuid, bool isConsole, std::string rawCommand, std::vector<std::string> args, std::unordered_map<std::string, size_t> argIndexByName) : server_(server), commandName_(std::move(commandName)), senderName_(std::move(senderName)), senderXuid_(std::move(senderXuid)), isConsole_(isConsole), rawCommand_(std::move(rawCommand)), args_(std::move(args)), argIndexByName_(std::move(argIndexByName));
commandName_(std::move(commandName)), senderName_(std::move(senderName)), senderXuid_(std::move(senderXuid)), isConsole_(isConsole), rawCommand_(std::move(rawCommand)), args_(std::move(args)), argIndexByName_(std::move(argIndexByName));
senderName_(std::move(senderName)), senderXuid_(std::move(senderXuid)), isConsole_(isConsole), rawCommand_(std::move(rawCommand)), args_(std::move(args)), argIndexByName_(std::move(argIndexByName));
senderXuid_(std::move(senderXuid)), isConsole_(isConsole), rawCommand_(std::move(rawCommand)), args_(std::move(args)), argIndexByName_(std::move(argIndexByName));
isConsole_(isConsole), rawCommand_(std::move(rawCommand)), args_(std::move(args)), argIndexByName_(std::move(argIndexByName));
rawCommand_(std::move(rawCommand)), args_(std::move(args)), argIndexByName_(std::move(argIndexByName));
args_(std::move(args)), argIndexByName_(std::move(argIndexByName));
argIndexByName_(std::move(argIndexByName));
const Server& server() const noexcept;
const std::string& commandName() const noexcept;
const std::string& senderName() const noexcept;
const std::string& senderXuid() const noexcept;
bool isConsole() const noexcept;
const std::string& rawCommand() const noexcept;
size_t argc() const noexcept;
const std::vector<std::string>& args() const noexcept;
std::optional<std::string> argAt(size_t index) const;
std::optional<std::string> argString(const std::string& name) const;
std::optional<int32_t> argInt(const std::string& name) const;
std::optional<float> argFloat(const std::string& name) const;
std::optional<bool> argBool(const std::string& name) const;
std::optional<std::string> argRest(const std::string& name) const;
void reply(const std::string& message) const;
bool hasPermission(const std::string& perm) const;
```

### `class mantle::sdk::ScopedCommand`
> RAII Handle untuk Command yang didaftarkan melalui CommandBuilder

**Public Methods (19):**
```cpp
ScopedCommand() = default;
ScopedCommand(const MantleCommandApi* api, std::string name, bool registeredNative, bool registeredChat, std::unique_ptr<detail::CommandDispatchState> state) : api_(api), name_(std::move(name)), registeredNative_(registeredNative), registeredChat_(registeredChat), state_(std::move(state));
name_(std::move(name)), registeredNative_(registeredNative), registeredChat_(registeredChat), state_(std::move(state));
registeredNative_(registeredNative), registeredChat_(registeredChat), state_(std::move(state));
registeredChat_(registeredChat), state_(std::move(state));
state_(std::move(state));
ScopedCommand(const ScopedCommand&) = delete;
ScopedCommand& operator=(const ScopedCommand&) = delete;
ScopedCommand(ScopedCommand&& other) noexcept : api_(other.api_), name_(std::move(other.name_)), registeredNative_(other.registeredNative_), registeredChat_(other.registeredChat_), state_(std::move(other.state_));
name_(std::move(other.name_)), registeredNative_(other.registeredNative_), registeredChat_(other.registeredChat_), state_(std::move(other.state_));
registeredNative_(other.registeredNative_), registeredChat_(other.registeredChat_), state_(std::move(other.state_));
registeredChat_(other.registeredChat_), state_(std::move(other.state_));
state_(std::move(other.state_));
ScopedCommand& operator=(ScopedCommand&& other) noexcept;
void reset();
const std::string& name() const noexcept;
bool isNative() const noexcept;
bool isChatFallback() const noexcept;
explicit operator bool() const noexcept;
```

### `struct mantle::sdk::CommandArgDef`

**Public Fields:**
```cpp
std::string name;
MantleCmdParamType type = MANTLE_CMD_PARAM_STRING;
bool optional = false;
std::string enumName;
std::vector<std::string> enumValues;
```

### `struct mantle::sdk::SubcommandDef`

**Public Fields:**
```cpp
std::string name;
std::string description;
std::string permission;
std::string denyMessage;
bool playerOnly = false;
bool consoleOnly = false;
std::string senderRestrictionMsg;
std::vector<CommandArgDef> args;
CommandHandlerFn handler;
```

---
[← Kembali ke Indeks](../README.md)