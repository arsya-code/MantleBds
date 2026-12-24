#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class HttpClient {
public:
    explicit HttpClient(const MantleHttpApi* api = nullptr) : api_(api) {}

    uint64_t requestAsync(const std::string& method, const std::string& url,
                          std::function<void(const HttpResponse&)> cb,
                          const std::string& headersJson = "",
                          const std::string& body = "",
                          int32_t timeoutMs = 10000) const {
        if (!api_ || !api_->requestAsync) return 0;
        if (!cb) {
            return api_->requestAsync(method.c_str(), url.c_str(),
                                      headersJson.empty() ? nullptr : headersJson.c_str(),
                                      body.empty() ? nullptr : body.c_str(),
                                      timeoutMs, nullptr, nullptr, nullptr);
        }
        auto* heapFn = new detail::HttpCallbackFn(std::move(cb));
        uint64_t id = api_->requestAsync(method.c_str(), url.c_str(),
                                         headersJson.empty() ? nullptr : headersJson.c_str(),
                                         body.empty() ? nullptr : body.c_str(),
                                         timeoutMs, &detail::httpResponseTrampoline, heapFn,
                                         &detail::destroyHeapCallback<detail::HttpCallbackFn>);
        if (id == 0) delete heapFn;
        return id;
    }

    uint64_t getAsync(const std::string& url, std::function<void(const HttpResponse&)> cb,
                      const std::string& headersJson = "", int32_t timeoutMs = 10000) const {
        return requestAsync("GET", url, std::move(cb), headersJson, "", timeoutMs);
    }

    uint64_t postAsync(const std::string& url, const std::string& body,
                       std::function<void(const HttpResponse&)> cb,
                       const std::string& headersJson = "", int32_t timeoutMs = 10000) const {
        return requestAsync("POST", url, std::move(cb), headersJson, body, timeoutMs);
    }

    uint64_t putAsync(const std::string& url, const std::string& body,
                      std::function<void(const HttpResponse&)> cb,
                      const std::string& headersJson = "", int32_t timeoutMs = 10000) const {
        return requestAsync("PUT", url, std::move(cb), headersJson, body, timeoutMs);
    }

    uint64_t deleteAsync(const std::string& url, std::function<void(const HttpResponse&)> cb,
                         const std::string& headersJson = "", int32_t timeoutMs = 10000) const {
        return requestAsync("DELETE", url, std::move(cb), headersJson, "", timeoutMs);
    }

    size_t pendingRequestCount() const {
        return (api_ && api_->getPendingRequestCount) ? api_->getPendingRequestCount() : 0;
    }

    bool cancelRequest(uint64_t requestId) const {
        return api_ && api_->cancelRequest && api_->cancelRequest(requestId);
    }

    bool isTlsAvailable() const {
        if (!detail::hasFn(api_, offsetof(MantleHttpApi, isTlsAvailable), &MantleHttpApi::isTlsAvailable)) return false;
        return api_->isTlsAvailable();
    }
    size_t cancelPluginRequests(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleHttpApi, cancelPluginRequests), &MantleHttpApi::cancelPluginRequests)) return 0;
        return api_->cancelPluginRequests(pluginName.c_str());
    }
    const MantleHttpApi* raw() const { return api_; }
    const MantleHttpApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleHttpApi* api_ = nullptr;
};

} // namespace mantle::sdk
