// Auto-generated C++17 SDK parity extension for PluginManager (MantlePluginApi)
// Included directly inside class PluginManager in MantleAPI.hpp

    bool getPluginInfo(const std::string& pluginName, MantleLoadedPluginInfo* outInfo) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getPluginInfo) + sizeof(api_->getPluginInfo) || !api_->getPluginInfo) return false;
        return api_->getPluginInfo(pluginName.c_str(), outInfo);
    }

    size_t getLoadedPlugins(MantleLoadedPluginInfo* outArray, size_t maxCount) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getLoadedPlugins) + sizeof(api_->getLoadedPlugins) || !api_->getLoadedPlugins) return 0;
        return api_->getLoadedPlugins(outArray, maxCount);
    }

    bool checkPluginVersion(const std::string& pluginName, const std::string& minSemver) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, checkPluginVersion) + sizeof(api_->checkPluginVersion) || !api_->checkPluginVersion) return false;
        return api_->checkPluginVersion(pluginName.c_str(), minSemver.c_str());
    }

    std::vector<std::string> getPluginDependencies(const std::string& pluginName) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getPluginDependencies) + sizeof(api_->getPluginDependencies) || !api_->getPluginDependencies) return out;
        api_->getPluginDependencies(pluginName.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::vector<std::string> getPluginSoftDependencies(const std::string& pluginName) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getPluginSoftDependencies) + sizeof(api_->getPluginSoftDependencies) || !api_->getPluginSoftDependencies) return out;
        api_->getPluginSoftDependencies(pluginName.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::string getPluginDescription(const std::string& pluginName) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getPluginDescription) + sizeof(api_->getPluginDescription) || !api_->getPluginDescription) return {};
        char buf[4096] = {};
        const size_t n = api_->getPluginDescription(pluginName.c_str(), buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    std::vector<std::string> getPluginLoadOrder() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getPluginLoadOrder) + sizeof(api_->getPluginLoadOrder) || !api_->getPluginLoadOrder) return out;
        api_->getPluginLoadOrder([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::vector<std::string> listPluginDataFiles(const std::string& pluginName, const std::string& relSubDir) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, listPluginDataFiles) + sizeof(api_->listPluginDataFiles) || !api_->listPluginDataFiles) return out;
        api_->listPluginDataFiles(pluginName.c_str(), relSubDir.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::string getPluginConfigFilePath(const std::string& pluginName, const std::string& fileName) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getPluginConfigFilePath) + sizeof(api_->getPluginConfigFilePath) || !api_->getPluginConfigFilePath) return {};
        char buf[4096] = {};
        const char* p = api_->getPluginConfigFilePath(pluginName.c_str(), fileName.c_str(), buf, sizeof(buf));
        return p ? std::string(p) : std::string();
    }

    bool loadPlugin(const std::string& filename) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, loadPlugin) + sizeof(api_->loadPlugin) || !api_->loadPlugin) return false;
        return api_->loadPlugin(filename.c_str());
    }

    bool unloadPlugin(const std::string& pluginName) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, unloadPlugin) + sizeof(api_->unloadPlugin) || !api_->unloadPlugin) return false;
        return api_->unloadPlugin(pluginName.c_str());
    }

    bool reloadPlugin(const std::string& pluginName) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, reloadPlugin) + sizeof(api_->reloadPlugin) || !api_->reloadPlugin) return false;
        return api_->reloadPlugin(pluginName.c_str());
    }

    size_t getOwnedResourceCount(const std::string& pluginName) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getOwnedResourceCount) + sizeof(api_->getOwnedResourceCount) || !api_->getOwnedResourceCount) return 0;
        return api_->getOwnedResourceCount(pluginName.c_str());
    }

    ScopedConfig openConfig(const std::string& pluginName, const std::string& fileName = "config.json") const {
        return ScopedConfig(api_, loadConfig(pluginName, fileName));
    }
