#pragma once

#include "detail/CommandBuilderCore.hpp"

namespace mantle::sdk {

class ScopedCommand {
public:
    ScopedCommand() = default;
    ScopedCommand(const MantleCommandApi* api, std::string name,
                  bool registeredNative, bool registeredChat,
                  std::unique_ptr<detail::CommandDispatchState> state)
        : api_(api),
          name_(std::move(name)),
          registeredNative_(registeredNative),
          registeredChat_(registeredChat),
          state_(std::move(state)) {}

    ~ScopedCommand() { reset(); }

    ScopedCommand(const ScopedCommand&) = delete;
    ScopedCommand& operator=(const ScopedCommand&) = delete;

    ScopedCommand(ScopedCommand&& other) noexcept
        : api_(other.api_),
          name_(std::move(other.name_)),
          registeredNative_(other.registeredNative_),
          registeredChat_(other.registeredChat_),
          state_(std::move(other.state_)) {
        other.api_ = nullptr;
        other.registeredNative_ = false;
        other.registeredChat_ = false;
    }

    ScopedCommand& operator=(ScopedCommand&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            name_ = std::move(other.name_);
            registeredNative_ = other.registeredNative_;
            registeredChat_ = other.registeredChat_;
            state_ = std::move(other.state_);
            other.api_ = nullptr;
            other.registeredNative_ = false;
            other.registeredChat_ = false;
        }
        return *this;
    }

    void reset() {
        if (api_ && !name_.empty()) {
            if (registeredNative_ &&
                api_->structSize >= offsetof(MantleCommandApi, unregisterNative) + sizeof(api_->unregisterNative) &&
                api_->unregisterNative) {
                api_->unregisterNative(name_.c_str());
            }
            if (registeredChat_ &&
                api_->structSize >= offsetof(MantleCommandApi, unregisterChatCommand) + sizeof(api_->unregisterChatCommand) &&
                api_->unregisterChatCommand) {
                api_->unregisterChatCommand(name_.c_str());
            }
        }
        state_.reset();
        api_ = nullptr;
        name_.clear();
        registeredNative_ = false;
        registeredChat_ = false;
    }

    const std::string& name() const noexcept { return name_; }
    bool isNative() const noexcept { return registeredNative_; }
    bool isChatFallback() const noexcept { return registeredChat_; }
    explicit operator bool() const noexcept { return registeredNative_ || registeredChat_; }

private:
    const MantleCommandApi* api_ = nullptr;
    std::string name_;
    bool registeredNative_ = false;
    bool registeredChat_ = false;
    std::unique_ptr<detail::CommandDispatchState> state_;
};

// Fluent CommandBuilder (Gaya Brigadier / Paper)

class CommandBuilder {
public:
    CommandBuilder(std::string name, std::string description = "")
        : name_(std::move(name)), description_(std::move(description)) {}

    CommandBuilder& alias(std::string v) { alias_ = std::move(v); return *this; }
    CommandBuilder& permLevel(MantleCmdPermLevel level) { permLevel_ = level; return *this; }

    CommandBuilder& permission(std::string perm, std::string denyMsg = "") {
        globalPerm_ = std::move(perm);
        globalDenyMsg_ = std::move(denyMsg);
        return *this;
    }

    CommandBuilder& playerOnly(std::string msg = "§cPerintah ini hanya dapat dijalankan oleh player.") {
        rootPlayerOnly_ = true;
        rootConsoleOnly_ = false;
        rootSenderRestrictionMsg_ = std::move(msg);
        return *this;
    }

    CommandBuilder& consoleOnly(std::string msg = "§cPerintah ini hanya dapat dijalankan dari console.") {
        rootConsoleOnly_ = true;
        rootPlayerOnly_ = false;
        rootSenderRestrictionMsg_ = std::move(msg);
        return *this;
    }

    CommandBuilder& chatFallback(bool enabled = true) {
        chatFallback_ = enabled;
        return *this;
    }

