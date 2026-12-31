#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class ScopedAttachment {
public:
    ScopedAttachment() = default;
    ScopedAttachment(const MantlePermissionApi* api, uint64_t id) : api_(api), id_(id) {}
    ~ScopedAttachment() { reset(); }

    ScopedAttachment(const ScopedAttachment&) = delete;
    ScopedAttachment& operator=(const ScopedAttachment&) = delete;

    ScopedAttachment(ScopedAttachment&& other) noexcept : api_(other.api_), id_(other.id_) {
        other.api_ = nullptr;
        other.id_ = 0;
    }

    ScopedAttachment& operator=(ScopedAttachment&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            id_ = other.id_;
            other.api_ = nullptr;
            other.id_ = 0;
        }
        return *this;
    }

    void reset() {
        if (api_ && api_->removeAttachment && id_ != 0) {
            api_->removeAttachment(id_);
        }
        api_ = nullptr;
        id_ = 0;
    }

    bool setPermission(const std::string& permission, bool value) const {
        return id_ != 0 && api_ && api_->setAttachmentPermission &&
               api_->setAttachmentPermission(id_, permission.c_str(), value);
    }

    bool unsetPermission(const std::string& permission) const {
        return id_ != 0 && api_ && api_->unsetAttachmentPermission &&
               api_->unsetAttachmentPermission(id_, permission.c_str());
    }

    uint64_t id() const { return id_; }
    uint64_t release() noexcept {
        uint64_t out = id_;
        api_ = nullptr;
        id_ = 0;
        return out;
    }
    explicit operator bool() const { return id_ != 0; }

private:
    const MantlePermissionApi* api_ = nullptr;
    uint64_t id_ = 0;
};

class PermissionManager {
public:
    explicit PermissionManager(const MantlePermissionApi* api = nullptr) : api_(api) {}

    bool registerPermission(const std::string& node, const std::string& description = "",
                            MantlePermDefault defaultVal = MANTLE_PERM_DEFAULT_OP) const {
        if (!api_ || !api_->registerPermission) return false;
        MantlePermissionDef def{};
        def.node = node.c_str();
        def.description = description.empty() ? nullptr : description.c_str();
        def.defaultVal = defaultVal;
        return api_->registerPermission(&def);
    }

    bool registerPermission(const MantlePermissionDef& def) const {
        return api_ && api_->registerPermission && api_->registerPermission(&def);
    }

    bool unregisterPermission(const std::string& node) const {
        return api_ && api_->unregisterPermission && api_->unregisterPermission(node.c_str());
    }

    bool hasPermission(const std::string& nameOrXuid, const std::string& permission) const {
        return api_ && api_->hasPermission && api_->hasPermission(nameOrXuid.c_str(), permission.c_str());
    }

    MantleTriState getPermissionValue(const std::string& nameOrXuid, const std::string& permission) const {
        if (!api_ || !api_->getPermissionValue) return MANTLE_TRISTATE_UNDEFINED;
        return api_->getPermissionValue(nameOrXuid.c_str(), permission.c_str());
    }

    bool isOp(const std::string& nameOrXuid) const {
        return api_ && api_->isOp && api_->isOp(nameOrXuid.c_str());
    }

    bool setOp(const std::string& nameOrXuid, bool op) const {
        return api_ && api_->setOp && api_->setOp(nameOrXuid.c_str(), op);
    }

    ScopedAttachment addAttachment(const std::string& nameOrXuid, const std::string& pluginName) const {
        uint64_t id = (api_ && api_->addAttachment) ? api_->addAttachment(nameOrXuid.c_str(), pluginName.c_str()) : 0;
        return ScopedAttachment(api_, id);
    }

    bool setAttachmentPermission(uint64_t attachmentId, const std::string& permission, bool value) const {
        return api_ && api_->setAttachmentPermission &&
               api_->setAttachmentPermission(attachmentId, permission.c_str(), value);
    }

    bool unsetAttachmentPermission(uint64_t attachmentId, const std::string& permission) const {
        return api_ && api_->unsetAttachmentPermission &&
               api_->unsetAttachmentPermission(attachmentId, permission.c_str());
    }

    bool removeAttachment(uint64_t attachmentId) const {
        return api_ && api_->removeAttachment && api_->removeAttachment(attachmentId);
    }

    bool registerProvider(const MantlePermissionProvider& provider) const {
        return api_ && api_->registerProvider && api_->registerProvider(&provider);
    }

