#pragma once

#include "Core.hpp"

namespace mantle::sdk {

// RAII Handle untuk Packet Listener (mendukung C callback maupun C++17 lambda)
class ScopedPacketListener {
public:
    using Callback = std::function<void(MantlePacketEvent&)>;

    ScopedPacketListener() = default;
    ScopedPacketListener(const MantlePacketApi* api, uint64_t id,
                         std::unique_ptr<Callback> ownedCb = nullptr)
        : api_(api), id_(id), ownedCb_(std::move(ownedCb)) {}
    ~ScopedPacketListener() { reset(); }

    ScopedPacketListener(const ScopedPacketListener&) = delete;
    ScopedPacketListener& operator=(const ScopedPacketListener&) = delete;

    ScopedPacketListener(ScopedPacketListener&& other) noexcept
        : api_(other.api_), id_(other.id_), ownedCb_(std::move(other.ownedCb_)) {
        other.api_ = nullptr;
        other.id_ = 0;
    }

    ScopedPacketListener& operator=(ScopedPacketListener&& other) noexcept {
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
        if (api_ && api_->unregister && id_ != 0) {
            api_->unregister(id_);
        }
        ownedCb_.reset();
        api_ = nullptr;
        id_ = 0;
    }

    uint64_t id() const { return id_; }
    explicit operator bool() const { return id_ != 0; }

private:
    const MantlePacketApi* api_ = nullptr;
    uint64_t id_ = 0;
    std::unique_ptr<Callback> ownedCb_;
};

class PacketManager {
public:
    explicit PacketManager(const MantlePacketApi* api = nullptr) : api_(api) {}

    ScopedPacketListener onReceive(int32_t packetId, MantlePacketCallback cb,
                                   MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                   bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || !api_->onPacketReceive || !cb) return ScopedPacketListener();
        uint64_t id = api_->onPacketReceive(packetId, cb, prio, ignoreCancelled, userData);
        return ScopedPacketListener(api_, id);
    }

    ScopedPacketListener onReceive(int32_t packetId, ScopedPacketListener::Callback cb,
                                   MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                   bool ignoreCancelled = false) const {
        if (!api_ || !api_->onPacketReceive || !cb) return ScopedPacketListener();
        auto owned = std::make_unique<ScopedPacketListener::Callback>(std::move(cb));
        uint64_t id = api_->onPacketReceive(packetId, &packetTrampoline, prio, ignoreCancelled, owned.get());
        if (id == 0) return ScopedPacketListener();
        return ScopedPacketListener(api_, id, std::move(owned));
    }

    ScopedPacketListener onSend(int32_t packetId, MantlePacketCallback cb,
                                MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || !api_->onPacketSend || !cb) return ScopedPacketListener();
        uint64_t id = api_->onPacketSend(packetId, cb, prio, ignoreCancelled, userData);
        return ScopedPacketListener(api_, id);
    }

    ScopedPacketListener onSend(int32_t packetId, ScopedPacketListener::Callback cb,
                                MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                bool ignoreCancelled = false) const {
        if (!api_ || !api_->onPacketSend || !cb) return ScopedPacketListener();
        auto owned = std::make_unique<ScopedPacketListener::Callback>(std::move(cb));
        uint64_t id = api_->onPacketSend(packetId, &packetTrampoline, prio, ignoreCancelled, owned.get());
        if (id == 0) return ScopedPacketListener();
        return ScopedPacketListener(api_, id, std::move(owned));
    }

    bool sendRawPacket(const std::string& playerName, int32_t packetId,
                       const std::vector<uint8_t>& payload) const {
        if (!detail::hasFn(api_, offsetof(MantlePacketApi, sendRawPacket), &MantlePacketApi::sendRawPacket)) return false;
        return api_->sendRawPacket(playerName.c_str(), packetId,
                                   payload.empty() ? nullptr : payload.data(), payload.size());
    }

    bool broadcastRawPacket(int32_t packetId, const std::vector<uint8_t>& payload) const {
        if (!detail::hasFn(api_, offsetof(MantlePacketApi, broadcastRawPacket), &MantlePacketApi::broadcastRawPacket)) return false;
        return api_->broadcastRawPacket(packetId,
                                        payload.empty() ? nullptr : payload.data(), payload.size());
    }

    bool flushPlayerNetwork(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantlePacketApi, flushPlayerNetwork), &MantlePacketApi::flushPlayerNetwork)) return false;
        return api_->flushPlayerNetwork(playerName.c_str());
    }

    std::optional<PacketStats> getPacketStats(int32_t packetId) const {
        if (!detail::hasFn(api_, offsetof(MantlePacketApi, getPacketStats), &MantlePacketApi::getPacketStats)) return std::nullopt;
        PacketStats st{};
        if (!api_->getPacketStats(packetId, &st.inbound, &st.outbound)) return std::nullopt;
        return st;
    }

    size_t registeredListenerCount(int32_t packetId = -1) const {
        if (!detail::hasFn(api_, offsetof(MantlePacketApi, getRegisteredPacketListenerCount), &MantlePacketApi::getRegisteredPacketListenerCount)) return 0;
        return api_->getRegisteredPacketListenerCount(packetId);
    }

    size_t clearPluginListeners(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantlePacketApi, clearPluginPacketListeners), &MantlePacketApi::clearPluginPacketListeners)) return 0;
        return api_->clearPluginPacketListeners(pluginName.c_str());
    }

    const MantlePacketApi* raw() const { return api_; }
    const MantlePacketApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    static void packetTrampoline(MantlePacketEvent* ev, void* ud) {
        if (!ev || !ud) return;
        auto* fn = static_cast<ScopedPacketListener::Callback*>(ud);
        if (*fn) (*fn)(*ev);
    }

    const MantlePacketApi* api_ = nullptr;
};

} // namespace mantle::sdk
