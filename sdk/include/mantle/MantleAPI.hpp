#pragma once

#include "MantleAPI.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace mantle::sdk {

class ScopedListener {
public:
    ScopedListener() = default;
    ScopedListener(const MantleEventApi* api, uint64_t id) : api_(api), id_(id) {}
    ~ScopedListener() { reset(); }

    ScopedListener(const ScopedListener&) = delete;
    ScopedListener& operator=(const ScopedListener&) = delete;

    ScopedListener(ScopedListener&& other) noexcept : api_(other.api_), id_(other.id_) {
        other.api_ = nullptr;
        other.id_ = 0;
    }

    ScopedListener& operator=(ScopedListener&& other) noexcept {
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
        if (api_ && api_->unregister && id_ != 0) {
            api_->unregister(id_);
        }
        api_ = nullptr;
        id_ = 0;
    }

    uint64_t id() const { return id_; }
    explicit operator bool() const { return id_ != 0; }

private:
    const MantleEventApi* api_ = nullptr;
    uint64_t id_ = 0;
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

    const MantlePermissionApi* raw() const { return api_; }

private:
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

    const MantleCommandApi* raw() const { return api_; }

private:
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

    ScopedListener onPlayerChat(MantleChatCallback cb,
                                MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                bool ignoreCancelled = false,
                                void* userData = nullptr) const {
        uint64_t id = (api_ && api_->onPlayerChat)
            ? api_->onPlayerChat(cb, prio, ignoreCancelled, userData) : 0;
        return ScopedListener(api_, id);
    }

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

    bool unregisterService(const std::string& name, const void* apiTable) const {
        return api_ && api_->unregisterService && api_->unregisterService(name.c_str(), apiTable);
    }

    template <typename T>
    const T* getService(const std::string& name, uint32_t* outVersion = nullptr) const {
        if (!api_ || !api_->getService) return nullptr;
        return static_cast<const T*>(api_->getService(name.c_str(), outVersion));
    }

    const MantleServiceApi* raw() const { return api_; }

private:
    const MantleServiceApi* api_ = nullptr;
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

    const MantlePlayerApi* raw() const { return api_; }

private:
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
    const MantleStorageApi* raw() const { return api_; }
private:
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
    const MantleTextApi* raw() const { return api_; }
private:
    const MantleTextApi* api_ = nullptr;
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
    const MantlePluginApi* raw() const { return api_; }
private:
    const MantlePluginApi* api_ = nullptr;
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
               ctx_->storage && ctx_->packets && ctx_->plugins && ctx_->recipes && ctx_->text;
    }

    uint32_t apiVersion() const { return ctx_ ? ctx_->apiVersion : 0; }
    const char* mantleVersion() const { return (ctx_ && ctx_->mantleVersion) ? ctx_->mantleVersion : ""; }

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

    const MantleWorldApi* worlds() const { return ctx_ ? ctx_->worlds : nullptr; }
    const MantleEntityApi* entities() const { return ctx_ ? ctx_->entities : nullptr; }
    const MantleUiApi* ui() const { return ctx_ ? ctx_->ui : nullptr; }
    const MantleScoreboardApi* scoreboard() const { return ctx_ ? ctx_->scoreboard : nullptr; }
    const MantleMessengerApi* messenger() const { return ctx_ ? ctx_->messenger : nullptr; }
    const MantleDiagnosticsApi* diagnostics() const { return ctx_ ? ctx_->diagnostics : nullptr; }
    const MantleUnsafeApi* unsafe() const { return ctx_ ? ctx_->unsafe : nullptr; }
    const MantlePacketApi* packets() const { return ctx_ ? ctx_->packets : nullptr; }
    const MantleRecipeApi* recipes() const { return ctx_ ? ctx_->recipes : nullptr; }

    const MantleServerContext* raw() const { return ctx_; }

private:
    const MantleServerContext* ctx_ = nullptr;
};

} // namespace mantle::sdk
