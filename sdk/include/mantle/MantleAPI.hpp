#pragma once

#include "MantleAPI.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace mantle::sdk {

class ScopedListener {
public:
    ScopedListener() = default;
    ScopedListener(const MantleEventApi* api, uint64_t id, std::shared_ptr<void> ownedCb = nullptr)
        : api_(api), id_(id), ownedCb_(std::move(ownedCb)) {}
    ~ScopedListener() { reset(); }

    ScopedListener(const ScopedListener&) = delete;
    ScopedListener& operator=(const ScopedListener&) = delete;

    ScopedListener(ScopedListener&& other) noexcept
        : api_(other.api_), id_(other.id_), ownedCb_(std::move(other.ownedCb_)) {
        other.api_ = nullptr;
        other.id_ = 0;
    }

    ScopedListener& operator=(ScopedListener&& other) noexcept {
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
        api_ = nullptr;
        id_ = 0;
        ownedCb_.reset();
    }

    uint64_t id() const { return id_; }
    explicit operator bool() const { return id_ != 0; }

private:
    const MantleEventApi* api_ = nullptr;
    uint64_t id_ = 0;
    std::shared_ptr<void> ownedCb_;
};

class ScopedTask {
public:
    ScopedTask() = default;
    ScopedTask(const MantleSchedulerApi* api, uint64_t id) : api_(api), id_(id) {}
    ~ScopedTask() { reset(); }

    ScopedTask(const ScopedTask&) = delete;
    ScopedTask& operator=(const ScopedTask&) = delete;

    ScopedTask(ScopedTask&& other) noexcept : api_(other.api_), id_(other.id_) {
        other.api_ = nullptr;
        other.id_ = 0;
    }

    ScopedTask& operator=(ScopedTask&& other) noexcept {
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
        if (api_ && api_->cancelTask && id_ != 0) {
            api_->cancelTask(id_);
        }
        api_ = nullptr;
        id_ = 0;
    }

    uint64_t id() const { return id_; }
    explicit operator bool() const { return id_ != 0; }

private:
    const MantleSchedulerApi* api_ = nullptr;
    uint64_t id_ = 0;
};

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

    uint64_t id() const { return id_; }
    explicit operator bool() const { return id_ != 0; }

private:
    const MantlePermissionApi* api_ = nullptr;
    uint64_t id_ = 0;
};

class ItemStackBuilder {
public:
    explicit ItemStackBuilder(std::string itemId, int32_t count = 1)
        : itemId_(std::move(itemId)), count_(count) {}

    ItemStackBuilder& data(int32_t v) { data_ = v; return *this; }
    ItemStackBuilder& name(std::string v) { nameTag_ = std::move(v); hasName_ = true; return *this; }
    ItemStackBuilder& addLore(std::string line) { lore_.push_back(std::move(line)); return *this; }
    ItemStackBuilder& addEnchant(std::string id, int32_t level) {
        enchantIds_.push_back(std::move(id));
        enchantLevels_.push_back(level);
        return *this;
    }
    ItemStackBuilder& durabilityDamage(int32_t v) { durabilityDamage_ = v; return *this; }
    ItemStackBuilder& keepOnDeath(bool v = true) { keepOnDeath_ = v; return *this; }
    ItemStackBuilder& lockMode(std::string v) { lockMode_ = std::move(v); hasLock_ = true; return *this; }
    ItemStackBuilder& customTagJson(std::string v) { customTagJson_ = std::move(v); hasCustomTag_ = true; return *this; }
    ItemStackBuilder& nbtBase64(std::string v) { nbtBase64_ = std::move(v); hasNbt_ = true; return *this; }

    MantleItemStack build() const {
        lorePtrs_.clear();
        lorePtrs_.reserve(lore_.size());
        for (const auto& l : lore_) lorePtrs_.push_back(l.c_str());

        enchants_.clear();
        enchants_.reserve(enchantIds_.size());
        for (size_t i = 0; i < enchantIds_.size(); ++i) {
            enchants_.push_back({enchantIds_[i].c_str(), enchantLevels_[i]});
        }

        MantleItemStack st{};
        st.itemId = itemId_.c_str();
        st.count = count_;
        st.data = data_;
        st.nameTag = hasName_ ? nameTag_.c_str() : nullptr;
        st.loreLines = lorePtrs_.empty() ? nullptr : lorePtrs_.data();
        st.loreCount = lorePtrs_.size();
        st.enchants = enchants_.empty() ? nullptr : enchants_.data();
        st.enchantCount = enchants_.size();
        st.durabilityDamage = durabilityDamage_;
        st.keepOnDeath = keepOnDeath_;
        st.lockMode = hasLock_ ? lockMode_.c_str() : nullptr;
        st.customTagJson = hasCustomTag_ ? customTagJson_.c_str() : nullptr;
        st.nbtBase64 = hasNbt_ ? nbtBase64_.c_str() : nullptr;
        return st;
    }

private:
    std::string itemId_;
    int32_t count_ = 1;
    int32_t data_ = 0;
    std::string nameTag_;
    bool hasName_ = false;
    std::vector<std::string> lore_;
    std::vector<std::string> enchantIds_;
    std::vector<int32_t> enchantLevels_;
    int32_t durabilityDamage_ = 0;
    bool keepOnDeath_ = false;
    std::string lockMode_;
    bool hasLock_ = false;
    std::string customTagJson_;
    bool hasCustomTag_ = false;
    std::string nbtBase64_;
    bool hasNbt_ = false;

    mutable std::vector<const char*> lorePtrs_;
    mutable std::vector<MantleItemEnchantment> enchants_;
};

class Logger {
public:
    explicit Logger(const MantleLoggerApi* api = nullptr) : api_(api) {}
    void info(const std::string& plugin, const std::string& msg) const {
        if (api_ && api_->info) api_->info(plugin.c_str(), msg.c_str());
    }
    void warn(const std::string& plugin, const std::string& msg) const {
        if (api_ && api_->warn) api_->warn(plugin.c_str(), msg.c_str());
    }
    void error(const std::string& plugin, const std::string& msg) const {
        if (api_ && api_->error) api_->error(plugin.c_str(), msg.c_str());
    }
    void debug(const std::string& plugin, const std::string& msg) const {
        if (api_ && api_->debug) api_->debug(plugin.c_str(), msg.c_str());
    }
    const MantleLoggerApi* raw() const { return api_; }

private:
    const MantleLoggerApi* api_ = nullptr;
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

    uint64_t addAttachment(const std::string& nameOrXuid, const std::string& pluginName) const {
        if (!api_ || !api_->addAttachment) return 0;
        return api_->addAttachment(nameOrXuid.c_str(), pluginName.c_str());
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

    bool hasAnyPermission(const std::string& nameOrXuid, const std::vector<const char*>& perms) const {
        if (!api_ || api_->structSize < offsetof(MantlePermissionApi, hasAnyPermission) + sizeof(api_->hasAnyPermission) ||
            !api_->hasAnyPermission) return false;
        return api_->hasAnyPermission(nameOrXuid.c_str(), perms.empty() ? nullptr : perms.data(), perms.size());
    }

    bool hasAllPermissions(const std::string& nameOrXuid, const std::vector<const char*>& perms) const {
        if (!api_ || api_->structSize < offsetof(MantlePermissionApi, hasAllPermissions) + sizeof(api_->hasAllPermissions) ||
            !api_->hasAllPermissions) return false;
        return api_->hasAllPermissions(nameOrXuid.c_str(), perms.empty() ? nullptr : perms.data(), perms.size());
    }

    std::vector<std::string> getEffectivePermissions(const std::string& nameOrXuid) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePermissionApi, getEffectivePermissions) + sizeof(api_->getEffectivePermissions) ||
            !api_->getEffectivePermissions) return out;
        api_->getEffectivePermissions(nameOrXuid.c_str(), collectStringVisitor, &out);
        return out;
    }

    bool recalculatePermissions(const std::string& nameOrXuid) const {
        if (!api_ || api_->structSize < offsetof(MantlePermissionApi, recalculatePermissions) + sizeof(api_->recalculatePermissions) ||
            !api_->recalculatePermissions) return false;
        return api_->recalculatePermissions(nameOrXuid.c_str());
    }

    std::vector<std::string> getRegisteredPermissions() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePermissionApi, getRegisteredPermissions) + sizeof(api_->getRegisteredPermissions) ||
            !api_->getRegisteredPermissions) return out;
        api_->getRegisteredPermissions(collectStringVisitor, &out);
        return out;
    }

    size_t clearPluginAttachments(const std::string& pluginName) const {
        if (!api_ || api_->structSize < offsetof(MantlePermissionApi, clearPluginAttachments) + sizeof(api_->clearPluginAttachments) ||
            !api_->clearPluginAttachments) return 0;
        return api_->clearPluginAttachments(pluginName.c_str());
    }

    size_t getActiveAttachmentCount() const {
        if (!api_ || api_->structSize < offsetof(MantlePermissionApi, getActiveAttachmentCount) + sizeof(api_->getActiveAttachmentCount) ||
            !api_->getActiveAttachmentCount) return 0;
        return api_->getActiveAttachmentCount();
    }

    #include "detail/PermissionManagerExt.hpp"

    const MantlePermissionApi* raw() const { return api_; }

private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantlePermissionApi* api_ = nullptr;
};

class CommandManager {
public:
    explicit CommandManager(const MantleCommandApi* api = nullptr) : api_(api) {}

    bool isNativeBridgeAvailable() const {
        return api_ && api_->isNativeBridgeAvailable && api_->isNativeBridgeAvailable();
    }

    bool registerNative(const std::string& name, const std::string& description,
                        MantleCmdPermLevel permLevel = MANTLE_CMD_PERM_ANY,
                        const std::string& alias = "") const {
        if (!api_ || !api_->registerNative) return false;
        return api_->registerNative(name.c_str(), description.c_str(), permLevel,
                                    alias.empty() ? nullptr : alias.c_str());
    }

    bool setNativePermission(const std::string& cmdName, const std::string& permission,
                             const std::string& denyMessage = "") const {
        if (!api_ || !api_->setNativePermission) return false;
        return api_->setNativePermission(cmdName.c_str(), permission.c_str(),
                                         denyMessage.empty() ? nullptr : denyMessage.c_str());
    }

    bool dispatch(const std::string& command, bool silent = true) const {
        return api_ && api_->dispatchCommand && api_->dispatchCommand(command.c_str(), silent);
    }

    bool unregisterNative(const std::string& cmdName) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, unregisterNative) + sizeof(api_->unregisterNative) ||
            !api_->unregisterNative) return false;
        return api_->unregisterNative(cmdName.c_str());
    }

    bool unregisterChatCommand(const std::string& cmdName) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, unregisterChatCommand) + sizeof(api_->unregisterChatCommand) ||
            !api_->unregisterChatCommand) return false;
        return api_->unregisterChatCommand(cmdName.c_str());
    }

    bool syncCommandsToPlayer(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, syncCommandsToPlayer) + sizeof(api_->syncCommandsToPlayer) ||
            !api_->syncCommandsToPlayer) return false;
        return api_->syncCommandsToPlayer(playerName.empty() ? nullptr : playerName.c_str());
    }

    std::string executeWithOutput(const std::string& command, size_t maxBuf = 4096) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, executeCommandWithOutput) + sizeof(api_->executeCommandWithOutput) ||
            !api_->executeCommandWithOutput || maxBuf == 0) return {};
        std::string out(maxBuf, '\0');
        const size_t n = api_->executeCommandWithOutput(command.c_str(), out.data(), out.size());
        out.resize(n < out.size() ? n : out.size());
        return out;
    }

    bool dispatchAsPlayer(const std::string& playerName, const std::string& command) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, dispatchCommandAsPlayer) + sizeof(api_->dispatchCommandAsPlayer) ||
            !api_->dispatchCommandAsPlayer) return false;
        return api_->dispatchCommandAsPlayer(playerName.c_str(), command.c_str());
    }

    std::vector<std::string> getRegisteredCommands() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, getRegisteredCommands) + sizeof(api_->getRegisteredCommands) ||
            !api_->getRegisteredCommands) return out;
        api_->getRegisteredCommands(collectStringVisitor, &out);
        return out;
    }

    std::string getCommandInfo(const std::string& cmdName) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, getCommandInfo) + sizeof(api_->getCommandInfo) ||
            !api_->getCommandInfo) return {};
        char buf[512] = {};
        const size_t n = api_->getCommandInfo(cmdName.c_str(), buf, sizeof(buf));
        return std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1);
    }

    bool setCommandCooldown(const std::string& cmdName, int32_t cooldownSec, const std::string& bypassPerm = "") const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, setCommandCooldown) + sizeof(api_->setCommandCooldown) ||
            !api_->setCommandCooldown) return false;
        return api_->setCommandCooldown(cmdName.c_str(), cooldownSec, bypassPerm.empty() ? nullptr : bypassPerm.c_str());
    }

    bool setCommandAliases(const std::string& cmdName, const std::vector<const char*>& aliases) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, setCommandAliases) + sizeof(api_->setCommandAliases) ||
            !api_->setCommandAliases) return false;
        return api_->setCommandAliases(cmdName.c_str(), aliases.empty() ? nullptr : aliases.data(), aliases.size());
    }

    bool setCommandDescription(const std::string& cmdName, const std::string& description) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, setCommandDescription) + sizeof(api_->setCommandDescription) ||
            !api_->setCommandDescription) return false;
        return api_->setCommandDescription(cmdName.c_str(), description.c_str());
    }

    size_t unregisterPluginCommands(const std::string& pluginName) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, unregisterPluginCommands) + sizeof(api_->unregisterPluginCommands) ||
            !api_->unregisterPluginCommands) return 0;
        return api_->unregisterPluginCommands(pluginName.c_str());
    }

    bool registerDynamicTabComplete(const std::string& cmdName, MantleDynamicTabCompleteCallback cb, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleCommandApi, registerDynamicTabComplete) + sizeof(api_->registerDynamicTabComplete) ||
            !api_->registerDynamicTabComplete) return false;
        return api_->registerDynamicTabComplete(cmdName.c_str(), cb, userData);
    }

    #include "detail/CommandManagerExt.hpp"

    const MantleCommandApi* raw() const { return api_; }

private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantleCommandApi* api_ = nullptr;
};

class EventManager {
public:
    explicit EventManager(const MantleEventApi* api = nullptr) : api_(api) {}

    bool unregister(uint64_t listenerId) const {
        return api_ && api_->unregister && api_->unregister(listenerId);
    }

    ScopedListener onTick(MantleTickCallback cb, void* userData = nullptr) const {
        uint64_t id = (api_ && api_->onTick) ? api_->onTick(cb, userData) : 0;
        return ScopedListener(api_, id);
    }

    ScopedListener onPlayerJoin(MantlePlayerJoinCallback cb,
                                MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                void* userData = nullptr) const {
        uint64_t id = (api_ && api_->onPlayerJoin) ? api_->onPlayerJoin(cb, prio, userData) : 0;
        return ScopedListener(api_, id);
    }

    ScopedListener onPlayerJoin(std::function<void(const MantlePlayerJoinEvent*)> fn,
                                MantleEventPriority prio = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || !api_->onPlayerJoin) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantlePlayerJoinEvent*)>>(std::move(fn));
        auto trampoline = [](const MantlePlayerJoinEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantlePlayerJoinEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerJoin(trampoline, prio, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerChat(MantleChatCallback cb,
                                MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                bool ignoreCancelled = false,
                                void* userData = nullptr) const {
        uint64_t id = (api_ && api_->onPlayerChat)
            ? api_->onPlayerChat(cb, prio, ignoreCancelled, userData) : 0;
        return ScopedListener(api_, id);
    }

    ScopedListener onPlayerChat(std::function<void(MantleChatEvent*)> fn,
                                MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                bool ignoreCancelled = false) const {
        if (!api_ || !api_->onPlayerChat) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleChatEvent*)>>(std::move(fn));
        auto trampoline = [](MantleChatEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleChatEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerChat(trampoline, prio, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    uint32_t registerCustomEvent(const std::string& eventName) const {
        return (api_ && api_->registerCustomEvent) ? api_->registerCustomEvent(eventName.c_str()) : 0;
    }

    ScopedListener onCustomEvent(const std::string& eventName, MantleCustomEventCallback cb,
                                 MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                 bool ignoreCancelled = false, void* userData = nullptr) const {
        uint64_t id = (api_ && api_->onCustomEvent)
            ? api_->onCustomEvent(eventName.c_str(), cb, prio, ignoreCancelled, userData) : 0;
        return ScopedListener(api_, id);
    }

    template <typename PayloadT>
    bool fireCustomEvent(const std::string& eventName, PayloadT& payload, bool* outCancelled = nullptr) const {
        if (!api_ || !api_->fireCustomEvent) return false;
        MantleCustomEvent ev{};
        ev.eventName = eventName.c_str();
        ev.payload = &payload;
        ev.payloadSize = sizeof(PayloadT);
        ev.cancelled = false;
        const bool ok = api_->fireCustomEvent(eventName.c_str(), &ev);
        if (outCancelled) *outCancelled = ev.cancelled;
        return ok;
    }

    template <typename PayloadT>
    static PayloadT* extractCustomPayload(MantleCustomEvent* ev) {
        if (!ev || !ev->payload || ev->payloadSize < sizeof(PayloadT)) return nullptr;
        return static_cast<PayloadT*>(ev->payload);
    }

    template <typename PayloadT>
    static const PayloadT* extractCustomPayload(const MantleCustomEvent* ev) {
        if (!ev || !ev->payload || ev->payloadSize < sizeof(PayloadT)) return nullptr;
        return static_cast<const PayloadT*>(ev->payload);
    }

    ScopedListener onPlayerKick(MantlePlayerKickCallback cb,
                                MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerKick) + sizeof(api_->onPlayerKick) ||
            !api_->onPlayerKick) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerKick(cb, prio, ignoreCancelled, userData));
    }

    ScopedListener onServerTickEnd(MantleTickCallback cb, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onServerTickEnd) + sizeof(api_->onServerTickEnd) ||
            !api_->onServerTickEnd) return ScopedListener();
        return ScopedListener(api_, api_->onServerTickEnd(cb, userData));
    }

    ScopedListener onPlayerChunkChange(MantlePlayerChunkChangeCallback cb,
                                       MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                       void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerChunkChange) + sizeof(api_->onPlayerChunkChange) ||
            !api_->onPlayerChunkChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerChunkChange(cb, prio, userData));
    }

    ScopedListener onInventoryClick(MantleInventoryClickCallback cb,
                                    MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                    bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onInventoryClick) + sizeof(api_->onInventoryClick) ||
            !api_->onInventoryClick) return ScopedListener();
        return ScopedListener(api_, api_->onInventoryClick(cb, prio, ignoreCancelled, userData));
    }

    ScopedListener onInventoryDrag(MantleInventoryClickCallback cb,
                                   MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                   bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onInventoryDrag) + sizeof(api_->onInventoryDrag) ||
            !api_->onInventoryDrag) return ScopedListener();
        return ScopedListener(api_, api_->onInventoryDrag(cb, prio, ignoreCancelled, userData));
    }

    ScopedListener onInventoryCreative(MantleInventoryCreativeCallback cb,
                                       MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                       bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onInventoryCreative) + sizeof(api_->onInventoryCreative) ||
            !api_->onInventoryCreative) return ScopedListener();
        return ScopedListener(api_, api_->onInventoryCreative(cb, prio, ignoreCancelled, userData));
    }

    ScopedListener onPlayerArmSwing(MantlePlayerArmSwingCallback cb,
                                    MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                    bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerArmSwing) + sizeof(api_->onPlayerArmSwing) ||
            !api_->onPlayerArmSwing) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerArmSwing(cb, prio, ignoreCancelled, userData));
    }

    ScopedListener onPlayerClientLoadedWorld(MantlePlayerClientLoadedCallback cb,
                                             MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                             void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerClientLoadedWorld) + sizeof(api_->onPlayerClientLoadedWorld) ||
            !api_->onPlayerClientLoadedWorld) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerClientLoadedWorld(cb, prio, userData));
    }

    ScopedListener onPlayerCommandSend(MantlePlayerCommandSendCallback cb,
                                       MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                       void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerCommandSend) + sizeof(api_->onPlayerCommandSend) ||
            !api_->onPlayerCommandSend) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerCommandSend(cb, prio, userData));
    }

    ScopedListener onWeatherChange(MantleWeatherChangeCallback cb,
                                   MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                   void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onWeatherChange) + sizeof(api_->onWeatherChange) ||
            !api_->onWeatherChange) return ScopedListener();
        return ScopedListener(api_, api_->onWeatherChange(cb, prio, userData));
    }

    ScopedListener onEntitySpawn(MantleEntitySpawnCallback cb,
                                 MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                 void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntitySpawn) + sizeof(api_->onEntitySpawn) ||
            !api_->onEntitySpawn) return ScopedListener();
        return ScopedListener(api_, api_->onEntitySpawn(cb, prio, userData));
    }

    ScopedListener onEntityRemoveFromWorld(MantleEntityRemoveCallback cb,
                                           MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                           void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityRemoveFromWorld) + sizeof(api_->onEntityRemoveFromWorld) ||
            !api_->onEntityRemoveFromWorld) return ScopedListener();
        return ScopedListener(api_, api_->onEntityRemoveFromWorld(cb, prio, userData));
    }

    ScopedListener onExplosionBlocks(MantleExplosionBlocksCallback cb,
                                     MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                     bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onExplosionBlocks) + sizeof(api_->onExplosionBlocks) ||
            !api_->onExplosionBlocks) return ScopedListener();
        return ScopedListener(api_, api_->onExplosionBlocks(cb, prio, ignoreCancelled, userData));
    }

    ScopedListener onPlayerDeathMutable(MantlePlayerDeathMutableCallback cb,
                                        MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                        void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerDeathMutable) + sizeof(api_->onPlayerDeathMutable) ||
            !api_->onPlayerDeathMutable) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerDeathMutable(cb, prio, userData));
    }

    ScopedListener onPlayerRespawnMutable(MantlePlayerRespawnMutableCallback cb,
                                          MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                          void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerRespawnMutable) + sizeof(api_->onPlayerRespawnMutable) ||
            !api_->onPlayerRespawnMutable) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerRespawnMutable(cb, prio, userData));
    }

    ScopedListener onEntityKnockbackByEntity(MantleEntityKnockbackCallback cb,
                                             MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                             bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityKnockbackByEntity) + sizeof(api_->onEntityKnockbackByEntity) ||
            !api_->onEntityKnockbackByEntity) return ScopedListener();
        return ScopedListener(api_, api_->onEntityKnockbackByEntity(cb, prio, ignoreCancelled, userData));
    }

    ScopedListener onPlayerLogin(MantlePlayerLoginCallback cb,
                                 MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                 bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerLogin) + sizeof(api_->onPlayerLogin) ||
            !api_->onPlayerLogin) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLogin(cb, prio, ignoreCancelled, userData));
    }

    ScopedListener onPlayerTeleport(MantlePlayerTeleportCallback cb,
                                    MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                    bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerTeleport) + sizeof(api_->onPlayerTeleport) ||
            !api_->onPlayerTeleport) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerTeleport(cb, prio, ignoreCancelled, userData));
    }

    ScopedListener onExplosionPrime(MantleExplosionPrimeCallback cb,
                                    MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                    bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onExplosionPrime) + sizeof(api_->onExplosionPrime) ||
            !api_->onExplosionPrime) return ScopedListener();
        return ScopedListener(api_, api_->onExplosionPrime(cb, prio, ignoreCancelled, userData));
    }

    ScopedListener onLootGenerate(MantleLootGenerateCallback cb,
                                  MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                  bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onLootGenerate) + sizeof(api_->onLootGenerate) ||
            !api_->onLootGenerate) return ScopedListener();
        return ScopedListener(api_, api_->onLootGenerate(cb, prio, ignoreCancelled, userData));
    }

    ScopedListener onPlayerDeathDrops(MantleDeathDropsCallback cb,
                                      MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                      void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerDeathDrops) + sizeof(api_->onPlayerDeathDrops) ||
            !api_->onPlayerDeathDrops) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerDeathDrops(cb, prio, userData));
    }

    ScopedListener onEntityDeathDrops(MantleDeathDropsCallback cb,
                                      MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                      void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityDeathDrops) + sizeof(api_->onEntityDeathDrops) ||
            !api_->onEntityDeathDrops) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDeathDrops(cb, prio, userData));
    }

    #include "detail/EventManagerExt.hpp"

    const MantleEventApi* raw() const { return api_; }

