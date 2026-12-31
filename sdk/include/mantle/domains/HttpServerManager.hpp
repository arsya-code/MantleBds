#pragma once

#include "Core.hpp"

namespace mantle::sdk {

struct HttpRequestView {
    std::string method;
    std::string path;
    std::string queryString;
    std::string headersJson;
    std::vector<uint8_t> body;
    std::string remoteIp;
    std::string matchedRoute;
    std::string pathSuffix;

    std::string bodyText() const {
        return std::string(reinterpret_cast<const char*>(body.data()), body.size());
    }
};

class HttpResponseWriter {
public:
    HttpResponseWriter(const MantleHttpServerApi* api, MantleHttpServerResponse* raw)
        : api_(api), raw_(raw) {}

    bool text(int32_t statusCode, const std::string& body,
              const std::string& contentType = "text/plain; charset=utf-8") const {
        return api_ && api_->setResponseText && raw_ &&
               api_->setResponseText(raw_, statusCode, contentType.c_str(), body.c_str());
    }
    bool json(int32_t statusCode, const std::string& jsonBody) const {
        return text(statusCode, jsonBody, "application/json; charset=utf-8");
    }
    bool html(int32_t statusCode, const std::string& htmlBody) const {
        return text(statusCode, htmlBody, "text/html; charset=utf-8");
    }
    bool bytes(int32_t statusCode, const std::string& contentType,
               const std::vector<uint8_t>& data) const {
        return api_ && api_->setResponseBytes && raw_ &&
               api_->setResponseBytes(raw_, statusCode, contentType.c_str(),
                                      data.empty() ? nullptr : data.data(), data.size());
    }
    bool header(const std::string& name, const std::string& value) const {
        return api_ && api_->setResponseHeader && raw_ &&
               api_->setResponseHeader(raw_, name.c_str(), value.c_str());
    }

    MantleHttpServerResponse* raw() const { return raw_; }

private:
    const MantleHttpServerApi* api_ = nullptr;
    MantleHttpServerResponse* raw_ = nullptr;
};

class ScopedHttpRoute {
public:
    using Callback = std::function<void(const HttpRequestView&, HttpResponseWriter&)>;

    ScopedHttpRoute() = default;
    ScopedHttpRoute(const MantleHttpServerApi* api, uint64_t routeId,
                    std::unique_ptr<Callback> ownedCb = nullptr)
        : api_(api), routeId_(routeId), ownedCb_(std::move(ownedCb)) {}
    ~ScopedHttpRoute() { reset(); }

    ScopedHttpRoute(const ScopedHttpRoute&) = delete;
    ScopedHttpRoute& operator=(const ScopedHttpRoute&) = delete;

    ScopedHttpRoute(ScopedHttpRoute&& other) noexcept
        : api_(other.api_), routeId_(other.routeId_), ownedCb_(std::move(other.ownedCb_)) {
        other.api_ = nullptr;
        other.routeId_ = 0;
    }

    ScopedHttpRoute& operator=(ScopedHttpRoute&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            routeId_ = other.routeId_;
            ownedCb_ = std::move(other.ownedCb_);
            other.api_ = nullptr;
            other.routeId_ = 0;
        }
        return *this;
    }

    void reset() {
        if (routeId_ != 0 && api_ && api_->unregisterRoute) {
            api_->unregisterRoute(routeId_);
        }
        routeId_ = 0;
        api_ = nullptr;
        ownedCb_.reset();
    }

    uint64_t id() const { return routeId_; }
    explicit operator bool() const { return routeId_ != 0 && api_ != nullptr; }

private:
    const MantleHttpServerApi* api_ = nullptr;
    uint64_t routeId_ = 0;
    std::unique_ptr<Callback> ownedCb_;
};

class HttpServerManager {
public:
    explicit HttpServerManager(const MantleHttpServerApi* api = nullptr) : api_(api) {}

