#pragma once

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// Catatan: file ini di-include di bagian akhir MantleAPI.hpp (setelah mantle::sdk::Server).
// Jika di-include secara terpisah, pastikan MantleAPI.hpp sudah di-include lebih dulu.
#ifndef MANTLE_API_VERSION
#include "MantleAPI.hpp"
#endif

namespace mantle::sdk {


namespace detail {

inline std::string toLowerAscii(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

inline std::optional<int32_t> parseInt32Strict(const std::string& s) {
    if (s.empty()) return std::nullopt;
    char* end = nullptr;
    errno = 0;
    long val = std::strtol(s.c_str(), &end, 10);
    if (errno != 0 || end != s.c_str() + s.size()) return std::nullopt;
    if (val < INT32_MIN || val > INT32_MAX) return std::nullopt;
    return static_cast<int32_t>(val);
}

inline std::optional<float> parseFloatStrict(const std::string& s) {
    if (s.empty()) return std::nullopt;
    char* end = nullptr;
    errno = 0;
    float val = std::strtof(s.c_str(), &end);
    if (errno != 0 || end != s.c_str() + s.size()) return std::nullopt;
    return val;
}

inline std::optional<bool> parseBoolStrict(const std::string& s) {
    std::string lo = toLowerAscii(s);
    if (lo == "true" || lo == "1" || lo == "yes" || lo == "on") return true;
    if (lo == "false" || lo == "0" || lo == "no" || lo == "off") return false;
    return std::nullopt;
}

inline std::vector<std::string> splitCommandArgs(const char* raw) {
    std::vector<std::string> out;
    if (!raw) return out;
    std::string cur;
    bool inQuotes = false;
    for (const char* p = raw; *p != '\0'; ++p) {
        char c = *p;
        if (c == '"') {
            inQuotes = !inQuotes;
            continue;
        }
        if (!inQuotes && std::isspace(static_cast<unsigned char>(c))) {
            if (!cur.empty()) {
                out.push_back(std::move(cur));
                cur.clear();
            }
        } else {
            cur.push_back(c);
        }
    }
    if (!cur.empty()) out.push_back(std::move(cur));
    return out;
}

} // namespace detail

// CommandContext — Typed Argument Extractor & Smart Reply (Player / Console)

class CommandContext {
public:
    CommandContext(Server server,
                   std::string commandName,
                   std::string senderName,
                   std::string senderXuid,
                   bool isConsole,
                   std::string rawCommand,
                   std::vector<std::string> args,
                   std::unordered_map<std::string, size_t> argIndexByName)
        : server_(server),
          commandName_(std::move(commandName)),
          senderName_(std::move(senderName)),
          senderXuid_(std::move(senderXuid)),
          isConsole_(isConsole),
          rawCommand_(std::move(rawCommand)),
          args_(std::move(args)),
          argIndexByName_(std::move(argIndexByName)) {}

    const Server& server() const noexcept { return server_; }
    const std::string& commandName() const noexcept { return commandName_; }
    const std::string& senderName() const noexcept { return senderName_; }
    const std::string& senderXuid() const noexcept { return senderXuid_; }
    bool isConsole() const noexcept { return isConsole_; }
    const std::string& rawCommand() const noexcept { return rawCommand_; }
    size_t argc() const noexcept { return args_.size(); }
    const std::vector<std::string>& args() const noexcept { return args_; }

    std::optional<std::string> argAt(size_t index) const {
        if (index >= args_.size()) return std::nullopt;
        return args_[index];
    }

    std::optional<std::string> argString(const std::string& name) const {
        auto it = argIndexByName_.find(name);
        if (it == argIndexByName_.end() || it->second >= args_.size()) return std::nullopt;
        return args_[it->second];
    }

    std::optional<int32_t> argInt(const std::string& name) const {
        auto s = argString(name);
        if (!s) return std::nullopt;
        return detail::parseInt32Strict(*s);
    }

    std::optional<float> argFloat(const std::string& name) const {
        auto s = argString(name);
        if (!s) return std::nullopt;
        return detail::parseFloatStrict(*s);
    }

    std::optional<bool> argBool(const std::string& name) const {
        auto s = argString(name);
        if (!s) return std::nullopt;
        return detail::parseBoolStrict(*s);
    }

    // Menggabungkan seluruh token mulai dari posisi argumen `name` sampai akhir
    std::optional<std::string> argRest(const std::string& name) const {
        auto it = argIndexByName_.find(name);
        if (it == argIndexByName_.end() || it->second >= args_.size()) return std::nullopt;
        std::string joined;
        for (size_t i = it->second; i < args_.size(); ++i) {
            if (i > it->second) joined.push_back(' ');
            joined += args_[i];
        }
        return joined;
    }