private:
    const MantleEventApi* api_ = nullptr;
};

class Scheduler {
public:
    explicit Scheduler(const MantleSchedulerApi* api = nullptr) : api_(api) {}

    bool runTask(MantleTaskCallback cb, void* userData = nullptr) const {
        return api_ && api_->runTask && api_->runTask(cb, userData);
    }

    uint64_t runTaskLater(uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr) const {
        return (api_ && api_->runTaskLater) ? api_->runTaskLater(delayTicks, cb, userData) : 0;
    }

    uint64_t runTaskTimer(uint64_t delayTicks, uint64_t intervalTicks,
                          MantleTaskCallback cb, void* userData = nullptr) const {
        return (api_ && api_->runTaskTimer) ? api_->runTaskTimer(delayTicks, intervalTicks, cb, userData) : 0;
    }

    bool cancelTask(uint64_t taskId) const {
        return api_ && api_->cancelTask && api_->cancelTask(taskId);
    }

    uint64_t runTaskAsync(MantleTaskCallback cb, void* userData = nullptr) const {
        return (api_ && api_->runTaskAsync) ? api_->runTaskAsync(cb, userData) : 0;
    }

    // One-shot lambda overload (self-deleting trampoline)
    bool runTask(std::function<void()> fn) const {
        if (!api_ || !api_->runTask || !fn) return false;
        auto* heapFn = new std::function<void()>(std::move(fn));
        if (!api_->runTask(&oneShotTrampoline, heapFn)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    uint64_t runTaskAsync(std::function<void()> fn) const {
        if (!api_ || !api_->runTaskAsync || !fn) return 0;
        auto* heapFn = new std::function<void()>(std::move(fn));
        uint64_t id = api_->runTaskAsync(&oneShotTrampoline, heapFn);
        if (id == 0) delete heapFn;
        return id;
    }

    bool isPrimaryThread() const {
        return api_ && api_->isPrimaryThread && api_->isPrimaryThread();
    }

    ScopedTask runEntityTaskLater(int64_t entityUniqueId, uint64_t delayTicks,
                                  MantleTaskCallback cb, void* userData = nullptr) const {
        uint64_t id = (api_ && api_->runEntityTaskLater)
            ? api_->runEntityTaskLater(entityUniqueId, delayTicks, cb, userData) : 0;
        return ScopedTask(api_, id);
    }

    ScopedTask runEntityTaskTimer(int64_t entityUniqueId, uint64_t delayTicks, uint64_t intervalTicks,
                                  MantleTaskCallback cb, void* userData = nullptr) const {
        uint64_t id = (api_ && api_->runEntityTaskTimer)
            ? api_->runEntityTaskTimer(entityUniqueId, delayTicks, intervalTicks, cb, userData) : 0;
        return ScopedTask(api_, id);
    }

    ScopedTask runRegionTaskLater(const std::string& dimension, int32_t chunkX, int32_t chunkZ,
                                  uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr) const {
        uint64_t id = (api_ && api_->runRegionTaskLater)
            ? api_->runRegionTaskLater(dimension.c_str(), chunkX, chunkZ, delayTicks, cb, userData) : 0;
        return ScopedTask(api_, id);
    }

    ScopedTask runTaskLaterAsync(uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, runTaskLaterAsync) + sizeof(api_->runTaskLaterAsync) ||
            !api_->runTaskLaterAsync) return ScopedTask();
        return ScopedTask(api_, api_->runTaskLaterAsync(delayTicks, cb, userData));
    }

    ScopedTask runTaskTimerAsync(uint64_t delayTicks, uint64_t intervalTicks,
                                 MantleTaskCallback cb, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, runTaskTimerAsync) + sizeof(api_->runTaskTimerAsync) ||
            !api_->runTaskTimerAsync) return ScopedTask();
        return ScopedTask(api_, api_->runTaskTimerAsync(delayTicks, intervalTicks, cb, userData));
    }

    size_t cancelPluginTasks(const std::string& pluginName) const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, cancelPluginTasks) + sizeof(api_->cancelPluginTasks) ||
            !api_->cancelPluginTasks) return 0;
        return api_->cancelPluginTasks(pluginName.c_str());
    }

    ScopedTask runRegionTaskTimer(const std::string& dimension, int32_t chunkX, int32_t chunkZ,
                                  uint64_t delayTicks, uint64_t intervalTicks,
                                  MantleTaskCallback cb, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, runRegionTaskTimer) + sizeof(api_->runRegionTaskTimer) ||
            !api_->runRegionTaskTimer) return ScopedTask();
        return ScopedTask(api_, api_->runRegionTaskTimer(dimension.c_str(), chunkX, chunkZ, delayTicks, intervalTicks, cb, userData));
    }

    uint64_t currentTick() const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, getCurrentTick) + sizeof(api_->getCurrentTick) ||
            !api_->getCurrentTick) return 0;
        return api_->getCurrentTick();
    }

    uint64_t serverUptimeMs() const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, getServerUptimeMs) + sizeof(api_->getServerUptimeMs) ||
            !api_->getServerUptimeMs) return 0;
        return api_->getServerUptimeMs();
    }

    ScopedTask runTaskTimerBounded(uint64_t delayTicks, uint64_t intervalTicks, uint64_t maxRuns,
                                   MantleTaskCallback cb, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, runTaskTimerBounded) + sizeof(api_->runTaskTimerBounded) ||
            !api_->runTaskTimerBounded) return ScopedTask();
        return ScopedTask(api_, api_->runTaskTimerBounded(delayTicks, intervalTicks, maxRuns, cb, userData));
    }

    ScopedTask runRegionTaskAtPos(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                                  uint64_t delayTicks, MantleTaskCallback cb, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, runRegionTaskAtPos) + sizeof(api_->runRegionTaskAtPos) ||
            !api_->runRegionTaskAtPos) return ScopedTask();
        return ScopedTask(api_, api_->runRegionTaskAtPos(dimension.c_str(), x, y, z, delayTicks, cb, userData));
    }

    bool isTaskQueued(uint64_t taskId) const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, isTaskQueued) + sizeof(api_->isTaskQueued) ||
            !api_->isTaskQueued) return false;
        return api_->isTaskQueued(taskId);
    }

    size_t getActiveTaskCount(const std::string& pluginName = "") const {
        if (!api_ || api_->structSize < offsetof(MantleSchedulerApi, getActiveTaskCount) + sizeof(api_->getActiveTaskCount) ||
            !api_->getActiveTaskCount) return 0;
        return api_->getActiveTaskCount(pluginName.empty() ? nullptr : pluginName.c_str());
    }

    #include "detail/SchedulerExt.hpp"

    const MantleSchedulerApi* raw() const { return api_; }

private:
    static void oneShotTrampoline(void* ud) {
        std::unique_ptr<std::function<void()>> fn(static_cast<std::function<void()>*>(ud));
        if (fn && *fn) (*fn)();
    }

    const MantleSchedulerApi* api_ = nullptr;
};

class ServiceManager {
public:
    explicit ServiceManager(const MantleServiceApi* api = nullptr) : api_(api) {}

    template <typename T>
    bool registerService(const std::string& name, uint32_t version, const T* apiTable,
                         MantleServicePriority priority = MANTLE_SERVICE_NORMAL) const {
        return api_ && api_->registerService &&
               api_->registerService(name.c_str(), version, apiTable, priority);
    }

    template <typename T>
    bool registerServiceEx(const std::string& name, uint32_t version, const T* apiTable,
                           MantleServicePriority priority = MANTLE_SERVICE_NORMAL,
                           uint32_t minCompatibleVersion = 0,
                           const std::string& description = {},
                           const std::string& ownerPlugin = {}) const {
        if (!api_ || !apiTable) return false;
        if (api_->structSize >= offsetof(MantleServiceApi, registerServiceEx) + sizeof(api_->registerServiceEx) &&
            api_->registerServiceEx) {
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
            return api_->registerServiceEx(&desc);
        }
        return registerService<T>(name, version, apiTable, priority);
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
        if (api_->structSize >= offsetof(MantleServiceApi, getServiceChecked) + sizeof(api_->getServiceChecked) &&
            api_->getServiceChecked) {
            return static_cast<const T*>(api_->getServiceChecked(
                name.c_str(), minVersion, static_cast<uint32_t>(sizeof(T)), outInfo));
        }
        uint32_t ver = 0;
        const T* ptr = getService<T>(name, &ver);
        return (ptr && ver >= minVersion) ? ptr : nullptr;
    }

    bool hasService(const std::string& name, uint32_t minVersion = 0) const {
        if (!api_) return false;
        if (api_->structSize >= offsetof(MantleServiceApi, hasService) + sizeof(api_->hasService) &&
            api_->hasService) {
            return api_->hasService(name.c_str(), minVersion);
        }
        uint32_t ver = 0;
        return api_->getService && api_->getService(name.c_str(), &ver) != nullptr && ver >= minVersion;
    }

    std::vector<MantleServiceInfo> getServiceProviders(const std::string& name, size_t maxCount = 32) const {
        std::vector<MantleServiceInfo> out;
        if (!api_ ||
            api_->structSize < offsetof(MantleServiceApi, getServiceProviders) + sizeof(api_->getServiceProviders) ||
            !api_->getServiceProviders || maxCount == 0) {
            return out;
        }
        out.resize(maxCount);
        const size_t n = api_->getServiceProviders(name.c_str(), out.data(), maxCount);
        out.resize(n < maxCount ? n : maxCount);
        return out;
    }

    std::vector<MantleServiceInfo> listServices(size_t maxCount = 128) const {
        std::vector<MantleServiceInfo> out;
        if (!api_ ||
            api_->structSize < offsetof(MantleServiceApi, listServices) + sizeof(api_->listServices) ||
            !api_->listServices || maxCount == 0) {
            return out;
        }
        out.resize(maxCount);
        const size_t n = api_->listServices(out.data(), maxCount);
        out.resize(n < maxCount ? n : maxCount);
        return out;
    }

    uint64_t onServiceEvent(const std::string& serviceNameFilter, MantleServiceEventCallback cb,
                            void* userData = nullptr) const {
        if (!api_ ||
            api_->structSize < offsetof(MantleServiceApi, onServiceEvent) + sizeof(api_->onServiceEvent) ||
            !api_->onServiceEvent) {
            return 0;
        }
        return api_->onServiceEvent(serviceNameFilter.empty() ? nullptr : serviceNameFilter.c_str(), cb, userData);
    }

    bool unregisterServiceEvent(uint64_t listenerId) const {
        if (!api_ ||
            api_->structSize < offsetof(MantleServiceApi, unregisterServiceEvent) + sizeof(api_->unregisterServiceEvent) ||
            !api_->unregisterServiceEvent) {
            return false;
        }
        return api_->unregisterServiceEvent(listenerId);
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
        if (!mgr.registerServiceEx<T>(name, version, apiTable, priority, minCompatibleVersion, description, ownerPlugin)) {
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
        return get() != nullptr;
    }

    void refresh() {
        const T* ptr = mgr_.getServiceChecked<T>(serviceName_, minVersion_, nullptr);
        cached_.store(ptr, std::memory_order_release);
    }

    void reset() {
        if (listenerId_ != 0) {
            mgr_.unregisterServiceEvent(listenerId_);
            listenerId_ = 0;
        }
        cached_.store(nullptr, std::memory_order_release);
        serviceName_.clear();
        minVersion_ = 1;
        mgr_ = ServiceManager();
    }

    const T* get() const { return cached_.load(std::memory_order_acquire); }
    bool valid() const { return get() != nullptr; }
    explicit operator bool() const { return valid(); }
    const T* operator->() const { return get(); }

private:
    static void onEventTrampoline(const MantleServiceEvent* /*ev*/, void* userData) {
        auto* self = static_cast<ServiceClient<T>*>(userData);
        if (self) self->refresh();
    }

    ServiceManager mgr_;
    std::string serviceName_;
    uint32_t minVersion_ = 1;
    uint64_t listenerId_ = 0;
    std::atomic<const T*> cached_{nullptr};
};

class PlayerManager {
public:
    explicit PlayerManager(const MantlePlayerApi* api = nullptr) : api_(api) {}

    bool sendMessage(const std::string& playerName, const std::string& msg) const {
        return api_ && api_->sendMessage &&
               api_->sendMessage(playerName.empty() ? nullptr : playerName.c_str(), msg.c_str());
    }

    bool giveItem(const std::string& playerName, const ItemStackBuilder& builder) const {
        if (!api_ || !api_->giveItem) return false;
        MantleItemStack st = builder.build();
        return api_->giveItem(playerName.c_str(), &st);
    }

    bool giveItem(const std::string& playerName, const MantleItemStack& item) const {
        return api_ && api_->giveItem && api_->giveItem(playerName.c_str(), &item);
    }

    size_t broadcastPermission(const std::string& message, const std::string& permission) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, broadcastPermission) + sizeof(api_->broadcastPermission) ||
            !api_->broadcastPermission) return 0;
        return api_->broadcastPermission(message.c_str(), permission.c_str());
    }

    bool setNoDamageTicks(const std::string& playerName, int32_t ticks) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setNoDamageTicks) + sizeof(api_->setNoDamageTicks) ||
            !api_->setNoDamageTicks) return false;
        return api_->setNoDamageTicks(playerName.c_str(), ticks);
    }

    int32_t getNoDamageTicks(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getNoDamageTicks) + sizeof(api_->getNoDamageTicks) ||
            !api_->getNoDamageTicks) return 0;
        return api_->getNoDamageTicks(playerName.c_str());
    }

    bool setCollidable(const std::string& playerName, bool collidable) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPlayerCollidable) + sizeof(api_->setPlayerCollidable) ||
            !api_->setPlayerCollidable) return false;
        return api_->setPlayerCollidable(playerName.c_str(), collidable);
    }

    bool isCollidable(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isPlayerCollidable) + sizeof(api_->isPlayerCollidable) ||
            !api_->isPlayerCollidable) return true;
        return api_->isPlayerCollidable(playerName.c_str());
    }

    bool setInvulnerable(const std::string& playerName, bool invulnerable) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPlayerInvulnerable) + sizeof(api_->setPlayerInvulnerable) ||
            !api_->setPlayerInvulnerable) return false;
        return api_->setPlayerInvulnerable(playerName.c_str(), invulnerable);
    }

    bool isInvulnerable(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isPlayerInvulnerable) + sizeof(api_->isPlayerInvulnerable) ||
            !api_->isPlayerInvulnerable) return false;
        return api_->isPlayerInvulnerable(playerName.c_str());
    }

    std::string serializeItemToBase64(const MantleItemStack& item) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, serializeItemToBase64) + sizeof(api_->serializeItemToBase64) ||
            !api_->serializeItemToBase64) return {};
        const size_t needed = api_->serializeItemToBase64(&item, nullptr, 0);
        if (needed == 0) return {};
        std::string out(needed, '\0');
        const size_t n = api_->serializeItemToBase64(&item, out.data(), out.size() + 1);
        out.resize(n);
        return out;
    }

    std::optional<MantleSlotItem> deserializeItemFromBase64(const std::string& base64) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, deserializeItemFromBase64) + sizeof(api_->deserializeItemFromBase64) ||
            !api_->deserializeItemFromBase64) return std::nullopt;
        MantleSlotItem item{};
        if (!api_->deserializeItemFromBase64(base64.c_str(), &item)) return std::nullopt;
        return item;
    }

    bool giveOrDropItem(const std::string& playerName, const MantleItemStack& item) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, giveOrDropItem) + sizeof(api_->giveOrDropItem) ||
            !api_->giveOrDropItem) return giveItem(playerName, item);
        return api_->giveOrDropItem(playerName.c_str(), &item);
    }

    int32_t takeItem(const std::string& playerName, const std::string& itemId,
                     int32_t count, const std::string& optionalCustomTag = "") const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, takeItem) + sizeof(api_->takeItem) ||
            !api_->takeItem) return 0;
        return api_->takeItem(playerName.c_str(), itemId.c_str(), count,
                              optionalCustomTag.empty() ? nullptr : optionalCustomTag.c_str());
    }

    bool getHunger(const std::string& playerName, int32_t& outFood, float& outSaturation) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getHunger) + sizeof(api_->getHunger) ||
            !api_->getHunger) return false;
        return api_->getHunger(playerName.c_str(), &outFood, &outSaturation);
    }

    bool getXp(const std::string& playerName, int32_t& outLevel, float& outProgress, int32_t& outTotal) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getXp) + sizeof(api_->getXp) ||
            !api_->getXp) return false;
        return api_->getXp(playerName.c_str(), &outLevel, &outProgress, &outTotal);
    }

    bool setXp(const std::string& playerName, int32_t level, float progress = 0.0f) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setXp) + sizeof(api_->setXp) ||
            !api_->setXp) return false;
        return api_->setXp(playerName.c_str(), level, progress);
    }

    bool removeEffect(const std::string& playerName, const std::string& effectId) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, removeEffect) + sizeof(api_->removeEffect) ||
            !api_->removeEffect) return false;
        return api_->removeEffect(playerName.c_str(), effectId.c_str());
    }

    bool hasEffect(const std::string& playerName, const std::string& effectId) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, hasEffect) + sizeof(api_->hasEffect) ||
            !api_->hasEffect) return false;
        return api_->hasEffect(playerName.c_str(), effectId.c_str());
    }

    int32_t selectedSlot(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getSelectedSlot) + sizeof(api_->getSelectedSlot) ||
            !api_->getSelectedSlot) return -1;
        return api_->getSelectedSlot(playerName.c_str());
    }

    bool setSelectedSlot(const std::string& playerName, int32_t slot) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setSelectedSlot) + sizeof(api_->setSelectedSlot) ||
            !api_->setSelectedSlot) return false;
        return api_->setSelectedSlot(playerName.c_str(), slot);
    }

    MantleInputMode clientInputMode(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getClientInputMode) + sizeof(api_->getClientInputMode) ||
            !api_->getClientInputMode) return MANTLE_INPUT_MODE_UNKNOWN;
        return api_->getClientInputMode(playerName.c_str());
    }

    int32_t clientMemoryTier(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getClientMemoryTier) + sizeof(api_->getClientMemoryTier) ||
            !api_->getClientMemoryTier) return -1;
        return api_->getClientMemoryTier(playerName.c_str());
    }

    bool addItem(const std::string& playerName, const MantleItemStack& item, int32_t* outOverflow = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, addItem) + sizeof(api_->addItem) ||
            !api_->addItem) return false;
        return api_->addItem(playerName.c_str(), &item, outOverflow);
    }

    int32_t emptySlotCount(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getEmptySlotCount) + sizeof(api_->getEmptySlotCount) ||
            !api_->getEmptySlotCount) return 0;
        return api_->getEmptySlotCount(playerName.c_str());
    }

    bool containsItem(const std::string& playerName, const std::string& itemId, int32_t minCount = 1) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, containsItem) + sizeof(api_->containsItem) ||
            !api_->containsItem) return false;
        return api_->containsItem(playerName.c_str(), itemId.c_str(), minCount);
    }

    bool closeContainer(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, closeContainer) + sizeof(api_->closeContainer) ||
            !api_->closeContainer) return false;
        return api_->closeContainer(playerName.c_str());
    }

    bool sendMultiBlockChange(const std::string& viewer, const std::vector<MantleBlockPlacement>& placements) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendMultiBlockChange) + sizeof(api_->sendMultiBlockChange) ||
            !api_->sendMultiBlockChange) return false;
        return api_->sendMultiBlockChange(viewer.c_str(), placements.empty() ? nullptr : placements.data(), placements.size());
    }

    bool setCanPickupItems(const std::string& playerName, bool canPickup) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPlayerCanPickupItems) + sizeof(api_->setPlayerCanPickupItems) ||
            !api_->setPlayerCanPickupItems) return false;
        return api_->setPlayerCanPickupItems(playerName.c_str(), canPickup);
    }

    bool canPickupItems(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isPlayerCanPickupItems) + sizeof(api_->isPlayerCanPickupItems) ||
            !api_->isPlayerCanPickupItems) return true;
        return api_->isPlayerCanPickupItems(playerName.c_str());
    }

    bool broadcastActionBar(const std::string& message) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, broadcastActionBar) + sizeof(api_->broadcastActionBar) ||
            !api_->broadcastActionBar) return false;
        return api_->broadcastActionBar(message.c_str());
    }

    bool broadcastTitle(const std::string& title, const std::string& subtitle = "",
                        int fadeInTicks = 10, int stayTicks = 70, int fadeOutTicks = 20) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, broadcastTitle) + sizeof(api_->broadcastTitle) ||
            !api_->broadcastTitle) return false;
        return api_->broadcastTitle(title.c_str(), subtitle.c_str(), fadeInTicks, stayTicks, fadeOutTicks);
    }

    bool broadcastSound(const std::string& soundId, float volume = 1.0f, float pitch = 1.0f) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, broadcastSound) + sizeof(api_->broadcastSound) ||
            !api_->broadcastSound) return false;
        return api_->broadcastSound(soundId.c_str(), volume, pitch);
    }

    std::vector<std::string> getBanList() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getBanList) + sizeof(api_->getBanList) ||
            !api_->getBanList) return out;
        api_->getBanList(collectStringVisitor, &out);
        return out;
    }

    std::vector<std::string> getWhitelist() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getWhitelist) + sizeof(api_->getWhitelist) ||
            !api_->getWhitelist) return out;
        api_->getWhitelist(collectStringVisitor, &out);
        return out;
    }

    std::vector<std::string> getOperators() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getOperators) + sizeof(api_->getOperators) ||
            !api_->getOperators) return out;
        api_->getOperators(collectStringVisitor, &out);
        return out;
    }

    bool setDisplayName(const std::string& playerName, const std::string& displayName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setDisplayName) + sizeof(api_->setDisplayName) ||
            !api_->setDisplayName) return false;
        return api_->setDisplayName(playerName.c_str(), displayName.c_str());
    }

    std::string getDisplayName(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getDisplayName) + sizeof(api_->getDisplayName) ||
            !api_->getDisplayName) return playerName;
        char buf[256] = {};
        const size_t n = api_->getDisplayName(playerName.c_str(), buf, sizeof(buf));
        return std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1);
    }

    bool getPlayerTime(const std::string& playerName, int32_t& outTimeTicks, bool& outRelative) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPlayerTime) + sizeof(api_->getPlayerTime) ||
            !api_->getPlayerTime) return false;
        return api_->getPlayerTime(playerName.c_str(), &outTimeTicks, &outRelative);
    }

    bool resetTitle(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, resetTitle) + sizeof(api_->resetTitle) ||
            !api_->resetTitle) return false;
        return api_->resetTitle(playerName.c_str());
    }

    bool kickAsync(const std::string& playerName, const std::string& reason = "") const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, kickAsync) + sizeof(api_->kickAsync) ||
            !api_->kickAsync) return false;
        return api_->kickAsync(playerName.c_str(), reason.c_str());
    }

    bool sendTitleTimings(const std::string& playerName, int fadeInTicks, int stayTicks, int fadeOutTicks) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, sendTitleTimings) + sizeof(api_->sendTitleTimings) ||
            !api_->sendTitleTimings) return false;
        return api_->sendTitleTimings(playerName.c_str(), fadeInTicks, stayTicks, fadeOutTicks);
    }

    size_t resetAllItemCooldowns(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, resetAllItemCooldowns) + sizeof(api_->resetAllItemCooldowns) ||
            !api_->resetAllItemCooldowns) return 0;
        return api_->resetAllItemCooldowns(playerName.c_str());
    }

    std::string getLastKnownIp(const std::string& nameOrXuid) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getLastKnownIp) + sizeof(api_->getLastKnownIp) ||
            !api_->getLastKnownIp) return {};
        char buf[128] = {};
        if (!api_->getLastKnownIp(nameOrXuid.c_str(), buf, sizeof(buf))) return {};
        return std::string(buf);
    }

    int32_t countItem(const std::string& playerName, const std::string& itemId,
                      const std::string& customTagJson = "") const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, countItem) + sizeof(api_->countItem) ||
            !api_->countItem) return 0;
        return api_->countItem(playerName.c_str(), itemId.c_str(),
                               customTagJson.empty() ? nullptr : customTagJson.c_str());
    }

    std::string getPlayerFacing(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPlayerFacing) + sizeof(api_->getPlayerFacing) ||
            !api_->getPlayerFacing) return {};
        char buf[32] = {};
        const size_t n = api_->getPlayerFacing(playerName.c_str(), buf, sizeof(buf));
        return std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1);
    }

    uint64_t getLastActivityTick(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPlayerLastActivityTick) + sizeof(api_->getPlayerLastActivityTick) ||
            !api_->getPlayerLastActivityTick) return 0;
        return api_->getPlayerLastActivityTick(playerName.c_str());
    }

    bool getCombatStats(const std::string& nameOrXuid, int32_t& outKills, int32_t& outDeaths, int32_t& outMobKills) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPlayerCombatStats) + sizeof(api_->getPlayerCombatStats) ||
            !api_->getPlayerCombatStats) return false;
        return api_->getPlayerCombatStats(nameOrXuid.c_str(), &outKills, &outDeaths, &outMobKills);
    }

    bool hasInventorySpaceFor(const std::string& playerName, const MantleItemStack& item) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, hasInventorySpaceFor) + sizeof(api_->hasInventorySpaceFor) ||
            !api_->hasInventorySpaceFor) return false;
        return api_->hasInventorySpaceFor(playerName.c_str(), &item);
    }

    uint64_t getSessionDurationSec(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getSessionDurationSec) + sizeof(api_->getSessionDurationSec) ||
            !api_->getSessionDurationSec) return 0;
        return api_->getSessionDurationSec(playerName.c_str());
    }

    int64_t getLastSeenEpoch(const std::string& nameOrXuid) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getLastSeenEpoch) + sizeof(api_->getLastSeenEpoch) ||
            !api_->getLastSeenEpoch) return 0;
        return api_->getLastSeenEpoch(nameOrXuid.c_str());
    }

    bool getMainHandItem(const std::string& playerName, MantleSlotItem& outItem) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getMainHandItem) + sizeof(api_->getMainHandItem) ||
            !api_->getMainHandItem) return false;
        return api_->getMainHandItem(playerName.c_str(), &outItem);
    }

    bool getOffhandItem(const std::string& playerName, MantleSlotItem& outItem) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getOffhandItem) + sizeof(api_->getOffhandItem) ||
            !api_->getOffhandItem) return false;
        return api_->getOffhandItem(playerName.c_str(), &outItem);
    }

    bool getOfflinePlayerInfo(const std::string& nameOrXuid, int64_t& outFirstPlayedEpoch,
                              int64_t& outLastPlayedEpoch, uint64_t& outTotalPlaytimeTicks) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getOfflinePlayerInfo) + sizeof(api_->getOfflinePlayerInfo) ||
            !api_->getOfflinePlayerInfo) return false;
        return api_->getOfflinePlayerInfo(nameOrXuid.c_str(), &outFirstPlayedEpoch, &outLastPlayedEpoch, &outTotalPlaytimeTicks);
    }

    uint64_t getPlaytimeTicks(const std::string& nameOrXuid) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPlaytimeTicks) + sizeof(api_->getPlaytimeTicks) ||
            !api_->getPlaytimeTicks) return 0;
        return api_->getPlaytimeTicks(nameOrXuid.c_str());
    }

    std::string getLocale(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getLocale) + sizeof(api_->getLocale) ||
            !api_->getLocale) return "en_US";
        char buf[32] = {};
        const size_t n = api_->getLocale(playerName.c_str(), buf, sizeof(buf));
        return std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1);
    }

    bool setViewDistance(const std::string& playerName, int32_t chunkRadius) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setViewDistance) + sizeof(api_->setViewDistance) ||
            !api_->setViewDistance) return false;
        return api_->setViewDistance(playerName.c_str(), chunkRadius);
    }

    bool setWalkSpeed(const std::string& playerName, float speed) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setWalkSpeed) + sizeof(api_->setWalkSpeed) ||
            !api_->setWalkSpeed) return false;
        return api_->setWalkSpeed(playerName.c_str(), speed);
    }

    bool setFlySpeed(const std::string& playerName, float speed) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setFlySpeed) + sizeof(api_->setFlySpeed) ||
            !api_->setFlySpeed) return false;
        return api_->setFlySpeed(playerName.c_str(), speed);
    }

    bool hideEntityFrom(int64_t entityUniqueId, const std::string& viewerPlayer, bool hidden) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, hideEntityFrom) + sizeof(api_->hideEntityFrom) ||
            !api_->hideEntityFrom) return false;
        return api_->hideEntityFrom(entityUniqueId, viewerPlayer.c_str(), hidden);
    }

    bool getNetworkTelemetry(const std::string& playerName, float& outPacketLoss, float& outJitterMs, int32_t& outAvgPingMs) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getNetworkTelemetry) + sizeof(api_->getNetworkTelemetry) ||
            !api_->getNetworkTelemetry) return false;
        return api_->getNetworkTelemetry(playerName.c_str(), &outPacketLoss, &outJitterMs, &outAvgPingMs);
    }

    bool setAbilityFlags(const std::string& playerName, uint32_t abilityMask, bool value) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setAbilityFlags) + sizeof(api_->setAbilityFlags) ||
            !api_->setAbilityFlags) return false;
        return api_->setAbilityFlags(playerName.c_str(), abilityMask, value);
    }

    bool getAbilityFlags(const std::string& playerName, uint32_t& outAbilityMask) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getAbilityFlags) + sizeof(api_->getAbilityFlags) ||
            !api_->getAbilityFlags) return false;
        return api_->getAbilityFlags(playerName.c_str(), &outAbilityMask);
    }

    bool setCommandPermissionLevel(const std::string& playerName, int32_t level) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setCommandPermissionLevel) + sizeof(api_->setCommandPermissionLevel) ||
            !api_->setCommandPermissionLevel) return false;
        return api_->setCommandPermissionLevel(playerName.c_str(), level);
    }

    int32_t getCommandPermissionLevel(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getCommandPermissionLevel) + sizeof(api_->getCommandPermissionLevel) ||
            !api_->getCommandPermissionLevel) return 0;
        return api_->getCommandPermissionLevel(playerName.c_str());
    }

    std::string getSkinData(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getSkinData) + sizeof(api_->getSkinData) ||
            !api_->getSkinData) return {};
        const size_t needed = api_->getSkinData(playerName.c_str(), nullptr, 0);
        if (needed == 0) return {};
        std::string out(needed, '\0');
        const size_t got = api_->getSkinData(playerName.c_str(), out.data(), out.size() + 1);
        out.resize(got < out.size() ? got : out.size());
        return out;
    }

    bool setSkinData(const std::string& playerName, const std::string& skinJson) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setSkinData) + sizeof(api_->setSkinData) ||
            !api_->setSkinData) return false;
        return api_->setSkinData(playerName.c_str(), skinJson.c_str());
    }

    bool resetSkin(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, resetSkin) + sizeof(api_->resetSkin) ||
            !api_->resetSkin) return false;
        return api_->resetSkin(playerName.c_str());
    }

    float getExhaustion(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getExhaustion) + sizeof(api_->getExhaustion) ||
            !api_->getExhaustion) return 0.0f;
        return api_->getExhaustion(playerName.c_str());
    }

    bool setExhaustion(const std::string& playerName, float exhaustion) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setExhaustion) + sizeof(api_->setExhaustion) ||
            !api_->setExhaustion) return false;
        return api_->setExhaustion(playerName.c_str(), exhaustion);
    }

    bool setFoodLevel(const std::string& playerName, int32_t foodLevel) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setFoodLevel) + sizeof(api_->setFoodLevel) ||
            !api_->setFoodLevel) return false;
        return api_->setFoodLevel(playerName.c_str(), foodLevel);
    }

    bool setSaturation(const std::string& playerName, float saturation) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setSaturation) + sizeof(api_->setSaturation) ||
            !api_->setSaturation) return false;
        return api_->setSaturation(playerName.c_str(), saturation);
    }

    bool setLastDeathLocation(const std::string& nameOrXuid, const std::string& dim, double x, double y, double z) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setLastDeathLocation) + sizeof(api_->setLastDeathLocation) ||
            !api_->setLastDeathLocation) return false;
        return api_->setLastDeathLocation(nameOrXuid.c_str(), dim.c_str(), x, y, z);
    }

    bool getCurrentInputVector(const std::string& playerName, float& outMoveX, float& outMoveZ,
                               bool& outJump, bool& outSneak) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getCurrentInputVector) + sizeof(api_->getCurrentInputVector) ||
            !api_->getCurrentInputVector) return false;
        return api_->getCurrentInputVector(playerName.c_str(), &outMoveX, &outMoveZ, &outJump, &outSneak);
    }

    bool isInVehicle(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, isInVehicle) + sizeof(api_->isInVehicle) ||
            !api_->isInVehicle) return false;
        return api_->isInVehicle(playerName.c_str());
    }

    int64_t getVehicleId(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getVehicleId) + sizeof(api_->getVehicleId) ||
            !api_->getVehicleId) return 0;
        return api_->getVehicleId(playerName.c_str());
    }

    bool ejectFromVehicle(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, ejectFromVehicle) + sizeof(api_->ejectFromVehicle) ||
            !api_->ejectFromVehicle) return false;
        return api_->ejectFromVehicle(playerName.c_str());
    }

    bool setPlayerTime(const std::string& playerName, int32_t timeTicks, bool relative = false) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPlayerTime) + sizeof(api_->setPlayerTime) ||
            !api_->setPlayerTime) return false;
        return api_->setPlayerTime(playerName.c_str(), timeTicks, relative);
    }

    bool resetPlayerTime(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, resetPlayerTime) + sizeof(api_->resetPlayerTime) ||
            !api_->resetPlayerTime) return false;
        return api_->resetPlayerTime(playerName.c_str());
    }

    bool setPlayerWeather(const std::string& playerName, const std::string& weather) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setPlayerWeather) + sizeof(api_->setPlayerWeather) ||
            !api_->setPlayerWeather) return false;
        return api_->setPlayerWeather(playerName.c_str(), weather.c_str());
    }

    bool resetPlayerWeather(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, resetPlayerWeather) + sizeof(api_->resetPlayerWeather) ||
            !api_->resetPlayerWeather) return false;
        return api_->resetPlayerWeather(playerName.c_str());
    }

    std::optional<std::string> getPlayerWeather(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, getPlayerWeather) + sizeof(api_->getPlayerWeather) ||
            !api_->getPlayerWeather) return std::nullopt;
        char buf[32]{};
        if (!api_->getPlayerWeather(playerName.c_str(), buf, sizeof(buf))) return std::nullopt;
        return std::string(buf);
    }

    bool isPerPlayerEnvironmentAvailable() const {
        if (!api_ ||
            api_->structSize < offsetof(MantlePlayerApi, isPerPlayerEnvironmentAvailable) +
                                   sizeof(api_->isPerPlayerEnvironmentAvailable) ||
            !api_->isPerPlayerEnvironmentAvailable) return false;
        return api_->isPerPlayerEnvironmentAvailable();
    }

    bool setSlotItemJson(const std::string& playerName, MantleInventorySlotType container, int32_t slot,
                         const std::string& itemMetaJson) const {
        if (!api_ || api_->structSize < offsetof(MantlePlayerApi, setSlotItemJson) + sizeof(api_->setSlotItemJson) ||
            !api_->setSlotItemJson) return false;
        return api_->setSlotItemJson(playerName.c_str(), container, slot,
                                     itemMetaJson.empty() ? nullptr : itemMetaJson.c_str());
    }

    #include "detail/PlayerManagerExt.hpp"

    const MantlePlayerApi* raw() const { return api_; }

