// Auto-generated C++17 SDK parity extension for CommandManager (MantleCommandApi)
// Included directly inside class CommandManager in MantleAPI.hpp

    bool registerEnum(const std::string& enumName, const char* const* values, size_t count) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, registerEnum) + sizeof(api_->registerEnum) || !api_->registerEnum) return false;
        return api_->registerEnum(enumName.c_str(), values, count);
    }

    bool updateSoftEnum(const std::string& enumName, const char* const* values, size_t count) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, updateSoftEnum) + sizeof(api_->updateSoftEnum) || !api_->updateSoftEnum) return false;
        return api_->updateSoftEnum(enumName.c_str(), values, count);
    }

    bool registerOverload(const std::string& cmdName, const MantleCmdParam* params, size_t paramCount, MantleNativeCommandHandler handler, void* userData) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, registerOverload) + sizeof(api_->registerOverload) || !api_->registerOverload) return false;
        return api_->registerOverload(cmdName.c_str(), params, paramCount, handler, userData);
    }

    bool registerConsole(const std::string& cmdName, const std::string& description, MantleConsoleCommandHandler handler, void* userData) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, registerConsole) + sizeof(api_->registerConsole) || !api_->registerConsole) return false;
        return api_->registerConsole(cmdName.c_str(), description.c_str(), handler, userData);
    }

    bool registerChatCommand(const std::string& cmdName, const std::string& description, MantleChatCommandHandler handler, void* userData) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, registerChatCommand) + sizeof(api_->registerChatCommand) || !api_->registerChatCommand) return false;
        return api_->registerChatCommand(cmdName.c_str(), description.c_str(), handler, userData);
    }

    bool setChatCommandPermission(const std::string& cmdName, const std::string& permission, const std::string& denyMessage) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, setChatCommandPermission) + sizeof(api_->setChatCommandPermission) || !api_->setChatCommandPermission) return false;
        return api_->setChatCommandPermission(cmdName.c_str(), permission.c_str(), denyMessage.c_str());
    }

    bool setCommandPermissionMessage(const std::string& cmdName, const std::string& denyMessage) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, setCommandPermissionMessage) + sizeof(api_->setCommandPermissionMessage) || !api_->setCommandPermissionMessage) return false;
        return api_->setCommandPermissionMessage(cmdName.c_str(), denyMessage.c_str());
    }

    bool setChatCommandPrefix(char prefixChar) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, setChatCommandPrefix) + sizeof(api_->setChatCommandPrefix) || !api_->setChatCommandPrefix) return false;
        return api_->setChatCommandPrefix(prefixChar);
    }

    char getChatCommandPrefix() const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, getChatCommandPrefix) + sizeof(api_->getChatCommandPrefix) || !api_->getChatCommandPrefix) return 0;
        return api_->getChatCommandPrefix();
    }
