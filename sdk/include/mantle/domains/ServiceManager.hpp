#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class ServiceManager {
public:
    explicit ServiceManager(const MantleServiceApi* api = nullptr) : api_(api) {}

    template <typename T>
    bool registerService(const std::string& name, uint32_t version, const T* apiTable,
                         MantleServicePriority priority = MANTLE_SERVICE_NORMAL,
                         uint32_t minCompatibleVersion = 0,
                         const std::string& description = {},
                         const std::string& ownerPlugin = {}) const {
        if (!api_ || !apiTable || !api_->registerService) return false;
        MantleServiceDescriptor desc{};
        desc.structSize = sizeof(MantleServiceDescriptor);
        desc.serviceName = name.c_str();
        desc.ownerPlugin = ownerPlugin.empty() ? nullptr : ownerPlugin.c_str();
        desc.description = description.empty() ? nullptr : description.c_str();
        desc.serviceVersion = version;
        desc.minCompatibleVersion = minCompatibleVersion;
        desc.apiStructSize = static_cast<uint32_t>(sizeof(T));
        desc.apiTable = apiTable;
        desc.priority = priority;
        return api_->registerService(&desc);
    }

    bool unregisterService(const std::string& name, const void* apiTable) const {
        return api_ && api_->unregisterService && api_->unregisterService(name.c_str(), apiTable);
    }

    template <typename T>
    const T* getService(const std::string& name, uint32_t* outVersion = nullptr) const {
        if (!api_ || !api_->getService) return nullptr;
        return static_cast<const T*>(api_->getService(name.c_str(), outVersion));
    }

    template <typename T>
    const T* getServiceChecked(const std::string& name, uint32_t minVersion = 1,
                               MantleServiceInfo* outInfo = nullptr) const {
        if (!api_) return nullptr;
        if (detail::hasFn(api_, offsetof(MantleServiceApi, getServiceChecked), &MantleServiceApi::getServiceChecked)) {
            return static_cast<const T*>(api_->getServiceChecked(
                name.c_str(), minVersion, static_cast<uint32_t>(sizeof(T)), outInfo));
        }
        uint32_t ver = 0;
        const T* ptr = getService<T>(name, &ver);
        return (ptr && ver >= minVersion) ? ptr : nullptr;
    }

    bool hasService(const std::string& name, uint32_t minVersion = 0) const {
        if (!api_) return false;
        if (detail::hasFn(api_, offsetof(MantleServiceApi, hasService), &MantleServiceApi::hasService)) {
            return api_->hasService(name.c_str(), minVersion);
        }
        uint32_t ver = 0;
        return api_->getService && api_->getService(name.c_str(), &ver) != nullptr && ver >= minVersion;
    }

    std::vector<MantleServiceInfo> getServiceProviders(const std::string& name, size_t maxCount = 32) const {
        std::vector<MantleServiceInfo> out;
        if (!detail::hasFn(api_, offsetof(MantleServiceApi, getServiceProviders), &MantleServiceApi::getServiceProviders) ||
            maxCount == 0) {
            return out;
        }
        out.resize(maxCount);
        const size_t n = api_->getServiceProviders(name.c_str(), out.data(), maxCount);
        out.resize(n < maxCount ? n : maxCount);
        return out;
    }

    std::vector<MantleServiceInfo> listServices(size_t maxCount = 128) const {
        std::vector<MantleServiceInfo> out;
        if (!detail::hasFn(api_, offsetof(MantleServiceApi, listServices), &MantleServiceApi::listServices) ||
            maxCount == 0) {
            return out;
        }
        out.resize(maxCount);
        const size_t n = api_->listServices(out.data(), maxCount);
        out.resize(n < maxCount ? n : maxCount);
        return out;
    }

    uint64_t onServiceEvent(const std::string& serviceNameFilter, MantleServiceEventCallback cb,
                            void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleServiceApi, onServiceEvent), &MantleServiceApi::onServiceEvent)) {
            return 0;
        }
        return api_->onServiceEvent(serviceNameFilter.empty() ? nullptr : serviceNameFilter.c_str(), cb, userData);
    }

    bool unregisterServiceEvent(uint64_t listenerId) const {
        if (!detail::hasFn(api_, offsetof(MantleServiceApi, unregisterServiceEvent), &MantleServiceApi::unregisterServiceEvent)) {
            return false;
        }
        return api_->unregisterServiceEvent(listenerId);
    }

    template <typename T>
    const T* acquireService(const std::string& serviceName, uint32_t minVersion,
                            uint64_t* outLeaseId, MantleServiceInfo* outInfo = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleServiceApi, acquireService), &MantleServiceApi::acquireService)) {
            if (outLeaseId) *outLeaseId = 0;
            return nullptr;
        }
        return static_cast<const T*>(
            api_->acquireService(serviceName.c_str(), minVersion, sizeof(T), outLeaseId, outInfo));
    }
    bool releaseService(uint64_t leaseId) const {
        if (leaseId == 0 ||
            !detail::hasFn(api_, offsetof(MantleServiceApi, releaseService), &MantleServiceApi::releaseService)) return false;
        return api_->releaseService(leaseId);
    }
    size_t unregisterPluginServices(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleServiceApi, unregisterPluginServices), &MantleServiceApi::unregisterPluginServices)) return 0;
        return api_->unregisterPluginServices(pluginName.c_str());
    }
    size_t getServiceLeaseCount(const std::string& serviceName = "") const {
        if (!detail::hasFn(api_, offsetof(MantleServiceApi, getServiceLeaseCount), &MantleServiceApi::getServiceLeaseCount)) return 0;
        return api_->getServiceLeaseCount(serviceName.empty() ? nullptr : serviceName.c_str());
    }
    const MantleServiceApi* raw() const { return api_; }