    bool start(const std::string& bindAddress = "127.0.0.1", uint16_t port = 0) const {
        return detail::hasFn(api_, offsetof(MantleHttpServerApi, start), &MantleHttpServerApi::start) &&
               api_->start(bindAddress.c_str(), port);
    }
    bool stop() const {
        return detail::hasFn(api_, offsetof(MantleHttpServerApi, stop), &MantleHttpServerApi::stop) &&
               api_->stop();
    }
    bool isRunning() const {
        return detail::hasFn(api_, offsetof(MantleHttpServerApi, isRunning), &MantleHttpServerApi::isRunning) &&
               api_->isRunning();
    }
    uint16_t port() const {
        return detail::hasFn(api_, offsetof(MantleHttpServerApi, getPort), &MantleHttpServerApi::getPort) ?
               api_->getPort() : 0;
    }

    ScopedHttpRoute registerRoute(const std::string& method, const std::string& pathPattern,
                                  ScopedHttpRoute::Callback cb,
                                  bool requireAuth = false,
                                  bool runOnMainThread = false) const {
        return registerRouteInternal(method, pathPattern, std::move(cb), requireAuth, runOnMainThread,
                                     nullptr);
    }

    ScopedHttpRoute registerRoute(const std::string& method, const std::string& pathPattern,
                                  ScopedHttpRoute::Callback cb,
                                  bool requireAuth,
                                  bool runOnMainThread,
                                  MantleDestroyUserDataFn destroyUserData) const {
        return registerRouteInternal(method, pathPattern, std::move(cb), requireAuth, runOnMainThread,
                                     destroyUserData);
    }

    ScopedHttpRoute get(const std::string& pathPattern, ScopedHttpRoute::Callback cb,
                        bool requireAuth = false, bool runOnMainThread = false) const {
        return registerRoute("GET", pathPattern, std::move(cb), requireAuth, runOnMainThread);
    }
    ScopedHttpRoute post(const std::string& pathPattern, ScopedHttpRoute::Callback cb,
                         bool requireAuth = false, bool runOnMainThread = false) const {
        return registerRoute("POST", pathPattern, std::move(cb), requireAuth, runOnMainThread);
    }

