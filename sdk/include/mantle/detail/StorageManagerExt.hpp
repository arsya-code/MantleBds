// Auto-generated C++17 SDK parity extension for StorageManager (MantleStorageApi)
// Included directly inside class StorageManager in MantleAPI.hpp

    std::string exportScopeJson(MantleStorageScope scope, const std::string& targetId) const {
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, exportScopeJson) + sizeof(api_->exportScopeJson) || !api_->exportScopeJson) return {};
        char buf[4096] = {};
        const size_t n = api_->exportScopeJson(scope, targetId.c_str(), buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool importScopeJson(MantleStorageScope scope, const std::string& targetId, const std::string& jsonStr) const {
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, importScopeJson) + sizeof(api_->importScopeJson) || !api_->importScopeJson) return false;
        return api_->importScopeJson(scope, targetId.c_str(), jsonStr.c_str());
    }

    std::vector<std::string> listPropertyTargets(MantleStorageScope scope) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, listPropertyTargets) + sizeof(api_->listPropertyTargets) || !api_->listPropertyTargets) return out;
        api_->listPropertyTargets(scope, [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    size_t copyProperties(MantleStorageScope scope, const std::string& srcTargetId, const std::string& dstTargetId, const std::string& prefix) const {
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, copyProperties) + sizeof(api_->copyProperties) || !api_->copyProperties) return 0;
        return api_->copyProperties(scope, srcTargetId.c_str(), dstTargetId.c_str(), prefix.c_str());
    }
