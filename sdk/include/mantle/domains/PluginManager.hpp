#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class ScopedConfig {
public:
    ScopedConfig() = default;
    ScopedConfig(const MantlePluginApi* api, uint64_t handle) : api_(api), handle_(handle) {}
    ~ScopedConfig() { close(); }

    ScopedConfig(const ScopedConfig&) = delete;
    ScopedConfig& operator=(const ScopedConfig&) = delete;

    ScopedConfig(ScopedConfig&& other) noexcept : api_(other.api_), handle_(other.handle_) {
        other.api_ = nullptr;
        other.handle_ = 0;
    }

    ScopedConfig& operator=(ScopedConfig&& other) noexcept {
        if (this != &other) {
            close();
            api_ = other.api_;
            handle_ = other.handle_;
            other.api_ = nullptr;
            other.handle_ = 0;
        }
        return *this;
    }

    void close() {
        if (api_ && api_->closePluginConfig && handle_ != 0) {
            api_->closePluginConfig(handle_);
        }
        api_ = nullptr;
        handle_ = 0;
    }

    bool save() const { return handle_ != 0 && api_ && api_->savePluginConfig && api_->savePluginConfig(handle_); }
    bool reload() const { return handle_ != 0 && api_ && api_->reloadPluginConfig && api_->reloadPluginConfig(handle_); }
    bool hasKey(const std::string& keyPath) const {
        return handle_ != 0 && api_ && api_->hasConfigKey && api_->hasConfigKey(handle_, keyPath.c_str());
    }
    bool removeKey(const std::string& keyPath) const {
        return handle_ != 0 && api_ && api_->removeConfigKey && api_->removeConfigKey(handle_, keyPath.c_str());
    }
    std::string getString(const std::string& keyPath, const std::string& defaultVal = "") const {
        if (handle_ == 0 || !api_) return defaultVal;
        if (detail::hasFn(api_, offsetof(MantlePluginApi, getConfigStringDefault), &MantlePluginApi::getConfigStringDefault)) {
            return detail::readCStringTwoCall([this, &keyPath, &defaultVal](char* buf, size_t cap) {
                return api_->getConfigStringDefault(handle_, keyPath.c_str(), defaultVal.c_str(), buf, cap);
            }, defaultVal);
        }
        if (!api_->getConfigString) return defaultVal;
        std::string out(1024, '\0');
        if (!api_->getConfigString(handle_, keyPath.c_str(), defaultVal.c_str(), out.data(), out.size())) return defaultVal;
        out.resize(std::strlen(out.c_str()));
        return out;
    }
    int64_t getInt(const std::string& keyPath, int64_t defaultVal = 0) const {
        return (handle_ != 0 && api_ && api_->getConfigInt) ? api_->getConfigInt(handle_, keyPath.c_str(), defaultVal) : defaultVal;
    }
    double getDouble(const std::string& keyPath, double defaultVal = 0.0) const {
        return (handle_ != 0 && api_ && api_->getConfigDouble) ? api_->getConfigDouble(handle_, keyPath.c_str(), defaultVal) : defaultVal;
    }
    bool getBool(const std::string& keyPath, bool defaultVal = false) const {
        return (handle_ != 0 && api_ && api_->getConfigBool) ? api_->getConfigBool(handle_, keyPath.c_str(), defaultVal) : defaultVal;
    }
    bool setString(const std::string& keyPath, const std::string& val) const {
        return handle_ != 0 && api_ && api_->setConfigString && api_->setConfigString(handle_, keyPath.c_str(), val.c_str());
    }
    bool setInt(const std::string& keyPath, int64_t val) const {
        return handle_ != 0 && api_ && api_->setConfigInt && api_->setConfigInt(handle_, keyPath.c_str(), val);
    }
    bool setDouble(const std::string& keyPath, double val) const {
        return handle_ != 0 && api_ && api_->setConfigDouble && api_->setConfigDouble(handle_, keyPath.c_str(), val);
    }
    bool setBool(const std::string& keyPath, bool val) const {
        return handle_ != 0 && api_ && api_->setConfigBool && api_->setConfigBool(handle_, keyPath.c_str(), val);
    }

    uint64_t handle() const { return handle_; }
    uint64_t release() noexcept { uint64_t h = handle_; handle_ = 0; api_ = nullptr; return h; }
    explicit operator bool() const { return handle_ != 0 && api_ != nullptr; }