    // Argumen root (untuk command 1-level tanpa subcommand)
    CommandBuilder& argString(std::string name, bool optional = false) {
        rootArgs_.push_back({std::move(name), MANTLE_CMD_PARAM_STRING, optional, "", {}});
        return *this;
    }

    CommandBuilder& argInt(std::string name, bool optional = false) {
        rootArgs_.push_back({std::move(name), MANTLE_CMD_PARAM_INT, optional, "", {}});
        return *this;
    }

    CommandBuilder& argFloat(std::string name, bool optional = false) {
        rootArgs_.push_back({std::move(name), MANTLE_CMD_PARAM_FLOAT, optional, "", {}});
        return *this;
    }

    CommandBuilder& argBool(std::string name, bool optional = false) {
        rootArgs_.push_back({std::move(name), MANTLE_CMD_PARAM_BOOL, optional, "", {}});
        return *this;
    }

    CommandBuilder& argPlayer(std::string name, bool optional = false) {
        rootArgs_.push_back({std::move(name), MANTLE_CMD_PARAM_PLAYER_SELECTOR, optional, "", {}});
        return *this;
    }

    CommandBuilder& argRawText(std::string name, bool optional = false) {
        rootArgs_.push_back({std::move(name), MANTLE_CMD_PARAM_RAW_TEXT, optional, "", {}});
        return *this;
    }

    CommandBuilder& argEnum(std::string name, std::string enumName,
                            std::vector<std::string> values, bool optional = false) {
        rootArgs_.push_back({std::move(name), MANTLE_CMD_PARAM_ENUM, optional,
                             std::move(enumName), std::move(values)});
        return *this;
    }

    CommandBuilder& executes(CommandHandlerFn fn) {
        rootHandler_ = std::move(fn);
        return *this;
    }

    CommandBuilder& subcommand(std::string subName, std::string subDesc,
                               const std::function<void(SubcommandBuilder&)>& configure) {
        SubcommandBuilder sb(std::move(subName), std::move(subDesc));
        if (configure) configure(sb);
        subcommands_.push_back(sb.takeDef());
        return *this;
    }