private:
    const MantleServiceApi* api_ = nullptr;
};

// RAII Guard untuk Plugin Penyedia API (otomatis unregister saat di-reset / dihancurkan)
template <typename T>
class ScopedService {
public:
    ScopedService() = default;
    ~ScopedService() { reset(); }

    ScopedService(const ScopedService&) = delete;
    ScopedService& operator=(const ScopedService&) = delete;

    ScopedService(ScopedService&& other) noexcept
        : mgr_(other.mgr_), name_(std::move(other.name_)), table_(other.table_) {
        other.mgr_ = ServiceManager();
        other.table_ = nullptr;
    }

    ScopedService& operator=(ScopedService&& other) noexcept {
        if (this != &other) {
            reset();
            mgr_ = other.mgr_;
            name_ = std::move(other.name_);
            table_ = other.table_;
            other.mgr_ = ServiceManager();
            other.table_ = nullptr;
        }
        return *this;
    }

    bool publish(ServiceManager mgr, const std::string& name, uint32_t version, const T* apiTable,
                 MantleServicePriority priority = MANTLE_SERVICE_NORMAL,
                 uint32_t minCompatibleVersion = 0,
                 const std::string& description = {},
                 const std::string& ownerPlugin = {}) {
        reset();
        if (!apiTable) return false;
        if (!mgr.registerService<T>(name, version, apiTable, priority, minCompatibleVersion, description, ownerPlugin)) {
            return false;
        }
        mgr_ = mgr;
        name_ = name;
        table_ = apiTable;
        return true;
    }

    void reset() {
        if (table_ && !name_.empty()) {
            mgr_.unregisterService(name_, table_);
        }
        table_ = nullptr;
        name_.clear();
        mgr_ = ServiceManager();
    }

    bool active() const { return table_ != nullptr; }

private:
    ServiceManager mgr_;
    std::string name_;
    const T* table_ = nullptr;
};

// RAII Lease Guard untuk pemanggilan service lintas plugin
template <typename T>
class ServiceLease {
public:
    ServiceLease() = default;
    ServiceLease(ServiceManager mgr, const T* ptr, uint64_t leaseId)
        : mgr_(mgr), ptr_(ptr), leaseId_(leaseId) {}
    ~ServiceLease() { reset(); }