    // Otomatis mengirim balasan ke Console logger atau chat Player
    void reply(const std::string& message) const {
        if (isConsole_) {
            server_.logger().info(commandName_, message);
        } else {
            server_.players().sendMessage(senderName_, message);
        }
    }

    bool hasPermission(const std::string& perm) const {
        if (isConsole_ || perm.empty()) return true;
        return server_.permissions().hasPermission(
            !senderXuid_.empty() ? senderXuid_ : senderName_, perm);
    }

private:
    Server server_;
    std::string commandName_;
    std::string senderName_;
    std::string senderXuid_;
    bool isConsole_ = false;
    std::string rawCommand_;
    std::vector<std::string> args_;
    std::unordered_map<std::string, size_t> argIndexByName_;
};

// Definisi Argumen & Subcommand Tree

struct CommandArgDef {
    std::string name;
    MantleCmdParamType type = MANTLE_CMD_PARAM_STRING;
    bool optional = false;
    std::string enumName;
    std::vector<std::string> enumValues;
};

using CommandHandlerFn = std::function<void(const CommandContext&)>;

struct SubcommandDef {
    std::string name;
    std::string description;
    std::string permission;
    std::string denyMessage;
    bool playerOnly = false;
    bool consoleOnly = false;
    std::string senderRestrictionMsg;
    std::vector<CommandArgDef> args;
    CommandHandlerFn handler;
};

class SubcommandBuilder {
public:
    SubcommandBuilder(std::string name, std::string description = "") {
        def_.name = std::move(name);
        def_.description = std::move(description);
    }

    SubcommandBuilder& permission(std::string perm, std::string denyMsg = "") {
        def_.permission = std::move(perm);
        def_.denyMessage = std::move(denyMsg);
        return *this;
    }

    SubcommandBuilder& playerOnly(std::string msg = "§cPerintah ini hanya dapat dijalankan oleh player.") {
        def_.playerOnly = true;
        def_.consoleOnly = false;
        def_.senderRestrictionMsg = std::move(msg);
        return *this;
    }

    SubcommandBuilder& consoleOnly(std::string msg = "§cPerintah ini hanya dapat dijalankan dari console.") {
        def_.consoleOnly = true;
        def_.playerOnly = false;
        def_.senderRestrictionMsg = std::move(msg);
        return *this;
    }

    SubcommandBuilder& argString(std::string name, bool optional = false) {
        def_.args.push_back({std::move(name), MANTLE_CMD_PARAM_STRING, optional, "", {}});
        return *this;
    }

    SubcommandBuilder& argInt(std::string name, bool optional = false) {
        def_.args.push_back({std::move(name), MANTLE_CMD_PARAM_INT, optional, "", {}});
        return *this;
    }

    SubcommandBuilder& argFloat(std::string name, bool optional = false) {
        def_.args.push_back({std::move(name), MANTLE_CMD_PARAM_FLOAT, optional, "", {}});
        return *this;
    }

    SubcommandBuilder& argBool(std::string name, bool optional = false) {
        def_.args.push_back({std::move(name), MANTLE_CMD_PARAM_BOOL, optional, "", {}});
        return *this;
    }

    SubcommandBuilder& argPlayer(std::string name, bool optional = false) {
        def_.args.push_back({std::move(name), MANTLE_CMD_PARAM_PLAYER_SELECTOR, optional, "", {}});
        return *this;
    }

    SubcommandBuilder& argEntity(std::string name, bool optional = false) {
        def_.args.push_back({std::move(name), MANTLE_CMD_PARAM_ENTITY_SELECTOR, optional, "", {}});
        return *this;
    }

    SubcommandBuilder& argRawText(std::string name, bool optional = false) {
        def_.args.push_back({std::move(name), MANTLE_CMD_PARAM_RAW_TEXT, optional, "", {}});
        return *this;
    }

    SubcommandBuilder& argEnum(std::string name, std::string enumName,
                               std::vector<std::string> values, bool optional = false) {
        def_.args.push_back({std::move(name), MANTLE_CMD_PARAM_ENUM, optional,
                             std::move(enumName), std::move(values)});
        return *this;
    }

    SubcommandBuilder& argSoftEnum(std::string name, std::string enumName, bool optional = false) {
        def_.args.push_back({std::move(name), MANTLE_CMD_PARAM_SOFT_ENUM, optional,
                             std::move(enumName), {}});
        return *this;
    }

