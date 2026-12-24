#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class ScopedNbt {
public:
    ScopedNbt() = default;
    ScopedNbt(const MantleNbtApi* api, uint64_t handle) : api_(api), handle_(handle) {}
    ~ScopedNbt() { reset(); }

    ScopedNbt(const ScopedNbt&) = delete;
    ScopedNbt& operator=(const ScopedNbt&) = delete;

    ScopedNbt(ScopedNbt&& other) noexcept : api_(other.api_), handle_(other.handle_) {
        other.api_ = nullptr;
        other.handle_ = 0;
    }

    ScopedNbt& operator=(ScopedNbt&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            handle_ = other.handle_;
            other.api_ = nullptr;
            other.handle_ = 0;
        }
        return *this;
    }

    void reset() {
        if (api_ && api_->destroy && handle_ != 0) {
            api_->destroy(handle_);
        }
        api_ = nullptr;
        handle_ = 0;
    }

    uint64_t handle() const { return handle_; }
    uint64_t release() noexcept {
        uint64_t h = handle_;
        api_ = nullptr;
        handle_ = 0;
        return h;
    }
    explicit operator bool() const { return handle_ != 0 && api_ != nullptr; }

    bool hasKey(const std::string& key) const {
        return handle_ != 0 && api_ && api_->hasKey && api_->hasKey(handle_, key.c_str());
    }
    bool removeKey(const std::string& key) const {
        return handle_ != 0 && api_ && api_->removeKey && api_->removeKey(handle_, key.c_str());
    }
    size_t getKeyCount() const {
        return (handle_ != 0 && api_ && api_->getKeyCount) ? api_->getKeyCount(handle_) : 0;
    }
    bool setInt(const std::string& key, int64_t value) const {
        return handle_ != 0 && api_ && api_->setInt && api_->setInt(handle_, key.c_str(), value);
    }
    int64_t getInt(const std::string& key, int64_t defaultValue = 0) const {
        return (handle_ != 0 && api_ && api_->getInt) ? api_->getInt(handle_, key.c_str(), defaultValue) : defaultValue;
    }
    bool setDouble(const std::string& key, double value) const {
        return handle_ != 0 && api_ && api_->setDouble && api_->setDouble(handle_, key.c_str(), value);
    }
    double getDouble(const std::string& key, double defaultValue = 0.0) const {
        return (handle_ != 0 && api_ && api_->getDouble) ? api_->getDouble(handle_, key.c_str(), defaultValue) : defaultValue;
    }
    bool setString(const std::string& key, const std::string& value) const {
        return handle_ != 0 && api_ && api_->setString && api_->setString(handle_, key.c_str(), value.c_str());
    }
    std::string getString(const std::string& key) const {
        if (handle_ == 0 || !api_ || !api_->getString) return {};
        return detail::readCStringTwoCall([this, &key](char* buf, size_t cap) {
            return api_->getString(handle_, key.c_str(), buf, cap);
        });
    }
    std::vector<uint8_t> serializeBinary() const {
        if (handle_ == 0 || !api_ || !api_->serializeBinary) return {};
        const size_t need = api_->serializeBinary(handle_, nullptr, 0);
        if (need == 0) return {};
        std::vector<uint8_t> out(need);
        const size_t written = api_->serializeBinary(handle_, out.data(), out.size());
        out.resize(written < out.size() ? written : out.size());
        return out;
    }
    std::string toJson() const {
        if (handle_ == 0 || !api_ || !api_->toJson) return {};
        return detail::readCStringTwoCall([this](char* buf, size_t cap) {
            return api_->toJson(handle_, buf, cap);
        });
    }

private:
    const MantleNbtApi* api_ = nullptr;
    uint64_t handle_ = 0;
};

class NbtManager {
public:
    explicit NbtManager(const MantleNbtApi* api = nullptr) : api_(api) {}
    bool valid() const { return api_ != nullptr; }

    ScopedNbt createCompound() const {
        uint64_t h = (api_ && api_->createCompound) ? api_->createCompound() : 0;
        return ScopedNbt(api_, h);
    }
    ScopedNbt parseBinary(const std::vector<uint8_t>& data) const {
        uint64_t h = (api_ && api_->parseBinary && !data.empty()) ? api_->parseBinary(data.data(), data.size()) : 0;
        return ScopedNbt(api_, h);
    }
    ScopedNbt parseJson(const std::string& jsonStr) const {
        uint64_t h = (api_ && api_->parseJson) ? api_->parseJson(jsonStr.c_str()) : 0;
        return ScopedNbt(api_, h);
    }
    std::vector<uint8_t> serializeBinary(uint64_t handle) const {
        if (!api_ || !api_->serializeBinary || handle == 0) return {};
        const size_t need = api_->serializeBinary(handle, nullptr, 0);
        if (need == 0) return {};
        std::vector<uint8_t> out(need);
        const size_t written = api_->serializeBinary(handle, out.data(), out.size());
        out.resize(written < out.size() ? written : out.size());
        return out;
    }
    std::string toJson(uint64_t handle) const {
        if (!api_ || !api_->toJson || handle == 0) return {};
        return detail::readCStringTwoCall([this, handle](char* buf, size_t cap) {
            return api_->toJson(handle, buf, cap);
        });
    }
    bool destroy(uint64_t handle) const {
        return (api_ && api_->destroy) ? api_->destroy(handle) : false;
    }
    bool hasKey(uint64_t handle, const std::string& key) const {
        return (api_ && api_->hasKey) ? api_->hasKey(handle, key.c_str()) : false;
    }
    bool removeKey(uint64_t handle, const std::string& key) const {
        return (api_ && api_->removeKey) ? api_->removeKey(handle, key.c_str()) : false;
    }
    size_t getKeyCount(uint64_t handle) const {
        return (api_ && api_->getKeyCount) ? api_->getKeyCount(handle) : 0;
    }
    bool setInt(uint64_t handle, const std::string& key, int64_t value) const {
        return (api_ && api_->setInt) ? api_->setInt(handle, key.c_str(), value) : false;
    }
    int64_t getInt(uint64_t handle, const std::string& key, int64_t defaultValue = 0) const {
        return (api_ && api_->getInt) ? api_->getInt(handle, key.c_str(), defaultValue) : defaultValue;
    }
    bool setDouble(uint64_t handle, const std::string& key, double value) const {
        return (api_ && api_->setDouble) ? api_->setDouble(handle, key.c_str(), value) : false;
    }
    double getDouble(uint64_t handle, const std::string& key, double defaultValue = 0.0) const {
        return (api_ && api_->getDouble) ? api_->getDouble(handle, key.c_str(), defaultValue) : defaultValue;
    }
    bool setString(uint64_t handle, const std::string& key, const std::string& value) const {
        return (api_ && api_->setString) ? api_->setString(handle, key.c_str(), value.c_str()) : false;
    }
    std::string getString(uint64_t handle, const std::string& key) const {
        if (!api_ || !api_->getString || handle == 0) return {};
        return detail::readCStringTwoCall([this, handle, &key](char* buf, size_t cap) {
            return api_->getString(handle, key.c_str(), buf, cap);
        });
    }
    size_t clearPluginTags(const std::string& pluginName) const {
        return (api_ && api_->clearPluginTags) ? api_->clearPluginTags(pluginName.c_str()) : 0;
    }
    const MantleNbtApi* raw() const { return api_; }

private:
    const MantleNbtApi* api_ = nullptr;
};

} // namespace mantle::sdk