    bool unregisterRoute(uint64_t routeId) const {
        return detail::hasFn(api_, offsetof(MantleHttpServerApi, unregisterRoute), &MantleHttpServerApi::unregisterRoute) &&
               api_->unregisterRoute(routeId);
    }
    size_t routeCount() const {
        return detail::hasFn(api_, offsetof(MantleHttpServerApi, getRegisteredRouteCount), &MantleHttpServerApi::getRegisteredRouteCount) ?
               api_->getRegisteredRouteCount() : 0;
    }
    std::vector<std::string> listRoutes() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleHttpServerApi, listRoutes), &MantleHttpServerApi::listRoutes)) {
            return out;
        }
        auto cb = [](const char* val, void* ud) {
            if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
        };
        api_->listRoutes(cb, &out);
        return out;
    }
    bool setAuthToken(const std::string& token) const {
        return detail::hasFn(api_, offsetof(MantleHttpServerApi, setAuthToken), &MantleHttpServerApi::setAuthToken) &&
               api_->setAuthToken(token.c_str());
    }
    bool setResponseText(MantleHttpServerResponse* res, int32_t statusCode,
                         const std::string& contentType, const std::string& body) const {
        return detail::hasFn(api_, offsetof(MantleHttpServerApi, setResponseText), &MantleHttpServerApi::setResponseText) &&
               api_->setResponseText(res, statusCode, contentType.c_str(), body.c_str());
    }
    bool setResponseBytes(MantleHttpServerResponse* res, int32_t statusCode,
                          const std::string& contentType, const std::vector<uint8_t>& data) const {
        return detail::hasFn(api_, offsetof(MantleHttpServerApi, setResponseBytes), &MantleHttpServerApi::setResponseBytes) &&
               api_->setResponseBytes(res, statusCode, contentType.c_str(),
                                      data.empty() ? nullptr : data.data(), data.size());
    }
    bool setResponseHeader(MantleHttpServerResponse* res, const std::string& name, const std::string& value) const {
        return detail::hasFn(api_, offsetof(MantleHttpServerApi, setResponseHeader), &MantleHttpServerApi::setResponseHeader) &&
               api_->setResponseHeader(res, name.c_str(), value.c_str());
    }

    uint64_t registerAsyncRoute(const std::string& method, const std::string& pathPattern,
                                bool requireAuth, bool runOnMainThread,
                                void (*cb)(const MantleHttpServerRequest* req, uint64_t responseHandle, void* userData),
                                void* userData = nullptr,
                                MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleHttpServerApi, registerAsyncRoute), &MantleHttpServerApi::registerAsyncRoute)) return 0;
        return api_->registerAsyncRoute(method.c_str(), pathPattern.c_str(), requireAuth, runOnMainThread, cb, userData,
                                        destroyUserData);
    }
    bool completeAsyncResponse(uint64_t responseHandle, int32_t statusCode,
                               const std::string& contentType, const uint8_t* data, size_t len,
                               const std::string& headersJson = "") const {
        if (!detail::hasFn(api_, offsetof(MantleHttpServerApi, completeAsyncResponse), &MantleHttpServerApi::completeAsyncResponse)) return false;
        return api_->completeAsyncResponse(responseHandle, statusCode, contentType.c_str(), data, len,
                                           headersJson.empty() ? nullptr : headersJson.c_str());
    }
    size_t unregisterPluginRoutes(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleHttpServerApi, unregisterPluginRoutes), &MantleHttpServerApi::unregisterPluginRoutes)) return 0;
        return api_->unregisterPluginRoutes(pluginName.c_str());
    }
    bool setAuthCallback(bool (*cb)(const MantleHttpServerRequest* req, void* userData), void* userData = nullptr,
                         MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleHttpServerApi, setAuthCallback), &MantleHttpServerApi::setAuthCallback)) return false;
        return api_->setAuthCallback(cb, userData, destroyUserData);
    }
    std::string bindAddress() const {
        if (!detail::hasFn(api_, offsetof(MantleHttpServerApi, getBindAddress), &MantleHttpServerApi::getBindAddress)) return {};
        return detail::readCStringTwoCall([this](char* buf, size_t cap) {
            return api_->getBindAddress(buf, cap);
        });
    }
    bool isAuthEnabled() const {
        return detail::hasFn(api_, offsetof(MantleHttpServerApi, isAuthEnabled), &MantleHttpServerApi::isAuthEnabled) &&
               api_->isAuthEnabled();
    }
    const MantleHttpServerApi* raw() const { return api_; }
    const MantleHttpServerApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    ScopedHttpRoute registerRouteInternal(const std::string& method, const std::string& pathPattern,
                                          ScopedHttpRoute::Callback cb,
                                          bool requireAuth, bool runOnMainThread,
                                          MantleDestroyUserDataFn destroyUserData) const {
        auto owned = std::make_unique<ScopedHttpRoute::Callback>(
            [api = api_, userFn = std::move(cb)](const HttpRequestView& req, HttpResponseWriter& rawWriter) {
                HttpResponseWriter boundWriter(api, rawWriter.raw());
                userFn(req, boundWriter);
            });
        auto trampoline = [](const MantleHttpServerRequest* rawReq, MantleHttpServerResponse* rawRes, void* ud) {
            if (!rawReq || !rawRes || !ud) return;
            auto* fn = static_cast<ScopedHttpRoute::Callback*>(ud);
            if (!*fn) return;
            HttpRequestView req;
            req.method = rawReq->method ? rawReq->method : "";
            req.path = rawReq->path ? rawReq->path : "";
            req.queryString = rawReq->queryString ? rawReq->queryString : "";
            req.headersJson = rawReq->headersJson ? rawReq->headersJson : "{}";
            if (rawReq->body && rawReq->bodyLen > 0) {
                req.body.assign(rawReq->body, rawReq->body + rawReq->bodyLen);
            }
            req.remoteIp = rawReq->remoteIp ? rawReq->remoteIp : "";
            req.matchedRoute = rawReq->matchedRoute ? rawReq->matchedRoute : "";
            req.pathSuffix = rawReq->pathSuffix ? rawReq->pathSuffix : "";
            HttpResponseWriter placeholder(nullptr, rawRes);
            (*fn)(req, placeholder);
        };
        const uint64_t id = api_->registerRoute(
            method.c_str(), pathPattern.c_str(), requireAuth, runOnMainThread, trampoline, owned.get(),
            destroyUserData);
        if (id == 0) return ScopedHttpRoute();
        return ScopedHttpRoute(api_, id, std::move(owned));
    }

    const MantleHttpServerApi* api_ = nullptr;
};

} // namespace mantle::sdk