    SubcommandBuilder& executes(CommandHandlerFn fn) {
        def_.handler = std::move(fn);
        return *this;
    }

    const SubcommandDef& def() const noexcept { return def_; }
    SubcommandDef takeDef() noexcept { return std::move(def_); }

private:
    SubcommandDef def_;
};

// Internal Dispatch State & RAII ScopedCommand Handle

namespace detail {

struct CommandDispatchState {
    Server server;
    std::string name;
    std::string description;
    std::string globalPermission;
    std::string globalDenyMessage;
    bool rootPlayerOnly = false;
    bool rootConsoleOnly = false;
    std::string rootSenderRestrictionMsg;
    std::vector<CommandArgDef> rootArgs;
    CommandHandlerFn rootHandler;
    std::vector<SubcommandDef> subcommands;

    static std::string formatUsage(const std::string& cmdName, const std::string& subName,
                                   const std::vector<CommandArgDef>& args) {
        std::string u = "/" + cmdName;
        if (!subName.empty()) {
            u += " ";
            u += subName;
        }
        for (const auto& a : args) {
            u += a.optional ? " [" : " <";
            u += a.name;
            u += a.optional ? "]" : ">";
        }
        return u;
    }

    static bool checkPerm(const Server& srv, const std::string& sender, const std::string& xuid,
                          bool isConsole, const std::string& perm) {
        if (isConsole || perm.empty()) return true;
        return srv.permissions().hasPermission(!xuid.empty() ? xuid : sender, perm);
    }

    void sendReply(const std::string& sender, bool isConsole, const std::string& msg) const {
        if (isConsole) {
            server.logger().info(name, msg);
        } else {
            server.players().sendMessage(sender, msg);
        }
    }

    void sendHelp(const std::string& sender, const std::string& xuid, bool isConsole) const {
        std::string header = "§6=== /" + name;
        if (!description.empty()) header += " §7(" + description + ")";
        header += " §6===";
        sendReply(sender, isConsole, header);

        if (subcommands.empty()) {
            sendReply(sender, isConsole, "§e" + formatUsage(name, "", rootArgs));
            return;
        }

        size_t shown = 0;
        for (const auto& sub : subcommands) {
            if (!checkPerm(server, sender, xuid, isConsole, sub.permission)) continue;
            if (isConsole && sub.playerOnly) continue;
            if (!isConsole && sub.consoleOnly) continue;
            std::string line = "§e" + formatUsage(name, sub.name, sub.args);
            if (!sub.description.empty()) line += " §7- " + sub.description;
            sendReply(sender, isConsole, line);
            ++shown;
        }
        if (shown == 0) {
            sendReply(sender, isConsole, "§cKamu tidak memiliki izin untuk subcommand apa pun.");
        }
    }

    bool validateAndDispatch(const std::string& sender, const std::string& xuid, bool isConsole,
                             const std::string& rawCommand, const std::string& subName,
                             const std::vector<CommandArgDef>& argDefs,
                             const std::vector<std::string>& argValues,
                             const CommandHandlerFn& handler) const {
        size_t requiredCount = 0;
        for (const auto& a : argDefs) {
            if (!a.optional) ++requiredCount;
        }
        if (argValues.size() < requiredCount) {
            sendReply(sender, isConsole, "§cPenggunaan: §e" + formatUsage(name, subName, argDefs));
            return false;
        }

        std::unordered_map<std::string, size_t> indexMap;
        for (size_t i = 0; i < argDefs.size(); ++i) {
            indexMap[argDefs[i].name] = i;
            if (i >= argValues.size()) continue;
            const auto& val = argValues[i];
            if (argDefs[i].type == MANTLE_CMD_PARAM_INT && !parseInt32Strict(val).has_value()) {
                sendReply(sender, isConsole,
                          "§cArgumen §e<" + argDefs[i].name + "> §charus berupa angka bulat (int).");
                return false;
            }
            if (argDefs[i].type == MANTLE_CMD_PARAM_FLOAT && !parseFloatStrict(val).has_value()) {
                sendReply(sender, isConsole,
                          "§cArgumen §e<" + argDefs[i].name + "> §charus berupa angka desimal (float).");
                return false;
            }
            if (argDefs[i].type == MANTLE_CMD_PARAM_BOOL && !parseBoolStrict(val).has_value()) {
                sendReply(sender, isConsole,
                          "§cArgumen §e<" + argDefs[i].name + "> §charus berupa true/false.");
                return false;
            }
        }

        CommandContext ctx(server, name, sender, xuid, isConsole, rawCommand, argValues, std::move(indexMap));
        if (handler) handler(ctx);
        return true;
    }