    bool unregisterProvider(const std::string& providerName) const {
        return api_ && api_->unregisterProvider && api_->unregisterProvider(providerName.c_str());
    }

    bool hasAnyPermission(const std::string& nameOrXuid, const std::vector<std::string>& perms) const {
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, hasAnyPermission), &MantlePermissionApi::hasAnyPermission)) {
            return false;
        }
        auto ptrs = detail::toCStringPtrs(perms);
        return api_->hasAnyPermission(nameOrXuid.c_str(), ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    bool hasAllPermissions(const std::string& nameOrXuid, const std::vector<std::string>& perms) const {
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, hasAllPermissions), &MantlePermissionApi::hasAllPermissions)) {
            return false;
        }
        auto ptrs = detail::toCStringPtrs(perms);
        return api_->hasAllPermissions(nameOrXuid.c_str(), ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    std::vector<std::string> getEffectivePermissions(const std::string& nameOrXuid) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, getEffectivePermissions), &MantlePermissionApi::getEffectivePermissions)) return out;
        api_->getEffectivePermissions(nameOrXuid.c_str(), collectStringVisitor, &out);
        return out;
    }

    bool recalculatePermissions(const std::string& nameOrXuid) const {
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, recalculatePermissions), &MantlePermissionApi::recalculatePermissions)) return false;
        return api_->recalculatePermissions(nameOrXuid.c_str());
    }

    std::vector<std::string> getRegisteredPermissions() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, getRegisteredPermissions), &MantlePermissionApi::getRegisteredPermissions)) return out;
        api_->getRegisteredPermissions(collectStringVisitor, &out);
        return out;
    }

    size_t clearPluginAttachments(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, clearPluginAttachments), &MantlePermissionApi::clearPluginAttachments)) return 0;
        return api_->clearPluginAttachments(pluginName.c_str());
    }

    size_t getActiveAttachmentCount() const {
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, getActiveAttachmentCount), &MantlePermissionApi::getActiveAttachmentCount)) return 0;
        return api_->getActiveAttachmentCount();
    }

    
    bool getPermissionDef(const std::string& node, MantlePermissionDef* outDef) const {
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, getPermissionDef), &MantlePermissionApi::getPermissionDef)) return false;
        return api_->getPermissionDef(node.c_str(), outDef);
    }

    size_t registerPermissionsBatch(const MantlePermissionDef* defs, size_t count) const {
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, registerPermissionsBatch), &MantlePermissionApi::registerPermissionsBatch)) return 0;
        return api_->registerPermissionsBatch(defs, count);
    }

    std::vector<std::string> getPlayerGroupsOrProviders(const std::string& nameOrXuid) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, getPlayerGroupsOrProviders), &MantlePermissionApi::getPlayerGroupsOrProviders)) return out;
        api_->getPlayerGroupsOrProviders(nameOrXuid.c_str(), [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    bool hasWildcardPermission(const std::string& nameOrXuid, const std::string& node) const {
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, hasWildcardPermission), &MantlePermissionApi::hasWildcardPermission)) return false;
        return api_->hasWildcardPermission(nameOrXuid.c_str(), node.c_str());
    }

    bool hasPermissionInContext(const std::string& nameOrXuid, const std::string& permission,
                                const std::string& dimension = "", int32_t gamemode = -1,
                                const std::string& contextJson = "") const {
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, hasPermissionInContext), &MantlePermissionApi::hasPermissionInContext)) {
            return hasPermission(nameOrXuid, permission);
        }
        MantlePermissionContext ctx{};
        ctx.structSize = sizeof(MantlePermissionContext);
        ctx.dimension = dimension.empty() ? nullptr : dimension.c_str();
        ctx.gamemode = gamemode;
        ctx.contextJson = contextJson.empty() ? nullptr : contextJson.c_str();
        return api_->hasPermissionInContext(nameOrXuid.c_str(), permission.c_str(), &ctx);
    }

    bool registerContextualProvider(const MantleContextualPermissionProvider& provider) const {
        if (!detail::hasFn(api_, offsetof(MantlePermissionApi, registerContextualProvider), &MantlePermissionApi::registerContextualProvider)) return false;
        MantleContextualPermissionProvider copy = provider;
        if (copy.structSize == 0) copy.structSize = sizeof(MantleContextualPermissionProvider);
        return api_->registerContextualProvider(&copy);
    }

    const MantlePermissionApi* raw() const { return api_; }

private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantlePermissionApi* api_ = nullptr;
};

} // namespace mantle::sdk