    ScopedCommand registerTo(const Server& server) const {
        const MantleCommandApi* cmdApi = server.commands().raw();
        if (!cmdApi || name_.empty()) return ScopedCommand();

        auto state = std::make_unique<detail::CommandDispatchState>();
        state->server = server;
        state->name = name_;
        state->description = description_;
        state->globalPermission = globalPerm_;
        state->globalDenyMessage = globalDenyMsg_;
        state->rootPlayerOnly = rootPlayerOnly_;
        state->rootConsoleOnly = rootConsoleOnly_;
        state->rootSenderRestrictionMsg = rootSenderRestrictionMsg_;
        state->rootArgs = rootArgs_;
        state->rootHandler = rootHandler_;
        state->subcommands = subcommands_;

        bool regNative = false;
        bool regChat = false;

        if (cmdApi->isNativeBridgeAvailable && cmdApi->isNativeBridgeAvailable() &&
            cmdApi->registerNative && cmdApi->registerOverload) {
            if (cmdApi->registerNative(name_.c_str(), description_.c_str(), permLevel_,
                                       alias_.empty() ? nullptr : alias_.c_str())) {
                if (!globalPerm_.empty() && cmdApi->setNativePermission) {
                    cmdApi->setNativePermission(
                        name_.c_str(), globalPerm_.c_str(),
                        globalDenyMsg_.empty() ? nullptr : globalDenyMsg_.c_str());
                }

                // Helper untuk mendaftarkan enum kustom pada daftar argumen
                auto registerArgEnums = [&](const std::vector<CommandArgDef>& args) {
                    if (!cmdApi->registerEnum) return;
                    for (const auto& a : args) {
                        if (a.type == MANTLE_CMD_PARAM_ENUM && !a.enumName.empty() && !a.enumValues.empty()) {
                            std::vector<const char*> ptrs;
                            ptrs.reserve(a.enumValues.size());
                            for (const auto& v : a.enumValues) ptrs.push_back(v.c_str());
                            cmdApi->registerEnum(a.enumName.c_str(), ptrs.data(), ptrs.size());
                        }
                    }
                };

                if (subcommands_.empty()) {
                    registerArgEnums(rootArgs_);
                    std::vector<MantleCmdParam> params;
                    params.reserve(rootArgs_.size());
                    for (const auto& a : rootArgs_) {
                        params.push_back({a.name.c_str(), a.type,
                                          a.enumName.empty() ? nullptr : a.enumName.c_str(), a.optional});
                    }
                    cmdApi->registerOverload(name_.c_str(),
                                             params.empty() ? nullptr : params.data(), params.size(),
                                             &detail::CommandDispatchState::nativeTrampoline, state.get());
                } else {
                    // 1) Overload 0-arg (untuk /cmd -> auto-help atau rootHandler)
                    cmdApi->registerOverload(name_.c_str(), nullptr, 0,
                                             &detail::CommandDispatchState::nativeTrampoline, state.get());

                    // 2) Enum subcommand + overload /cmd <subcommand> ...
                    std::string subEnumName = "mantle_sub_" + name_;
                    std::vector<std::string> subNames;
                    subNames.reserve(subcommands_.size() + 1);
                    for (const auto& s : subcommands_) subNames.push_back(s.name);
                    subNames.push_back("help");

                    if (cmdApi->registerEnum) {
                        std::vector<const char*> ptrs;
                        ptrs.reserve(subNames.size());
                        for (const auto& sn : subNames) ptrs.push_back(sn.c_str());
                        cmdApi->registerEnum(subEnumName.c_str(), ptrs.data(), ptrs.size());
                    }

                    // Overload untuk /cmd <subcommand> (termasuk /cmd help)
                    MantleCmdParam subOnlyParam{"action", MANTLE_CMD_PARAM_ENUM, subEnumName.c_str(), false};
                    cmdApi->registerOverload(name_.c_str(), &subOnlyParam, 1,
                                             &detail::CommandDispatchState::nativeTrampoline, state.get());

                    // Overload per subcommand dengan argumennya
                    for (const auto& sub : subcommands_) {
                        registerArgEnums(sub.args);
                        if (sub.args.empty()) continue;
                        std::vector<MantleCmdParam> params;
                        params.reserve(1 + sub.args.size());
                        params.push_back({"action", MANTLE_CMD_PARAM_ENUM, subEnumName.c_str(), false});
                        for (const auto& a : sub.args) {
                            params.push_back({a.name.c_str(), a.type,
                                              a.enumName.empty() ? nullptr : a.enumName.c_str(), a.optional});
                        }
                        cmdApi->registerOverload(name_.c_str(), params.data(), params.size(),
                                                 &detail::CommandDispatchState::nativeTrampoline, state.get());
                    }
                }
                regNative = true;
            }
        }

        if (!regNative && chatFallback_ && cmdApi->registerChatCommand) {
            if (cmdApi->registerChatCommand(name_.c_str(), description_.c_str(),
                                            &detail::CommandDispatchState::chatTrampoline, state.get())) {
                if (!globalPerm_.empty() && cmdApi->setChatCommandPermission) {
                    cmdApi->setChatCommandPermission(
                        name_.c_str(), globalPerm_.c_str(),
                        globalDenyMsg_.empty() ? nullptr : globalDenyMsg_.c_str());
                }
                regChat = true;
            }
        }

        if (!regNative && !regChat) return ScopedCommand();
        return ScopedCommand(cmdApi, name_, regNative, regChat, std::move(state));
    }

private:
    std::string name_;
    std::string description_;
    std::string alias_;
    MantleCmdPermLevel permLevel_ = MANTLE_CMD_PERM_ANY;
    std::string globalPerm_;
    std::string globalDenyMsg_;
    bool rootPlayerOnly_ = false;
    bool rootConsoleOnly_ = false;
    std::string rootSenderRestrictionMsg_;
    bool chatFallback_ = true;
    std::vector<CommandArgDef> rootArgs_;
    CommandHandlerFn rootHandler_;
    std::vector<SubcommandDef> subcommands_;
};

} // namespace mantle::sdk