private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantlePlayerApi* api_ = nullptr;
};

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
        char buf[1024];
        if (!api_->getProperty(scope, targetId.c_str(), key.c_str(), buf, sizeof(buf))) return defVal;
        return std::string(buf);
    }
    bool removeProperty(MantleStorageScope scope, const std::string& targetId, const std::string& key) const {
        return api_ && api_->removeProperty && api_->removeProperty(scope, targetId.c_str(), key.c_str());
    }
    bool hasProperty(MantleStorageScope scope, const std::string& targetId, const std::string& key) const {
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, hasProperty) + sizeof(api_->hasProperty) ||
            !api_->hasProperty) return false;
        return api_->hasProperty(scope, targetId.c_str(), key.c_str());
    }
    std::vector<std::string> listProperties(MantleStorageScope scope, const std::string& targetId,
                                            const std::string& prefix = "") const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, listProperties) + sizeof(api_->listProperties) ||
            !api_->listProperties) return out;
        api_->listProperties(scope, targetId.c_str(), prefix.empty() ? nullptr : prefix.c_str(),
                             &collectStringVisitor, &out);
        return out;
    }
    size_t clearProperties(MantleStorageScope scope, const std::string& targetId,
                           const std::string& prefix = "") const {
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, clearProperties) + sizeof(api_->clearProperties) ||
            !api_->clearProperties) return 0;
        return api_->clearProperties(scope, targetId.c_str(), prefix.empty() ? nullptr : prefix.c_str());
    }
    bool setInt64(MantleStorageScope scope, const std::string& targetId, const std::string& key, int64_t val) const {
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, setInt64) + sizeof(api_->setInt64) ||
            !api_->setInt64) return false;
        return api_->setInt64(scope, targetId.c_str(), key.c_str(), val);
    }
    std::optional<int64_t> getInt64(MantleStorageScope scope, const std::string& targetId, const std::string& key) const {
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, getInt64) + sizeof(api_->getInt64) ||
            !api_->getInt64) return std::nullopt;
        int64_t v = 0;
        if (!api_->getInt64(scope, targetId.c_str(), key.c_str(), &v)) return std::nullopt;
        return v;
    }
    bool setDouble(MantleStorageScope scope, const std::string& targetId, const std::string& key, double val) const {
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, setDouble) + sizeof(api_->setDouble) ||
            !api_->setDouble) return false;
        return api_->setDouble(scope, targetId.c_str(), key.c_str(), val);
    }
    std::optional<double> getDouble(MantleStorageScope scope, const std::string& targetId, const std::string& key) const {
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, getDouble) + sizeof(api_->getDouble) ||
            !api_->getDouble) return std::nullopt;
        double v = 0.0;
        if (!api_->getDouble(scope, targetId.c_str(), key.c_str(), &v)) return std::nullopt;
        return v;
    }
    bool setBytes(MantleStorageScope scope, const std::string& targetId, const std::string& key,
                  const std::vector<uint8_t>& data) const {
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, setBytes) + sizeof(api_->setBytes) ||
            !api_->setBytes) return false;
        return api_->setBytes(scope, targetId.c_str(), key.c_str(), data.data(), data.size());
    }
    std::vector<uint8_t> getBytes(MantleStorageScope scope, const std::string& targetId, const std::string& key) const {
        std::vector<uint8_t> out;
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, getBytes) + sizeof(api_->getBytes) ||
            !api_->getBytes) return out;
        const size_t needed = api_->getBytes(scope, targetId.c_str(), key.c_str(), nullptr, 0);
        if (needed == 0) return out;
        out.resize(needed);
        const size_t got = api_->getBytes(scope, targetId.c_str(), key.c_str(), out.data(), out.size());
        out.resize(got < out.size() ? got : out.size());
        return out;
    }
    std::optional<int64_t> atomicIncrementInt64(MantleStorageScope scope, const std::string& targetId,
                                                const std::string& key, int64_t delta) const {
        if (!api_ || api_->structSize < offsetof(MantleStorageApi, atomicIncrementInt64) + sizeof(api_->atomicIncrementInt64) ||
            !api_->atomicIncrementInt64) return std::nullopt;
        int64_t nextVal = 0;
        if (!api_->atomicIncrementInt64(scope, targetId.c_str(), key.c_str(), delta, &nextVal)) return std::nullopt;
        return nextVal;
    }
    #include "detail/StorageManagerExt.hpp"

    const MantleStorageApi* raw() const { return api_; }
private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantleStorageApi* api_ = nullptr;
};

class TextFormatter {
public:
    explicit TextFormatter(const MantleTextApi* api = nullptr) : api_(api) {}
    std::string format(const std::string& miniText) const {
        if (!api_ || !api_->formatMiniText) return miniText;
        char buf[2048];
        api_->formatMiniText(miniText.c_str(), buf, sizeof(buf));
        return std::string(buf);
    }
    std::string strip(const std::string& text) const {
        if (!api_ || !api_->stripFormatting) return text;
        char buf[2048];
        api_->stripFormatting(text.c_str(), buf, sizeof(buf));
        return std::string(buf);
    }
    std::string escape(const std::string& plainText) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, escapeMiniText) + sizeof(api_->escapeMiniText) ||
            !api_->escapeMiniText) return plainText;
        char buf[2048];
        const size_t n = api_->escapeMiniText(plainText.c_str(), buf, sizeof(buf));
        return std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1);
    }
    std::string toRawTextJson(const std::string& miniText) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, toRawTextJson) + sizeof(api_->toRawTextJson) ||
            !api_->toRawTextJson) return {};
        char buf[4096];
        const size_t n = api_->toRawTextJson(miniText.c_str(), buf, sizeof(buf));
        return std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1);
    }
    bool sendRawTextJson(const std::string& playerName, const std::string& rawJson) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, sendRawTextJson) + sizeof(api_->sendRawTextJson) ||
            !api_->sendRawTextJson) return false;
        return api_->sendRawTextJson(playerName.empty() ? nullptr : playerName.c_str(), rawJson.c_str());
    }
    std::string ampersandToSection(const std::string& text) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, ampersandToSection) + sizeof(api_->ampersandToSection) ||
            !api_->ampersandToSection) return text;
        const size_t needed = api_->ampersandToSection(text.c_str(), nullptr, 0);
        std::string out(needed, '\0');
        if (needed > 0) api_->ampersandToSection(text.c_str(), out.data(), out.size() + 1);
        return out;
    }
    std::string replacePlaceholders(const std::string& text,
                                    const std::vector<const char*>& keys,
                                    const std::vector<const char*>& vals) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, replacePlaceholders) + sizeof(api_->replacePlaceholders) ||
            !api_->replacePlaceholders) return text;
        const size_t count = keys.size() < vals.size() ? keys.size() : vals.size();
        const size_t needed = api_->replacePlaceholders(text.c_str(),
                                                        count ? keys.data() : nullptr,
                                                        count ? vals.data() : nullptr,
                                                        count, nullptr, 0);
        std::string out(needed, '\0');
        if (needed > 0) {
            api_->replacePlaceholders(text.c_str(), keys.data(), vals.data(), count, out.data(), out.size() + 1);
        }
        return out;
    }
    #include "detail/TextFormatterExt.hpp"

    const MantleTextApi* raw() const { return api_; }
private:
    const MantleTextApi* api_ = nullptr;
};

class ScopedConfig {
public:
    ScopedConfig() = default;
    ScopedConfig(const MantlePluginApi* api, uint64_t handle) : api_(api), handle_(handle) {}
    ~ScopedConfig() { close(); }

    ScopedConfig(const ScopedConfig&) = delete;
    ScopedConfig& operator=(const ScopedConfig&) = delete;

    ScopedConfig(ScopedConfig&& other) noexcept : api_(other.api_), handle_(other.handle_) {
        other.api_ = nullptr;
        other.handle_ = 0;
    }

    ScopedConfig& operator=(ScopedConfig&& other) noexcept {
        if (this != &other) {
            close();
            api_ = other.api_;
            handle_ = other.handle_;
            other.api_ = nullptr;
            other.handle_ = 0;
        }
        return *this;
    }

    void close() {
        if (api_ && api_->closePluginConfig && handle_ != 0) {
            api_->closePluginConfig(handle_);
        }
        api_ = nullptr;
        handle_ = 0;
    }

    bool save() const { return handle_ != 0 && api_ && api_->savePluginConfig && api_->savePluginConfig(handle_); }
    bool reload() const { return handle_ != 0 && api_ && api_->reloadPluginConfig && api_->reloadPluginConfig(handle_); }
    bool hasKey(const std::string& keyPath) const {
        return handle_ != 0 && api_ && api_->hasConfigKey && api_->hasConfigKey(handle_, keyPath.c_str());
    }
    bool removeKey(const std::string& keyPath) const {
        return handle_ != 0 && api_ && api_->removeConfigKey && api_->removeConfigKey(handle_, keyPath.c_str());
    }
    std::string getString(const std::string& keyPath, const std::string& defaultVal = "") const {
        if (handle_ == 0 || !api_ || !api_->getConfigString) return defaultVal;
        char buf[1024]{};
        if (!api_->getConfigString(handle_, keyPath.c_str(), defaultVal.c_str(), buf, sizeof(buf))) return defaultVal;
        return std::string(buf);
    }
    int64_t getInt(const std::string& keyPath, int64_t defaultVal = 0) const {
        return (handle_ != 0 && api_ && api_->getConfigInt) ? api_->getConfigInt(handle_, keyPath.c_str(), defaultVal) : defaultVal;
    }
    double getDouble(const std::string& keyPath, double defaultVal = 0.0) const {
        return (handle_ != 0 && api_ && api_->getConfigDouble) ? api_->getConfigDouble(handle_, keyPath.c_str(), defaultVal) : defaultVal;
    }
    bool getBool(const std::string& keyPath, bool defaultVal = false) const {
        return (handle_ != 0 && api_ && api_->getConfigBool) ? api_->getConfigBool(handle_, keyPath.c_str(), defaultVal) : defaultVal;
    }
    bool setString(const std::string& keyPath, const std::string& val) const {
        return handle_ != 0 && api_ && api_->setConfigString && api_->setConfigString(handle_, keyPath.c_str(), val.c_str());
    }
    bool setInt(const std::string& keyPath, int64_t val) const {
        return handle_ != 0 && api_ && api_->setConfigInt && api_->setConfigInt(handle_, keyPath.c_str(), val);
    }
    bool setDouble(const std::string& keyPath, double val) const {
        return handle_ != 0 && api_ && api_->setConfigDouble && api_->setConfigDouble(handle_, keyPath.c_str(), val);
    }
    bool setBool(const std::string& keyPath, bool val) const {
        return handle_ != 0 && api_ && api_->setConfigBool && api_->setConfigBool(handle_, keyPath.c_str(), val);
    }

    uint64_t handle() const { return handle_; }
    uint64_t release() noexcept { uint64_t h = handle_; handle_ = 0; api_ = nullptr; return h; }
    explicit operator bool() const { return handle_ != 0 && api_ != nullptr; }

private:
    const MantlePluginApi* api_ = nullptr;
    uint64_t handle_ = 0;
};

class PluginManager {
public:
    explicit PluginManager(const MantlePluginApi* api = nullptr) : api_(api) {}
    bool isPluginEnabled(const std::string& name) const {
        return api_ && api_->isPluginEnabled && api_->isPluginEnabled(name.c_str());
    }
    uint64_t loadConfig(const std::string& pluginName, const std::string& fileName = "config.json") const {
        return (api_ && api_->loadPluginConfig) ? api_->loadPluginConfig(pluginName.c_str(), fileName.c_str()) : 0;
    }
    bool saveDefaultConfig(const std::string& pluginName, const std::string& fileName,
                           const std::string& defaultContent) const {
        return api_ && api_->saveDefaultConfig &&
               api_->saveDefaultConfig(pluginName.c_str(), fileName.c_str(), defaultContent.c_str());
    }
    bool hasConfigKey(uint64_t handle, const std::string& keyPath) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, hasConfigKey) + sizeof(api_->hasConfigKey) ||
            !api_->hasConfigKey) return false;
        return api_->hasConfigKey(handle, keyPath.c_str());
    }
    std::vector<std::string> getConfigStringList(uint64_t handle, const std::string& keyPath) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getConfigStringList) + sizeof(api_->getConfigStringList) ||
            !api_->getConfigStringList) return out;
        api_->getConfigStringList(handle, keyPath.c_str(), &collectStringVisitor, &out);
        return out;
    }
    bool setConfigStringList(uint64_t handle, const std::string& keyPath, const std::vector<std::string>& items) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, setConfigStringList) + sizeof(api_->setConfigStringList) ||
            !api_->setConfigStringList) return false;
        std::vector<const char*> ptrs;
        ptrs.reserve(items.size());
        for (const auto& s : items) ptrs.push_back(s.c_str());
        return api_->setConfigStringList(handle, keyPath.c_str(), ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }
    bool reloadConfig(uint64_t handle) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, reloadPluginConfig) + sizeof(api_->reloadPluginConfig) ||
            !api_->reloadPluginConfig) return false;
        return api_->reloadPluginConfig(handle);
    }
    std::vector<std::string> getConfigKeys(uint64_t handle, const std::string& sectionPath = "") const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getConfigKeys) + sizeof(api_->getConfigKeys) ||
            !api_->getConfigKeys) return out;
        api_->getConfigKeys(handle, sectionPath.empty() ? nullptr : sectionPath.c_str(), &collectStringVisitor, &out);
        return out;
    }
    bool removeConfigKey(uint64_t handle, const std::string& keyPath) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, removeConfigKey) + sizeof(api_->removeConfigKey) ||
            !api_->removeConfigKey) return false;
        return api_->removeConfigKey(handle, keyPath.c_str());
    }
    std::string getConfigStringDefault(uint64_t handle, const std::string& keyPath,
                                       const std::string& defaultVal) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getConfigStringDefault) + sizeof(api_->getConfigStringDefault) ||
            !api_->getConfigStringDefault) return defaultVal;
        const size_t needed = api_->getConfigStringDefault(handle, keyPath.c_str(), defaultVal.c_str(), nullptr, 0);
        std::string out(needed, '\0');
        if (needed > 0) api_->getConfigStringDefault(handle, keyPath.c_str(), defaultVal.c_str(), out.data(), out.size() + 1);
        return out;
    }
    std::string getConfigSectionJson(uint64_t handle, const std::string& sectionPath = "") const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getConfigSectionJson) + sizeof(api_->getConfigSectionJson) ||
            !api_->getConfigSectionJson) return {};
        const size_t needed = api_->getConfigSectionJson(handle, sectionPath.c_str(), nullptr, 0);
        std::string out(needed, '\0');
        if (needed > 0) api_->getConfigSectionJson(handle, sectionPath.c_str(), out.data(), out.size() + 1);
        return out;
    }
    bool setConfigSectionJson(uint64_t handle, const std::string& sectionPath, const std::string& jsonStr) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, setConfigSectionJson) + sizeof(api_->setConfigSectionJson) ||
            !api_->setConfigSectionJson) return false;
        return api_->setConfigSectionJson(handle, sectionPath.c_str(), jsonStr.c_str());
    }
    bool disablePlugin(const std::string& pluginName) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, disablePlugin) + sizeof(api_->disablePlugin) ||
            !api_->disablePlugin) return false;
        return api_->disablePlugin(pluginName.c_str());
    }
    bool getPluginMetrics(const std::string& pluginName, uint64_t& outCpuUs,
                          size_t& outTaskCount, size_t& outListenerCount) const {
        if (!api_ || api_->structSize < offsetof(MantlePluginApi, getPluginMetrics) + sizeof(api_->getPluginMetrics) ||
            !api_->getPluginMetrics) return false;
        return api_->getPluginMetrics(pluginName.c_str(), &outCpuUs, &outTaskCount, &outListenerCount);
    }
    #include "detail/PluginManagerExt.hpp"

    const MantlePluginApi* raw() const { return api_; }
