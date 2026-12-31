#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class CommandManager {
public:
    explicit CommandManager(const MantleCommandApi* api = nullptr) : api_(api) {}

    bool isNativeBridgeAvailable() const {
        return api_ && api_->isNativeBridgeAvailable && api_->isNativeBridgeAvailable();
    }

    bool registerNative(const std::string& name, const std::string& description,
                        MantleCmdPermLevel permLevel = MANTLE_CMD_PERM_ANY,
                        const std::string& alias = "") const {
        if (!api_ || !api_->registerNative) return false;
        return api_->registerNative(name.c_str(), description.c_str(), permLevel,
                                    alias.empty() ? nullptr : alias.c_str());
    }

    bool setNativePermission(const std::string& cmdName, const std::string& permission,
                             const std::string& denyMessage = "") const {
        if (!api_ || !api_->setNativePermission) return false;
        return api_->setNativePermission(cmdName.c_str(), permission.c_str(),
                                         denyMessage.empty() ? nullptr : denyMessage.c_str());
    }

    bool dispatch(const std::string& command, bool silent = true) const {
        return api_ && api_->dispatchCommand && api_->dispatchCommand(command.c_str(), silent);
    }

    bool unregisterNative(const std::string& cmdName) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, unregisterNative), &MantleCommandApi::unregisterNative)) return false;
        return api_->unregisterNative(cmdName.c_str());
    }

    bool unregisterChatCommand(const std::string& cmdName) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, unregisterChatCommand), &MantleCommandApi::unregisterChatCommand)) return false;
        return api_->unregisterChatCommand(cmdName.c_str());
    }

    bool syncCommandsToPlayer(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, syncCommandsToPlayer), &MantleCommandApi::syncCommandsToPlayer)) return false;
        return api_->syncCommandsToPlayer(playerName.empty() ? nullptr : playerName.c_str());
    }

    std::string executeWithOutput(const std::string& command) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, executeCommandWithOutput), &MantleCommandApi::executeCommandWithOutput)) {
            return {};
        }
        return detail::readCStringTwoCall([this, &command](char* buf, size_t cap) {
            return api_->executeCommandWithOutput(command.c_str(), buf, cap);
        });
    }

    bool dispatchAsPlayer(const std::string& playerName, const std::string& command) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, dispatchCommandAsPlayer), &MantleCommandApi::dispatchCommandAsPlayer)) return false;
        return api_->dispatchCommandAsPlayer(playerName.c_str(), command.c_str());
    }

    std::vector<std::string> getRegisteredCommands() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, getRegisteredCommands), &MantleCommandApi::getRegisteredCommands)) return out;
        api_->getRegisteredCommands(collectStringVisitor, &out);
        return out;
    }

    std::string getCommandInfo(const std::string& cmdName) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, getCommandInfo), &MantleCommandApi::getCommandInfo)) {
            return {};
        }
        return detail::readCStringTwoCall([this, &cmdName](char* buf, size_t cap) {
            return api_->getCommandInfo(cmdName.c_str(), buf, cap);
        });
    }

    bool setCommandCooldown(const std::string& cmdName, int32_t cooldownSec, const std::string& bypassPerm = "") const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, setCommandCooldown), &MantleCommandApi::setCommandCooldown)) return false;
        return api_->setCommandCooldown(cmdName.c_str(), cooldownSec, bypassPerm.empty() ? nullptr : bypassPerm.c_str());
    }

    bool setCommandAliases(const std::string& cmdName, const std::vector<std::string>& aliases) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, setCommandAliases), &MantleCommandApi::setCommandAliases)) {
            return false;
        }
        auto ptrs = detail::toCStringPtrs(aliases);
        return api_->setCommandAliases(cmdName.c_str(), ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    bool setCommandDescription(const std::string& cmdName, const std::string& description) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, setCommandDescription), &MantleCommandApi::setCommandDescription)) return false;
        return api_->setCommandDescription(cmdName.c_str(), description.c_str());
    }

    size_t unregisterPluginCommands(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, unregisterPluginCommands), &MantleCommandApi::unregisterPluginCommands)) return 0;
        return api_->unregisterPluginCommands(pluginName.c_str());
    }

    bool registerDynamicTabComplete(const std::string& cmdName, MantleDynamicTabCompleteCallback cb, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, registerDynamicTabComplete), &MantleCommandApi::registerDynamicTabComplete)) return false;
        return api_->registerDynamicTabComplete(cmdName.c_str(), cb, userData);
    }

    
    bool registerEnum(const std::string& enumName, const char* const* values, size_t count) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, registerEnum), &MantleCommandApi::registerEnum)) return false;
        return api_->registerEnum(enumName.c_str(), values, count);
    }

    bool updateSoftEnum(const std::string& enumName, const char* const* values, size_t count) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, updateSoftEnum), &MantleCommandApi::updateSoftEnum)) return false;
        return api_->updateSoftEnum(enumName.c_str(), values, count);
    }

    bool registerOverload(const std::string& cmdName, const MantleCmdParam* params, size_t paramCount, MantleNativeCommandHandler handler, void* userData) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, registerOverload), &MantleCommandApi::registerOverload)) return false;
        return api_->registerOverload(cmdName.c_str(), params, paramCount, handler, userData);
    }

    bool registerConsole(const std::string& cmdName, const std::string& description, MantleConsoleCommandHandler handler, void* userData) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, registerConsole), &MantleCommandApi::registerConsole)) return false;
        return api_->registerConsole(cmdName.c_str(), description.c_str(), handler, userData);
    }

    bool registerChatCommand(const std::string& cmdName, const std::string& description, MantleChatCommandHandler handler, void* userData) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, registerChatCommand), &MantleCommandApi::registerChatCommand)) return false;
        return api_->registerChatCommand(cmdName.c_str(), description.c_str(), handler, userData);
    }

    bool setChatCommandPermission(const std::string& cmdName, const std::string& permission, const std::string& denyMessage) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, setChatCommandPermission), &MantleCommandApi::setChatCommandPermission)) return false;
        return api_->setChatCommandPermission(cmdName.c_str(), permission.c_str(), denyMessage.c_str());
    }

    bool setCommandPermissionMessage(const std::string& cmdName, const std::string& denyMessage) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, setCommandPermissionMessage), &MantleCommandApi::setCommandPermissionMessage)) return false;
        return api_->setCommandPermissionMessage(cmdName.c_str(), denyMessage.c_str());
    }

    bool setChatCommandPrefix(char prefixChar) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, setChatCommandPrefix), &MantleCommandApi::setChatCommandPrefix)) return false;
        return api_->setChatCommandPrefix(prefixChar);
    }

    char getChatCommandPrefix() const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, getChatCommandPrefix), &MantleCommandApi::getChatCommandPrefix)) return 0;
        return api_->getChatCommandPrefix();
    }

    bool unregisterConsole(const std::string& cmdName) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, unregisterConsole), &MantleCommandApi::unregisterConsole)) return false;
        return api_->unregisterConsole(cmdName.c_str());
    }

    bool unregisterDynamicTabComplete(const std::string& cmdName) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, unregisterDynamicTabComplete), &MantleCommandApi::unregisterDynamicTabComplete)) return false;
        return api_->unregisterDynamicTabComplete(cmdName.c_str());
    }

    bool getCommandCooldown(const std::string& cmdName, int32_t& outCooldownSec, std::string* outBypassPerm = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, getCommandCooldown), &MantleCommandApi::getCommandCooldown)) return false;
        std::string permBuf(256, '\0');
        if (!api_->getCommandCooldown(cmdName.c_str(), &outCooldownSec,
                                      outBypassPerm ? permBuf.data() : nullptr,
                                      outBypassPerm ? permBuf.size() : 0)) {
            return false;
        }
        if (outBypassPerm) {
            permBuf.resize(std::strlen(permBuf.c_str()));
            *outBypassPerm = std::move(permBuf);
        }
        return true;
    }

    bool setVanillaCommandPermission(const std::string& cmdName, const std::string& permission,
                                     const std::string& denyMessage = "") const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, setVanillaCommandPermission), &MantleCommandApi::setVanillaCommandPermission)) return false;
        return api_->setVanillaCommandPermission(cmdName.c_str(), permission.c_str(),
                                                 denyMessage.empty() ? nullptr : denyMessage.c_str());
    }

    bool unregisterVanillaCommand(const std::string& cmdName) const {
        if (!detail::hasFn(api_, offsetof(MantleCommandApi, unregisterVanillaCommand), &MantleCommandApi::unregisterVanillaCommand)) return false;
        return api_->unregisterVanillaCommand(cmdName.c_str());
    }

    const MantleCommandApi* raw() const { return api_; }

private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantleCommandApi* api_ = nullptr;
};

} // namespace mantle::sdk