private:
    const MantlePluginApi* api_ = nullptr;
    uint64_t handle_ = 0;
};

class PluginManager {
public:
    explicit PluginManager(const MantlePluginApi* api = nullptr) : api_(api) {}
    bool isPluginEnabled(const std::string& name) const {
        return api_ && api_->isPluginEnabled && api_->isPluginEnabled(name.c_str());
    }
    ScopedConfig loadConfig(const std::string& pluginName, const std::string& fileName = "config.json") const {
        uint64_t h = (api_ && api_->loadPluginConfig) ? api_->loadPluginConfig(pluginName.c_str(), fileName.c_str()) : 0;
        return ScopedConfig(api_, h);
    }
    bool saveDefaultConfig(const std::string& pluginName, const std::string& fileName,
                           const std::string& defaultContent) const {
        return api_ && api_->saveDefaultConfig &&
               api_->saveDefaultConfig(pluginName.c_str(), fileName.c_str(), defaultContent.c_str());
    }
    bool hasConfigKey(uint64_t handle, const std::string& keyPath) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, hasConfigKey), &MantlePluginApi::hasConfigKey)) return false;
        return api_->hasConfigKey(handle, keyPath.c_str());
    }
    std::vector<std::string> getConfigStringList(uint64_t handle, const std::string& keyPath) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getConfigStringList), &MantlePluginApi::getConfigStringList)) return out;
        api_->getConfigStringList(handle, keyPath.c_str(), &collectStringVisitor, &out);
        return out;
    }
    bool setConfigStringList(uint64_t handle, const std::string& keyPath, const std::vector<std::string>& items) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, setConfigStringList), &MantlePluginApi::setConfigStringList)) return false;
        std::vector<const char*> ptrs;
        ptrs.reserve(items.size());
        for (const auto& s : items) ptrs.push_back(s.c_str());
        return api_->setConfigStringList(handle, keyPath.c_str(), ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }
    bool reloadConfig(uint64_t handle) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, reloadPluginConfig), &MantlePluginApi::reloadPluginConfig)) return false;
        return api_->reloadPluginConfig(handle);
    }
    std::vector<std::string> getConfigKeys(uint64_t handle, const std::string& sectionPath = "") const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getConfigKeys), &MantlePluginApi::getConfigKeys)) return out;
        api_->getConfigKeys(handle, sectionPath.empty() ? nullptr : sectionPath.c_str(), &collectStringVisitor, &out);
        return out;
    }
    bool removeConfigKey(uint64_t handle, const std::string& keyPath) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, removeConfigKey), &MantlePluginApi::removeConfigKey)) return false;
        return api_->removeConfigKey(handle, keyPath.c_str());
    }
    std::string getConfigStringDefault(uint64_t handle, const std::string& keyPath,
                                       const std::string& defaultVal) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getConfigStringDefault), &MantlePluginApi::getConfigStringDefault)) {
            return defaultVal;
        }
        return detail::readCStringTwoCall([this, handle, &keyPath, &defaultVal](char* buf, size_t cap) {
            return api_->getConfigStringDefault(handle, keyPath.c_str(), defaultVal.c_str(), buf, cap);
        }, defaultVal);
    }
    std::string getConfigSectionJson(uint64_t handle, const std::string& sectionPath = "") const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getConfigSectionJson), &MantlePluginApi::getConfigSectionJson)) {
            return {};
        }
        return detail::readCStringTwoCall([this, handle, &sectionPath](char* buf, size_t cap) {
            return api_->getConfigSectionJson(handle, sectionPath.c_str(), buf, cap);
        });
    }
    bool setConfigSectionJson(uint64_t handle, const std::string& sectionPath, const std::string& jsonStr) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, setConfigSectionJson), &MantlePluginApi::setConfigSectionJson)) return false;
        return api_->setConfigSectionJson(handle, sectionPath.c_str(), jsonStr.c_str());
    }
    bool disablePlugin(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, disablePlugin), &MantlePluginApi::disablePlugin)) return false;
        return api_->disablePlugin(pluginName.c_str());
    }
    bool getPluginMetrics(const std::string& pluginName, uint64_t& outCpuUs,
                          size_t& outTaskCount, size_t& outListenerCount) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getPluginMetrics), &MantlePluginApi::getPluginMetrics)) return false;
        return api_->getPluginMetrics(pluginName.c_str(), &outCpuUs, &outTaskCount, &outListenerCount);
    }
    
    bool getPluginInfo(const std::string& pluginName, MantleLoadedPluginInfo* outInfo) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getPluginInfo), &MantlePluginApi::getPluginInfo)) return false;
        return api_->getPluginInfo(pluginName.c_str(), outInfo);
    }

    size_t getLoadedPlugins(MantleLoadedPluginInfo* outArray, size_t maxCount) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getLoadedPlugins), &MantlePluginApi::getLoadedPlugins)) return 0;
        return api_->getLoadedPlugins(outArray, maxCount);
    }

    bool checkPluginVersion(const std::string& pluginName, const std::string& minSemver) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, checkPluginVersion), &MantlePluginApi::checkPluginVersion)) return false;
        return api_->checkPluginVersion(pluginName.c_str(), minSemver.c_str());
    }

    std::vector<std::string> getPluginDependencies(const std::string& pluginName) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getPluginDependencies), &MantlePluginApi::getPluginDependencies)) return out;
        api_->getPluginDependencies(pluginName.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::vector<std::string> getPluginSoftDependencies(const std::string& pluginName) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getPluginSoftDependencies), &MantlePluginApi::getPluginSoftDependencies)) return out;
        api_->getPluginSoftDependencies(pluginName.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::string getPluginDescription(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getPluginDescription), &MantlePluginApi::getPluginDescription)) return {};
        return detail::readCStringTwoCall([this, &pluginName](char* buf, size_t cap) { return api_->getPluginDescription(pluginName.c_str(), buf, cap); });
    }

    std::vector<std::string> getPluginLoadOrder() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getPluginLoadOrder), &MantlePluginApi::getPluginLoadOrder)) return out;
        api_->getPluginLoadOrder([](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::vector<std::string> listPluginDataFiles(const std::string& pluginName, const std::string& relSubDir) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, listPluginDataFiles), &MantlePluginApi::listPluginDataFiles)) return out;
        api_->listPluginDataFiles(pluginName.c_str(), relSubDir.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::string getPluginConfigFilePath(const std::string& pluginName, const std::string& fileName) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getPluginConfigFilePath), &MantlePluginApi::getPluginConfigFilePath)) return {};
        std::string out(4096, '\0');
        const char* p = api_->getPluginConfigFilePath(pluginName.c_str(), fileName.c_str(), out.data(), out.size());
        return p ? std::string(p) : std::string();
    }

    bool loadPlugin(const std::string& filename) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, loadPlugin), &MantlePluginApi::loadPlugin)) return false;
        return api_->loadPlugin(filename.c_str());
    }

    bool unloadPlugin(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, unloadPlugin), &MantlePluginApi::unloadPlugin)) return false;
        return api_->unloadPlugin(pluginName.c_str());
    }

    bool reloadPlugin(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, reloadPlugin), &MantlePluginApi::reloadPlugin)) return false;
        return api_->reloadPlugin(pluginName.c_str());
    }

    size_t getOwnedResourceCount(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, getOwnedResourceCount), &MantlePluginApi::getOwnedResourceCount)) return 0;
        return api_->getOwnedResourceCount(pluginName.c_str());
    }

    ScopedConfig openConfig(const std::string& pluginName, const std::string& fileName = "config.json") const {
        return loadConfig(pluginName, fileName);
    }

    bool enablePlugin(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantlePluginApi, enablePlugin), &MantlePluginApi::enablePlugin)) return false;
        return api_->enablePlugin(pluginName.c_str());
    }
    const MantlePluginApi* raw() const { return api_; }
private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantlePluginApi* api_ = nullptr;
};

} // namespace mantle::sdk