private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantlePluginApi* api_ = nullptr;
};

class DebugTools {
public:
    explicit DebugTools(const MantleDiagnosticsApi* api = nullptr) : api_(api) {}

    bool isEnabled() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, isApiDebugEnabled) + sizeof(api_->isApiDebugEnabled)) {
            return false;
        }
        return api_->isApiDebugEnabled && api_->isApiDebugEnabled();
    }

    std::string lastError() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getLastApiError) + sizeof(api_->getLastApiError) ||
            !api_->getLastApiError) {
            return {};
        }
        const size_t needed = api_->getLastApiError(nullptr, 0);
        if (needed == 0) return {};
        std::string out(needed, '\0');
        const size_t written = api_->getLastApiError(out.data(), out.size() + 1);
        out.resize(written);
        return out;
    }

    void trace(const std::string& pluginName, const std::string& tag, const std::string& detail = {}) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, traceCustom) + sizeof(api_->traceCustom) ||
            !api_->traceCustom) {
            return;
        }
        api_->traceCustom(pluginName.c_str(), tag.c_str(), detail.c_str());
    }

    std::string snapshotJson() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getApiDebugSnapshotJson) + sizeof(api_->getApiDebugSnapshotJson) ||
            !api_->getApiDebugSnapshotJson) {
            return "{}";
        }
        const size_t needed = api_->getApiDebugSnapshotJson(nullptr, 0);
        if (needed == 0) return "{}";
        std::string out(needed, '\0');
        const size_t written = api_->getApiDebugSnapshotJson(out.data(), out.size() + 1);
        out.resize(written);
        return out;
    }

    bool hasCapability(MantleCapability cap) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, hasCapability) + sizeof(api_->hasCapability) ||
            !api_->hasCapability) return false;
        return api_->hasCapability(cap);
    }

    bool shutdown(const std::string& reason = "") const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, shutdown) + sizeof(api_->shutdown) ||
            !api_->shutdown) return false;
        return api_->shutdown(reason.empty() ? nullptr : reason.c_str());
    }

    std::string bdsVersion() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getBdsVersion) + sizeof(api_->getBdsVersion) ||
            !api_->getBdsVersion) return {};
        char buf[128] = {};
        const size_t n = api_->getBdsVersion(buf, sizeof(buf));
        return std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1);
    }

    int32_t maxPlayers() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getMaxPlayers) + sizeof(api_->getMaxPlayers) ||
            !api_->getMaxPlayers) return 0;
        return api_->getMaxPlayers();
    }

    uint64_t beginProfileSpan(const std::string& pluginName, const std::string& spanName) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, beginProfileSpan) + sizeof(api_->beginProfileSpan) ||
            !api_->beginProfileSpan) return 0;
        return api_->beginProfileSpan(pluginName.c_str(), spanName.c_str());
    }

    double endProfileSpan(uint64_t spanId) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, endProfileSpan) + sizeof(api_->endProfileSpan) ||
            !api_->endProfileSpan || spanId == 0) return 0.0;
        return api_->endProfileSpan(spanId);
    }

    bool getTpsHistory(double& out10s, double& out1m, double& out5m) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getTpsHistory) + sizeof(api_->getTpsHistory) ||
            !api_->getTpsHistory) return false;
        return api_->getTpsHistory(&out10s, &out1m, &out5m);
    }

    std::vector<uint64_t> getTickTimesNs(size_t maxCount = 120) const {
        std::vector<uint64_t> out(maxCount, 0);
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getTickTimesNs) + sizeof(api_->getTickTimesNs) ||
            !api_->getTickTimesNs || maxCount == 0) {
            out.clear();
            return out;
        }
        const size_t n = api_->getTickTimesNs(out.data(), out.size());
        out.resize(n);
        return out;
    }

    std::string getServerProperty(const std::string& key) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getServerProperty) + sizeof(api_->getServerProperty) ||
            !api_->getServerProperty) return {};
        char buf[512] = {};
        const size_t n = api_->getServerProperty(key.c_str(), buf, sizeof(buf));
        return std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1);
    }

    std::string resolveSafePluginPath(const std::string& pluginName, const std::string& relPath) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, resolveSafePluginPath) + sizeof(api_->resolveSafePluginPath) ||
            !api_->resolveSafePluginPath) return {};
        char buf[512] = {};
        const char* p = api_->resolveSafePluginPath(pluginName.c_str(), relPath.c_str(), buf, sizeof(buf));
        return p ? std::string(p) : std::string{};
    }

    std::string ensurePluginSubDir(const std::string& pluginName, const std::string& relSubDir) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, ensurePluginSubDir) + sizeof(api_->ensurePluginSubDir) ||
            !api_->ensurePluginSubDir) return {};
        char buf[512] = {};
        const char* p = api_->ensurePluginSubDir(pluginName.c_str(), relSubDir.c_str(), buf, sizeof(buf));
        return p ? std::string(p) : std::string{};
    }

    int32_t viewDistance() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getViewDistance) + sizeof(api_->getViewDistance) ||
            !api_->getViewDistance) return 0;
        return api_->getViewDistance();
    }

    int32_t simulationDistance() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getSimulationDistance) + sizeof(api_->getSimulationDistance) ||
            !api_->getSimulationDistance) return 0;
        return api_->getSimulationDistance();
    }

    int32_t serverPort() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getServerPort) + sizeof(api_->getServerPort) ||
            !api_->getServerPort) return 0;
        return api_->getServerPort();
    }

    std::string serverIp() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getServerIp) + sizeof(api_->getServerIp) ||
            !api_->getServerIp) return {};
        char buf[128] = {};
        const size_t n = api_->getServerIp(buf, sizeof(buf));
        return std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1);
    }

    int32_t onlinePlayerCount() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getOnlinePlayerCount) + sizeof(api_->getOnlinePlayerCount) ||
            !api_->getOnlinePlayerCount) return 0;
        return api_->getOnlinePlayerCount();
    }

    int32_t loadedDimensionsCount() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getLoadedDimensionsCount) + sizeof(api_->getLoadedDimensionsCount) ||
            !api_->getLoadedDimensionsCount) return 0;
        return api_->getLoadedDimensionsCount();
    }

    bool isServerStopping() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, isServerStopping) + sizeof(api_->isServerStopping) ||
            !api_->isServerStopping) return false;
        return api_->isServerStopping();
    }

    bool reloadWhitelist() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, reloadWhitelist) + sizeof(api_->reloadWhitelist) ||
            !api_->reloadWhitelist) return false;
        return api_->reloadWhitelist();
    }

    bool reloadPermissions() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, reloadPermissions) + sizeof(api_->reloadPermissions) ||
            !api_->reloadPermissions) return false;
        return api_->reloadPermissions();
    }

    bool reloadRecipes() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, reloadRecipes) + sizeof(api_->reloadRecipes) ||
            !api_->reloadRecipes) return false;
        return api_->reloadRecipes();
    }

    bool getMemoryBreakdown(double& outPrivateMb, double& outRssMb, double& outPeakMb, double& outSystemTotalMb) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getMemoryBreakdown) + sizeof(api_->getMemoryBreakdown) ||
            !api_->getMemoryBreakdown) return false;
        return api_->getMemoryBreakdown(&outPrivateMb, &outRssMb, &outPeakMb, &outSystemTotalMb);
    }

    std::string getAobHookStatus(const std::string& hookName) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getAobHookStatus) + sizeof(api_->getAobHookStatus) ||
            !api_->getAobHookStatus) return {};
        char buf[256] = {};
        if (!api_->getAobHookStatus(hookName.c_str(), buf, sizeof(buf))) return {};
        return std::string(buf);
    }

    std::vector<std::string> listActiveHooks() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, listActiveHooks) + sizeof(api_->listActiveHooks) ||
            !api_->listActiveHooks) return out;
        api_->listActiveHooks(collectStringVisitor, &out);
        return out;
    }

    const MantleDiagnosticsApi* raw() const { return api_; }
private:
    static void collectStringVisitor(const char* val, void* ud) {
        if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
    const MantleDiagnosticsApi* api_ = nullptr;
};

// RAII Guard untuk Spark Profile Span (API-U96 / API-U108)
class ScopedProfileSpan {
public:
    ScopedProfileSpan(const MantleDiagnosticsApi* api, const std::string& pluginName, const std::string& spanName)
        : api_(api) {
        if (api_ && api_->structSize >= offsetof(MantleDiagnosticsApi, beginProfileSpan) + sizeof(api_->beginProfileSpan) &&
            api_->beginProfileSpan) {
            spanId_ = api_->beginProfileSpan(pluginName.c_str(), spanName.c_str());
        }
    }
    ~ScopedProfileSpan() { finish(); }

    ScopedProfileSpan(const ScopedProfileSpan&) = delete;
    ScopedProfileSpan& operator=(const ScopedProfileSpan&) = delete;

    double finish() {
        if (spanId_ != 0 && api_ &&
            api_->structSize >= offsetof(MantleDiagnosticsApi, endProfileSpan) + sizeof(api_->endProfileSpan) &&
            api_->endProfileSpan) {
            const double ms = api_->endProfileSpan(spanId_);
            spanId_ = 0;
            return ms;
        }
        spanId_ = 0;
        return 0.0;
    }

private:
    const MantleDiagnosticsApi* api_ = nullptr;
    uint64_t spanId_ = 0;
};

// Fluent C++17 ModalForm Builder (API-U128 / API-U108)
class ModalFormBuilder {
public:
    explicit ModalFormBuilder(std::string title) : title_(std::move(title)) {}