    ServiceLease(const ServiceLease&) = delete;
    ServiceLease& operator=(const ServiceLease&) = delete;
    ServiceLease(ServiceLease&& other) noexcept
        : mgr_(other.mgr_), ptr_(other.ptr_), leaseId_(other.leaseId_) {
        other.ptr_ = nullptr;
        other.leaseId_ = 0;
    }
    ServiceLease& operator=(ServiceLease&& other) noexcept {
        if (this != &other) {
            reset();
            mgr_ = other.mgr_;
            ptr_ = other.ptr_;
            leaseId_ = other.leaseId_;
            other.ptr_ = nullptr;
            other.leaseId_ = 0;
        }
        return *this;
    }

    void reset() {
        if (leaseId_ != 0) {
            mgr_.releaseService(leaseId_);
            leaseId_ = 0;
        }
        ptr_ = nullptr;
    }

    const T* get() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }
    const T* operator->() const { return ptr_; }

private:
    ServiceManager mgr_;
    const T* ptr_ = nullptr;
    uint64_t leaseId_ = 0;
};

// RAII Smart Client untuk Plugin Konsumen API (auto-refresh & anti dangling pointer via ServiceEvent)
template <typename T>
class ServiceClient {
public:
    ServiceClient() = default;
    ~ServiceClient() { reset(); }

    ServiceClient(const ServiceClient&) = delete;
    ServiceClient& operator=(const ServiceClient&) = delete;
    ServiceClient(ServiceClient&&) = delete;
    ServiceClient& operator=(ServiceClient&&) = delete;

    bool bind(ServiceManager mgr, const std::string& serviceName, uint32_t minVersion = 1) {
        reset();
        mgr_ = mgr;
        serviceName_ = serviceName;
        minVersion_ = minVersion;
        refresh();
        listenerId_ = mgr_.onServiceEvent(serviceName_, &ServiceClient::onEventTrampoline, this);
        return valid();
    }

    void refresh() {
        std::lock_guard<std::mutex> lock(mu_);
        cached_ = mgr_.getServiceChecked<T>(serviceName_, minVersion_, nullptr);
    }

    // Acquire refcounted lease guard sebelum memanggil method service
    ServiceLease<T> acquire(MantleServiceInfo* outInfo = nullptr) const {
        std::string nameCopy;
        uint32_t minVer = 1;
        ServiceManager mgrCopy;
        {
            std::lock_guard<std::mutex> lock(mu_);
            nameCopy = serviceName_;
            minVer = minVersion_;
            mgrCopy = mgr_;
        }
        if (nameCopy.empty() || !mgrCopy.raw()) return ServiceLease<T>{};
        uint64_t leaseId = 0;
        const T* ptr = mgrCopy.acquireService<T>(nameCopy, minVer, &leaseId, outInfo);
        if (ptr) return ServiceLease<T>(mgrCopy, ptr, leaseId);
        // Fallback jika backend lama belum memiliki acquireService
        if (!detail::hasFn(mgrCopy.raw(), offsetof(MantleServiceApi, acquireService), &MantleServiceApi::acquireService)) {
            return ServiceLease<T>(mgrCopy, mgrCopy.getServiceChecked<T>(nameCopy, minVer, outInfo), 0);
        }
        return ServiceLease<T>{};
    }

    void reset() {
        if (listenerId_ != 0) {
            mgr_.unregisterServiceEvent(listenerId_);
            listenerId_ = 0;
        }
        std::lock_guard<std::mutex> lock(mu_);
        cached_ = nullptr;
        serviceName_.clear();
        minVersion_ = 1;
        mgr_ = ServiceManager();
    }

    bool valid() const {
        std::lock_guard<std::mutex> lock(mu_);
        return cached_ != nullptr;
    }
    explicit operator bool() const { return valid(); }

private:
    static void onEventTrampoline(const MantleServiceEvent* /*ev*/, void* userData) {
        auto* self = static_cast<ServiceClient<T>*>(userData);
        if (self) self->refresh();
    }

    mutable std::mutex mu_;
    ServiceManager mgr_;
    std::string serviceName_;
    uint32_t minVersion_ = 1;
    uint64_t listenerId_ = 0;
    const T* cached_ = nullptr;
};

} // namespace mantle::sdk