    void dispatch(const std::string& sender, const std::string& xuid, bool isConsole,
                  const std::string& rawCommand, const std::vector<std::string>& tokens) const {
        if (!checkPerm(server, sender, xuid, isConsole, globalPermission)) {
            sendReply(sender, isConsole,
                      globalDenyMessage.empty()
                          ? ("§cKamu membutuhkan izin '" + globalPermission + "'.")
                          : globalDenyMessage);
            return;
        }

        // Mode 1: Command tunggal tanpa subcommand
        if (subcommands.empty()) {
            if (rootPlayerOnly && isConsole) {
                sendReply(sender, isConsole, rootSenderRestrictionMsg);
                return;
            }
            if (rootConsoleOnly && !isConsole) {
                sendReply(sender, isConsole, rootSenderRestrictionMsg);
                return;
            }
            if (!rootHandler) {
                sendHelp(sender, xuid, isConsole);
                return;
            }
            validateAndDispatch(sender, xuid, isConsole, rawCommand, "", rootArgs, tokens, rootHandler);
            return;
        }

        // Mode 2: Subcommand Tree
        if (tokens.empty()) {
            if (rootHandler) {
                CommandContext ctx(server, name, sender, xuid, isConsole, rawCommand, {}, {});
                rootHandler(ctx);
            } else {
                sendHelp(sender, xuid, isConsole);
            }
            return;
        }

        const std::string subKey = toLowerAscii(tokens[0]);
        if (subKey == "help" || subKey == "?") {
            sendHelp(sender, xuid, isConsole);
            return;
        }

        for (const auto& sub : subcommands) {
            if (toLowerAscii(sub.name) != subKey) continue;

            if (sub.playerOnly && isConsole) {
                sendReply(sender, isConsole, sub.senderRestrictionMsg);
                return;
            }
            if (sub.consoleOnly && !isConsole) {
                sendReply(sender, isConsole, sub.senderRestrictionMsg);
                return;
            }
            if (!checkPerm(server, sender, xuid, isConsole, sub.permission)) {
                sendReply(sender, isConsole,
                          sub.denyMessage.empty()
                              ? ("§cKamu membutuhkan izin '" + sub.permission + "'.")
                              : sub.denyMessage);
                return;
            }

            std::vector<std::string> subArgs(tokens.begin() + 1, tokens.end());
            validateAndDispatch(sender, xuid, isConsole, rawCommand, sub.name, sub.args, subArgs, sub.handler);
            return;
        }

        sendReply(sender, isConsole, "§cSubcommand tidak dikenal: §e" + tokens[0]);
        sendHelp(sender, xuid, isConsole);
    }

    static void nativeTrampoline(const MantleNativeCmdContext* cmdCtx, void* ud) {
        if (!cmdCtx || !ud) return;
        const auto* st = static_cast<const CommandDispatchState*>(ud);
        std::vector<std::string> tokens;
        tokens.reserve(cmdCtx->argc);
        for (size_t i = 0; i < cmdCtx->argc; ++i) {
            if (cmdCtx->argv && cmdCtx->argv[i]) tokens.emplace_back(cmdCtx->argv[i]);
        }
        st->dispatch(cmdCtx->senderName ? cmdCtx->senderName : "",
                     cmdCtx->senderXuid ? cmdCtx->senderXuid : "",
                     cmdCtx->isConsole,
                     cmdCtx->rawCommand ? cmdCtx->rawCommand : "",
                     tokens);
    }

    static void chatTrampoline(const char* playerName, const char* args, void* ud) {
        if (!ud) return;
        const auto* st = static_cast<const CommandDispatchState*>(ud);
        std::string pName = playerName ? playerName : "";
        std::string xuid;
        if (const MantlePlayerApi* pApi = st->server.players().raw()) {
            if (pApi->structSize >= offsetof(MantlePlayerApi, getXuidByName) + sizeof(pApi->getXuidByName) &&
                pApi->getXuidByName) {
                // MANTLE_STACKBUF_OK: bounded XUID (numeric, <=64 chars) trampoline read;
                // documented exception per CI guardrail (see AI_RULES.md section 7).
                char xBuf[64]{};
                if (pApi->getXuidByName(pName.c_str(), xBuf, sizeof(xBuf))) xuid = xBuf;
            }
        }
        st->dispatch(pName, xuid, false, args ? args : "", splitCommandArgs(args));
    }
};

} // namespace detail

// RAII Handle untuk Command yang didaftarkan melalui CommandBuilder
} // namespace mantle::sdk