    ModalFormBuilder& addInput(std::string label, std::string placeholder = "", std::string defaultText = "") {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_INPUT;
        fs.label = std::move(label);
        fs.placeholder = std::move(placeholder);
        fs.defaultText = std::move(defaultText);
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addToggle(std::string label, bool defaultVal = false) {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_TOGGLE;
        fs.label = std::move(label);
        fs.defaultBool = defaultVal;
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addSlider(std::string label, float minVal, float maxVal, float step = 1.0f, float defaultVal = 0.0f) {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_SLIDER;
        fs.label = std::move(label);
        fs.minVal = minVal;
        fs.maxVal = maxVal;
        fs.stepVal = step;
        fs.defaultFloat = defaultVal;
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addDropdown(std::string label, std::vector<std::string> options, int32_t defaultIdx = 0) {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_DROPDOWN;
        fs.label = std::move(label);
        fs.options = std::move(options);
        fs.defaultIndex = defaultIdx;
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addHeader(std::string text) {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_HEADER;
        fs.label = std::move(text);
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addLabel(std::string text) {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_LABEL;
        fs.label = std::move(text);
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addDivider() {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_DIVIDER;
        fields_.push_back(std::move(fs));
        return *this;
    }

    uint64_t show(const MantleUiApi* ui, const std::string& playerName,
                  MantleFormResponseCallback cb, void* userData = nullptr) const {
        if (!ui || ui->structSize < offsetof(MantleUiApi, showModalFormFields) + sizeof(ui->showModalFormFields) ||
            !ui->showModalFormFields) return 0;
        std::vector<std::vector<const char*>> optPtrStorage;
        optPtrStorage.resize(fields_.size());
        std::vector<MantleModalFormField> cFields;
        cFields.reserve(fields_.size());
        for (size_t i = 0; i < fields_.size(); ++i) {
            const auto& f = fields_[i];
            MantleModalFormField cf{};
            cf.type = f.type;
            cf.label = f.label.c_str();
            cf.placeholder = f.placeholder.empty() ? nullptr : f.placeholder.c_str();
            cf.defaultText = f.defaultText.empty() ? nullptr : f.defaultText.c_str();
            cf.defaultBool = f.defaultBool;
            cf.minVal = f.minVal;
            cf.maxVal = f.maxVal;
            cf.stepVal = f.stepVal;
            cf.defaultFloat = f.defaultFloat;
            if (!f.options.empty()) {
                optPtrStorage[i].reserve(f.options.size());
                for (const auto& o : f.options) optPtrStorage[i].push_back(o.c_str());
                cf.options = optPtrStorage[i].data();
                cf.optionCount = optPtrStorage[i].size();
            }
            cf.defaultIndex = f.defaultIndex;
            cFields.push_back(cf);
        }
        return ui->showModalFormFields(playerName.c_str(), title_.c_str(),
                                       cFields.empty() ? nullptr : cFields.data(), cFields.size(),
                                       cb, userData);
    }

    const std::string& title() const { return title_; }

private:
    struct FieldStorage {
        MantleModalFieldType type = MANTLE_MODAL_INPUT;
        std::string label;
        std::string placeholder;
        std::string defaultText;
        bool defaultBool = false;
        float minVal = 0.0f;
        float maxVal = 100.0f;
        float stepVal = 1.0f;
        float defaultFloat = 0.0f;
        std::vector<std::string> options;
        int32_t defaultIndex = 0;
    };
    std::string title_;
    std::vector<FieldStorage> fields_;
};

// ============================================================================
// Owned Value Structs & RAII Handles untuk 10 Domain Wrapper C++17
// ============================================================================

struct FormResponse {
    std::string playerName;
    bool cancelled = true;
    int32_t selection = -1;
    std::string responseJson;
};

struct HttpResponse {
    uint64_t requestId = 0;
    int32_t statusCode = 0;
    std::string headersJson;
    std::string body;
    std::string error;
    bool ok = false;
};

struct DbExecResult {
    bool ok = false;
    int64_t rowsAffected = 0;
    int64_t lastInsertId = 0;
    std::string error;
};

struct DbQueryResult {
    bool ok = false;
    std::string rowsJson;
    size_t rowCount = 0;
    std::string error;
};

struct ScoreEntry {
    std::string target;
    int32_t score = 0;
};

struct TeamInfo {
    std::string prefix;
    std::string suffix;
    bool friendlyFire = true;
};

struct BlockStateResult {
    std::string blockId;
    std::string statesJson;
};

struct WorldTimeInfo {
    int64_t absTick = 0;
    int32_t dayTick = 0;
};

struct LightLevelInfo {
    uint8_t skyLight = 0;
    uint8_t blockLight = 0;
};

struct Vec3d {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

struct Vec3f {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct TpsHistory {
    double tps10s = 0.0;
    double tps1m = 0.0;
    double tps5m = 0.0;
};

struct MemoryBreakdown {
    double privateMb = 0.0;
    double rssMb = 0.0;
    double peakMb = 0.0;
    double systemTotalMb = 0.0;
};

struct PacketStats {
    uint64_t inbound = 0;
    uint64_t outbound = 0;
};

namespace detail {

inline void collectStringVisitor(const char* val, void* ud) {
    if (val && ud) {
        static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
}

inline void collectScoreEntryVisitor(const char* target, int32_t score, void* ud) {
    if (target && ud) {
        static_cast<std::vector<ScoreEntry>*>(ud)->push_back({target, score});
    }
}

using FormCallbackFn = std::function<void(const FormResponse&)>;
inline void formResponseTrampoline(const char* playerName, bool cancelled, int32_t selection,
                                   const char* responseJson, void* ud) {
    std::unique_ptr<FormCallbackFn> fn(static_cast<FormCallbackFn*>(ud));
    if (!fn || !(*fn)) return;
    FormResponse resp{};
    resp.playerName = playerName ? playerName : "";
    resp.cancelled = cancelled;
    resp.selection = selection;
    resp.responseJson = responseJson ? responseJson : "";
    (*fn)(resp);
}

using HttpCallbackFn = std::function<void(const HttpResponse&)>;
inline void httpResponseTrampoline(const MantleHttpResponse* raw, void* ud) {
    std::unique_ptr<HttpCallbackFn> fn(static_cast<HttpCallbackFn*>(ud));
    if (!fn || !(*fn)) return;
    HttpResponse resp{};
    if (raw) {
        resp.requestId = raw->requestId;
        resp.statusCode = raw->statusCode;
        resp.headersJson = raw->headersJson ? raw->headersJson : "";
        if (raw->body && raw->bodySize > 0) {
            resp.body.assign(raw->body, raw->bodySize);
        } else if (raw->body) {
            resp.body = raw->body;
        }
        resp.error = raw->error ? raw->error : "";
        resp.ok = raw->ok;
    }
    (*fn)(resp);
}

using DbExecCallbackFn = std::function<void(const DbExecResult&)>;
inline void dbExecTrampoline(const MantleDbExecResult* raw, void* ud) {
    std::unique_ptr<DbExecCallbackFn> fn(static_cast<DbExecCallbackFn*>(ud));
    if (!fn || !(*fn)) return;
    DbExecResult res{};
    if (raw) {
        res.ok = raw->ok;
        res.rowsAffected = raw->rowsAffected;
        res.lastInsertId = raw->lastInsertId;
        res.error = raw->error ? raw->error : "";
    }
    (*fn)(res);
}

using DbQueryCallbackFn = std::function<void(const DbQueryResult&)>;
inline void dbQueryTrampoline(const MantleDbQueryResult* raw, void* ud) {
    std::unique_ptr<DbQueryCallbackFn> fn(static_cast<DbQueryCallbackFn*>(ud));
    if (!fn || !(*fn)) return;
    DbQueryResult res{};
    if (raw) {
        res.ok = raw->ok;
        res.rowsJson = raw->rowsJson ? raw->rowsJson : "";
        res.rowCount = raw->rowCount;
        res.error = raw->error ? raw->error : "";
    }
    (*fn)(res);
}

using BlockQueryCallbackFn = std::function<void(const std::string&, int32_t, int32_t, int32_t, const std::string&)>;
inline void blockQueryTrampoline(const char* dim, int32_t x, int32_t y, int32_t z,
                                 const char* blockId, void* ud) {
    std::unique_ptr<BlockQueryCallbackFn> fn(static_cast<BlockQueryCallbackFn*>(ud));
    if (!fn || !(*fn)) return;
    (*fn)(dim ? dim : "", x, y, z, blockId ? blockId : "");
}

using EntitiesQueryCallbackFn = std::function<void(const std::string&)>;
inline void entitiesQueryTrampoline(const char* entitiesJson, void* ud) {
    std::unique_ptr<EntitiesQueryCallbackFn> fn(static_cast<EntitiesQueryCallbackFn*>(ud));
    if (!fn || !(*fn)) return;
    (*fn)(entitiesJson ? entitiesJson : "[]");
}

using ScoreQueryCallbackFn = std::function<void(const std::string&, const std::string&, bool, int32_t)>;
inline void scoreQueryTrampoline(const char* objective, const char* target,
                                 bool found, int32_t score, void* ud) {
    std::unique_ptr<ScoreQueryCallbackFn> fn(static_cast<ScoreQueryCallbackFn*>(ud));
    if (!fn || !(*fn)) return;
    (*fn)(objective ? objective : "", target ? target : "", found, score);
}

} // namespace detail

// RAII Guard untuk thread-safe MantleChunkSnapshot
class ScopedChunkSnapshot {
public:
    ScopedChunkSnapshot() = default;
    ScopedChunkSnapshot(const MantleWorldApi* api, const MantleChunkSnapshot* snapshot)
        : api_(api), snapshot_(snapshot) {}
    ~ScopedChunkSnapshot() { reset(); }

    ScopedChunkSnapshot(const ScopedChunkSnapshot&) = delete;
    ScopedChunkSnapshot& operator=(const ScopedChunkSnapshot&) = delete;

    ScopedChunkSnapshot(ScopedChunkSnapshot&& other) noexcept
        : api_(other.api_), snapshot_(other.snapshot_) {
        other.api_ = nullptr;
        other.snapshot_ = nullptr;
    }

    ScopedChunkSnapshot& operator=(ScopedChunkSnapshot&& other) noexcept {
        if (this != &other) {
            reset();
            api_ = other.api_;
            snapshot_ = other.snapshot_;
            other.api_ = nullptr;
            other.snapshot_ = nullptr;
        }
        return *this;
    }

    void reset() {
        if (snapshot_ && api_ &&
            api_->structSize >= offsetof(MantleWorldApi, freeChunkSnapshot) + sizeof(api_->freeChunkSnapshot) &&
            api_->freeChunkSnapshot) {
            api_->freeChunkSnapshot(snapshot_);
        }
        api_ = nullptr;
        snapshot_ = nullptr;
    }

    const MantleChunkSnapshot* get() const { return snapshot_; }
    const MantleChunkSnapshot* operator->() const { return snapshot_; }
    explicit operator bool() const { return snapshot_ != nullptr; }

private:
    const MantleWorldApi* api_ = nullptr;
    const MantleChunkSnapshot* snapshot_ = nullptr;
};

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

// RAII Handle untuk Incoming Messenger Channel (BP/Cross-Plugin -> Plugin)
class ScopedIncomingChannel {
public:
    using Callback = std::function<void(const std::string& channel, const std::string& payload)>;

    ScopedIncomingChannel() = default;
    ScopedIncomingChannel(const MantleMessengerApi* api, uint64_t id,
                          std::unique_ptr<Callback> ownedCb = nullptr)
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
    std::unique_ptr<Callback> ownedCb_;
};

// RAII Handle untuk Virtual Chest / Virtual Container GUI
class ScopedVirtualChest {
public:
    using ClickCallback = std::function<void(MantleVirtualChestClickEvent&)>;
    using CloseCallback = std::function<void(uint64_t chestId, const std::string& playerName)>;

    struct CallbackState {
        ClickCallback onClick;
        CloseCallback onClose;
    };

    ScopedVirtualChest() = default;
    ScopedVirtualChest(const MantleUiApi* api, uint64_t chestId,
                       std::unique_ptr<CallbackState> state = nullptr)
        : api_(api), chestId_(chestId), state_(std::move(state)) {}
    ~ScopedVirtualChest() { close(); }

    ScopedVirtualChest(const ScopedVirtualChest&) = delete;
    ScopedVirtualChest& operator=(const ScopedVirtualChest&) = delete;

    ScopedVirtualChest(ScopedVirtualChest&& other) noexcept
        : api_(other.api_), chestId_(other.chestId_), state_(std::move(other.state_)) {
        other.api_ = nullptr;
        other.chestId_ = 0;
    }

    ScopedVirtualChest& operator=(ScopedVirtualChest&& other) noexcept {
        if (this != &other) {
            close();
            api_ = other.api_;
            chestId_ = other.chestId_;
            state_ = std::move(other.state_);
            other.api_ = nullptr;
            other.chestId_ = 0;
        }
        return *this;
    }

    bool updateSlot(int32_t slot, const MantleItemStack* item) const {
        if (chestId_ == 0 || !api_ ||
            api_->structSize < offsetof(MantleUiApi, updateVirtualChestSlot) + sizeof(api_->updateVirtualChestSlot) ||
            !api_->updateVirtualChestSlot) return false;
        return api_->updateVirtualChestSlot(chestId_, slot, item);
    }

    bool updateSlot(int32_t slot, const ItemStackBuilder& builder) const {
        MantleItemStack st = builder.build();
        return updateSlot(slot, &st);
    }

    bool clearSlot(int32_t slot) const {
        return updateSlot(slot, static_cast<const MantleItemStack*>(nullptr));
    }

    void close() {
        if (chestId_ != 0 && api_ &&
            api_->structSize >= offsetof(MantleUiApi, closeVirtualChest) + sizeof(api_->closeVirtualChest) &&
            api_->closeVirtualChest) {
            api_->closeVirtualChest(chestId_);
        }
        state_.reset();
        api_ = nullptr;
        chestId_ = 0;
    }

    uint64_t id() const { return chestId_; }
    explicit operator bool() const { return chestId_ != 0; }

private:
    const MantleUiApi* api_ = nullptr;
    uint64_t chestId_ = 0;
    std::unique_ptr<CallbackState> state_;
};

// Owned Parameter & Statement Helpers untuk Parameterized Queries & Transactions
class DbParam {
public:
    static DbParam null() { return DbParam(); }
    static DbParam i64(int64_t v) {
        DbParam p;
        p.type_ = MANTLE_DB_PARAM_INT64;
        p.intVal_ = v;
        return p;
    }
    static DbParam f64(double v) {
        DbParam p;
        p.type_ = MANTLE_DB_PARAM_DOUBLE;
        p.doubleVal_ = v;
        return p;
    }
    static DbParam text(std::string v) {
        DbParam p;
        p.type_ = MANTLE_DB_PARAM_TEXT;
        p.textVal_ = std::move(v);
        return p;
    }
    static DbParam blob(std::vector<uint8_t> v) {
        DbParam p;
        p.type_ = MANTLE_DB_PARAM_BLOB;
        p.blobVal_ = std::move(v);
        return p;
    }

    MantleDbParam toRaw() const noexcept {
        MantleDbParam raw{};
        raw.type = type_;
        raw.intVal = intVal_;
        raw.doubleVal = doubleVal_;
        raw.textVal = (type_ == MANTLE_DB_PARAM_TEXT) ? textVal_.c_str() : nullptr;
        raw.blobVal = (type_ == MANTLE_DB_PARAM_BLOB && !blobVal_.empty()) ? blobVal_.data() : nullptr;
        raw.blobSize = (type_ == MANTLE_DB_PARAM_BLOB) ? blobVal_.size() : 0;
        return raw;
    }

private:
    MantleDbParamType type_ = MANTLE_DB_PARAM_NULL;
    int64_t intVal_ = 0;
    double doubleVal_ = 0.0;
    std::string textVal_;
    std::vector<uint8_t> blobVal_;
};

struct DbStatement {
    std::string sql;
    std::vector<DbParam> params;
};

// RAII Handle untuk SQLite3 / MySQL Database Connection
class ScopedDatabase {
public:
    ScopedDatabase() = default;
    ScopedDatabase(const MantleDatabaseApi* api, uint64_t handle)
        : api_(api), handle_(handle) {}
    ~ScopedDatabase() { close(); }

    ScopedDatabase(const ScopedDatabase&) = delete;
    ScopedDatabase& operator=(const ScopedDatabase&) = delete;

    ScopedDatabase(ScopedDatabase&& other) noexcept
        : api_(other.api_), handle_(other.handle_) {
        other.api_ = nullptr;
        other.handle_ = 0;
    }

    ScopedDatabase& operator=(ScopedDatabase&& other) noexcept {
        if (this != &other) {
            close();
            api_ = other.api_;
            handle_ = other.handle_;
            other.api_ = nullptr;
            other.handle_ = 0;
        }
        return *this;
    }

    bool execAsync(const std::string& sql, MantleDbExecCallback cb = nullptr, void* userData = nullptr) const {
        if (handle_ == 0 || !api_ || !api_->execAsync) return false;
        return api_->execAsync(handle_, sql.c_str(), cb, userData);
    }

    bool execAsync(const std::string& sql, std::function<void(const DbExecResult&)> cb) const {
        if (handle_ == 0 || !api_ || !api_->execAsync) return false;
        if (!cb) return api_->execAsync(handle_, sql.c_str(), nullptr, nullptr);
        auto* heapFn = new detail::DbExecCallbackFn(std::move(cb));
        if (!api_->execAsync(handle_, sql.c_str(), &detail::dbExecTrampoline, heapFn)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool queryAsync(const std::string& sql, MantleDbQueryCallback cb, void* userData = nullptr) const {
        if (handle_ == 0 || !api_ || !api_->queryAsync) return false;
        return api_->queryAsync(handle_, sql.c_str(), cb, userData);
    }

    bool queryAsync(const std::string& sql, std::function<void(const DbQueryResult&)> cb) const {
        if (handle_ == 0 || !api_ || !api_->queryAsync || !cb) return false;
        auto* heapFn = new detail::DbQueryCallbackFn(std::move(cb));
        if (!api_->queryAsync(handle_, sql.c_str(), &detail::dbQueryTrampoline, heapFn)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool execParamsAsync(const std::string& sql, const std::vector<DbParam>& params,
                         std::function<void(const DbExecResult&)> cb = nullptr) const {
        if (handle_ == 0 || !api_ ||
            api_->structSize < offsetof(MantleDatabaseApi, execParamsAsync) + sizeof(api_->execParamsAsync) ||
            !api_->execParamsAsync) return false;
        std::vector<MantleDbParam> rawParams;
        rawParams.reserve(params.size());
        for (const auto& p : params) rawParams.push_back(p.toRaw());
        if (!cb) {
            return api_->execParamsAsync(handle_, sql.c_str(),
                                         rawParams.empty() ? nullptr : rawParams.data(), rawParams.size(),
                                         nullptr, nullptr);
        }
        auto* heapFn = new detail::DbExecCallbackFn(std::move(cb));
        if (!api_->execParamsAsync(handle_, sql.c_str(),
                                   rawParams.empty() ? nullptr : rawParams.data(), rawParams.size(),
                                   &detail::dbExecTrampoline, heapFn)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool queryParamsAsync(const std::string& sql, const std::vector<DbParam>& params,
                          std::function<void(const DbQueryResult&)> cb) const {
        if (handle_ == 0 || !api_ || !cb ||
            api_->structSize < offsetof(MantleDatabaseApi, queryParamsAsync) + sizeof(api_->queryParamsAsync) ||
            !api_->queryParamsAsync) return false;
        std::vector<MantleDbParam> rawParams;
        rawParams.reserve(params.size());
        for (const auto& p : params) rawParams.push_back(p.toRaw());
        auto* heapFn = new detail::DbQueryCallbackFn(std::move(cb));
        if (!api_->queryParamsAsync(handle_, sql.c_str(),
                                    rawParams.empty() ? nullptr : rawParams.data(), rawParams.size(),
                                    &detail::dbQueryTrampoline, heapFn)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool runTransactionAsync(const std::vector<DbStatement>& statements,
                             std::function<void(const DbExecResult&)> cb = nullptr) const {
        if (handle_ == 0 || !api_ || statements.empty() ||
            api_->structSize < offsetof(MantleDatabaseApi, runTransactionAsync) + sizeof(api_->runTransactionAsync) ||
            !api_->runTransactionAsync) return false;
        std::vector<std::vector<MantleDbParam>> paramStorage(statements.size());
        std::vector<MantleDbStatement> rawStmts;
        rawStmts.reserve(statements.size());
        for (size_t i = 0; i < statements.size(); ++i) {
            paramStorage[i].reserve(statements[i].params.size());
            for (const auto& p : statements[i].params) paramStorage[i].push_back(p.toRaw());
            rawStmts.push_back({statements[i].sql.c_str(),
                                paramStorage[i].empty() ? nullptr : paramStorage[i].data(),
                                paramStorage[i].size()});
        }
        if (!cb) {
            return api_->runTransactionAsync(handle_, rawStmts.data(), rawStmts.size(), nullptr, nullptr);
        }
        auto* heapFn = new detail::DbExecCallbackFn(std::move(cb));
        if (!api_->runTransactionAsync(handle_, rawStmts.data(), rawStmts.size(),
                                       &detail::dbExecTrampoline, heapFn)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    // Schema Migration Helper (PRAGMA user_version) untuk SQLite
    bool migrateAsync(int32_t targetVersion, const std::string& migrationSql,
                      std::function<void(const DbExecResult&)> cb = nullptr) const {
        if (handle_ == 0 || !api_ || targetVersion <= 0 || migrationSql.empty()) return false;
        const MantleDatabaseApi* apiCopy = api_;
        const uint64_t hCopy = handle_;
        return queryAsync("PRAGMA user_version;",
            [apiCopy, hCopy, targetVersion, migrationSql, cb = std::move(cb)](const DbQueryResult& q) mutable {
                if (!q.ok) {
                    if (cb) cb(DbExecResult{false, 0, 0, q.error});
                    return;
                }
                int32_t currentVer = 0;
                const size_t colon = q.rowsJson.find(':');
                if (colon != std::string::npos) {
                    size_t p = colon + 1;
                    while (p < q.rowsJson.size() && (q.rowsJson[p] == ' ' || q.rowsJson[p] == '"')) ++p;
                    currentVer = std::atoi(q.rowsJson.c_str() + p);
                }
                if (currentVer >= targetVersion) {
                    if (cb) cb(DbExecResult{true, 0, 0, ""});
                    return;
                }
                std::vector<DbStatement> stmts;
                stmts.push_back({migrationSql, {}});
                stmts.push_back({"PRAGMA user_version = " + std::to_string(targetVersion) + ";", {}});
                ScopedDatabase view(apiCopy, hCopy);
                const bool queued = view.runTransactionAsync(stmts, std::move(cb));
                // Lepas kepemilikan agar destructor view tidak menutup handle asli!
                view.release();
                (void)queued;
            });
    }

    bool setMainThreadCallbacks(bool deliverOnMainThread) const {
        if (handle_ == 0 || !api_ ||
            api_->structSize < offsetof(MantleDatabaseApi, setMainThreadCallbacks) + sizeof(api_->setMainThreadCallbacks) ||
            !api_->setMainThreadCallbacks) return false;
        return api_->setMainThreadCallbacks(handle_, deliverOnMainThread);
    }

    bool checkpoint() const {
        if (handle_ == 0 || !api_ ||
            api_->structSize < offsetof(MantleDatabaseApi, checkpoint) + sizeof(api_->checkpoint) ||
            !api_->checkpoint) return false;
        return api_->checkpoint(handle_);
    }

    size_t pendingQueryCount() const {
        if (handle_ == 0 || !api_ ||
            api_->structSize < offsetof(MantleDatabaseApi, getPendingQueryCount) + sizeof(api_->getPendingQueryCount) ||
            !api_->getPendingQueryCount) return 0;
        return api_->getPendingQueryCount(handle_);
    }

    bool isOpen() const {
        return handle_ != 0 && api_ && api_->isOpen && api_->isOpen(handle_);
    }

    std::string lastError() const {
        if (handle_ == 0 || !api_ || !api_->getLastError) return "";
        char buf[512]{};
        size_t n = api_->getLastError(handle_, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n) : std::string();
    }

    void close() {
        if (handle_ != 0 && api_ && api_->close) {
            api_->close(handle_);
        }
        api_ = nullptr;
        handle_ = 0;
    }

    uint64_t release() noexcept {
        uint64_t h = handle_;
        api_ = nullptr;
        handle_ = 0;
        return h;
    }

    uint64_t handle() const { return handle_; }
    explicit operator bool() const { return handle_ != 0; }

private:
    const MantleDatabaseApi* api_ = nullptr;
    uint64_t handle_ = 0;
};

// Fluent C++17 ActionForm Builder
class ActionFormBuilder {
public:
    explicit ActionFormBuilder(std::string title, std::string body = "")
        : title_(std::move(title)), body_(std::move(body)) {}

    ActionFormBuilder& title(std::string v) { title_ = std::move(v); return *this; }
    ActionFormBuilder& body(std::string v) { body_ = std::move(v); return *this; }
    ActionFormBuilder& addButton(std::string text, std::string iconPath = "") {
        buttons_.push_back({std::move(text), std::move(iconPath)});
        return *this;
    }

    uint64_t show(const MantleUiApi* ui, const std::string& playerName,
                  MantleFormResponseCallback cb, void* userData = nullptr) const {
        if (!ui || !ui->showActionForm) return 0;
        std::vector<MantleActionFormButton> cBtns;
        cBtns.reserve(buttons_.size());
        for (const auto& b : buttons_) {
            cBtns.push_back({b.text.c_str(), b.iconPath.empty() ? nullptr : b.iconPath.c_str()});
        }
        return ui->showActionForm(playerName.c_str(), title_.c_str(), body_.c_str(),
                                  cBtns.empty() ? nullptr : cBtns.data(), cBtns.size(),
                                  cb, userData);
    }

    uint64_t show(const MantleUiApi* ui, const std::string& playerName,
                  std::function<void(const FormResponse&)> cb) const {
        if (!ui || !ui->showActionForm) return 0;
        if (!cb) return show(ui, playerName, static_cast<MantleFormResponseCallback>(nullptr), nullptr);
        auto* heapFn = new detail::FormCallbackFn(std::move(cb));
        uint64_t id = show(ui, playerName, &detail::formResponseTrampoline, heapFn);
        if (id == 0) delete heapFn;
        return id;
    }

private:
    struct ButtonStorage {
        std::string text;
        std::string iconPath;
    };
    std::string title_;
    std::string body_;
    std::vector<ButtonStorage> buttons_;
};

// ============================================================================
// 10 Modular Domain Wrappers (World, Entity, Ui, Scoreboard, Messenger,
// Diagnostics, Packet, Recipe, Http, Database)
// ============================================================================

class WorldManager {
public:
    explicit WorldManager(const MantleWorldApi* api = nullptr) : api_(api) {}

    bool isNativeBlockAccessAvailable() const {
        return api_ && api_->isNativeBlockAccessAvailable && api_->isNativeBlockAccessAvailable();
    }

    std::optional<std::string> getBlock(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || !api_->getBlockSync) return std::nullopt;
        char buf[128]{};
        if (!api_->getBlockSync(dimension.c_str(), x, y, z, buf, sizeof(buf))) return std::nullopt;
        return std::string(buf);
    }

    bool setBlock(const std::string& dimension, int32_t x, int32_t y, int32_t z, const std::string& blockId) const {
        return api_ && api_->setBlockSync && api_->setBlockSync(dimension.c_str(), x, y, z, blockId.c_str());
    }

    int32_t fillBlocks(const std::string& dimension,
                       int32_t minX, int32_t minY, int32_t minZ,
                       int32_t maxX, int32_t maxY, int32_t maxZ,
                       const std::string& blockId) const {
        return (api_ && api_->fillBlocksSync)
            ? api_->fillBlocksSync(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, blockId.c_str())
            : 0;
    }

    bool queryBlockAsync(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                         std::function<void(const std::string& dim, int32_t bx, int32_t by, int32_t bz, const std::string& blockId)> cb) const {
        if (!api_ || !api_->queryBlockAsync || !cb) return false;
        auto* heapFn = new detail::BlockQueryCallbackFn(std::move(cb));
        if (!api_->queryBlockAsync(dimension.c_str(), x, y, z, &detail::blockQueryTrampoline, heapFn)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    std::optional<BlockStateResult> getBlockState(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBlockStateSync) + sizeof(api_->getBlockStateSync) ||
            !api_->getBlockStateSync) return std::nullopt;
        char idBuf[128]{};
        char stBuf[1024]{};
        if (!api_->getBlockStateSync(dimension.c_str(), x, y, z, idBuf, sizeof(idBuf), stBuf, sizeof(stBuf))) {
            return std::nullopt;
        }
        return BlockStateResult{idBuf, stBuf};
    }

    bool setBlockState(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                       const std::string& blockId, const std::string& statesJson = "") const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setBlockStateSync) + sizeof(api_->setBlockStateSync) ||
            !api_->setBlockStateSync) return false;
        return api_->setBlockStateSync(dimension.c_str(), x, y, z, blockId.c_str(),
                                       statesJson.empty() ? nullptr : statesJson.c_str());
    }

    int32_t setBlocksBatch(const std::string& dimension, const std::vector<MantleBlockPlacement>& placements) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setBlocksBatchSync) + sizeof(api_->setBlocksBatchSync) ||
            !api_->setBlocksBatchSync || placements.empty()) return 0;
        return api_->setBlocksBatchSync(dimension.c_str(), placements.data(), placements.size());
    }

    int32_t replaceBlocksInBox(const std::string& dimension,
                               int32_t minX, int32_t minY, int32_t minZ,
                               int32_t maxX, int32_t maxY, int32_t maxZ,
                               const std::string& fromBlockId, const std::string& toBlockId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, replaceBlocksInBoxSync) + sizeof(api_->replaceBlocksInBoxSync) ||
            !api_->replaceBlocksInBoxSync) return 0;
        return api_->replaceBlocksInBoxSync(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ,
                                            fromBlockId.c_str(), toBlockId.c_str());
    }

    int32_t countBlocksInBox(const std::string& dimension,
                             int32_t minX, int32_t minY, int32_t minZ,
                             int32_t maxX, int32_t maxY, int32_t maxZ,
                             const std::string& blockId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, countBlocksInBoxSync) + sizeof(api_->countBlocksInBoxSync) ||
            !api_->countBlocksInBoxSync) return 0;
        return api_->countBlocksInBoxSync(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, blockId.c_str());
    }

    std::optional<int32_t> getHighestBlockY(const std::string& dimension, int32_t x, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getHighestBlockY) + sizeof(api_->getHighestBlockY) ||
            !api_->getHighestBlockY) return std::nullopt;
        int32_t y = 0;
        if (!api_->getHighestBlockY(dimension.c_str(), x, z, &y)) return std::nullopt;
        return y;
    }

    bool isNativeChunkQueryAvailable() const {
        return api_ && api_->isNativeChunkQueryAvailable && api_->isNativeChunkQueryAvailable();
    }

    bool isChunkLoaded(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        return api_ && api_->isChunkLoaded && api_->isChunkLoaded(dimension.c_str(), chunkX, chunkZ);
    }

    bool areChunksLoaded(const std::string& dimension,
                         int32_t minChunkX, int32_t minChunkZ,
                         int32_t maxChunkX, int32_t maxChunkZ) const {
        return api_ && api_->areChunksLoaded &&
               api_->areChunksLoaded(dimension.c_str(), minChunkX, minChunkZ, maxChunkX, maxChunkZ);
    }

    bool isLocationLoaded(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isLocationLoaded) + sizeof(api_->isLocationLoaded) ||
            !api_->isLocationLoaded) return false;
        return api_->isLocationLoaded(dimension.c_str(), x, y, z);
    }

    ScopedChunkSnapshot getChunkSnapshot(const std::string& dimension, int32_t chunkX, int32_t chunkZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getChunkSnapshot) + sizeof(api_->getChunkSnapshot) ||
            !api_->getChunkSnapshot) return ScopedChunkSnapshot();
        return ScopedChunkSnapshot(api_, api_->getChunkSnapshot(dimension.c_str(), chunkX, chunkZ));
    }

    bool addPluginChunkTicket(const std::string& pluginName, const std::string& dimension,
                              int32_t cx, int32_t cz) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, addPluginChunkTicket) + sizeof(api_->addPluginChunkTicket) ||
            !api_->addPluginChunkTicket) return false;
        return api_->addPluginChunkTicket(pluginName.c_str(), dimension.c_str(), cx, cz);
    }

    bool removePluginChunkTicket(const std::string& pluginName, const std::string& dimension,
                                 int32_t cx, int32_t cz) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, removePluginChunkTicket) + sizeof(api_->removePluginChunkTicket) ||
            !api_->removePluginChunkTicket) return false;
        return api_->removePluginChunkTicket(pluginName.c_str(), dimension.c_str(), cx, cz);
    }

    std::vector<std::string> getDimensions() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getDimensionList) + sizeof(api_->getDimensionList) ||
            !api_->getDimensionList) return out;
        api_->getDimensionList(&detail::collectStringVisitor, &out);
        return out;
    }

    std::string getWorldFolderName() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getWorldFolderName) + sizeof(api_->getWorldFolderName) ||
            !api_->getWorldFolderName) return "";
        char buf[256]{};
        size_t n = api_->getWorldFolderName(buf, sizeof(buf));
        return n > 0 ? std::string(buf, n) : std::string();
    }

    int64_t getWorldSeed() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getWorldSeed) + sizeof(api_->getWorldSeed) ||
            !api_->getWorldSeed) return 0;
        return api_->getWorldSeed();
    }

    bool isSlimeChunk(int32_t chunkX, int32_t chunkZ) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isSlimeChunk) + sizeof(api_->isSlimeChunk) ||
            !api_->isSlimeChunk) return false;
        return api_->isSlimeChunk(chunkX, chunkZ);
    }

    std::optional<MantleSlotItem> getContainerItem(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                                                   int32_t slot) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getContainerItem) + sizeof(api_->getContainerItem) ||
            !api_->getContainerItem) return std::nullopt;
        MantleSlotItem item{};
        if (!api_->getContainerItem(dimension.c_str(), x, y, z, slot, &item)) return std::nullopt;
        return item;
    }

    bool setContainerItem(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                          int32_t slot, const MantleItemStack* item) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setContainerItem) + sizeof(api_->setContainerItem) ||
            !api_->setContainerItem) return false;
        return api_->setContainerItem(dimension.c_str(), x, y, z, slot, item);
    }

    bool setContainerItem(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                          int32_t slot, const ItemStackBuilder& builder) const {
        MantleItemStack st = builder.build();
        return setContainerItem(dimension, x, y, z, slot, &st);
    }

    std::vector<MantleSlotItem> getContainerItems(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                                                  size_t maxCount = 54) const {
        std::vector<MantleSlotItem> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getContainerItems) + sizeof(api_->getContainerItems) ||
            !api_->getContainerItems || maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getContainerItems(dimension.c_str(), x, y, z, out.data(), out.size());
        out.resize(n);
        return out;
    }

    std::optional<std::string> getSignText(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                                           bool backSide = false) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getSignText) + sizeof(api_->getSignText) ||
            !api_->getSignText) return std::nullopt;
        char buf[512]{};
        if (!api_->getSignText(dimension.c_str(), x, y, z, backSide, buf, sizeof(buf))) return std::nullopt;
        return std::string(buf);
    }

    bool setSignText(const std::string& dimension, int32_t x, int32_t y, int32_t z,
                     const std::string& text, bool backSide = false) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setSignText) + sizeof(api_->setSignText) ||
            !api_->setSignText) return false;
        return api_->setSignText(dimension.c_str(), x, y, z, backSide, text.c_str());
    }

    std::optional<WorldTimeInfo> getTime() const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getTime) + sizeof(api_->getTime) ||
            !api_->getTime) return std::nullopt;
        WorldTimeInfo info{};
        if (!api_->getTime(&info.absTick, &info.dayTick)) return std::nullopt;
        return info;
    }

    bool setTime(int32_t timeTicks) const {
        return api_ && api_->setTime && api_->setTime(timeTicks);
    }

    std::optional<std::string> getWeather(const std::string& dimension = "overworld") const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getWeather) + sizeof(api_->getWeather) ||
            !api_->getWeather) return std::nullopt;
        char buf[64]{};
        if (!api_->getWeather(dimension.c_str(), buf, sizeof(buf))) return std::nullopt;
        return std::string(buf);
    }

    bool setWeather(const std::string& weather, int32_t durationSec = 0) const {
        return api_ && api_->setWeather && api_->setWeather(weather.c_str(), durationSec);
    }

    std::optional<std::string> getGamerule(const std::string& ruleName) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getGamerule) + sizeof(api_->getGamerule) ||
            !api_->getGamerule) return std::nullopt;
        char buf[128]{};
        if (!api_->getGamerule(ruleName.c_str(), buf, sizeof(buf))) return std::nullopt;
        return std::string(buf);
    }

    bool setGamerule(const std::string& ruleName, const std::string& value) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setGamerule) + sizeof(api_->setGamerule) ||
            !api_->setGamerule) return false;
        return api_->setGamerule(ruleName.c_str(), value.c_str());
    }

    std::optional<std::string> getBiomeAt(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getBiomeAt) + sizeof(api_->getBiomeAt) ||
            !api_->getBiomeAt) return std::nullopt;
        char buf[128]{};
        if (!api_->getBiomeAt(dimension.c_str(), x, y, z, buf, sizeof(buf))) return std::nullopt;
        return std::string(buf);
    }

    std::optional<LightLevelInfo> getLightLevel(const std::string& dimension, int32_t x, int32_t y, int32_t z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getLightLevel) + sizeof(api_->getLightLevel) ||
            !api_->getLightLevel) return std::nullopt;
        LightLevelInfo info{};
        if (!api_->getLightLevel(dimension.c_str(), x, y, z, &info.skyLight, &info.blockLight)) return std::nullopt;
        return info;
    }

    std::optional<MantleWorldBorder> getWorldBorder(const std::string& dimension = "overworld") const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getWorldBorder) + sizeof(api_->getWorldBorder) ||
            !api_->getWorldBorder) return std::nullopt;
        MantleWorldBorder b{};
        if (!api_->getWorldBorder(dimension.c_str(), &b)) return std::nullopt;
        return b;
    }

    bool setWorldBorder(const std::string& dimension, const MantleWorldBorder& border) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setWorldBorder) + sizeof(api_->setWorldBorder) ||
            !api_->setWorldBorder) return false;
        return api_->setWorldBorder(dimension.c_str(), &border);
    }

    std::optional<Vec3d> getSpawnLocation(const std::string& dimension = "overworld") const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getSpawnLocation) + sizeof(api_->getSpawnLocation) ||
            !api_->getSpawnLocation) return std::nullopt;
        Vec3d pos{};
        if (!api_->getSpawnLocation(dimension.c_str(), &pos.x, &pos.y, &pos.z)) return std::nullopt;
        return pos;
    }

    bool setSpawnLocation(const std::string& dimension, double x, double y, double z) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setSpawnLocation) + sizeof(api_->setSpawnLocation) ||
            !api_->setSpawnLocation) return false;
        return api_->setSpawnLocation(dimension.c_str(), x, y, z);
    }

    std::optional<Vec3d> findNearestSafeLocation(const std::string& dimension, double x, double y, double z,
                                                 int32_t maxRadius = 16) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, findNearestSafeLocation) + sizeof(api_->findNearestSafeLocation) ||
            !api_->findNearestSafeLocation) return std::nullopt;
        Vec3d pos{};
        if (!api_->findNearestSafeLocation(dimension.c_str(), x, y, z, maxRadius, &pos.x, &pos.y, &pos.z)) {
            return std::nullopt;
        }
        return pos;
    }

    std::optional<MantleBlockRaycastHit> raycastBlock(const std::string& dimension,
                                                      double ox, double oy, double oz,
                                                      double dx, double dy, double dz,
                                                      double maxDistance, bool includeFluids = false) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, raycastBlock) + sizeof(api_->raycastBlock) ||
            !api_->raycastBlock) return std::nullopt;
        MantleBlockRaycastHit hit{};
        if (!api_->raycastBlock(dimension.c_str(), ox, oy, oz, dx, dy, dz, maxDistance, includeFluids, &hit) || !hit.hit) {
            return std::nullopt;
        }
        return hit;
    }

    std::optional<MantleEntityRaycastHit> raycastEntity(const std::string& dimension,
                                                        double ox, double oy, double oz,
                                                        double dx, double dy, double dz,
                                                        double maxDistance, int64_t ignoreEntityId = 0) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, raycastEntity) + sizeof(api_->raycastEntity) ||
            !api_->raycastEntity) return std::nullopt;
        MantleEntityRaycastHit hit{};
        if (!api_->raycastEntity(dimension.c_str(), ox, oy, oz, dx, dy, dz, maxDistance, ignoreEntityId, &hit) || !hit.hit) {
            return std::nullopt;
        }
        return hit;
    }

    int64_t dropItem(const std::string& dimension, double x, double y, double z, const MantleItemStack& item) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, dropItem) + sizeof(api_->dropItem) ||
            !api_->dropItem) return 0;
        return api_->dropItem(dimension.c_str(), x, y, z, &item);
    }

    int64_t dropItem(const std::string& dimension, double x, double y, double z, const ItemStackBuilder& builder) const {
        MantleItemStack st = builder.build();
        return dropItem(dimension, x, y, z, st);
    }

    bool createExplosion(const std::string& dimension, double x, double y, double z,
                         float radius, bool causesFire = false, bool breaksBlocks = true) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, createExplosion) + sizeof(api_->createExplosion) ||
            !api_->createExplosion) return false;
        return api_->createExplosion(dimension.c_str(), x, y, z, radius, causesFire, breaksBlocks);
    }

    bool playSoundAt(const std::string& dimension, const std::string& soundId,
                     double x, double y, double z, float volume = 1.0f, float pitch = 1.0f) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, playSoundAt) + sizeof(api_->playSoundAt) ||
            !api_->playSoundAt) return false;
        return api_->playSoundAt(dimension.c_str(), soundId.c_str(), x, y, z, volume, pitch);
    }

    bool spawnParticle(const std::string& dimension, const std::string& particleId,
                       double x, double y, double z) const {
        return api_ && api_->spawnParticle && api_->spawnParticle(dimension.c_str(), particleId.c_str(), x, y, z);
    }

    bool strikeLightning(const std::string& dimension, double x, double y, double z, bool effectOnly = false) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, strikeLightning) + sizeof(api_->strikeLightning) ||
            !api_->strikeLightning) return false;
        return api_->strikeLightning(dimension.c_str(), x, y, z, effectOnly);
    }

    bool saveAll(bool flush = true) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, saveAll) + sizeof(api_->saveAll) ||
            !api_->saveAll) return false;
        return api_->saveAll(flush);
    }

    bool setPvpEnabled(const std::string& dimension, bool enabled) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, setPvpEnabled) + sizeof(api_->setPvpEnabled) ||
            !api_->setPvpEnabled) return false;
        return api_->setPvpEnabled(dimension.c_str(), enabled);
    }

    bool isPvpEnabled(const std::string& dimension = "overworld") const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, isPvpEnabled) + sizeof(api_->isPvpEnabled) ||
            !api_->isPvpEnabled) return true;
        return api_->isPvpEnabled(dimension.c_str());
    }

    std::vector<MantlePlayerState> getPlayersInDimension(const std::string& dimension, size_t maxCount = 256) const {
        std::vector<MantlePlayerState> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getPlayersInDimension) + sizeof(api_->getPlayersInDimension) ||
            !api_->getPlayersInDimension || maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getPlayersInDimension(dimension.c_str(), out.data(), out.size());
        out.resize(n);
        return out;
    }

    std::vector<MantlePlayerState> getNearbyPlayers(const std::string& dimension, double x, double y, double z,
                                                    double radius, size_t maxCount = 64) const {
        std::vector<MantlePlayerState> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getNearbyPlayers) + sizeof(api_->getNearbyPlayers) ||
            !api_->getNearbyPlayers || maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getNearbyPlayers(dimension.c_str(), x, y, z, radius, out.data(), out.size());
        out.resize(n);
        return out;
    }

    std::optional<MantlePlayerState> getNearestPlayer(const std::string& dimension, double x, double y, double z,
                                                      double maxRadius = 128.0) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getNearestPlayer) + sizeof(api_->getNearestPlayer) ||
            !api_->getNearestPlayer) return std::nullopt;
        MantlePlayerState st{};
        if (!api_->getNearestPlayer(dimension.c_str(), x, y, z, maxRadius, &st)) return std::nullopt;
        return st;
    }

    std::vector<MantleEntitySnapshot> getEntitiesInAABB(const std::string& dimension,
                                                        double minX, double minY, double minZ,
                                                        double maxX, double maxY, double maxZ,
                                                        size_t maxCount = 256) const {
        std::vector<MantleEntitySnapshot> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getEntitiesInAABB) + sizeof(api_->getEntitiesInAABB) ||
            !api_->getEntitiesInAABB || maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getEntitiesInAABB(dimension.c_str(), minX, minY, minZ, maxX, maxY, maxZ, out.data(), out.size());
        out.resize(n);
        return out;
    }

    std::vector<MantleEntitySnapshot> getEntitiesByType(const std::string& dimension, const std::string& typeId,
                                                        size_t maxCount = 256) const {
        std::vector<MantleEntitySnapshot> out;
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, getEntitiesByType) + sizeof(api_->getEntitiesByType) ||
            !api_->getEntitiesByType || maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getEntitiesByType(dimension.c_str(), typeId.c_str(), out.data(), out.size());
        out.resize(n);
        return out;
    }

    bool sendFakeBlock(const std::string& playerName, int32_t x, int32_t y, int32_t z,
                       const std::string& blockId, const std::string& statesJson = "") const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, sendFakeBlock) + sizeof(api_->sendFakeBlock) ||
            !api_->sendFakeBlock) return false;
        return api_->sendFakeBlock(playerName.c_str(), x, y, z, blockId.c_str(),
                                   statesJson.empty() ? nullptr : statesJson.c_str());
    }

    bool clearFakeBlocks(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, clearFakeBlocks) + sizeof(api_->clearFakeBlocks) ||
            !api_->clearFakeBlocks) return false;
        return api_->clearFakeBlocks(playerName.c_str());
    }

    int64_t spawnFakeEntity(const std::string& playerName, const std::string& entityTypeId,
                            double x, double y, double z, float yaw = 0.0f, float pitch = 0.0f,
                            const std::string& nameTag = "") const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, spawnFakeEntity) + sizeof(api_->spawnFakeEntity) ||
            !api_->spawnFakeEntity) return 0;
        return api_->spawnFakeEntity(playerName.c_str(), entityTypeId.c_str(), x, y, z, yaw, pitch,
                                     nameTag.empty() ? nullptr : nameTag.c_str());
    }

    bool updateFakeEntity(const std::string& playerName, int64_t fakeEntityId,
                          double x, double y, double z, float yaw = 0.0f, float pitch = 0.0f,
                          const std::string& nameTag = "") const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, updateFakeEntity) + sizeof(api_->updateFakeEntity) ||
            !api_->updateFakeEntity) return false;
        return api_->updateFakeEntity(playerName.c_str(), fakeEntityId, x, y, z, yaw, pitch,
                                      nameTag.empty() ? nullptr : nameTag.c_str());
    }

    bool removeFakeEntity(const std::string& playerName, int64_t fakeEntityId) const {
        if (!api_ || api_->structSize < offsetof(MantleWorldApi, removeFakeEntity) + sizeof(api_->removeFakeEntity) ||
            !api_->removeFakeEntity) return false;
        return api_->removeFakeEntity(playerName.c_str(), fakeEntityId);
    }

    bool registerCustomDimension(const std::string& dimensionId, int32_t numericId = -1) const {
        if (!api_ ||
            api_->structSize < offsetof(MantleWorldApi, registerCustomDimension) +
                                   sizeof(api_->registerCustomDimension) ||
            !api_->registerCustomDimension) return false;
        return api_->registerCustomDimension(dimensionId.c_str(), numericId);
    }

    bool unregisterCustomDimension(const std::string& dimensionId) const {
        if (!api_ ||
            api_->structSize < offsetof(MantleWorldApi, unregisterCustomDimension) +
                                   sizeof(api_->unregisterCustomDimension) ||
            !api_->unregisterCustomDimension) return false;
        return api_->unregisterCustomDimension(dimensionId.c_str());
    }

    int32_t getDimensionNumericId(const std::string& dimensionId) const {
        if (!api_ ||
            api_->structSize < offsetof(MantleWorldApi, getDimensionNumericId) +
                                   sizeof(api_->getDimensionNumericId) ||
            !api_->getDimensionNumericId) return -1;
        return api_->getDimensionNumericId(dimensionId.c_str());
    }

    #include "detail/WorldManagerExt.hpp"

    const MantleWorldApi* raw() const { return api_; }
    const MantleWorldApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleWorldApi* api_ = nullptr;
};

