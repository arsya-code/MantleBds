#pragma once

#include "Core.hpp"

namespace mantle::sdk {

// RAII Handle untuk Incoming Messenger Channel (BP/Cross-Plugin -> Plugin)
class ScopedIncomingChannel {
public:
    using Callback = std::function<void(const std::string& channel, const std::string& senderPlugin,
                                        const std::vector<uint8_t>& payload)>;

    ScopedIncomingChannel() = default;
    ScopedIncomingChannel(const MantleMessengerApi* api, uint64_t id,
                          std::shared_ptr<void> ownedCb = nullptr)
        : api_(api), id_(id), ownedCb_(std::move(ownedCb)) {}
    ~ScopedIncomingChannel() { reset(); }

    ScopedIncomingChannel(const ScopedIncomingChannel&) = delete;
    ScopedIncomingChannel& operator=(const ScopedIncomingChannel&) = delete;

    ScopedIncomingChannel(ScopedIncomingChannel&& other) noexcept
        : api_(other.api_), id_(other.id_), ownedCb_(std::move(other.ownedCb_)) {
        other.api_ = nullptr;
        other.id_ = 0;
    }

    ScopedIncomingChannel& operator=(ScopedIncomingChannel&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            id_ = other.id_;
            ownedCb_ = std::move(other.ownedCb_);
            other.api_ = nullptr;
            other.id_ = 0;
        }
        return *this;
    }

    void reset() {
        if (api_ && api_->unregisterIncomingChannel && id_ != 0) {
            api_->unregisterIncomingChannel(id_);
        }
        ownedCb_.reset();
        api_ = nullptr;
        id_ = 0;
    }

    uint64_t id() const { return id_; }
    explicit operator bool() const { return id_ != 0; }

private:
    const MantleMessengerApi* api_ = nullptr;
    uint64_t id_ = 0;
    std::shared_ptr<void> ownedCb_;
};

class MessengerManager {
public:
    explicit MessengerManager(const MantleMessengerApi* api = nullptr) : api_(api) {}

    bool sendScriptEvent(const std::string& eventId, const std::string& message = "") const {
        return api_ && api_->sendScriptEvent && api_->sendScriptEvent(eventId.c_str(), message.c_str());
    }

    ScopedIncomingChannel registerIncomingChannel(const std::string& channel,
                                                  MantlePluginMessageCallback cb,
                                                  void* userData = nullptr) const {
        if (!api_ || !api_->registerIncomingChannel || !cb) return ScopedIncomingChannel();
        uint64_t id = api_->registerIncomingChannel(channel.c_str(), cb, userData);
        return ScopedIncomingChannel(api_, id);
    }

    ScopedIncomingChannel registerIncomingChannel(const std::string& channel,
                                                  ScopedIncomingChannel::Callback cb) const {
        if (!api_ || !api_->registerIncomingChannel || !cb) return ScopedIncomingChannel();
        auto owned = std::make_shared<ScopedIncomingChannel::Callback>(std::move(cb));
        uint64_t id = api_->registerIncomingChannel(channel.c_str(), &incomingTrampoline, owned.get());
        if (id == 0) return ScopedIncomingChannel();
        return ScopedIncomingChannel(api_, id, std::move(owned));
    }

    bool sendCrossPluginMessage(const std::string& targetPlugin, const std::string& channel,
                                const std::string& payload) const {
        if (!detail::hasFn(api_, offsetof(MantleMessengerApi, sendCrossPluginMessage), &MantleMessengerApi::sendCrossPluginMessage)) return false;
        return api_->sendCrossPluginMessage(targetPlugin.c_str(), channel.c_str(), payload.data(), payload.size());
    }

    std::vector<std::string> listRegisteredChannels() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleMessengerApi, listRegisteredChannels), &MantleMessengerApi::listRegisteredChannels)) return out;
        api_->listRegisteredChannels(&detail::collectStringVisitor, &out);
        return out;
    }

    bool isChannelRegistered(const std::string& channel) const {
        if (!detail::hasFn(api_, offsetof(MantleMessengerApi, isChannelRegistered), &MantleMessengerApi::isChannelRegistered)) return false;
        return api_->isChannelRegistered(channel.c_str());
    }

    size_t clearPluginChannels(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleMessengerApi, clearPluginChannels), &MantleMessengerApi::clearPluginChannels)) return 0;
        return api_->clearPluginChannels(pluginName.c_str());
    }
    const MantleMessengerApi* raw() const { return api_; }
    const MantleMessengerApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    static void incomingTrampoline(const char* channel, const char* senderPlugin,
                                   const uint8_t* payload, size_t size, void* ud) {
        if (!ud) return;
        auto* fn = static_cast<ScopedIncomingChannel::Callback*>(ud);
        if (!*fn) return;
        std::vector<uint8_t> bytes;
        if (payload && size > 0) bytes.assign(payload, payload + size);
        (*fn)(channel ? channel : "", senderPlugin ? senderPlugin : "", bytes);
    }

    const MantleMessengerApi* api_ = nullptr;
};

} // namespace mantle::sdk
