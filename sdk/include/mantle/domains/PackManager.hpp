#pragma once

#include "Core.hpp"

namespace mantle::sdk {

struct PackInfo {
    std::string uuid;
    std::string name;
    std::string version;
    std::string type;
    bool activeInWorld = false;
    bool managedByPlugin = false;
    std::string ownerPlugin;
    std::string description;
    std::string minEngineVersion;
    std::string path;
    uint64_t sizeBytes = 0;
    bool hasScript = false;
    bool isEncrypted = false;
    bool isGlobal = false;
};

class PackManager {
public:
    explicit PackManager(const MantlePackApi* api = nullptr) : api_(api) {}

    std::vector<PackInfo> installedPacks() const {
        std::vector<PackInfo> out;
        if (!detail::hasFn(api_, offsetof(MantlePackApi, getInstalledPacks), &MantlePackApi::getInstalledPacks)) {
            return out;
        }
        const size_t total = api_->getInstalledPacks(nullptr, 0);
        if (total == 0) return out;
        std::vector<MantlePackInfo> raw(total);
        const size_t n = api_->getInstalledPacks(raw.data(), raw.size());
        out.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            PackInfo p;
            p.uuid = raw[i].uuid;
            p.name = raw[i].name;
            p.version = raw[i].version;
            p.type = raw[i].type;
            p.activeInWorld = raw[i].activeInWorld;
            p.managedByPlugin = raw[i].managedByPlugin;
            p.ownerPlugin = raw[i].ownerPlugin;
            p.description = raw[i].description;
            p.minEngineVersion = raw[i].minEngineVersion;
            p.path = raw[i].path;
            p.sizeBytes = raw[i].sizeBytes;
            p.hasScript = raw[i].hasScript;
            p.isEncrypted = raw[i].isEncrypted;
            p.isGlobal = raw[i].isGlobal;
            out.push_back(std::move(p));
        }
        return out;
    }

    bool isPackActive(const std::string& uuid) const {
        return detail::hasFn(api_, offsetof(MantlePackApi, isPackActive), &MantlePackApi::isPackActive) &&
               api_->isPackActive(uuid.c_str());
    }

    bool isTexturePackRequired() const {
        return detail::hasFn(api_, offsetof(MantlePackApi, isTexturePackRequired), &MantlePackApi::isTexturePackRequired) &&
               api_->isTexturePackRequired();
    }

    MantlePluginPackStatus pluginPackStatus(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantlePackApi, getPluginPackStatus), &MantlePackApi::getPluginPackStatus)) {
            return MANTLE_PACK_STATUS_NONE;
        }
        return api_->getPluginPackStatus(pluginName.c_str());
    }

    std::pair<std::string, std::string> pluginPackUuids(const std::string& pluginName) const {
        std::pair<std::string, std::string> res;
        if (!detail::hasFn(api_, offsetof(MantlePackApi, getPluginPackUuids), &MantlePackApi::getPluginPackUuids)) {
            return res;
        }
        std::string rp(64, '\0');
        std::string bp(64, '\0');
        if (api_->getPluginPackUuids(pluginName.c_str(), rp.data(), rp.size(), bp.data(), bp.size())) {
            rp.resize(std::strlen(rp.c_str()));
            bp.resize(std::strlen(bp.c_str()));
            res.first = std::move(rp);
            res.second = std::move(bp);
        }
        return res;
    }

    const MantlePackApi* raw() const { return api_; }
    const MantlePackApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantlePackApi* api_ = nullptr;
};

} // namespace mantle::sdk