class EntityManager {
public:
    explicit EntityManager(const MantleEntityApi* api = nullptr) : api_(api) {}

    int64_t spawn(const std::string& dimension, const std::string& entityTypeId,
                  double x, double y, double z, const std::string& nameTag = "") const {
        if (!api_ || !api_->spawn) return 0;
        return api_->spawn(dimension.c_str(), entityTypeId.c_str(), x, y, z,
                           nameTag.empty() ? nullptr : nameTag.c_str());
    }

    bool remove(int64_t uniqueId) const {
        return remove(std::to_string(uniqueId));
    }

    bool remove(const std::string& entityId) const {
        return api_ && api_->remove && api_->remove(entityId.c_str());
    }

    bool setNameTag(int64_t uniqueId, const std::string& nameTag) const {
        return setNameTag(std::to_string(uniqueId), nameTag);
    }

    bool setNameTag(const std::string& entityId, const std::string& nameTag) const {
        return api_ && api_->setNameTag && api_->setNameTag(entityId.c_str(), nameTag.c_str());
    }

    bool teleport(int64_t uniqueId, const std::string& dimension, double x, double y, double z) const {
        return teleport(std::to_string(uniqueId), dimension, x, y, z);
    }

    bool teleport(const std::string& entityId, const std::string& dimension, double x, double y, double z) const {
        return api_ && api_->teleport && api_->teleport(entityId.c_str(), dimension.c_str(), x, y, z);
    }

    std::vector<MantleEntitySnapshot> queryInRadius(const std::string& dimension, double x, double y, double z,
                                                    double radius, size_t maxCount = 128) const {
        std::vector<MantleEntitySnapshot> out;
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, queryInRadiusSync) + sizeof(api_->queryInRadiusSync) ||
            !api_->queryInRadiusSync || maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->queryInRadiusSync(dimension.c_str(), x, y, z, radius, out.data(), out.size());
        out.resize(n);
        return out;
    }

    bool queryInRadiusAsync(const std::string& dimension, double x, double y, double z, double radius,
                            std::function<void(const std::string& entitiesJson)> cb) const {
        if (!api_ || !api_->queryInRadius || !cb) return false;
        auto* heapFn = new detail::EntitiesQueryCallbackFn(std::move(cb));
        if (!api_->queryInRadius(dimension.c_str(), x, y, z, radius, &detail::entitiesQueryTrampoline, heapFn)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    std::optional<MantleEntitySnapshot> getState(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityState) + sizeof(api_->getEntityState) ||
            !api_->getEntityState) return std::nullopt;
        MantleEntitySnapshot snap{};
        if (!api_->getEntityState(uniqueId, &snap)) return std::nullopt;
        return snap;
    }

    bool isValid(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntityValid) + sizeof(api_->isEntityValid) ||
            !api_->isEntityValid) return false;
        return api_->isEntityValid(uniqueId);
    }

    bool isAlive(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, isEntityAlive) + sizeof(api_->isEntityAlive) ||
            !api_->isEntityAlive) return false;
        return api_->isEntityAlive(uniqueId);
    }

    std::optional<float> getAttribute(int64_t uniqueId, const std::string& attributeName) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getAttribute) + sizeof(api_->getAttribute) ||
            !api_->getAttribute) return std::nullopt;
        float val = 0.0f;
        if (!api_->getAttribute(uniqueId, attributeName.c_str(), &val)) return std::nullopt;
        return val;
    }

    bool setAttribute(int64_t uniqueId, const std::string& attributeName, float value) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setAttribute) + sizeof(api_->setAttribute) ||
            !api_->setAttribute) return false;
        return api_->setAttribute(uniqueId, attributeName.c_str(), value);
    }

    bool setHealth(int64_t uniqueId, float health) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityHealth) + sizeof(api_->setEntityHealth) ||
            !api_->setEntityHealth) return false;
        return api_->setEntityHealth(uniqueId, health);
    }

    bool setMaxHealth(int64_t uniqueId, float maxHealth) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityMaxHealth) + sizeof(api_->setEntityMaxHealth) ||
            !api_->setEntityMaxHealth) return false;
        return api_->setEntityMaxHealth(uniqueId, maxHealth);
    }

    bool damage(int64_t uniqueId, float amount, const std::string& cause = "entity_attack",
                int64_t attackerUniqueId = 0) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, damageEntity) + sizeof(api_->damageEntity) ||
            !api_->damageEntity) return false;
        return api_->damageEntity(uniqueId, amount, cause.c_str(), attackerUniqueId);
    }

    bool setAI(int64_t uniqueId, bool enabled) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setAI) + sizeof(api_->setAI) ||
            !api_->setAI) return false;
        return api_->setAI(uniqueId, enabled);
    }

    bool hasAI(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, hasAI) + sizeof(api_->hasAI) ||
            !api_->hasAI) return false;
        return api_->hasAI(uniqueId);
    }

    bool setGravity(int64_t uniqueId, bool enabled) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setGravity) + sizeof(api_->setGravity) ||
            !api_->setGravity) return false;
        return api_->setGravity(uniqueId, enabled);
    }

    bool setSilent(int64_t uniqueId, bool silent) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setSilent) + sizeof(api_->setSilent) ||
            !api_->setSilent) return false;
        return api_->setSilent(uniqueId, silent);
    }

    bool setVelocity(int64_t uniqueId, float vx, float vy, float vz) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setVelocity) + sizeof(api_->setVelocity) ||
            !api_->setVelocity) return false;
        return api_->setVelocity(uniqueId, vx, vy, vz);
    }

    std::optional<Vec3f> getVelocity(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getVelocity) + sizeof(api_->getVelocity) ||
            !api_->getVelocity) return std::nullopt;
        Vec3f v{};
        if (!api_->getVelocity(uniqueId, &v.x, &v.y, &v.z)) return std::nullopt;
        return v;
    }

    bool applyImpulse(int64_t uniqueId, float vx, float vy, float vz) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, applyImpulse) + sizeof(api_->applyImpulse) ||
            !api_->applyImpulse) return false;
        return api_->applyImpulse(uniqueId, vx, vy, vz);
    }

    bool lookAt(int64_t uniqueId, double x, double y, double z) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, lookAt) + sizeof(api_->lookAt) ||
            !api_->lookAt) return false;
        return api_->lookAt(uniqueId, x, y, z);
    }

    bool setPersistent(int64_t uniqueId, bool persistent) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setPersistent) + sizeof(api_->setPersistent) ||
            !api_->setPersistent) return false;
        return api_->setPersistent(uniqueId, persistent);
    }

    bool setInvulnerable(int64_t uniqueId, bool invulnerable) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setInvulnerable) + sizeof(api_->setInvulnerable) ||
            !api_->setInvulnerable) return false;
        return api_->setInvulnerable(uniqueId, invulnerable);
    }

    bool setInvisible(int64_t uniqueId, bool invisible) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setInvisible) + sizeof(api_->setInvisible) ||
            !api_->setInvisible) return false;
        return api_->setInvisible(uniqueId, invisible);
    }

    bool setScale(int64_t uniqueId, float scale) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityScale) + sizeof(api_->setEntityScale) ||
            !api_->setEntityScale) return false;
        return api_->setEntityScale(uniqueId, scale);
    }

    bool addEffect(int64_t uniqueId, const std::string& effectId, int32_t durationSec,
                   int32_t amplifier = 0, bool showParticles = true) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, addEntityEffect) + sizeof(api_->addEntityEffect) ||
            !api_->addEntityEffect) return false;
        return api_->addEntityEffect(uniqueId, effectId.c_str(), durationSec, amplifier, showParticles);
    }

    bool removeEffect(int64_t uniqueId, const std::string& effectId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, removeEntityEffect) + sizeof(api_->removeEntityEffect) ||
            !api_->removeEntityEffect) return false;
        return api_->removeEntityEffect(uniqueId, effectId.c_str());
    }

    bool clearEffects(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, clearEntityEffects) + sizeof(api_->clearEntityEffects) ||
            !api_->clearEntityEffects) return false;
        return api_->clearEntityEffects(uniqueId);
    }

    std::vector<MantleEffectInfo> getEffects(int64_t uniqueId, size_t maxCount = 32) const {
        std::vector<MantleEffectInfo> out;
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityEffects) + sizeof(api_->getEntityEffects) ||
            !api_->getEntityEffects || maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getEntityEffects(uniqueId, out.data(), out.size());
        out.resize(n);
        return out;
    }

    bool setEquipment(int64_t uniqueId, MantleEquipmentSlot slot, const MantleItemStack* item) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityEquipment) + sizeof(api_->setEntityEquipment) ||
            !api_->setEntityEquipment) return false;
        return api_->setEntityEquipment(uniqueId, slot, item);
    }

    bool setEquipment(int64_t uniqueId, MantleEquipmentSlot slot, const ItemStackBuilder& builder) const {
        MantleItemStack st = builder.build();
        return setEquipment(uniqueId, slot, &st);
    }

    std::optional<MantleSlotItem> getEquipment(int64_t uniqueId, MantleEquipmentSlot slot) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityEquipment) + sizeof(api_->getEntityEquipment) ||
            !api_->getEntityEquipment) return std::nullopt;
        MantleSlotItem item{};
        if (!api_->getEntityEquipment(uniqueId, slot, &item)) return std::nullopt;
        return item;
    }

    bool addTag(int64_t uniqueId, const std::string& tag) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, addScoreboardTag) + sizeof(api_->addScoreboardTag) ||
            !api_->addScoreboardTag) return false;
        return api_->addScoreboardTag(uniqueId, tag.c_str());
    }

    bool removeTag(int64_t uniqueId, const std::string& tag) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, removeScoreboardTag) + sizeof(api_->removeScoreboardTag) ||
            !api_->removeScoreboardTag) return false;
        return api_->removeScoreboardTag(uniqueId, tag.c_str());
    }

    bool hasTag(int64_t uniqueId, const std::string& tag) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, hasScoreboardTag) + sizeof(api_->hasScoreboardTag) ||
            !api_->hasScoreboardTag) return false;
        return api_->hasScoreboardTag(uniqueId, tag.c_str());
    }

    std::vector<int64_t> getPassengers(int64_t uniqueId, size_t maxCount = 16) const {
        std::vector<int64_t> out;
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getPassengers) + sizeof(api_->getPassengers) ||
            !api_->getPassengers || maxCount == 0) return out;
        out.resize(maxCount);
        size_t n = api_->getPassengers(uniqueId, out.data(), out.size());
        out.resize(n);
        return out;
    }

    bool triggerEvent(int64_t uniqueId, const std::string& eventName) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, triggerEntityEvent) + sizeof(api_->triggerEntityEvent) ||
            !api_->triggerEntityEvent) return false;
        return api_->triggerEntityEvent(uniqueId, eventName.c_str());
    }

    bool playAnimation(int64_t uniqueId, const std::string& animation,
                       const std::string& controller = "", float blendOutTime = 0.0f) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, playAnimation) + sizeof(api_->playAnimation) ||
            !api_->playAnimation) return false;
        return api_->playAnimation(uniqueId, animation.c_str(),
                                   controller.empty() ? nullptr : controller.c_str(), blendOutTime);
    }

    int64_t launchProjectile(int64_t shooterId, const std::string& projectileTypeId,
                             float vx, float vy, float vz) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, launchProjectile) + sizeof(api_->launchProjectile) ||
            !api_->launchProjectile) return 0;
        return api_->launchProjectile(shooterId, projectileTypeId.c_str(), vx, vy, vz);
    }

    std::optional<std::string> getNbt(int64_t uniqueId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, getEntityNbt) + sizeof(api_->getEntityNbt) ||
            !api_->getEntityNbt) return std::nullopt;
        char buf[8192]{};
        size_t n = api_->getEntityNbt(uniqueId, buf, sizeof(buf));
        if (n == 0) return std::nullopt;
        return std::string(buf, n);
    }

    bool setNbt(int64_t uniqueId, const std::string& nbtBase64) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, setEntityNbt) + sizeof(api_->setEntityNbt) ||
            !api_->setEntityNbt) return false;
        return api_->setEntityNbt(uniqueId, nbtBase64.c_str());
    }

    int64_t spawnFloatingText(const std::string& dimension, double x, double y, double z,
                              const std::string& text, const std::string& viewerOrEmpty = "") const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, spawnFloatingText) + sizeof(api_->spawnFloatingText) ||
            !api_->spawnFloatingText) return 0;
        return api_->spawnFloatingText(viewerOrEmpty.empty() ? nullptr : viewerOrEmpty.c_str(),
                                       dimension.c_str(), x, y, z, text.c_str());
    }

    bool updateFloatingText(int64_t holoId, const std::string& text) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, updateFloatingText) + sizeof(api_->updateFloatingText) ||
            !api_->updateFloatingText) return false;
        return api_->updateFloatingText(holoId, text.c_str());
    }

    bool removeFloatingText(int64_t holoId) const {
        if (!api_ || api_->structSize < offsetof(MantleEntityApi, removeFloatingText) + sizeof(api_->removeFloatingText) ||
            !api_->removeFloatingText) return false;
        return api_->removeFloatingText(holoId);
    }

    #include "detail/EntityManagerExt.hpp"

    const MantleEntityApi* raw() const { return api_; }
    const MantleEntityApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleEntityApi* api_ = nullptr;
};

