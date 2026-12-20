// Auto-generated C++17 SDK parity extension for PermissionManager (MantlePermissionApi)
// Included directly inside class PermissionManager in MantleAPI.hpp

    bool getPermissionDef(const std::string& node, MantlePermissionDef* outDef) const {
        if (!api_ || api_->structSize < offsetof(MantlePermissionApi, getPermissionDef) + sizeof(api_->getPermissionDef) || !api_->getPermissionDef) return false;
        return api_->getPermissionDef(node.c_str(), outDef);
    }

    size_t registerPermissionsBatch(const MantlePermissionDef* defs, size_t count) const {
        if (!api_ || api_->structSize < offsetof(MantlePermissionApi, registerPermissionsBatch) + sizeof(api_->registerPermissionsBatch) || !api_->registerPermissionsBatch) return 0;
        return api_->registerPermissionsBatch(defs, count);
    }

    std::vector<std::string> getPlayerGroupsOrProviders(const std::string& nameOrXuid) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePermissionApi, getPlayerGroupsOrProviders) + sizeof(api_->getPlayerGroupsOrProviders) || !api_->getPlayerGroupsOrProviders) return out;
        api_->getPlayerGroupsOrProviders(nameOrXuid.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool hasWildcardPermission(const std::string& nameOrXuid, const std::string& node) const {
        if (!api_ || api_->structSize < offsetof(MantlePermissionApi, hasWildcardPermission) + sizeof(api_->hasWildcardPermission) || !api_->hasWildcardPermission) return false;
        return api_->hasWildcardPermission(nameOrXuid.c_str(), node.c_str());
    }
