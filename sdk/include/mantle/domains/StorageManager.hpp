#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class StorageManager {
public:
    explicit StorageManager(const MantleStorageApi* api = nullptr) : api_(api) {}
    bool setProperty(MantleStorageScope scope, const std::string& targetId,
                     const std::string& key, const std::string& value) const {
        return api_ && api_->setProperty &&
               api_->setProperty(scope, targetId.c_str(), key.c_str(), value.c_str());
    }
    std::string getProperty(MantleStorageScope scope, const std::string& targetId,
                            const std::string& key, const std::string& defVal = "") const {
        if (!api_ || !api_->getProperty) return defVal;
        const size_t needed = api_->getProperty(scope, targetId.c_str(), key.c_str(), nullptr, 0);
        if (needed == SIZE_MAX) return defVal;
        if (needed == 0) return "";
        std::string out(needed + 1, '\0');
        const size_t n = api_->getProperty(scope, targetId.c_str(), key.c_str(), out.data(), out.size());
        if (n == SIZE_MAX) return defVal;
        out.resize(n < needed ? n : needed);
        return out;
    }
    bool removeProperty(MantleStorageScope scope, const std::string& targetId, const std::string& key) const {
        return api_ && api_->removeProperty && api_->removeProperty(scope, targetId.c_str(), key.c_str());
    }
    bool hasProperty(MantleStorageScope scope, const std::string& targetId, const std::string& key) const {
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, hasProperty), &MantleStorageApi::hasProperty)) return false;
        return api_->hasProperty(scope, targetId.c_str(), key.c_str());
    }
    std::vector<std::string> listProperties(MantleStorageScope scope, const std::string& targetId,
                                            const std::string& prefix = "") const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, listProperties), &MantleStorageApi::listProperties)) return out;
        api_->listProperties(scope, targetId.c_str(), prefix.empty() ? nullptr : prefix.c_str(),
                             &collectStringVisitor, &out);
        return out;
    }
    size_t clearProperties(MantleStorageScope scope, const std::string& targetId,
                           const std::string& prefix = "") const {
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, clearProperties), &MantleStorageApi::clearProperties)) return 0;
        return api_->clearProperties(scope, targetId.c_str(), prefix.empty() ? nullptr : prefix.c_str());
    }
    bool setInt64(MantleStorageScope scope, const std::string& targetId, const std::string& key, int64_t val) const {
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, setInt64), &MantleStorageApi::setInt64)) return false;
        return api_->setInt64(scope, targetId.c_str(), key.c_str(), val);
    }
    std::optional<int64_t> getInt64(MantleStorageScope scope, const std::string& targetId, const std::string& key) const {
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, getInt64), &MantleStorageApi::getInt64)) return std::nullopt;
        int64_t v = 0;
        if (!api_->getInt64(scope, targetId.c_str(), key.c_str(), &v)) return std::nullopt;
        return v;
    }
    bool setDouble(MantleStorageScope scope, const std::string& targetId, const std::string& key, double val) const {
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, setDouble), &MantleStorageApi::setDouble)) return false;
        return api_->setDouble(scope, targetId.c_str(), key.c_str(), val);
    }
    std::optional<double> getDouble(MantleStorageScope scope, const std::string& targetId, const std::string& key) const {
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, getDouble), &MantleStorageApi::getDouble)) return std::nullopt;
        double v = 0.0;
        if (!api_->getDouble(scope, targetId.c_str(), key.c_str(), &v)) return std::nullopt;
        return v;
    }
    bool setBytes(MantleStorageScope scope, const std::string& targetId, const std::string& key,
                  const std::vector<uint8_t>& data) const {
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, setBytes), &MantleStorageApi::setBytes)) return false;
        return api_->setBytes(scope, targetId.c_str(), key.c_str(), data.data(), data.size());
    }
    std::vector<uint8_t> getBytes(MantleStorageScope scope, const std::string& targetId, const std::string& key) const {
        std::vector<uint8_t> out;
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, getBytes), &MantleStorageApi::getBytes)) return out;
        const size_t needed = api_->getBytes(scope, targetId.c_str(), key.c_str(), nullptr, 0);
        if (needed == 0) return out;
        out.resize(needed);
        const size_t got = api_->getBytes(scope, targetId.c_str(), key.c_str(), out.data(), out.size());
        out.resize(got < out.size() ? got : out.size());
        return out;
    }
    std::optional<int64_t> atomicIncrementInt64(MantleStorageScope scope, const std::string& targetId,
                                                const std::string& key, int64_t delta) const {
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, atomicIncrementInt64), &MantleStorageApi::atomicIncrementInt64)) return std::nullopt;
        int64_t nextVal = 0;
        if (!api_->atomicIncrementInt64(scope, targetId.c_str(), key.c_str(), delta, &nextVal)) return std::nullopt;
        return nextVal;
    }
    
    std::string exportScopeJson(MantleStorageScope scope, const std::string& targetId) const {
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, exportScopeJson), &MantleStorageApi::exportScopeJson)) return {};
        return detail::readCStringTwoCall([this, scope, &targetId](char* buf, size_t cap) { return api_->exportScopeJson(scope, targetId.c_str(), buf, cap); });
    }

    bool importScopeJson(MantleStorageScope scope, const std::string& targetId, const std::string& jsonStr) const {
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, importScopeJson), &MantleStorageApi::importScopeJson)) return false;
        return api_->importScopeJson(scope, targetId.c_str(), jsonStr.c_str());
    }

    std::vector<std::string> listPropertyTargets(MantleStorageScope scope) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, listPropertyTargets), &MantleStorageApi::listPropertyTargets)) return out;
        api_->listPropertyTargets(scope, [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    size_t copyProperties(MantleStorageScope scope, const std::string& srcTargetId, const std::string& dstTargetId, const std::string& prefix) const {
        if (!detail::hasFn(api_, offsetof(MantleStorageApi, copyProperties), &MantleStorageApi::copyProperties)) return 0;
        return api_->copyProperties(scope, srcTargetId.c_str(), dstTargetId.c_str(), prefix.c_str());
    }

    const MantleStorageApi* raw() const { return api_; }
private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantleStorageApi* api_ = nullptr;
};

} // namespace mantle::sdk