class UiManager {
public:
    explicit UiManager(const MantleUiApi* api = nullptr) : api_(api) {}

    bool isNativeUiPacketsAvailable() const {
        return api_ && api_->isNativeUiPacketsAvailable && api_->isNativeUiPacketsAvailable();
    }

    uint64_t showActionForm(const std::string& playerName, const ActionFormBuilder& builder,
                            std::function<void(const FormResponse&)> cb) const {
        return builder.show(api_, playerName, std::move(cb));
    }

    uint64_t showActionForm(const std::string& playerName, const ActionFormBuilder& builder,
                            MantleFormResponseCallback cb, void* userData = nullptr) const {
        return builder.show(api_, playerName, cb, userData);
    }

    uint64_t showMessageForm(const std::string& playerName, const std::string& title, const std::string& body,
                             const std::string& button1, const std::string& button2,
                             std::function<void(const FormResponse&)> cb) const {
        if (!api_ || !api_->showMessageForm) return 0;
        if (!cb) {
            return api_->showMessageForm(playerName.c_str(), title.c_str(), body.c_str(),
                                         button1.c_str(), button2.c_str(), nullptr, nullptr);
        }
        auto* heapFn = new detail::FormCallbackFn(std::move(cb));
        uint64_t id = api_->showMessageForm(playerName.c_str(), title.c_str(), body.c_str(),
                                            button1.c_str(), button2.c_str(),
                                            &detail::formResponseTrampoline, heapFn);
        if (id == 0) delete heapFn;
        return id;
    }

    uint64_t showModalForm(const std::string& playerName, const ModalFormBuilder& builder,
                           std::function<void(const FormResponse&)> cb) const {
        if (!api_) return 0;
        if (!cb) return builder.show(api_, playerName, nullptr, nullptr);
        auto* heapFn = new detail::FormCallbackFn(std::move(cb));
        uint64_t id = builder.show(api_, playerName, &detail::formResponseTrampoline, heapFn);
        if (id == 0) delete heapFn;
        return id;
    }

    uint64_t showModalForm(const std::string& playerName, const std::string& title, const std::string& fieldsJson,
                           std::function<void(const FormResponse&)> cb) const {
        if (!api_ || !api_->showModalForm) return 0;
        if (!cb) {
            return api_->showModalForm(playerName.c_str(), title.c_str(), fieldsJson.c_str(), nullptr, nullptr);
        }
        auto* heapFn = new detail::FormCallbackFn(std::move(cb));
        uint64_t id = api_->showModalForm(playerName.c_str(), title.c_str(), fieldsJson.c_str(),
                                          &detail::formResponseTrampoline, heapFn);
        if (id == 0) delete heapFn;
        return id;
    }

    bool isFormPending(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, isFormPending) + sizeof(api_->isFormPending) ||
            !api_->isFormPending) return false;
        return api_->isFormPending(playerName.c_str());
    }

    bool setBossBar(const std::string& playerName, const std::string& barId, const std::string& title,
                    float percent, MantleBossBarColor color = MANTLE_BOSSBAR_PURPLE) const {
        return api_ && api_->setBossBar &&
               api_->setBossBar(playerName.c_str(), barId.c_str(), title.c_str(), percent, color);
    }

    bool removeBossBar(const std::string& playerName, const std::string& barId) const {
        return api_ && api_->removeBossBar && api_->removeBossBar(playerName.c_str(), barId.c_str());
    }

    bool setBossBarGlobal(const std::string& barId, const std::string& title,
                          float percent, MantleBossBarColor color = MANTLE_BOSSBAR_PURPLE) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, setBossBarGlobal) + sizeof(api_->setBossBarGlobal) ||
            !api_->setBossBarGlobal) return false;
        return api_->setBossBarGlobal(barId.c_str(), title.c_str(), percent, color);
    }

    bool removeBossBarGlobal(const std::string& barId) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, removeBossBarGlobal) + sizeof(api_->removeBossBarGlobal) ||
            !api_->removeBossBarGlobal) return false;
        return api_->removeBossBarGlobal(barId.c_str());
    }

    bool updateBossBarPercent(const std::string& barId, float percent) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, updateBossBarPercent) + sizeof(api_->updateBossBarPercent) ||
            !api_->updateBossBarPercent) return false;
        return api_->updateBossBarPercent(barId.c_str(), percent);
    }

    bool updateBossBarTitle(const std::string& barId, const std::string& title) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, updateBossBarTitle) + sizeof(api_->updateBossBarTitle) ||
            !api_->updateBossBarTitle) return false;
        return api_->updateBossBarTitle(barId.c_str(), title.c_str());
    }

    bool setCameraFade(const std::string& playerName, float fadeInSec, float holdSec, float fadeOutSec,
                       uint8_t r, uint8_t g, uint8_t b) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, setCameraFade) + sizeof(api_->setCameraFade) ||
            !api_->setCameraFade) return false;
        return api_->setCameraFade(playerName.c_str(), fadeInSec, holdSec, fadeOutSec, r, g, b);
    }

    bool setCameraPreset(const std::string& playerName, const std::string& presetId,
                         const std::string& optionsJson = "") const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, setCameraPreset) + sizeof(api_->setCameraPreset) ||
            !api_->setCameraPreset) return false;
        return api_->setCameraPreset(playerName.c_str(), presetId.c_str(),
                                     optionsJson.empty() ? nullptr : optionsJson.c_str());
    }

    bool cameraShake(const std::string& playerName, float intensity, float durationSec,
                     const std::string& shakeType = "positional") const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, cameraShake) + sizeof(api_->cameraShake) ||
            !api_->cameraShake) return false;
        return api_->cameraShake(playerName.c_str(), intensity, durationSec, shakeType.c_str());
    }

    bool clearCamera(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, clearCamera) + sizeof(api_->clearCamera) ||
            !api_->clearCamera) return false;
        return api_->clearCamera(playerName.c_str());
    }

    bool pushFog(const std::string& playerName, const std::string& fogId, const std::string& userProvidedId) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, pushFog) + sizeof(api_->pushFog) ||
            !api_->pushFog) return false;
        return api_->pushFog(playerName.c_str(), fogId.c_str(), userProvidedId.c_str());
    }

    bool popFog(const std::string& playerName, const std::string& userProvidedId) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, popFog) + sizeof(api_->popFog) ||
            !api_->popFog) return false;
        return api_->popFog(playerName.c_str(), userProvidedId.c_str());
    }

    bool clearFog(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, clearFog) + sizeof(api_->clearFog) ||
            !api_->clearFog) return false;
        return api_->clearFog(playerName.c_str());
    }

    bool setHudVisibility(const std::string& playerName, uint32_t hudElementMask, bool visible) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, setHudVisibility) + sizeof(api_->setHudVisibility) ||
            !api_->setHudVisibility) return false;
        return api_->setHudVisibility(playerName.c_str(), hudElementMask, visible);
    }

    bool broadcastToast(const std::string& title, const std::string& body) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, broadcastToast) + sizeof(api_->broadcastToast) ||
            !api_->broadcastToast) return false;
        return api_->broadcastToast(title.c_str(), body.c_str());
    }

    bool sendMiniActionBar(const std::string& playerName, const std::string& miniText) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, sendMiniActionBar) + sizeof(api_->sendMiniActionBar) ||
            !api_->sendMiniActionBar) return false;
        return api_->sendMiniActionBar(playerName.c_str(), miniText.c_str());
    }

    ScopedVirtualChest openVirtualChest(const std::string& playerName, const std::string& title, int32_t size,
                                        const std::vector<ItemStackBuilder>& initialItems,
                                        ScopedVirtualChest::ClickCallback onClick,
                                        ScopedVirtualChest::CloseCallback onClose = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, openVirtualChest) + sizeof(api_->openVirtualChest) ||
            !api_->openVirtualChest) return ScopedVirtualChest();
        std::vector<MantleItemStack> cItems;
        cItems.reserve(initialItems.size());
        for (const auto& b : initialItems) cItems.push_back(b.build());

        auto state = std::make_unique<ScopedVirtualChest::CallbackState>();
        state->onClick = std::move(onClick);
        state->onClose = std::move(onClose);

        uint64_t id = api_->openVirtualChest(
            playerName.c_str(), title.c_str(), size,
            cItems.empty() ? nullptr : cItems.data(), cItems.size(),
            state->onClick ? &virtualChestClickTrampoline : nullptr,
            state->onClose ? &virtualChestCloseTrampoline : nullptr,
            state.get());
        if (id == 0) return ScopedVirtualChest();
        return ScopedVirtualChest(api_, id, std::move(state));
    }

    ScopedVirtualChest openVirtualContainer(const std::string& playerName, const std::string& containerType,
                                            const std::string& title, int32_t size,
                                            const std::vector<ItemStackBuilder>& initialItems,
                                            ScopedVirtualChest::ClickCallback onClick,
                                            ScopedVirtualChest::CloseCallback onClose = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, openVirtualContainer) + sizeof(api_->openVirtualContainer) ||
            !api_->openVirtualContainer) return ScopedVirtualChest();
        std::vector<MantleItemStack> cItems;
        cItems.reserve(initialItems.size());
        for (const auto& b : initialItems) cItems.push_back(b.build());

        auto state = std::make_unique<ScopedVirtualChest::CallbackState>();
        state->onClick = std::move(onClick);
        state->onClose = std::move(onClose);

        uint64_t id = api_->openVirtualContainer(
            playerName.c_str(), containerType.c_str(), title.c_str(), size,
            cItems.empty() ? nullptr : cItems.data(), cItems.size(),
            state->onClick ? &virtualChestClickTrampoline : nullptr,
            state->onClose ? &virtualChestCloseTrampoline : nullptr,
            state.get());
        if (id == 0) return ScopedVirtualChest();
        return ScopedVirtualChest(api_, id, std::move(state));
    }

    bool openVirtualWorkbench(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, openVirtualWorkbench) + sizeof(api_->openVirtualWorkbench) ||
            !api_->openVirtualWorkbench) return false;
        return api_->openVirtualWorkbench(playerName.c_str());
    }

    bool openVirtualAnvil(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, openVirtualAnvil) + sizeof(api_->openVirtualAnvil) ||
            !api_->openVirtualAnvil) return false;
        return api_->openVirtualAnvil(playerName.c_str());
    }

    bool openSignEditor(const std::string& playerName, int32_t x, int32_t y, int32_t z, bool backSide = false) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, openSignEditor) + sizeof(api_->openSignEditor) ||
            !api_->openSignEditor) return false;
        return api_->openSignEditor(playerName.c_str(), x, y, z, backSide);
    }

    bool openNpcDialogue(const std::string& playerName, int64_t entityId, const std::string& scene,
                         const std::string& title, const std::string& body,
                         const std::string& buttonsJson = "[]") const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, openNpcDialogue) + sizeof(api_->openNpcDialogue) ||
            !api_->openNpcDialogue) return false;
        return api_->openNpcDialogue(playerName.c_str(), entityId, scene.c_str(),
                                     title.c_str(), body.c_str(), buttonsJson.c_str());
    }

    #include "detail/UiManagerExt.hpp"

    const MantleUiApi* raw() const { return api_; }
    const MantleUiApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    static void virtualChestClickTrampoline(MantleVirtualChestClickEvent* ev, void* ud) {
        if (!ev || !ud) return;
        auto* st = static_cast<ScopedVirtualChest::CallbackState*>(ud);
        if (st->onClick) st->onClick(*ev);
    }

    static void virtualChestCloseTrampoline(uint64_t chestId, const char* playerName, void* ud) {
        if (!ud) return;
        auto* st = static_cast<ScopedVirtualChest::CallbackState*>(ud);
        if (st->onClose) st->onClose(chestId, playerName ? playerName : "");
    }

    const MantleUiApi* api_ = nullptr;
};

class ScoreboardManager {
public:
    explicit ScoreboardManager(const MantleScoreboardApi* api = nullptr) : api_(api) {}

    bool isNativePacketsAvailable() const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, isNativeScoreboardPacketsAvailable) + sizeof(api_->isNativeScoreboardPacketsAvailable) ||
            !api_->isNativeScoreboardPacketsAvailable) return false;
        return api_->isNativeScoreboardPacketsAvailable();
    }

    bool setSidebar(const std::string& playerName, const std::string& title,
                    const std::vector<std::string>& lines) const {
        if (!api_ || !api_->setSidebar) return false;
        std::vector<const char*> ptrs;
        ptrs.reserve(lines.size());
        for (const auto& l : lines) ptrs.push_back(l.c_str());
        return api_->setSidebar(playerName.c_str(), title.c_str(),
                                ptrs.empty() ? nullptr : ptrs.data(), ptrs.size());
    }

    bool updateSidebarLine(const std::string& playerName, int32_t lineIndex, const std::string& text) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, updateSidebarLine) + sizeof(api_->updateSidebarLine) ||
            !api_->updateSidebarLine) return false;
        return api_->updateSidebarLine(playerName.c_str(), lineIndex, text.c_str());
    }

    bool clearSidebar(const std::string& playerName) const {
        return api_ && api_->clearSidebar && api_->clearSidebar(playerName.c_str());
    }

    bool setBelowName(const std::string& objective, const std::string& displayName) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, setBelowName) + sizeof(api_->setBelowName) ||
            !api_->setBelowName) return false;
        return api_->setBelowName(objective.c_str(), displayName.c_str());
    }

    bool clearBelowName() const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, clearBelowName) + sizeof(api_->clearBelowName) ||
            !api_->clearBelowName) return false;
        return api_->clearBelowName();
    }

    bool setListScore(const std::string& objective, const std::string& displayName, bool ascending = false) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, setListScore) + sizeof(api_->setListScore) ||
            !api_->setListScore) return false;
        return api_->setListScore(objective.c_str(), displayName.c_str(), ascending);
    }

    bool createObjective(const std::string& objective, const std::string& displayName = "") const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, createObjective) + sizeof(api_->createObjective) ||
            !api_->createObjective) return false;
        return api_->createObjective(objective.c_str(),
                                     displayName.empty() ? objective.c_str() : displayName.c_str());
    }

    bool removeObjective(const std::string& objective) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, removeObjective) + sizeof(api_->removeObjective) ||
            !api_->removeObjective) return false;
        return api_->removeObjective(objective.c_str());
    }

    std::vector<std::string> getObjectives() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, getObjectiveList) + sizeof(api_->getObjectiveList) ||
            !api_->getObjectiveList) return out;
        api_->getObjectiveList(&detail::collectStringVisitor, &out);
        return out;
    }

    bool setScore(const std::string& objective, const std::string& target, int32_t score) const {
        return api_ && api_->setScore && api_->setScore(objective.c_str(), target.c_str(), score);
    }

    bool addScore(const std::string& objective, const std::string& target, int32_t delta) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, addScore) + sizeof(api_->addScore) ||
            !api_->addScore) return false;
        return api_->addScore(objective.c_str(), target.c_str(), delta);
    }

    bool resetScore(const std::string& objective, const std::string& target) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, resetScore) + sizeof(api_->resetScore) ||
            !api_->resetScore) return false;
        return api_->resetScore(objective.c_str(), target.c_str());
    }

    std::optional<int32_t> getScore(const std::string& objective, const std::string& target) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, getScoreSync) + sizeof(api_->getScoreSync) ||
            !api_->getScoreSync) return std::nullopt;
        int32_t val = 0;
        if (!api_->getScoreSync(objective.c_str(), target.c_str(), &val)) return std::nullopt;
        return val;
    }

    bool queryScoreAsync(const std::string& objective, const std::string& target,
                         std::function<void(const std::string& obj, const std::string& tgt, bool found, int32_t score)> cb) const {
        if (!api_ || !api_->queryScore || !cb) return false;
        auto* heapFn = new detail::ScoreQueryCallbackFn(std::move(cb));
        if (!api_->queryScore(objective.c_str(), target.c_str(), &detail::scoreQueryTrampoline, heapFn)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    std::vector<ScoreEntry> getObjectiveScores(const std::string& objective) const {
        std::vector<ScoreEntry> out;
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, getObjectiveScores) + sizeof(api_->getObjectiveScores) ||
            !api_->getObjectiveScores) return out;
        api_->getObjectiveScores(objective.c_str(), &detail::collectScoreEntryVisitor, &out);
        return out;
    }

    bool createTeam(const std::string& teamName, const std::string& prefix = "",
                    const std::string& suffix = "", bool friendlyFire = true) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, createTeam) + sizeof(api_->createTeam) ||
            !api_->createTeam) return false;
        return api_->createTeam(teamName.c_str(), prefix.c_str(), suffix.c_str(), friendlyFire);
    }

    bool removeTeam(const std::string& teamName) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, removeTeam) + sizeof(api_->removeTeam) ||
            !api_->removeTeam) return false;
        return api_->removeTeam(teamName.c_str());
    }

    bool addTeamEntry(const std::string& teamName, const std::string& entry) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, addTeamEntry) + sizeof(api_->addTeamEntry) ||
            !api_->addTeamEntry) return false;
        return api_->addTeamEntry(teamName.c_str(), entry.c_str());
    }

    bool removeTeamEntry(const std::string& teamName, const std::string& entry) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, removeTeamEntry) + sizeof(api_->removeTeamEntry) ||
            !api_->removeTeamEntry) return false;
        return api_->removeTeamEntry(teamName.c_str(), entry.c_str());
    }

    std::vector<std::string> getTeamEntries(const std::string& teamName) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, getTeamEntries) + sizeof(api_->getTeamEntries) ||
            !api_->getTeamEntries) return out;
        api_->getTeamEntries(teamName.c_str(), &detail::collectStringVisitor, &out);
        return out;
    }

    std::optional<TeamInfo> getTeamInfo(const std::string& teamName) const {
        if (!api_ || api_->structSize < offsetof(MantleScoreboardApi, getTeamInfo) + sizeof(api_->getTeamInfo) ||
            !api_->getTeamInfo) return std::nullopt;
        char prefixBuf[128]{};
        char suffixBuf[128]{};
        bool ff = true;
        if (!api_->getTeamInfo(teamName.c_str(), prefixBuf, sizeof(prefixBuf), suffixBuf, sizeof(suffixBuf), &ff)) {
            return std::nullopt;
        }
        return TeamInfo{prefixBuf, suffixBuf, ff};
    }

    #include "detail/ScoreboardManagerExt.hpp"

    const MantleScoreboardApi* raw() const { return api_; }
    const MantleScoreboardApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleScoreboardApi* api_ = nullptr;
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
        auto owned = std::make_unique<ScopedIncomingChannel::Callback>(std::move(cb));
        uint64_t id = api_->registerIncomingChannel(channel.c_str(), &incomingTrampoline, owned.get());
        if (id == 0) return ScopedIncomingChannel();
        return ScopedIncomingChannel(api_, id, std::move(owned));
    }

    bool sendCrossPluginMessage(const std::string& targetPlugin, const std::string& channel,
                                const std::string& payload) const {
        if (!api_ || api_->structSize < offsetof(MantleMessengerApi, sendCrossPluginMessage) + sizeof(api_->sendCrossPluginMessage) ||
            !api_->sendCrossPluginMessage) return false;
        return api_->sendCrossPluginMessage(targetPlugin.c_str(), channel.c_str(), payload.data(), payload.size());
    }

    std::vector<std::string> listRegisteredChannels() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleMessengerApi, listRegisteredChannels) + sizeof(api_->listRegisteredChannels) ||
            !api_->listRegisteredChannels) return out;
        api_->listRegisteredChannels(&detail::collectStringVisitor, &out);
        return out;
    }

    bool isChannelRegistered(const std::string& channel) const {
        if (!api_ || api_->structSize < offsetof(MantleMessengerApi, isChannelRegistered) + sizeof(api_->isChannelRegistered) ||
            !api_->isChannelRegistered) return false;
        return api_->isChannelRegistered(channel.c_str());
    }

    const MantleMessengerApi* raw() const { return api_; }
    const MantleMessengerApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    static void incomingTrampoline(const char* channel, const char* payload, void* ud) {
        if (!ud) return;
        auto* fn = static_cast<ScopedIncomingChannel::Callback*>(ud);
        if (*fn) (*fn)(channel ? channel : "", payload ? payload : "");
    }

    const MantleMessengerApi* api_ = nullptr;
};

class DiagnosticsManager {
public:
    explicit DiagnosticsManager(const MantleDiagnosticsApi* api = nullptr) : api_(api) {}

    MantleStatsSnapshot getStats() const {
        MantleStatsSnapshot st{};
        if (api_ && api_->getStats) api_->getStats(&st);
        return st;
    }

    bool triggerMemoryTrim() const {
        return api_ && api_->triggerMemoryTrim && api_->triggerMemoryTrim();
    }

    std::string latestWorldJson() const {
        if (!api_ || !api_->getLatestWorldJson) return "";
        char buf[65536]{};
        size_t n = api_->getLatestWorldJson(buf, sizeof(buf));
        return n > 0 ? std::string(buf, n) : std::string();
    }

    bool setServerMotd(const std::string& motd, const std::string& subMotd = "") const {
        return api_ && api_->setServerMotd &&
               api_->setServerMotd(motd.c_str(), subMotd.empty() ? nullptr : subMotd.c_str());
    }

    bool setMaxPlayers(int32_t maxPlayers) const {
        return api_ && api_->setMaxPlayers && api_->setMaxPlayers(maxPlayers);
    }

