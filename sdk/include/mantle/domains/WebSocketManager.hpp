#pragma once

#include "Core.hpp"

namespace mantle::sdk {

struct WsMessage {
    uint64_t connId = 0;
    MantleWsEventType type = MANTLE_WS_TEXT;
    std::vector<uint8_t> data;
    int32_t closeCode = 0;
    std::string reason;

    std::string text() const {
        return data.empty() ? std::string() : std::string(reinterpret_cast<const char*>(data.data()), data.size());
    }
};

class ScopedWebSocket {
public:
    using Callback = std::function<void(const WsMessage&)>;

    ScopedWebSocket() = default;
    ScopedWebSocket(const MantleWebSocketApi* api, uint64_t connId, std::shared_ptr<Callback> ownedCb = nullptr)
        : api_(api), connId_(connId), ownedCb_(std::move(ownedCb)) {}
    ~ScopedWebSocket() { close(); }

    ScopedWebSocket(const ScopedWebSocket&) = delete;
    ScopedWebSocket& operator=(const ScopedWebSocket&) = delete;

    ScopedWebSocket(ScopedWebSocket&& other) noexcept
        : api_(other.api_), connId_(other.connId_), ownedCb_(std::move(other.ownedCb_)) {
        other.api_ = nullptr;
        other.connId_ = 0;
    }

    ScopedWebSocket& operator=(ScopedWebSocket&& other) noexcept {
        if (this != &other) {
            close();
            api_ = other.api_;
            connId_ = other.connId_;
            ownedCb_ = std::move(other.ownedCb_);
            other.api_ = nullptr;
            other.connId_ = 0;
        }
        return *this;
    }

    bool sendText(const std::string& text) const {
        return connId_ != 0 && api_ && api_->sendText && api_->sendText(connId_, text.data(), text.size());
    }
    bool sendBinary(const std::vector<uint8_t>& data) const {
        return connId_ != 0 && api_ && api_->sendBinary &&
               api_->sendBinary(connId_, data.empty() ? nullptr : data.data(), data.size());
    }
    bool ping() const { return connId_ != 0 && api_ && api_->ping && api_->ping(connId_); }
    bool isConnected() const { return connId_ != 0 && api_ && api_->isConnected && api_->isConnected(connId_); }

    void close(int32_t code = 1000, const std::string& reason = "") {
        if (connId_ != 0 && api_ && api_->close) {
            api_->close(connId_, code, reason.empty() ? nullptr : reason.c_str());
        }
        connId_ = 0;
        api_ = nullptr;
        ownedCb_.reset();
    }

    uint64_t id() const { return connId_; }
    explicit operator bool() const { return connId_ != 0 && api_ != nullptr; }

private:
    const MantleWebSocketApi* api_ = nullptr;
    uint64_t connId_ = 0;
    std::shared_ptr<Callback> ownedCb_;
};

class WebSocketManager {
public:
    explicit WebSocketManager(const MantleWebSocketApi* api = nullptr) : api_(api) {}

    ScopedWebSocket connectAsync(const std::string& url, ScopedWebSocket::Callback cb,
                                 const std::string& headersJson = "",
                                 int32_t timeoutMs = 10000,
                                 bool deliverOnMainThread = true) const {
        if (!api_ || !api_->connectAsync) return ScopedWebSocket();
        auto owned = std::make_shared<ScopedWebSocket::Callback>(std::move(cb));
        auto trampoline = [](const MantleWsMessage* raw, void* ud) {
            if (!raw || !ud) return;
            auto* fn = static_cast<ScopedWebSocket::Callback*>(ud);
            if (!*fn) return;
            WsMessage msg;
            msg.connId = raw->connId;
            msg.type = raw->type;
            if (raw->data && raw->size > 0) msg.data.assign(raw->data, raw->data + raw->size);
            msg.closeCode = raw->closeCode;
            msg.reason = raw->reason ? raw->reason : "";
            (*fn)(msg);
        };
        const uint64_t id = api_->connectAsync(
            url.c_str(),
            headersJson.empty() ? nullptr : headersJson.c_str(),
            timeoutMs, deliverOnMainThread, trampoline, owned.get());
        if (id == 0) return ScopedWebSocket();
        return ScopedWebSocket(api_, id, std::move(owned));
    }

    bool sendText(uint64_t connId, const std::string& text) const {
        return api_ && api_->sendText && api_->sendText(connId, text.data(), text.size());
    }
    bool sendBinary(uint64_t connId, const std::vector<uint8_t>& data) const {
        return api_ && api_->sendBinary && api_->sendBinary(connId, data.empty() ? nullptr : data.data(), data.size());
    }
    bool ping(uint64_t connId) const { return api_ && api_->ping && api_->ping(connId); }
    bool close(uint64_t connId, int32_t closeCode = 1000, const std::string& reason = "") const {
        return api_ && api_->close && api_->close(connId, closeCode, reason.empty() ? nullptr : reason.c_str());
    }
    bool isConnected(uint64_t connId) const { return api_ && api_->isConnected && api_->isConnected(connId); }
    size_t activeConnectionCount() const {
        return (api_ && api_->getActiveConnectionCount) ? api_->getActiveConnectionCount() : 0;
    }
    bool isTlsAvailable() const { return api_ && api_->isTlsAvailable && api_->isTlsAvailable(); }

    size_t closePluginConnections(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleWebSocketApi, closePluginConnections), &MantleWebSocketApi::closePluginConnections)) return 0;
        return api_->closePluginConnections(pluginName.c_str());
    }
    const MantleWebSocketApi* raw() const { return api_; }
    const MantleWebSocketApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleWebSocketApi* api_ = nullptr;
};

} // namespace mantle::sdk