    int32_t maxPlayers() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getMaxPlayers) + sizeof(api_->getMaxPlayers) ||
            !api_->getMaxPlayers) return 0;
        return api_->getMaxPlayers();
    }

    std::string getPluginDataDir(const std::string& pluginName) const {
        if (!api_ || !api_->getPluginDataDir) return "";
        char buf[512]{};
        const char* p = api_->getPluginDataDir(pluginName.c_str(), buf, sizeof(buf));
        return p ? std::string(p) : std::string();
    }

    std::string resolveSafePluginPath(const std::string& pluginName, const std::string& relPath) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, resolveSafePluginPath) + sizeof(api_->resolveSafePluginPath) ||
            !api_->resolveSafePluginPath) return "";
        char buf[512]{};
        const char* p = api_->resolveSafePluginPath(pluginName.c_str(), relPath.c_str(), buf, sizeof(buf));
        return p ? std::string(p) : std::string();
    }

    std::string ensurePluginSubDir(const std::string& pluginName, const std::string& relSubDir) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, ensurePluginSubDir) + sizeof(api_->ensurePluginSubDir) ||
            !api_->ensurePluginSubDir) return "";
        char buf[512]{};
        const char* p = api_->ensurePluginSubDir(pluginName.c_str(), relSubDir.c_str(), buf, sizeof(buf));
        return p ? std::string(p) : std::string();
    }

    bool hasCapability(MantleCapability cap) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, hasCapability) + sizeof(api_->hasCapability) ||
            !api_->hasCapability) return false;
        return api_->hasCapability(cap);
    }

    bool shutdown(const std::string& reason = "") const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, shutdown) + sizeof(api_->shutdown) ||
            !api_->shutdown) return false;
        return api_->shutdown(reason.empty() ? nullptr : reason.c_str());
    }

    std::string bdsVersion() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getBdsVersion) + sizeof(api_->getBdsVersion) ||
            !api_->getBdsVersion) return "";
        char buf[64]{};
        size_t n = api_->getBdsVersion(buf, sizeof(buf));
        return n > 0 ? std::string(buf, n) : std::string();
    }

    ScopedProfileSpan profileSpan(const std::string& pluginName, const std::string& spanName) const {
        return ScopedProfileSpan(api_, pluginName, spanName);
    }

    std::optional<TpsHistory> tpsHistory() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getTpsHistory) + sizeof(api_->getTpsHistory) ||
            !api_->getTpsHistory) return std::nullopt;
        TpsHistory h{};
        if (!api_->getTpsHistory(&h.tps10s, &h.tps1m, &h.tps5m)) return std::nullopt;
        return h;
    }

    std::optional<std::string> serverProperty(const std::string& key) const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getServerProperty) + sizeof(api_->getServerProperty) ||
            !api_->getServerProperty) return std::nullopt;
        char buf[256]{};
        size_t n = api_->getServerProperty(key.c_str(), buf, sizeof(buf));
        if (n == 0) return std::nullopt;
        return std::string(buf, n);
    }

    int32_t onlinePlayerCount() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getOnlinePlayerCount) + sizeof(api_->getOnlinePlayerCount) ||
            !api_->getOnlinePlayerCount) return 0;
        return api_->getOnlinePlayerCount();
    }

    bool isServerStopping() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, isServerStopping) + sizeof(api_->isServerStopping) ||
            !api_->isServerStopping) return false;
        return api_->isServerStopping();
    }

    std::optional<MemoryBreakdown> memoryBreakdown() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, getMemoryBreakdown) + sizeof(api_->getMemoryBreakdown) ||
            !api_->getMemoryBreakdown) return std::nullopt;
        MemoryBreakdown m{};
        if (!api_->getMemoryBreakdown(&m.privateMb, &m.rssMb, &m.peakMb, &m.systemTotalMb)) return std::nullopt;
        return m;
    }

    std::vector<std::string> listActiveHooks() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, listActiveHooks) + sizeof(api_->listActiveHooks) ||
            !api_->listActiveHooks) return out;
        api_->listActiveHooks(&detail::collectStringVisitor, &out);
        return out;
    }

    bool isProfilerRunning() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, isProfilerRunning) + sizeof(api_->isProfilerRunning) ||
            !api_->isProfilerRunning) return false;
        return api_->isProfilerRunning();
    }

    bool isAntiXrayEnabled() const {
        if (!api_ || api_->structSize < offsetof(MantleDiagnosticsApi, isAntiXrayEnabled) + sizeof(api_->isAntiXrayEnabled) ||
            !api_->isAntiXrayEnabled) return false;
        return api_->isAntiXrayEnabled();
    }

    #include "detail/DiagnosticsManagerExt.hpp"

    const MantleDiagnosticsApi* raw() const { return api_; }
    const MantleDiagnosticsApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleDiagnosticsApi* api_ = nullptr;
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
        if (!api_ || api_->structSize < offsetof(MantlePacketApi, sendRawPacket) + sizeof(api_->sendRawPacket) ||
            !api_->sendRawPacket) return false;
        return api_->sendRawPacket(playerName.c_str(), packetId,
                                   payload.empty() ? nullptr : payload.data(), payload.size());
    }

    bool broadcastRawPacket(int32_t packetId, const std::vector<uint8_t>& payload) const {
        if (!api_ || api_->structSize < offsetof(MantlePacketApi, broadcastRawPacket) + sizeof(api_->broadcastRawPacket) ||
            !api_->broadcastRawPacket) return false;
        return api_->broadcastRawPacket(packetId,
                                        payload.empty() ? nullptr : payload.data(), payload.size());
    }

    bool flushPlayerNetwork(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantlePacketApi, flushPlayerNetwork) + sizeof(api_->flushPlayerNetwork) ||
            !api_->flushPlayerNetwork) return false;
        return api_->flushPlayerNetwork(playerName.c_str());
    }

    std::optional<PacketStats> getPacketStats(int32_t packetId) const {
        if (!api_ || api_->structSize < offsetof(MantlePacketApi, getPacketStats) + sizeof(api_->getPacketStats) ||
            !api_->getPacketStats) return std::nullopt;
        PacketStats st{};
        if (!api_->getPacketStats(packetId, &st.inbound, &st.outbound)) return std::nullopt;
        return st;
    }

    size_t registeredListenerCount(int32_t packetId = -1) const {
        if (!api_ || api_->structSize < offsetof(MantlePacketApi, getRegisteredPacketListenerCount) + sizeof(api_->getRegisteredPacketListenerCount) ||
            !api_->getRegisteredPacketListenerCount) return 0;
        return api_->getRegisteredPacketListenerCount(packetId);
    }

    size_t clearPluginListeners(const std::string& pluginName) const {
        if (!api_ || api_->structSize < offsetof(MantlePacketApi, clearPluginPacketListeners) + sizeof(api_->clearPluginPacketListeners) ||
            !api_->clearPluginPacketListeners) return 0;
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

class RecipeManager {
public:
    explicit RecipeManager(const MantleRecipeApi* api = nullptr) : api_(api) {}

    bool addShaped(const MantleShapedRecipe& recipe) const {
        return api_ && api_->addShapedRecipe && api_->addShapedRecipe(&recipe);
    }

    bool addShapeless(const MantleShapelessRecipe& recipe) const {
        return api_ && api_->addShapelessRecipe && api_->addShapelessRecipe(&recipe);
    }

    bool addFurnace(const MantleFurnaceRecipe& recipe) const {
        return api_ && api_->addFurnaceRecipe && api_->addFurnaceRecipe(&recipe);
    }

    bool addSmithing(const std::string& recipeId, const std::string& baseItem,
                     const std::string& additionItem, const std::string& templateItem,
                     const std::string& resultItem) const {
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, addSmithingRecipe) + sizeof(api_->addSmithingRecipe) ||
            !api_->addSmithingRecipe) return false;
        return api_->addSmithingRecipe(recipeId.c_str(), baseItem.c_str(), additionItem.c_str(),
                                       templateItem.c_str(), resultItem.c_str());
    }

    bool addStonecutter(const std::string& recipeId, const std::string& inputItem,
                        const std::string& resultItem, int32_t resultCount = 1) const {
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, addStonecutterRecipe) + sizeof(api_->addStonecutterRecipe) ||
            !api_->addStonecutterRecipe) return false;
        return api_->addStonecutterRecipe(recipeId.c_str(), inputItem.c_str(), resultItem.c_str(), resultCount);
    }

    bool addBrewing(const std::string& recipeId, const std::string& inputItem,
                    const std::string& reagentItem, const std::string& outputItem) const {
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, addBrewingRecipe) + sizeof(api_->addBrewingRecipe) ||
            !api_->addBrewingRecipe) return false;
        return api_->addBrewingRecipe(recipeId.c_str(), inputItem.c_str(), reagentItem.c_str(), outputItem.c_str());
    }

    bool remove(const std::string& recipeId) const {
        return api_ && api_->removeRecipe && api_->removeRecipe(recipeId.c_str());
    }

    bool syncToPlayer(const std::string& playerName) const {
        return api_ && api_->syncRecipesToPlayer && api_->syncRecipesToPlayer(playerName.c_str());
    }

    std::vector<std::string> getRecipesForItem(const std::string& itemId) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, getRecipesForItem) + sizeof(api_->getRecipesForItem) ||
            !api_->getRecipesForItem) return out;
        api_->getRecipesForItem(itemId.c_str(), &detail::collectStringVisitor, &out);
        return out;
    }

    std::vector<std::string> getAllRecipes() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, getAllRecipes) + sizeof(api_->getAllRecipes) ||
            !api_->getAllRecipes) return out;
        api_->getAllRecipes(&detail::collectStringVisitor, &out);
        return out;
    }

    size_t clearCustomRecipes() const {
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, clearCustomRecipes) + sizeof(api_->clearCustomRecipes) ||
            !api_->clearCustomRecipes) return 0;
        return api_->clearCustomRecipes();
    }

    bool disableVanilla(const std::string& recipeId) const {
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, disableVanillaRecipe) + sizeof(api_->disableVanillaRecipe) ||
            !api_->disableVanillaRecipe) return false;
        return api_->disableVanillaRecipe(recipeId.c_str());
    }

    bool restoreVanilla(const std::string& recipeId) const {
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, restoreVanillaRecipe) + sizeof(api_->restoreVanillaRecipe) ||
            !api_->restoreVanillaRecipe) return false;
        return api_->restoreVanillaRecipe(recipeId.c_str());
    }

    bool discover(const std::string& playerName, const std::string& recipeId) const {
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, discoverRecipe) + sizeof(api_->discoverRecipe) ||
            !api_->discoverRecipe) return false;
        return api_->discoverRecipe(playerName.c_str(), recipeId.c_str());
    }

    bool undiscover(const std::string& playerName, const std::string& recipeId) const {
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, undiscoverRecipe) + sizeof(api_->undiscoverRecipe) ||
            !api_->undiscoverRecipe) return false;
        return api_->undiscoverRecipe(playerName.c_str(), recipeId.c_str());
    }

    bool hasRecipe(const std::string& recipeId) const {
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, hasRecipe) + sizeof(api_->hasRecipe) ||
            !api_->hasRecipe) return false;
        return api_->hasRecipe(recipeId.c_str());
    }

    size_t customRecipeCount() const {
        if (!api_ || api_->structSize < offsetof(MantleRecipeApi, getCustomRecipeCount) + sizeof(api_->getCustomRecipeCount) ||
            !api_->getCustomRecipeCount) return 0;
        return api_->getCustomRecipeCount();
    }

    const MantleRecipeApi* raw() const { return api_; }
    const MantleRecipeApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleRecipeApi* api_ = nullptr;
};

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
                                      timeoutMs, nullptr, nullptr);
        }
        auto* heapFn = new detail::HttpCallbackFn(std::move(cb));
        uint64_t id = api_->requestAsync(method.c_str(), url.c_str(),
                                         headersJson.empty() ? nullptr : headersJson.c_str(),
                                         body.empty() ? nullptr : body.c_str(),
                                         timeoutMs, &detail::httpResponseTrampoline, heapFn);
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

    const MantleHttpApi* raw() const { return api_; }
    const MantleHttpApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleHttpApi* api_ = nullptr;
};

class DatabaseManager {
public:
    explicit DatabaseManager(const MantleDatabaseApi* api = nullptr) : api_(api) {}

    ScopedDatabase open(const std::string& pluginName, const std::string& fileName) const {
        if (!api_ || !api_->open) return ScopedDatabase();
        uint64_t h = api_->open(pluginName.c_str(), fileName.c_str());
        return ScopedDatabase(api_, h);
    }

    ScopedDatabase openMysql(const std::string& host, uint16_t port,
                             const std::string& user, const std::string& password,
                             const std::string& database, uint32_t poolSize = 4,
                             uint32_t timeoutSec = 5) const {
        if (!api_ ||
            api_->structSize < offsetof(MantleDatabaseApi, openMysql) + sizeof(api_->openMysql) ||
            !api_->openMysql) return ScopedDatabase();
        MantleMysqlConfig cfg{};
        cfg.host = host.c_str();
        cfg.port = port;
        cfg.user = user.c_str();
        cfg.password = password.c_str();
        cfg.database = database.c_str();
        cfg.poolSize = poolSize;
        cfg.timeoutSec = timeoutSec;
        return ScopedDatabase(api_, api_->openMysql(&cfg));
    }

    bool isMysqlDriverAvailable() const {
        if (!api_ ||
            api_->structSize < offsetof(MantleDatabaseApi, isMysqlDriverAvailable) + sizeof(api_->isMysqlDriverAvailable) ||
            !api_->isMysqlDriverAvailable) return false;
        return api_->isMysqlDriverAvailable();
    }

    bool execAsync(uint64_t handle, const std::string& sql,
                   std::function<void(const DbExecResult&)> cb = nullptr) const {
        if (handle == 0 || !api_ || !api_->execAsync) return false;
        if (!cb) return api_->execAsync(handle, sql.c_str(), nullptr, nullptr);
        auto* heapFn = new detail::DbExecCallbackFn(std::move(cb));
        if (!api_->execAsync(handle, sql.c_str(), &detail::dbExecTrampoline, heapFn)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool queryAsync(uint64_t handle, const std::string& sql,
                    std::function<void(const DbQueryResult&)> cb) const {
        if (handle == 0 || !api_ || !api_->queryAsync || !cb) return false;
        auto* heapFn = new detail::DbQueryCallbackFn(std::move(cb));
        if (!api_->queryAsync(handle, sql.c_str(), &detail::dbQueryTrampoline, heapFn)) {
            delete heapFn;
            return false;
        }
        return true;
    }

    bool close(uint64_t handle) const {
        return api_ && api_->close && api_->close(handle);
    }

    bool isOpen(uint64_t handle) const {
        return api_ && api_->isOpen && api_->isOpen(handle);
    }

    std::string lastError(uint64_t handle) const {
        if (handle == 0 || !api_ || !api_->getLastError) return "";
        char buf[512]{};
        size_t n = api_->getLastError(handle, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n) : std::string();
    }

    const MantleDatabaseApi* raw() const { return api_; }
    const MantleDatabaseApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleDatabaseApi* api_ = nullptr;
};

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

    const MantleWebSocketApi* raw() const { return api_; }
    const MantleWebSocketApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleWebSocketApi* api_ = nullptr;
};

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
        return api_ && api_->structSize >= offsetof(MantleHttpServerApi, start) + sizeof(api_->start) &&
               api_->start && api_->start(bindAddress.c_str(), port);
    }
    bool stop() const {
        return api_ && api_->structSize >= offsetof(MantleHttpServerApi, stop) + sizeof(api_->stop) &&
               api_->stop && api_->stop();
    }
    bool isRunning() const {
        return api_ && api_->structSize >= offsetof(MantleHttpServerApi, isRunning) + sizeof(api_->isRunning) &&
               api_->isRunning && api_->isRunning();
    }
    uint16_t port() const {
        return (api_ && api_->structSize >= offsetof(MantleHttpServerApi, getPort) + sizeof(api_->getPort) &&
                api_->getPort) ? api_->getPort() : 0;
    }

    ScopedHttpRoute registerRoute(const std::string& method, const std::string& pathPattern,
                                  ScopedHttpRoute::Callback cb,
                                  bool requireAuth = false,
                                  bool runOnMainThread = false) const {
        if (!api_ || api_->structSize < offsetof(MantleHttpServerApi, registerRoute) + sizeof(api_->registerRoute) ||
            !api_->registerRoute || !cb) {
            return ScopedHttpRoute();
        }
        return registerRouteInternal(method, pathPattern, std::move(cb), requireAuth, runOnMainThread);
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
        return api_ && api_->structSize >= offsetof(MantleHttpServerApi, unregisterRoute) + sizeof(api_->unregisterRoute) &&
               api_->unregisterRoute && api_->unregisterRoute(routeId);
    }
    size_t routeCount() const {
        return (api_ && api_->structSize >= offsetof(MantleHttpServerApi, getRegisteredRouteCount) + sizeof(api_->getRegisteredRouteCount) &&
                api_->getRegisteredRouteCount) ? api_->getRegisteredRouteCount() : 0;
    }
    std::vector<std::string> listRoutes() const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleHttpServerApi, listRoutes) + sizeof(api_->listRoutes) ||
            !api_->listRoutes) {
            return out;
        }
        auto cb = [](const char* val, void* ud) {
            if (val && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
        };
        api_->listRoutes(cb, &out);
        return out;
    }
    bool setAuthToken(const std::string& token) const {
        return api_ && api_->structSize >= offsetof(MantleHttpServerApi, setAuthToken) + sizeof(api_->setAuthToken) &&
               api_->setAuthToken && api_->setAuthToken(token.c_str());
    }
    bool setResponseText(MantleHttpServerResponse* res, int32_t statusCode,
                         const std::string& contentType, const std::string& body) const {
        return api_ && api_->structSize >= offsetof(MantleHttpServerApi, setResponseText) + sizeof(api_->setResponseText) &&
               api_->setResponseText && api_->setResponseText(res, statusCode, contentType.c_str(), body.c_str());
    }
    bool setResponseBytes(MantleHttpServerResponse* res, int32_t statusCode,
                          const std::string& contentType, const std::vector<uint8_t>& data) const {
        return api_ && api_->structSize >= offsetof(MantleHttpServerApi, setResponseBytes) + sizeof(api_->setResponseBytes) &&
               api_->setResponseBytes &&
               api_->setResponseBytes(res, statusCode, contentType.c_str(),
                                      data.empty() ? nullptr : data.data(), data.size());
    }
    bool setResponseHeader(MantleHttpServerResponse* res, const std::string& name, const std::string& value) const {
        return api_ && api_->structSize >= offsetof(MantleHttpServerApi, setResponseHeader) + sizeof(api_->setResponseHeader) &&
               api_->setResponseHeader && api_->setResponseHeader(res, name.c_str(), value.c_str());
    }

    const MantleHttpServerApi* raw() const { return api_; }
    const MantleHttpServerApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    ScopedHttpRoute registerRouteInternal(const std::string& method, const std::string& pathPattern,
                                          ScopedHttpRoute::Callback cb,
                                          bool requireAuth, bool runOnMainThread) const {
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
            method.c_str(), pathPattern.c_str(), requireAuth, runOnMainThread, trampoline, owned.get());
        if (id == 0) return ScopedHttpRoute();
        return ScopedHttpRoute(api_, id, std::move(owned));
    }

    const MantleHttpServerApi* api_ = nullptr;
};

struct PackInfo {
    std::string uuid;
    std::string name;
    std::string version;
    std::string type;
    bool activeInWorld = false;
    bool managedByPlugin = false;
    std::string ownerPlugin;
};

class PackManager {
public:
    explicit PackManager(const MantlePackApi* api = nullptr) : api_(api) {}

    std::vector<PackInfo> installedPacks() const {
        std::vector<PackInfo> out;
        if (!api_ || api_->structSize < offsetof(MantlePackApi, getInstalledPacks) + sizeof(api_->getInstalledPacks) ||
            !api_->getInstalledPacks) {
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
            out.push_back(std::move(p));
        }
        return out;
    }

    bool isPackActive(const std::string& uuid) const {
        return api_ && api_->structSize >= offsetof(MantlePackApi, isPackActive) + sizeof(api_->isPackActive) &&
               api_->isPackActive && api_->isPackActive(uuid.c_str());
    }

    bool isTexturePackRequired() const {
        return api_ && api_->structSize >= offsetof(MantlePackApi, isTexturePackRequired) + sizeof(api_->isTexturePackRequired) &&
               api_->isTexturePackRequired && api_->isTexturePackRequired();
    }

    MantlePluginPackStatus pluginPackStatus(const std::string& pluginName) const {
        if (!api_ || api_->structSize < offsetof(MantlePackApi, getPluginPackStatus) + sizeof(api_->getPluginPackStatus) ||
            !api_->getPluginPackStatus) {
            return MANTLE_PACK_STATUS_NONE;
        }
        return api_->getPluginPackStatus(pluginName.c_str());
    }

    std::pair<std::string, std::string> pluginPackUuids(const std::string& pluginName) const {
        std::pair<std::string, std::string> res;
        if (!api_ || api_->structSize < offsetof(MantlePackApi, getPluginPackUuids) + sizeof(api_->getPluginPackUuids) ||
            !api_->getPluginPackUuids) {
            return res;
        }
        char rp[64]{};
        char bp[64]{};
        if (api_->getPluginPackUuids(pluginName.c_str(), rp, sizeof(rp), bp, sizeof(bp))) {
            res.first = rp;
            res.second = bp;
        }
        return res;
    }

    const MantlePackApi* raw() const { return api_; }
    const MantlePackApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantlePackApi* api_ = nullptr;
};

class UnsafeManager {
public:
    explicit UnsafeManager(const MantleUnsafeApi* api = nullptr) : api_(api) {}

    void* scanSignature(const std::string& aobPattern) const {
        return (api_ && api_->scanSignature) ? api_->scanSignature(aobPattern.c_str()) : nullptr;
    }
    bool installHook(void* target, void* detour, void** originalOut) const {
        return api_ && api_->installHook && api_->installHook(target, detour, originalOut);
    }

    const MantleUnsafeApi* raw() const { return api_; }
    const MantleUnsafeApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleUnsafeApi* api_ = nullptr;
};

class Server {
public:
    explicit Server(const MantleServerContext* ctx = nullptr) : ctx_(ctx) {}

    bool valid() const {
        return ctx_ != nullptr && ctx_->apiVersion >= MANTLE_API_VERSION &&
               ctx_->logger && ctx_->events && ctx_->commands && ctx_->permissions &&
               ctx_->services && ctx_->scheduler && ctx_->players && ctx_->worlds &&
               ctx_->entities && ctx_->ui && ctx_->scoreboard && ctx_->messenger &&
               ctx_->diagnostics && ctx_->unsafe &&
               ctx_->storage && ctx_->packets && ctx_->plugins && ctx_->recipes && ctx_->text &&
               ctx_->http && ctx_->database;
    }

    uint32_t apiVersion() const { return ctx_ ? ctx_->apiVersion : 0; }
    const char* mantleVersion() const { return (ctx_ && ctx_->mantleVersion) ? ctx_->mantleVersion : ""; }

    bool hasCapability(MantleCapability cap) const {
        return ctx_ && ctx_->diagnostics &&
               ctx_->diagnostics->structSize >= offsetof(MantleDiagnosticsApi, hasCapability) + sizeof(ctx_->diagnostics->hasCapability) &&
               ctx_->diagnostics->hasCapability && ctx_->diagnostics->hasCapability(cap);
    }
    bool hasCapability(const std::string& capName) const {
        return ctx_ && ctx_->diagnostics &&
               ctx_->diagnostics->structSize >= offsetof(MantleDiagnosticsApi, hasCapabilityByName) + sizeof(ctx_->diagnostics->hasCapabilityByName) &&
               ctx_->diagnostics->hasCapabilityByName && ctx_->diagnostics->hasCapabilityByName(capName.c_str());
    }

    Logger logger() const { return Logger(ctx_ ? ctx_->logger : nullptr); }
    EventManager events() const { return EventManager(ctx_ ? ctx_->events : nullptr); }
    CommandManager commands() const { return CommandManager(ctx_ ? ctx_->commands : nullptr); }
    PermissionManager permissions() const { return PermissionManager(ctx_ ? ctx_->permissions : nullptr); }
    ServiceManager services() const { return ServiceManager(ctx_ ? ctx_->services : nullptr); }
    Scheduler scheduler() const { return Scheduler(ctx_ ? ctx_->scheduler : nullptr); }
    PlayerManager players() const { return PlayerManager(ctx_ ? ctx_->players : nullptr); }
    StorageManager storage() const { return StorageManager(ctx_ ? ctx_->storage : nullptr); }
    PluginManager plugins() const { return PluginManager(ctx_ ? ctx_->plugins : nullptr); }
    TextFormatter text() const { return TextFormatter(ctx_ ? ctx_->text : nullptr); }
    DebugTools debug() const { return DebugTools(ctx_ ? ctx_->diagnostics : nullptr); }

    WorldManager worlds() const { return WorldManager(ctx_ ? ctx_->worlds : nullptr); }
    EntityManager entities() const { return EntityManager(ctx_ ? ctx_->entities : nullptr); }
    UiManager ui() const { return UiManager(ctx_ ? ctx_->ui : nullptr); }
    ScoreboardManager scoreboard() const { return ScoreboardManager(ctx_ ? ctx_->scoreboard : nullptr); }
    MessengerManager messenger() const { return MessengerManager(ctx_ ? ctx_->messenger : nullptr); }
    DiagnosticsManager diagnostics() const { return DiagnosticsManager(ctx_ ? ctx_->diagnostics : nullptr); }
    PacketManager packets() const { return PacketManager(ctx_ ? ctx_->packets : nullptr); }
    RecipeManager recipes() const { return RecipeManager(ctx_ ? ctx_->recipes : nullptr); }
    HttpClient http() const { return HttpClient(ctx_ ? ctx_->http : nullptr); }
    DatabaseManager database() const { return DatabaseManager(ctx_ ? ctx_->database : nullptr); }
    WebSocketManager websocket() const {
        if (!ctx_ || ctx_->structSize < offsetof(MantleServerContext, websocket) + sizeof(ctx_->websocket)) {
            return WebSocketManager(nullptr);
        }
        return WebSocketManager(ctx_->websocket);
    }
    HttpServerManager httpServer() const {
        if (!ctx_ || ctx_->structSize < offsetof(MantleServerContext, httpServer) + sizeof(ctx_->httpServer)) {
            return HttpServerManager(nullptr);
        }
        return HttpServerManager(ctx_->httpServer);
    }
    PackManager packs() const {
        if (!ctx_ || ctx_->structSize < offsetof(MantleServerContext, packs) + sizeof(ctx_->packs)) {
            return PackManager(nullptr);
        }
        return PackManager(ctx_->packs);
    }
    UnsafeManager unsafe() const { return UnsafeManager(ctx_ ? ctx_->unsafe : nullptr); }

    const MantleServerContext* raw() const { return ctx_; }

private:
    const MantleServerContext* ctx_ = nullptr;
};

} // namespace mantle::sdk

#include "MantleCommandBuilder.hpp"
