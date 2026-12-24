#pragma once

#include "Core.hpp"

namespace mantle::sdk {

 // namespace detail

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

    template <typename RegFn, typename Fn>
    ScopedListener on(RegFn MantleEventApi::* member, Fn&& fn,
                      MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                      bool ignoreCancelled = false) const {
        if (!api_ || !(api_->*member)) return ScopedListener();
        using Traits = detail::EventRegTraits<RegFn>;
        if constexpr (Traits::argCount == 0) {
            using CbType = std::function<void()>;
            auto owned = std::make_shared<CbType>(std::forward<Fn>(fn));
            auto trampoline = [](void* ud) {
                if (!ud) return;
                auto* f = static_cast<CbType*>(ud);
                if (*f) (*f)();
            };
            const uint64_t id = (api_->*member)(trampoline, owned.get());
            return id != 0 ? ScopedListener(api_, id, std::move(owned)) : ScopedListener();
        } else {
            using EventArg = typename Traits::EventArg;
            using CbType = std::function<void(EventArg)>;
            auto owned = std::make_shared<CbType>(std::forward<Fn>(fn));
            auto trampoline = [](EventArg ev, void* ud) {
                if (!ud) return;
                auto* f = static_cast<CbType*>(ud);
                if (*f) (*f)(ev);
            };
            uint64_t id = 0;
            if constexpr (Traits::hasIgnoreCancelled) {
                id = (api_->*member)(trampoline, prio, ignoreCancelled, owned.get());
            } else if constexpr (Traits::hasPriority) {
                (void)ignoreCancelled;
                id = (api_->*member)(trampoline, prio, owned.get());
            } else {
                (void)prio;
                (void)ignoreCancelled;
                id = (api_->*member)(trampoline, owned.get());
            }
            return id != 0 ? ScopedListener(api_, id, std::move(owned)) : ScopedListener();
        }
    }

    ScopedListener onPlayerJoin(MantlePlayerJoinCallback cb,
                                MantleEventPriority prio = MANTLE_PRIORITY_NORMAL,
                                void* userData = nullptr) const {
        uint64_t id = (api_ && api_->onPlayerJoin) ? api_->onPlayerJoin(cb, prio, userData) : 0;
        return ScopedListener(api_, id);
    }

    ScopedListener onPlayerJoin(std::function<void(const MantlePlayerJoinEvent*)> fn,
                                MantleEventPriority prio = MANTLE_PRIORITY_NORMAL) const {
        return on(&MantleEventApi::onPlayerJoin, std::move(fn), prio);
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
        return on(&MantleEventApi::onPlayerChat, std::move(fn), prio, ignoreCancelled);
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

    
    ScopedListener onConfigReload(MantleLifecycleCallback cb, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onConfigReload), &MantleEventApi::onConfigReload)) return ScopedListener();
        return ScopedListener(api_, api_->onConfigReload(cb, userData));
    }
    ScopedListener onConfigReload(std::function<void()> fn) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onConfigReload), &MantleEventApi::onConfigReload)) return ScopedListener();
        return on(&MantleEventApi::onConfigReload, std::move(fn));
    }

    ScopedListener onServerStopping(MantleLifecycleCallback cb, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerStopping), &MantleEventApi::onServerStopping)) return ScopedListener();
        return ScopedListener(api_, api_->onServerStopping(cb, userData));
    }
    ScopedListener onServerStopping(std::function<void()> fn) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerStopping), &MantleEventApi::onServerStopping)) return ScopedListener();
        return on(&MantleEventApi::onServerStopping, std::move(fn));
    }

    ScopedListener onPlayerPreLogin(MantlePlayerPreLoginCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerPreLogin), &MantleEventApi::onPlayerPreLogin)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerPreLogin(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerPreLogin(std::function<void(MantlePlayerPreLoginEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerPreLogin), &MantleEventApi::onPlayerPreLogin)) return ScopedListener();
        return on(&MantleEventApi::onPlayerPreLogin, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerQuit(MantlePlayerQuitCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerQuit), &MantleEventApi::onPlayerQuit)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerQuit(cb, priority, userData));
    }
    ScopedListener onPlayerQuit(std::function<void(const MantlePlayerQuitEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerQuit), &MantleEventApi::onPlayerQuit)) return ScopedListener();
        return on(&MantleEventApi::onPlayerQuit, std::move(fn), priority);
    }

    ScopedListener onPlayerMove(MantlePlayerMoveCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerMove), &MantleEventApi::onPlayerMove)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerMove(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerMove(std::function<void(MantlePlayerMoveEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerMove), &MantleEventApi::onPlayerMove)) return ScopedListener();
        return on(&MantleEventApi::onPlayerMove, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerDimensionChange(MantleDimensionChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerDimensionChange), &MantleEventApi::onPlayerDimensionChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerDimensionChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerDimensionChange(std::function<void(MantleDimensionChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerDimensionChange), &MantleEventApi::onPlayerDimensionChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerDimensionChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerCommandPreprocess(MantleCommandPreprocessCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerCommandPreprocess), &MantleEventApi::onPlayerCommandPreprocess)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerCommandPreprocess(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerCommandPreprocess(std::function<void(MantleCommandPreprocessEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerCommandPreprocess), &MantleEventApi::onPlayerCommandPreprocess)) return ScopedListener();
        return on(&MantleEventApi::onPlayerCommandPreprocess, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerItemUse(MantleItemUseCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemUse), &MantleEventApi::onPlayerItemUse)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemUse(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemUse(std::function<void(MantleItemUseEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemUse), &MantleEventApi::onPlayerItemUse)) return ScopedListener();
        return on(&MantleEventApi::onPlayerItemUse, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerItemDrop(MantleItemTransferCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemDrop), &MantleEventApi::onPlayerItemDrop)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemDrop(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemDrop(std::function<void(MantleItemTransferEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemDrop), &MantleEventApi::onPlayerItemDrop)) return ScopedListener();
        return on(&MantleEventApi::onPlayerItemDrop, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerItemPickup(MantleItemTransferCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemPickup), &MantleEventApi::onPlayerItemPickup)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemPickup(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemPickup(std::function<void(MantleItemTransferEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemPickup), &MantleEventApi::onPlayerItemPickup)) return ScopedListener();
        return on(&MantleEventApi::onPlayerItemPickup, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerContainerOpen(MantleContainerOpenCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerContainerOpen), &MantleEventApi::onPlayerContainerOpen)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerContainerOpen(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerContainerOpen(std::function<void(MantleContainerOpenEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerContainerOpen), &MantleEventApi::onPlayerContainerOpen)) return ScopedListener();
        return on(&MantleEventApi::onPlayerContainerOpen, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerItemStackRequest(MantleItemStackRequestCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemStackRequest), &MantleEventApi::onPlayerItemStackRequest)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemStackRequest(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemStackRequest(std::function<void(MantleItemStackRequestEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemStackRequest), &MantleEventApi::onPlayerItemStackRequest)) return ScopedListener();
        return on(&MantleEventApi::onPlayerItemStackRequest, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockBreak(MantleBlockEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockBreak), &MantleEventApi::onBlockBreak)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockBreak(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockBreak(std::function<void(MantleBlockEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockBreak), &MantleEventApi::onBlockBreak)) return ScopedListener();
        return on(&MantleEventApi::onBlockBreak, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockPlace(MantleBlockEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockPlace), &MantleEventApi::onBlockPlace)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockPlace(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockPlace(std::function<void(MantleBlockEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockPlace), &MantleEventApi::onBlockPlace)) return ScopedListener();
        return on(&MantleEventApi::onBlockPlace, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerInteractWithBlock(MantleBlockEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerInteractWithBlock), &MantleEventApi::onPlayerInteractWithBlock)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerInteractWithBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerInteractWithBlock(std::function<void(MantleBlockEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerInteractWithBlock), &MantleEventApi::onPlayerInteractWithBlock)) return ScopedListener();
        return on(&MantleEventApi::onPlayerInteractWithBlock, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onExplosion(MantleExplosionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onExplosion), &MantleEventApi::onExplosion)) return ScopedListener();
        return ScopedListener(api_, api_->onExplosion(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onExplosion(std::function<void(MantleExplosionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onExplosion), &MantleEventApi::onExplosion)) return ScopedListener();
        return on(&MantleEventApi::onExplosion, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityInteract(MantleEntityInteractCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityInteract), &MantleEventApi::onEntityInteract)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityInteract(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityInteract(std::function<void(MantleEntityInteractEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityInteract), &MantleEventApi::onEntityInteract)) return ScopedListener();
        return on(&MantleEventApi::onEntityInteract, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityDamage(MantleEntityDamageCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDamage), &MantleEventApi::onEntityDamage)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDamage(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityDamage(std::function<void(MantleEntityDamageEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDamage), &MantleEventApi::onEntityDamage)) return ScopedListener();
        return on(&MantleEventApi::onEntityDamage, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntitySpawn(MantleEntitySpawnCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntitySpawn), &MantleEventApi::onEntitySpawn)) return ScopedListener();
        return ScopedListener(api_, api_->onEntitySpawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntitySpawn(std::function<void(MantleEntitySpawnEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntitySpawn), &MantleEventApi::onEntitySpawn)) return ScopedListener();
        return on(&MantleEventApi::onEntitySpawn, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onProjectileHit(MantleProjectileHitCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onProjectileHit), &MantleEventApi::onProjectileHit)) return ScopedListener();
        return ScopedListener(api_, api_->onProjectileHit(cb, priority, userData));
    }
    ScopedListener onProjectileHit(std::function<void(const MantleProjectileHitEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onProjectileHit), &MantleEventApi::onProjectileHit)) return ScopedListener();
        return on(&MantleEventApi::onProjectileHit, std::move(fn), priority);
    }

    ScopedListener onServerStarted(MantleLifecycleCallback cb, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerStarted), &MantleEventApi::onServerStarted)) return ScopedListener();
        return ScopedListener(api_, api_->onServerStarted(cb, userData));
    }
    ScopedListener onServerStarted(std::function<void()> fn) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerStarted), &MantleEventApi::onServerStarted)) return ScopedListener();
        return on(&MantleEventApi::onServerStarted, std::move(fn));
    }

    ScopedListener onChunkLoad(MantleChunkCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onChunkLoad), &MantleEventApi::onChunkLoad)) return ScopedListener();
        return ScopedListener(api_, api_->onChunkLoad(cb, priority, userData));
    }
    ScopedListener onChunkLoad(std::function<void(const MantleChunkEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onChunkLoad), &MantleEventApi::onChunkLoad)) return ScopedListener();
        return on(&MantleEventApi::onChunkLoad, std::move(fn), priority);
    }

    ScopedListener onChunkUnload(MantleChunkCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onChunkUnload), &MantleEventApi::onChunkUnload)) return ScopedListener();
        return ScopedListener(api_, api_->onChunkUnload(cb, priority, userData));
    }
    ScopedListener onChunkUnload(std::function<void(const MantleChunkEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onChunkUnload), &MantleEventApi::onChunkUnload)) return ScopedListener();
        return on(&MantleEventApi::onChunkUnload, std::move(fn), priority);
    }

    ScopedListener onEntityDeath(MantleEntityDeathCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDeath), &MantleEventApi::onEntityDeath)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDeath(cb, priority, userData));
    }
    ScopedListener onEntityDeath(std::function<void(const MantleEntityDeathEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDeath), &MantleEventApi::onEntityDeath)) return ScopedListener();
        return on(&MantleEventApi::onEntityDeath, std::move(fn), priority);
    }

    ScopedListener onProjectileLaunch(MantleProjectileLaunchCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onProjectileLaunch), &MantleEventApi::onProjectileLaunch)) return ScopedListener();
        return ScopedListener(api_, api_->onProjectileLaunch(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onProjectileLaunch(std::function<void(MantleProjectileLaunchEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onProjectileLaunch), &MantleEventApi::onProjectileLaunch)) return ScopedListener();
        return on(&MantleEventApi::onProjectileLaunch, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityEffectAdd(MantleEntityEffectCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEffectAdd), &MantleEventApi::onEntityEffectAdd)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEffectAdd(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityEffectAdd(std::function<void(MantleEntityEffectEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEffectAdd), &MantleEventApi::onEntityEffectAdd)) return ScopedListener();
        return on(&MantleEventApi::onEntityEffectAdd, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onLiquidFlow(MantleLiquidFlowCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLiquidFlow), &MantleEventApi::onLiquidFlow)) return ScopedListener();
        return ScopedListener(api_, api_->onLiquidFlow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onLiquidFlow(std::function<void(MantleLiquidFlowEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLiquidFlow), &MantleEventApi::onLiquidFlow)) return ScopedListener();
        return on(&MantleEventApi::onLiquidFlow, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onHopperTransfer(MantleHopperTransferCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onHopperTransfer), &MantleEventApi::onHopperTransfer)) return ScopedListener();
        return ScopedListener(api_, api_->onHopperTransfer(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onHopperTransfer(std::function<void(MantleHopperTransferEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onHopperTransfer), &MantleEventApi::onHopperTransfer)) return ScopedListener();
        return on(&MantleEventApi::onHopperTransfer, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityGrief(MantleEntityGriefCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityGrief), &MantleEventApi::onEntityGrief)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityGrief(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityGrief(std::function<void(MantleEntityGriefEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityGrief), &MantleEventApi::onEntityGrief)) return ScopedListener();
        return on(&MantleEventApi::onEntityGrief, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onFireSpread(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFireSpread), &MantleEventApi::onFireSpread)) return ScopedListener();
        return ScopedListener(api_, api_->onFireSpread(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onFireSpread(std::function<void(MantleBlockChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFireSpread), &MantleEventApi::onFireSpread)) return ScopedListener();
        return on(&MantleEventApi::onFireSpread, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockBurn(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockBurn), &MantleEventApi::onBlockBurn)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockBurn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockBurn(std::function<void(MantleBlockChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockBurn), &MantleEventApi::onBlockBurn)) return ScopedListener();
        return on(&MantleEventApi::onBlockBurn, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onFarmlandTrample(MantleFarmlandTrampleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFarmlandTrample), &MantleEventApi::onFarmlandTrample)) return ScopedListener();
        return ScopedListener(api_, api_->onFarmlandTrample(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onFarmlandTrample(std::function<void(MantleFarmlandTrampleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFarmlandTrample), &MantleEventApi::onFarmlandTrample)) return ScopedListener();
        return on(&MantleEventApi::onFarmlandTrample, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onSignChange(MantleSignChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSignChange), &MantleEventApi::onSignChange)) return ScopedListener();
        return ScopedListener(api_, api_->onSignChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSignChange(std::function<void(MantleSignChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSignChange), &MantleEventApi::onSignChange)) return ScopedListener();
        return on(&MantleEventApi::onSignChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerConsumeItem(MantleItemUseCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerConsumeItem), &MantleEventApi::onPlayerConsumeItem)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerConsumeItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerConsumeItem(std::function<void(MantleItemUseEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerConsumeItem), &MantleEventApi::onPlayerConsumeItem)) return ScopedListener();
        return on(&MantleEventApi::onPlayerConsumeItem, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerChangeHeldSlot(MantleHeldSlotChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerChangeHeldSlot), &MantleEventApi::onPlayerChangeHeldSlot)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerChangeHeldSlot(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerChangeHeldSlot(std::function<void(MantleHeldSlotChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerChangeHeldSlot), &MantleEventApi::onPlayerChangeHeldSlot)) return ScopedListener();
        return on(&MantleEventApi::onPlayerChangeHeldSlot, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerGamemodeChange(MantleGamemodeChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerGamemodeChange), &MantleEventApi::onPlayerGamemodeChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerGamemodeChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerGamemodeChange(std::function<void(MantleGamemodeChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerGamemodeChange), &MantleEventApi::onPlayerGamemodeChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerGamemodeChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerCraft(MantleCraftCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerCraft), &MantleEventApi::onPlayerCraft)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerCraft(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerCraft(std::function<void(MantleCraftEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerCraft), &MantleEventApi::onPlayerCraft)) return ScopedListener();
        return on(&MantleEventApi::onPlayerCraft, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onAnvilUse(MantleAnvilUseCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onAnvilUse), &MantleEventApi::onAnvilUse)) return ScopedListener();
        return ScopedListener(api_, api_->onAnvilUse(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onAnvilUse(std::function<void(MantleAnvilUseEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onAnvilUse), &MantleEventApi::onAnvilUse)) return ScopedListener();
        return on(&MantleEventApi::onAnvilUse, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerArmorChange(MantlePlayerArmorChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerArmorChange), &MantleEventApi::onPlayerArmorChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerArmorChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerArmorChange(std::function<void(MantlePlayerArmorChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerArmorChange), &MantleEventApi::onPlayerArmorChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerArmorChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerToggleSprint(MantlePlayerToggleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerToggleSprint), &MantleEventApi::onPlayerToggleSprint)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerToggleSprint(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerToggleSprint(std::function<void(MantlePlayerToggleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerToggleSprint), &MantleEventApi::onPlayerToggleSprint)) return ScopedListener();
        return on(&MantleEventApi::onPlayerToggleSprint, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerToggleSneak(MantlePlayerToggleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerToggleSneak), &MantleEventApi::onPlayerToggleSneak)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerToggleSneak(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerToggleSneak(std::function<void(MantlePlayerToggleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerToggleSneak), &MantleEventApi::onPlayerToggleSneak)) return ScopedListener();
        return on(&MantleEventApi::onPlayerToggleSneak, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerToggleGlide(MantlePlayerToggleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerToggleGlide), &MantleEventApi::onPlayerToggleGlide)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerToggleGlide(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerToggleGlide(std::function<void(MantlePlayerToggleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerToggleGlide), &MantleEventApi::onPlayerToggleGlide)) return ScopedListener();
        return on(&MantleEventApi::onPlayerToggleGlide, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerToggleSwim(MantlePlayerToggleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerToggleSwim), &MantleEventApi::onPlayerToggleSwim)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerToggleSwim(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerToggleSwim(std::function<void(MantlePlayerToggleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerToggleSwim), &MantleEventApi::onPlayerToggleSwim)) return ScopedListener();
        return on(&MantleEventApi::onPlayerToggleSwim, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerToggleFlight(MantlePlayerToggleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerToggleFlight), &MantleEventApi::onPlayerToggleFlight)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerToggleFlight(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerToggleFlight(std::function<void(MantlePlayerToggleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerToggleFlight), &MantleEventApi::onPlayerToggleFlight)) return ScopedListener();
        return on(&MantleEventApi::onPlayerToggleFlight, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerAttackEntity(MantlePlayerAttackEntityCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerAttackEntity), &MantleEventApi::onPlayerAttackEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerAttackEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerAttackEntity(std::function<void(MantlePlayerAttackEntityEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerAttackEntity), &MantleEventApi::onPlayerAttackEntity)) return ScopedListener();
        return on(&MantleEventApi::onPlayerAttackEntity, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerBucketFill(MantlePlayerBucketCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBucketFill), &MantleEventApi::onPlayerBucketFill)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBucketFill(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerBucketFill(std::function<void(MantlePlayerBucketEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBucketFill), &MantleEventApi::onPlayerBucketFill)) return ScopedListener();
        return on(&MantleEventApi::onPlayerBucketFill, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerBucketEmpty(MantlePlayerBucketCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBucketEmpty), &MantleEventApi::onPlayerBucketEmpty)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBucketEmpty(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerBucketEmpty(std::function<void(MantlePlayerBucketEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBucketEmpty), &MantleEventApi::onPlayerBucketEmpty)) return ScopedListener();
        return on(&MantleEventApi::onPlayerBucketEmpty, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerPortal(MantlePlayerPortalCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerPortal), &MantleEventApi::onPlayerPortal)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerPortal(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerPortal(std::function<void(MantlePlayerPortalEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerPortal), &MantleEventApi::onPlayerPortal)) return ScopedListener();
        return on(&MantleEventApi::onPlayerPortal, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockRedstone(MantleBlockRedstoneCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockRedstone), &MantleEventApi::onBlockRedstone)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockRedstone(cb, priority, userData));
    }
    ScopedListener onBlockRedstone(std::function<void(const MantleBlockRedstoneEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockRedstone), &MantleEventApi::onBlockRedstone)) return ScopedListener();
        return on(&MantleEventApi::onBlockRedstone, std::move(fn), priority);
    }

    ScopedListener onBlockGrow(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockGrow), &MantleEventApi::onBlockGrow)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockGrow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockGrow(std::function<void(MantleBlockChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockGrow), &MantleEventApi::onBlockGrow)) return ScopedListener();
        return on(&MantleEventApi::onBlockGrow, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockForm(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockForm), &MantleEventApi::onBlockForm)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockForm(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockForm(std::function<void(MantleBlockChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockForm), &MantleEventApi::onBlockForm)) return ScopedListener();
        return on(&MantleEventApi::onBlockForm, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockFade(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockFade), &MantleEventApi::onBlockFade)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockFade(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockFade(std::function<void(MantleBlockChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockFade), &MantleEventApi::onBlockFade)) return ScopedListener();
        return on(&MantleEventApi::onBlockFade, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onLeavesDecay(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLeavesDecay), &MantleEventApi::onLeavesDecay)) return ScopedListener();
        return ScopedListener(api_, api_->onLeavesDecay(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onLeavesDecay(std::function<void(MantleBlockChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLeavesDecay), &MantleEventApi::onLeavesDecay)) return ScopedListener();
        return on(&MantleEventApi::onLeavesDecay, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onStructureGrow(MantleStructureGrowCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onStructureGrow), &MantleEventApi::onStructureGrow)) return ScopedListener();
        return ScopedListener(api_, api_->onStructureGrow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onStructureGrow(std::function<void(MantleStructureGrowEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onStructureGrow), &MantleEventApi::onStructureGrow)) return ScopedListener();
        return on(&MantleEventApi::onStructureGrow, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityTarget(MantleEntityTargetCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityTarget), &MantleEventApi::onEntityTarget)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityTarget(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityTarget(std::function<void(MantleEntityTargetEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityTarget), &MantleEventApi::onEntityTarget)) return ScopedListener();
        return on(&MantleEventApi::onEntityTarget, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerFish(MantlePlayerFishCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerFish), &MantleEventApi::onPlayerFish)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerFish(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerFish(std::function<void(MantlePlayerFishEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerFish), &MantleEventApi::onPlayerFish)) return ScopedListener();
        return on(&MantleEventApi::onPlayerFish, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerBedEnter(MantlePlayerBedCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBedEnter), &MantleEventApi::onPlayerBedEnter)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBedEnter(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerBedEnter(std::function<void(MantlePlayerBedEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBedEnter), &MantleEventApi::onPlayerBedEnter)) return ScopedListener();
        return on(&MantleEventApi::onPlayerBedEnter, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerBedLeave(MantlePlayerBedCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBedLeave), &MantleEventApi::onPlayerBedLeave)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBedLeave(cb, priority, userData));
    }
    ScopedListener onPlayerBedLeave(std::function<void(MantlePlayerBedEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBedLeave), &MantleEventApi::onPlayerBedLeave)) return ScopedListener();
        return on(&MantleEventApi::onPlayerBedLeave, std::move(fn), priority);
    }

    ScopedListener onPlayerResourcePackStatus(MantleResourcePackStatusCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerResourcePackStatus), &MantleEventApi::onPlayerResourcePackStatus)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerResourcePackStatus(cb, priority, userData));
    }
    ScopedListener onPlayerResourcePackStatus(std::function<void(const MantleResourcePackStatusEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerResourcePackStatus), &MantleEventApi::onPlayerResourcePackStatus)) return ScopedListener();
        return on(&MantleEventApi::onPlayerResourcePackStatus, std::move(fn), priority);
    }

    ScopedListener onEntityTeleport(MantleEntityTeleportCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityTeleport), &MantleEventApi::onEntityTeleport)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityTeleport(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityTeleport(std::function<void(MantleEntityTeleportEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityTeleport), &MantleEventApi::onEntityTeleport)) return ScopedListener();
        return on(&MantleEventApi::onEntityTeleport, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityMount(MantleEntityMountCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityMount), &MantleEventApi::onEntityMount)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityMount(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityMount(std::function<void(MantleEntityMountEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityMount), &MantleEventApi::onEntityMount)) return ScopedListener();
        return on(&MantleEventApi::onEntityMount, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityDismount(MantleEntityMountCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDismount), &MantleEventApi::onEntityDismount)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDismount(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityDismount(std::function<void(MantleEntityMountEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDismount), &MantleEventApi::onEntityDismount)) return ScopedListener();
        return on(&MantleEventApi::onEntityDismount, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerTrade(MantlePlayerTradeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerTrade), &MantleEventApi::onPlayerTrade)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerTrade(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerTrade(std::function<void(MantlePlayerTradeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerTrade), &MantleEventApi::onPlayerTrade)) return ScopedListener();
        return on(&MantleEventApi::onPlayerTrade, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onVillagerReplenishTrade(MantleVillagerReplenishCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVillagerReplenishTrade), &MantleEventApi::onVillagerReplenishTrade)) return ScopedListener();
        return ScopedListener(api_, api_->onVillagerReplenishTrade(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVillagerReplenishTrade(std::function<void(MantleVillagerReplenishEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVillagerReplenishTrade), &MantleEventApi::onVillagerReplenishTrade)) return ScopedListener();
        return on(&MantleEventApi::onVillagerReplenishTrade, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerKick(MantlePlayerKickCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerKick), &MantleEventApi::onPlayerKick)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerKick(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerKick(std::function<void(MantlePlayerKickEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerKick), &MantleEventApi::onPlayerKick)) return ScopedListener();
        return on(&MantleEventApi::onPlayerKick, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onServerTickEnd(MantleTickCallback cb, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerTickEnd), &MantleEventApi::onServerTickEnd)) return ScopedListener();
        return ScopedListener(api_, api_->onServerTickEnd(cb, userData));
    }
    ScopedListener onServerTickEnd(std::function<void(const MantleTickEvent* ev)> fn) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerTickEnd), &MantleEventApi::onServerTickEnd)) return ScopedListener();
        return on(&MantleEventApi::onServerTickEnd, std::move(fn));
    }

    ScopedListener onPlayerChunkChange(MantlePlayerChunkChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerChunkChange), &MantleEventApi::onPlayerChunkChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerChunkChange(cb, priority, userData));
    }
    ScopedListener onPlayerChunkChange(std::function<void(const MantlePlayerChunkChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerChunkChange), &MantleEventApi::onPlayerChunkChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerChunkChange, std::move(fn), priority);
    }

    ScopedListener onInventoryClick(MantleInventoryClickCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onInventoryClick), &MantleEventApi::onInventoryClick)) return ScopedListener();
        return ScopedListener(api_, api_->onInventoryClick(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onInventoryClick(std::function<void(MantleInventoryClickEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onInventoryClick), &MantleEventApi::onInventoryClick)) return ScopedListener();
        return on(&MantleEventApi::onInventoryClick, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onInventoryDrag(MantleInventoryClickCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onInventoryDrag), &MantleEventApi::onInventoryDrag)) return ScopedListener();
        return ScopedListener(api_, api_->onInventoryDrag(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onInventoryDrag(std::function<void(MantleInventoryClickEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onInventoryDrag), &MantleEventApi::onInventoryDrag)) return ScopedListener();
        return on(&MantleEventApi::onInventoryDrag, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onInventoryCreative(MantleInventoryCreativeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onInventoryCreative), &MantleEventApi::onInventoryCreative)) return ScopedListener();
        return ScopedListener(api_, api_->onInventoryCreative(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onInventoryCreative(std::function<void(MantleInventoryCreativeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onInventoryCreative), &MantleEventApi::onInventoryCreative)) return ScopedListener();
        return on(&MantleEventApi::onInventoryCreative, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerArmSwing(MantlePlayerArmSwingCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerArmSwing), &MantleEventApi::onPlayerArmSwing)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerArmSwing(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerArmSwing(std::function<void(MantlePlayerArmSwingEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerArmSwing), &MantleEventApi::onPlayerArmSwing)) return ScopedListener();
        return on(&MantleEventApi::onPlayerArmSwing, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerClientLoadedWorld(MantlePlayerClientLoadedCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerClientLoadedWorld), &MantleEventApi::onPlayerClientLoadedWorld)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerClientLoadedWorld(cb, priority, userData));
    }
    ScopedListener onPlayerClientLoadedWorld(std::function<void(const MantlePlayerClientLoadedEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerClientLoadedWorld), &MantleEventApi::onPlayerClientLoadedWorld)) return ScopedListener();
        return on(&MantleEventApi::onPlayerClientLoadedWorld, std::move(fn), priority);
    }

    ScopedListener onPlayerCommandSend(MantlePlayerCommandSendCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerCommandSend), &MantleEventApi::onPlayerCommandSend)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerCommandSend(cb, priority, userData));
    }
    ScopedListener onPlayerCommandSend(std::function<void(MantlePlayerCommandSendEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerCommandSend), &MantleEventApi::onPlayerCommandSend)) return ScopedListener();
        return on(&MantleEventApi::onPlayerCommandSend, std::move(fn), priority);
    }

    ScopedListener onWeatherChange(MantleWeatherChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onWeatherChange), &MantleEventApi::onWeatherChange)) return ScopedListener();
        return ScopedListener(api_, api_->onWeatherChange(cb, priority, userData));
    }
    ScopedListener onWeatherChange(std::function<void(const MantleWeatherChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onWeatherChange), &MantleEventApi::onWeatherChange)) return ScopedListener();
        return on(&MantleEventApi::onWeatherChange, std::move(fn), priority);
    }

    ScopedListener onEntityRemoveFromWorld(MantleEntityRemoveCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityRemoveFromWorld), &MantleEventApi::onEntityRemoveFromWorld)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityRemoveFromWorld(cb, priority, userData));
    }
    ScopedListener onEntityRemoveFromWorld(std::function<void(const MantleEntityRemoveEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityRemoveFromWorld), &MantleEventApi::onEntityRemoveFromWorld)) return ScopedListener();
        return on(&MantleEventApi::onEntityRemoveFromWorld, std::move(fn), priority);
    }

    ScopedListener onPlayerDeath(MantlePlayerDeathCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerDeath), &MantleEventApi::onPlayerDeath)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerDeath(cb, priority, userData));
    }
    ScopedListener onPlayerDeath(std::function<void(MantlePlayerDeathEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerDeath), &MantleEventApi::onPlayerDeath)) return ScopedListener();
        return on(&MantleEventApi::onPlayerDeath, std::move(fn), priority);
    }

    ScopedListener onPlayerRespawn(MantlePlayerRespawnCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerRespawn), &MantleEventApi::onPlayerRespawn)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerRespawn(cb, priority, userData));
    }
    ScopedListener onPlayerRespawn(std::function<void(MantlePlayerRespawnEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerRespawn), &MantleEventApi::onPlayerRespawn)) return ScopedListener();
        return on(&MantleEventApi::onPlayerRespawn, std::move(fn), priority);
    }

    ScopedListener onEntityKnockbackByEntity(MantleEntityKnockbackCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityKnockbackByEntity), &MantleEventApi::onEntityKnockbackByEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityKnockbackByEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityKnockbackByEntity(std::function<void(MantleEntityKnockbackEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityKnockbackByEntity), &MantleEventApi::onEntityKnockbackByEntity)) return ScopedListener();
        return on(&MantleEventApi::onEntityKnockbackByEntity, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onLootGenerate(MantleLootGenerateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLootGenerate), &MantleEventApi::onLootGenerate)) return ScopedListener();
        return ScopedListener(api_, api_->onLootGenerate(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onLootGenerate(std::function<void(MantleLootGenerateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLootGenerate), &MantleEventApi::onLootGenerate)) return ScopedListener();
        return on(&MantleEventApi::onLootGenerate, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerLogin(MantlePlayerLoginCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLogin), &MantleEventApi::onPlayerLogin)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLogin(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerLogin(std::function<void(MantlePlayerLoginEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLogin), &MantleEventApi::onPlayerLogin)) return ScopedListener();
        return on(&MantleEventApi::onPlayerLogin, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerTeleport(MantlePlayerTeleportCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerTeleport), &MantleEventApi::onPlayerTeleport)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerTeleport(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerTeleport(std::function<void(MantlePlayerTeleportEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerTeleport), &MantleEventApi::onPlayerTeleport)) return ScopedListener();
        return on(&MantleEventApi::onPlayerTeleport, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityPlace(MantleEntityPlaceCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityPlace), &MantleEventApi::onEntityPlace)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityPlace(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityPlace(std::function<void(MantleEntityPlaceEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityPlace), &MantleEventApi::onEntityPlace)) return ScopedListener();
        return on(&MantleEventApi::onEntityPlace, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onHangingBreak(MantleHangingCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onHangingBreak), &MantleEventApi::onHangingBreak)) return ScopedListener();
        return ScopedListener(api_, api_->onHangingBreak(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onHangingBreak(std::function<void(MantleHangingEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onHangingBreak), &MantleEventApi::onHangingBreak)) return ScopedListener();
        return on(&MantleEventApi::onHangingBreak, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onHangingPlace(MantleHangingCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onHangingPlace), &MantleEventApi::onHangingPlace)) return ScopedListener();
        return ScopedListener(api_, api_->onHangingPlace(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onHangingPlace(std::function<void(MantleHangingEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onHangingPlace), &MantleEventApi::onHangingPlace)) return ScopedListener();
        return on(&MantleEventApi::onHangingPlace, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerArmorStandManipulate(MantleArmorStandManipulateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerArmorStandManipulate), &MantleEventApi::onPlayerArmorStandManipulate)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerArmorStandManipulate(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerArmorStandManipulate(std::function<void(MantleArmorStandManipulateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerArmorStandManipulate), &MantleEventApi::onPlayerArmorStandManipulate)) return ScopedListener();
        return on(&MantleEventApi::onPlayerArmorStandManipulate, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPistonMove(MantlePistonMoveCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPistonMove), &MantleEventApi::onPistonMove)) return ScopedListener();
        return ScopedListener(api_, api_->onPistonMove(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPistonMove(std::function<void(MantlePistonMoveEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPistonMove), &MantleEventApi::onPistonMove)) return ScopedListener();
        return on(&MantleEventApi::onPistonMove, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityShootBow(MantleEntityShootBowCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityShootBow), &MantleEventApi::onEntityShootBow)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityShootBow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityShootBow(std::function<void(MantleEntityShootBowEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityShootBow), &MantleEventApi::onEntityShootBow)) return ScopedListener();
        return on(&MantleEventApi::onEntityShootBow, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onItemSpawn(MantleItemSpawnCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemSpawn), &MantleEventApi::onItemSpawn)) return ScopedListener();
        return ScopedListener(api_, api_->onItemSpawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onItemSpawn(std::function<void(MantleItemSpawnEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemSpawn), &MantleEventApi::onItemSpawn)) return ScopedListener();
        return on(&MantleEventApi::onItemSpawn, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onSpawnerSpawn(MantleSpawnerSpawnCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSpawnerSpawn), &MantleEventApi::onSpawnerSpawn)) return ScopedListener();
        return ScopedListener(api_, api_->onSpawnerSpawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSpawnerSpawn(std::function<void(MantleSpawnerSpawnEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSpawnerSpawn), &MantleEventApi::onSpawnerSpawn)) return ScopedListener();
        return on(&MantleEventApi::onSpawnerSpawn, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerItemFrameChange(MantleItemFrameChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemFrameChange), &MantleEventApi::onPlayerItemFrameChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemFrameChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemFrameChange(std::function<void(MantleItemFrameChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemFrameChange), &MantleEventApi::onPlayerItemFrameChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerItemFrameChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onExplosionPrime(MantleExplosionPrimeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onExplosionPrime), &MantleEventApi::onExplosionPrime)) return ScopedListener();
        return ScopedListener(api_, api_->onExplosionPrime(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onExplosionPrime(std::function<void(MantleExplosionPrimeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onExplosionPrime), &MantleEventApi::onExplosionPrime)) return ScopedListener();
        return on(&MantleEventApi::onExplosionPrime, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerChunkLoad(MantlePlayerChunkCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerChunkLoad), &MantleEventApi::onPlayerChunkLoad)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerChunkLoad(cb, priority, userData));
    }
    ScopedListener onPlayerChunkLoad(std::function<void(const MantlePlayerChunkEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerChunkLoad), &MantleEventApi::onPlayerChunkLoad)) return ScopedListener();
        return on(&MantleEventApi::onPlayerChunkLoad, std::move(fn), priority);
    }

    ScopedListener onPlayerChunkUnload(MantlePlayerChunkCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerChunkUnload), &MantleEventApi::onPlayerChunkUnload)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerChunkUnload(cb, priority, userData));
    }
    ScopedListener onPlayerChunkUnload(std::function<void(const MantlePlayerChunkEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerChunkUnload), &MantleEventApi::onPlayerChunkUnload)) return ScopedListener();
        return on(&MantleEventApi::onPlayerChunkUnload, std::move(fn), priority);
    }

    ScopedListener onEntityDeathDrops(MantleDeathDropsCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDeathDrops), &MantleEventApi::onEntityDeathDrops)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDeathDrops(cb, priority, userData));
    }
    ScopedListener onEntityDeathDrops(std::function<void(MantleDeathDropsEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDeathDrops), &MantleEventApi::onEntityDeathDrops)) return ScopedListener();
        return on(&MantleEventApi::onEntityDeathDrops, std::move(fn), priority);
    }

    ScopedListener onPluginStateChange(MantlePluginStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPluginStateChange), &MantleEventApi::onPluginStateChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPluginStateChange(cb, priority, userData));
    }
    ScopedListener onPluginStateChange(std::function<void(const MantlePluginStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPluginStateChange), &MantleEventApi::onPluginStateChange)) return ScopedListener();
        return on(&MantleEventApi::onPluginStateChange, std::move(fn), priority);
    }

    ScopedListener onPlayerPostRespawn(MantlePlayerPostRespawnCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerPostRespawn), &MantleEventApi::onPlayerPostRespawn)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerPostRespawn(cb, priority, userData));
    }
    ScopedListener onPlayerPostRespawn(std::function<void(const MantlePlayerPostRespawnEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerPostRespawn), &MantleEventApi::onPlayerPostRespawn)) return ScopedListener();
        return on(&MantleEventApi::onPlayerPostRespawn, std::move(fn), priority);
    }

    ScopedListener onServerCommand(MantleServerCommandCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerCommand), &MantleEventApi::onServerCommand)) return ScopedListener();
        return ScopedListener(api_, api_->onServerCommand(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onServerCommand(std::function<void(MantleServerCommandEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerCommand), &MantleEventApi::onServerCommand)) return ScopedListener();
        return on(&MantleEventApi::onServerCommand, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onServerLoad(MantleServerLoadCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerLoad), &MantleEventApi::onServerLoad)) return ScopedListener();
        return ScopedListener(api_, api_->onServerLoad(cb, priority, userData));
    }
    ScopedListener onServerLoad(std::function<void(const MantleServerLoadEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerLoad), &MantleEventApi::onServerLoad)) return ScopedListener();
        return on(&MantleEventApi::onServerLoad, std::move(fn), priority);
    }

    ScopedListener onPlayerLevelChange(MantlePlayerLevelChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLevelChange), &MantleEventApi::onPlayerLevelChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLevelChange(cb, priority, userData));
    }
    ScopedListener onPlayerLevelChange(std::function<void(const MantlePlayerLevelChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLevelChange), &MantleEventApi::onPlayerLevelChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerLevelChange, std::move(fn), priority);
    }

    ScopedListener onServerListPing(MantleServerListPingCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerListPing), &MantleEventApi::onServerListPing)) return ScopedListener();
        return ScopedListener(api_, api_->onServerListPing(cb, priority, userData));
    }
    ScopedListener onServerListPing(std::function<void(MantleServerListPingEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onServerListPing), &MantleEventApi::onServerListPing)) return ScopedListener();
        return on(&MantleEventApi::onServerListPing, std::move(fn), priority);
    }

    ScopedListener onFurnaceSmelt(MantleFurnaceCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFurnaceSmelt), &MantleEventApi::onFurnaceSmelt)) return ScopedListener();
        return ScopedListener(api_, api_->onFurnaceSmelt(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onFurnaceSmelt(std::function<void(MantleFurnaceEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFurnaceSmelt), &MantleEventApi::onFurnaceSmelt)) return ScopedListener();
        return on(&MantleEventApi::onFurnaceSmelt, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onFurnaceBurn(MantleFurnaceCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFurnaceBurn), &MantleEventApi::onFurnaceBurn)) return ScopedListener();
        return ScopedListener(api_, api_->onFurnaceBurn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onFurnaceBurn(std::function<void(MantleFurnaceEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFurnaceBurn), &MantleEventApi::onFurnaceBurn)) return ScopedListener();
        return on(&MantleEventApi::onFurnaceBurn, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityTame(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityTame), &MantleEventApi::onEntityTame)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityTame(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityTame(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityTame), &MantleEventApi::onEntityTame)) return ScopedListener();
        return on(&MantleEventApi::onEntityTame, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityBreed(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityBreed), &MantleEventApi::onEntityBreed)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityBreed(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityBreed(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityBreed), &MantleEventApi::onEntityBreed)) return ScopedListener();
        return on(&MantleEventApi::onEntityBreed, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityTransform(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityTransform), &MantleEventApi::onEntityTransform)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityTransform(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityTransform(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityTransform), &MantleEventApi::onEntityTransform)) return ScopedListener();
        return on(&MantleEventApi::onEntityTransform, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onItemDespawn(MantleItemEntityCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemDespawn), &MantleEventApi::onItemDespawn)) return ScopedListener();
        return ScopedListener(api_, api_->onItemDespawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onItemDespawn(std::function<void(MantleItemEntityEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemDespawn), &MantleEventApi::onItemDespawn)) return ScopedListener();
        return on(&MantleEventApi::onItemDespawn, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onItemMerge(MantleItemEntityCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemMerge), &MantleEventApi::onItemMerge)) return ScopedListener();
        return ScopedListener(api_, api_->onItemMerge(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onItemMerge(std::function<void(MantleItemEntityEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemMerge), &MantleEventApi::onItemMerge)) return ScopedListener();
        return on(&MantleEventApi::onItemMerge, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityResurrect(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityResurrect), &MantleEventApi::onEntityResurrect)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityResurrect(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityResurrect(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityResurrect), &MantleEventApi::onEntityResurrect)) return ScopedListener();
        return on(&MantleEventApi::onEntityResurrect, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockDispense(MantleRedstoneMechanismCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockDispense), &MantleEventApi::onBlockDispense)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockDispense(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockDispense(std::function<void(MantleRedstoneMechanismEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockDispense), &MantleEventApi::onBlockDispense)) return ScopedListener();
        return on(&MantleEventApi::onBlockDispense, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockIgnite(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockIgnite), &MantleEventApi::onBlockIgnite)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockIgnite(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockIgnite(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockIgnite), &MantleEventApi::onBlockIgnite)) return ScopedListener();
        return on(&MantleEventApi::onBlockIgnite, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockFertilize(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockFertilize), &MantleEventApi::onBlockFertilize)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockFertilize(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockFertilize(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockFertilize), &MantleEventApi::onBlockFertilize)) return ScopedListener();
        return on(&MantleEventApi::onBlockFertilize, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerTrackEntity(MantlePlayerEntityActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerTrackEntity), &MantleEventApi::onPlayerTrackEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerTrackEntity(cb, priority, userData));
    }
    ScopedListener onPlayerTrackEntity(std::function<void(MantlePlayerEntityActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerTrackEntity), &MantleEventApi::onPlayerTrackEntity)) return ScopedListener();
        return on(&MantleEventApi::onPlayerTrackEntity, std::move(fn), priority);
    }

    ScopedListener onPlayerUntrackEntity(MantlePlayerEntityActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerUntrackEntity), &MantleEventApi::onPlayerUntrackEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerUntrackEntity(cb, priority, userData));
    }
    ScopedListener onPlayerUntrackEntity(std::function<void(MantlePlayerEntityActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerUntrackEntity), &MantleEventApi::onPlayerUntrackEntity)) return ScopedListener();
        return on(&MantleEventApi::onPlayerUntrackEntity, std::move(fn), priority);
    }

    ScopedListener onEntityPortalEnter(MantlePortalCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityPortalEnter), &MantleEventApi::onEntityPortalEnter)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityPortalEnter(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityPortalEnter(std::function<void(MantlePortalEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityPortalEnter), &MantleEventApi::onEntityPortalEnter)) return ScopedListener();
        return on(&MantleEventApi::onEntityPortalEnter, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPortalCreate(MantlePortalCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPortalCreate), &MantleEventApi::onPortalCreate)) return ScopedListener();
        return ScopedListener(api_, api_->onPortalCreate(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPortalCreate(std::function<void(MantlePortalEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPortalCreate), &MantleEventApi::onPortalCreate)) return ScopedListener();
        return on(&MantleEventApi::onPortalCreate, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onChunkPopulate(MantleWorldLifecycleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onChunkPopulate), &MantleEventApi::onChunkPopulate)) return ScopedListener();
        return ScopedListener(api_, api_->onChunkPopulate(cb, priority, userData));
    }
    ScopedListener onChunkPopulate(std::function<void(MantleWorldLifecycleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onChunkPopulate), &MantleEventApi::onChunkPopulate)) return ScopedListener();
        return on(&MantleEventApi::onChunkPopulate, std::move(fn), priority);
    }

    ScopedListener onWorldSave(MantleWorldLifecycleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onWorldSave), &MantleEventApi::onWorldSave)) return ScopedListener();
        return ScopedListener(api_, api_->onWorldSave(cb, priority, userData));
    }
    ScopedListener onWorldSave(std::function<void(MantleWorldLifecycleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onWorldSave), &MantleEventApi::onWorldSave)) return ScopedListener();
        return on(&MantleEventApi::onWorldSave, std::move(fn), priority);
    }

    ScopedListener onEntityChangeBlock(MantleEntityBlockInteractionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityChangeBlock), &MantleEventApi::onEntityChangeBlock)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityChangeBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityChangeBlock(std::function<void(MantleEntityBlockInteractionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityChangeBlock), &MantleEventApi::onEntityChangeBlock)) return ScopedListener();
        return on(&MantleEventApi::onEntityChangeBlock, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPrepareItemCraft(MantleCraftingStationCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPrepareItemCraft), &MantleEventApi::onPrepareItemCraft)) return ScopedListener();
        return ScopedListener(api_, api_->onPrepareItemCraft(cb, priority, userData));
    }
    ScopedListener onPrepareItemCraft(std::function<void(MantleCraftingStationEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPrepareItemCraft), &MantleEventApi::onPrepareItemCraft)) return ScopedListener();
        return on(&MantleEventApi::onPrepareItemCraft, std::move(fn), priority);
    }

    ScopedListener onPrepareAnvil(MantleCraftingStationCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPrepareAnvil), &MantleEventApi::onPrepareAnvil)) return ScopedListener();
        return ScopedListener(api_, api_->onPrepareAnvil(cb, priority, userData));
    }
    ScopedListener onPrepareAnvil(std::function<void(MantleCraftingStationEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPrepareAnvil), &MantleEventApi::onPrepareAnvil)) return ScopedListener();
        return on(&MantleEventApi::onPrepareAnvil, std::move(fn), priority);
    }

    ScopedListener onRedstoneCircuitEvaluate(MantleRedstoneMechanismCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onRedstoneCircuitEvaluate), &MantleEventApi::onRedstoneCircuitEvaluate)) return ScopedListener();
        return ScopedListener(api_, api_->onRedstoneCircuitEvaluate(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onRedstoneCircuitEvaluate(std::function<void(MantleRedstoneMechanismEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onRedstoneCircuitEvaluate), &MantleEventApi::onRedstoneCircuitEvaluate)) return ScopedListener();
        return on(&MantleEventApi::onRedstoneCircuitEvaluate, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityCombust(MantleEntityCombatCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityCombust), &MantleEventApi::onEntityCombust)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityCombust(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityCombust(std::function<void(MantleEntityCombatEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityCombust), &MantleEventApi::onEntityCombust)) return ScopedListener();
        return on(&MantleEventApi::onEntityCombust, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityDamageByBlock(MantleEntityCombatCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDamageByBlock), &MantleEventApi::onEntityDamageByBlock)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDamageByBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityDamageByBlock(std::function<void(MantleEntityCombatEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDamageByBlock), &MantleEventApi::onEntityDamageByBlock)) return ScopedListener();
        return on(&MantleEventApi::onEntityDamageByBlock, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onVehicleCreate(MantleVehicleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVehicleCreate), &MantleEventApi::onVehicleCreate)) return ScopedListener();
        return ScopedListener(api_, api_->onVehicleCreate(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVehicleCreate(std::function<void(MantleVehicleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVehicleCreate), &MantleEventApi::onVehicleCreate)) return ScopedListener();
        return on(&MantleEventApi::onVehicleCreate, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onVehicleDamage(MantleVehicleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVehicleDamage), &MantleEventApi::onVehicleDamage)) return ScopedListener();
        return ScopedListener(api_, api_->onVehicleDamage(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVehicleDamage(std::function<void(MantleVehicleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVehicleDamage), &MantleEventApi::onVehicleDamage)) return ScopedListener();
        return on(&MantleEventApi::onVehicleDamage, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onVehicleDestroy(MantleVehicleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVehicleDestroy), &MantleEventApi::onVehicleDestroy)) return ScopedListener();
        return ScopedListener(api_, api_->onVehicleDestroy(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVehicleDestroy(std::function<void(MantleVehicleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVehicleDestroy), &MantleEventApi::onVehicleDestroy)) return ScopedListener();
        return on(&MantleEventApi::onVehicleDestroy, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerLeashEntity(MantlePlayerEntityActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLeashEntity), &MantleEventApi::onPlayerLeashEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLeashEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerLeashEntity(std::function<void(MantlePlayerEntityActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLeashEntity), &MantleEventApi::onPlayerLeashEntity)) return ScopedListener();
        return on(&MantleEventApi::onPlayerLeashEntity, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerUnleashEntity(MantlePlayerEntityActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerUnleashEntity), &MantleEventApi::onPlayerUnleashEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerUnleashEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerUnleashEntity(std::function<void(MantlePlayerEntityActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerUnleashEntity), &MantleEventApi::onPlayerUnleashEntity)) return ScopedListener();
        return on(&MantleEventApi::onPlayerUnleashEntity, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerInteractEntityAt(MantlePlayerEntityActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerInteractEntityAt), &MantleEventApi::onPlayerInteractEntityAt)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerInteractEntityAt(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerInteractEntityAt(std::function<void(MantlePlayerEntityActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerInteractEntityAt), &MantleEventApi::onPlayerInteractEntityAt)) return ScopedListener();
        return on(&MantleEventApi::onPlayerInteractEntityAt, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerBucketEntity(MantlePlayerEntityActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBucketEntity), &MantleEventApi::onPlayerBucketEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBucketEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerBucketEntity(std::function<void(MantlePlayerEntityActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBucketEntity), &MantleEventApi::onPlayerBucketEntity)) return ScopedListener();
        return on(&MantleEventApi::onPlayerBucketEntity, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerTakeLecternBook(MantlePlayerBlockActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerTakeLecternBook), &MantleEventApi::onPlayerTakeLecternBook)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerTakeLecternBook(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerTakeLecternBook(std::function<void(MantlePlayerBlockActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerTakeLecternBook), &MantleEventApi::onPlayerTakeLecternBook)) return ScopedListener();
        return on(&MantleEventApi::onPlayerTakeLecternBook, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerHarvestBlock(MantlePlayerBlockActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerHarvestBlock), &MantleEventApi::onPlayerHarvestBlock)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerHarvestBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerHarvestBlock(std::function<void(MantlePlayerBlockActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerHarvestBlock), &MantleEventApi::onPlayerHarvestBlock)) return ScopedListener();
        return on(&MantleEventApi::onPlayerHarvestBlock, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockSpread(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockSpread), &MantleEventApi::onBlockSpread)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockSpread(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockSpread(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockSpread), &MantleEventApi::onBlockSpread)) return ScopedListener();
        return on(&MantleEventApi::onBlockSpread, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockMultiPlace(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockMultiPlace), &MantleEventApi::onBlockMultiPlace)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockMultiPlace(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockMultiPlace(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockMultiPlace), &MantleEventApi::onBlockMultiPlace)) return ScopedListener();
        return on(&MantleEventApi::onBlockMultiPlace, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityEffectRemove(MantleEntityEffectStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEffectRemove), &MantleEventApi::onEntityEffectRemove)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEffectRemove(cb, priority, userData));
    }
    ScopedListener onEntityEffectRemove(std::function<void(MantleEntityEffectStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEffectRemove), &MantleEventApi::onEntityEffectRemove)) return ScopedListener();
        return on(&MantleEventApi::onEntityEffectRemove, std::move(fn), priority);
    }

    ScopedListener onEntityEffectExpire(MantleEntityEffectStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEffectExpire), &MantleEventApi::onEntityEffectExpire)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEffectExpire(cb, priority, userData));
    }
    ScopedListener onEntityEffectExpire(std::function<void(MantleEntityEffectStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEffectExpire), &MantleEventApi::onEntityEffectExpire)) return ScopedListener();
        return on(&MantleEventApi::onEntityEffectExpire, std::move(fn), priority);
    }

    ScopedListener onPlayerSwapHandItems(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerSwapHandItems), &MantleEventApi::onPlayerSwapHandItems)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerSwapHandItems(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerSwapHandItems(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerSwapHandItems), &MantleEventApi::onPlayerSwapHandItems)) return ScopedListener();
        return on(&MantleEventApi::onPlayerSwapHandItems, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerOpenSign(MantlePlayerBlockActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerOpenSign), &MantleEventApi::onPlayerOpenSign)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerOpenSign(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerOpenSign(std::function<void(MantlePlayerBlockActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerOpenSign), &MantleEventApi::onPlayerOpenSign)) return ScopedListener();
        return on(&MantleEventApi::onPlayerOpenSign, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerVelocity(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerVelocity), &MantleEventApi::onPlayerVelocity)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerVelocity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerVelocity(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerVelocity), &MantleEventApi::onPlayerVelocity)) return ScopedListener();
        return on(&MantleEventApi::onPlayerVelocity, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerPickupExperience(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerPickupExperience), &MantleEventApi::onPlayerPickupExperience)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerPickupExperience(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerPickupExperience(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerPickupExperience), &MantleEventApi::onPlayerPickupExperience)) return ScopedListener();
        return on(&MantleEventApi::onPlayerPickupExperience, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityPickupItem(MantleItemEntityCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityPickupItem), &MantleEventApi::onEntityPickupItem)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityPickupItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityPickupItem(std::function<void(MantleItemEntityEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityPickupItem), &MantleEventApi::onEntityPickupItem)) return ScopedListener();
        return on(&MantleEventApi::onEntityPickupItem, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerInventorySlotChange(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerInventorySlotChange), &MantleEventApi::onPlayerInventorySlotChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerInventorySlotChange(cb, priority, userData));
    }
    ScopedListener onPlayerInventorySlotChange(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerInventorySlotChange), &MantleEventApi::onPlayerInventorySlotChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerInventorySlotChange, std::move(fn), priority);
    }

    ScopedListener onEntityBreakDoor(MantleEntityBlockInteractionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityBreakDoor), &MantleEventApi::onEntityBreakDoor)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityBreakDoor(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityBreakDoor(std::function<void(MantleEntityBlockInteractionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityBreakDoor), &MantleEventApi::onEntityBreakDoor)) return ScopedListener();
        return on(&MantleEventApi::onEntityBreakDoor, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerFailMove(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerFailMove), &MantleEventApi::onPlayerFailMove)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerFailMove(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerFailMove(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerFailMove), &MantleEventApi::onPlayerFailMove)) return ScopedListener();
        return on(&MantleEventApi::onPlayerFailMove, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onThunderChange(MantleEnvironmentCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onThunderChange), &MantleEventApi::onThunderChange)) return ScopedListener();
        return ScopedListener(api_, api_->onThunderChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onThunderChange(std::function<void(MantleEnvironmentEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onThunderChange), &MantleEventApi::onThunderChange)) return ScopedListener();
        return on(&MantleEventApi::onThunderChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onLightningStrike(MantleEnvironmentCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLightningStrike), &MantleEventApi::onLightningStrike)) return ScopedListener();
        return ScopedListener(api_, api_->onLightningStrike(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onLightningStrike(std::function<void(MantleEnvironmentEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLightningStrike), &MantleEventApi::onLightningStrike)) return ScopedListener();
        return on(&MantleEventApi::onLightningStrike, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerEditBook(MantlePlayerBlockActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerEditBook), &MantleEventApi::onPlayerEditBook)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerEditBook(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerEditBook(std::function<void(MantlePlayerBlockActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerEditBook), &MantleEventApi::onPlayerEditBook)) return ScopedListener();
        return on(&MantleEventApi::onPlayerEditBook, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerItemMend(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemMend), &MantleEventApi::onPlayerItemMend)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemMend(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemMend(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemMend), &MantleEventApi::onPlayerItemMend)) return ScopedListener();
        return on(&MantleEventApi::onPlayerItemMend, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPotionSplash(MantleEntityEffectStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPotionSplash), &MantleEventApi::onPotionSplash)) return ScopedListener();
        return ScopedListener(api_, api_->onPotionSplash(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPotionSplash(std::function<void(MantleEntityEffectStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPotionSplash), &MantleEventApi::onPotionSplash)) return ScopedListener();
        return on(&MantleEventApi::onPotionSplash, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onLingeringPotionSplash(MantleEntityEffectStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLingeringPotionSplash), &MantleEventApi::onLingeringPotionSplash)) return ScopedListener();
        return ScopedListener(api_, api_->onLingeringPotionSplash(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onLingeringPotionSplash(std::function<void(MantleEntityEffectStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLingeringPotionSplash), &MantleEventApi::onLingeringPotionSplash)) return ScopedListener();
        return on(&MantleEventApi::onLingeringPotionSplash, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockDamageStart(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockDamageStart), &MantleEventApi::onBlockDamageStart)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockDamageStart(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockDamageStart(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockDamageStart), &MantleEventApi::onBlockDamageStart)) return ScopedListener();
        return on(&MantleEventApi::onBlockDamageStart, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockDamageAbort(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockDamageAbort), &MantleEventApi::onBlockDamageAbort)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockDamageAbort(cb, priority, userData));
    }
    ScopedListener onBlockDamageAbort(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockDamageAbort), &MantleEventApi::onBlockDamageAbort)) return ScopedListener();
        return on(&MantleEventApi::onBlockDamageAbort, std::move(fn), priority);
    }

    ScopedListener onPlayerSetSpawn(MantlePlayerBlockActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerSetSpawn), &MantleEventApi::onPlayerSetSpawn)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerSetSpawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerSetSpawn(std::function<void(MantlePlayerBlockActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerSetSpawn), &MantleEventApi::onPlayerSetSpawn)) return ScopedListener();
        return on(&MantleEventApi::onPlayerSetSpawn, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerShieldDisable(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerShieldDisable), &MantleEventApi::onPlayerShieldDisable)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerShieldDisable(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerShieldDisable(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerShieldDisable), &MantleEventApi::onPlayerShieldDisable)) return ScopedListener();
        return on(&MantleEventApi::onPlayerShieldDisable, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerExpChange(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerExpChange), &MantleEventApi::onPlayerExpChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerExpChange(cb, priority, userData));
    }
    ScopedListener onPlayerExpChange(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerExpChange), &MantleEventApi::onPlayerExpChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerExpChange, std::move(fn), priority);
    }

    ScopedListener onPlayerFoodLevelChange(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerFoodLevelChange), &MantleEventApi::onPlayerFoodLevelChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerFoodLevelChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerFoodLevelChange(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerFoodLevelChange), &MantleEventApi::onPlayerFoodLevelChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerFoodLevelChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onInventoryClose(MantleInventoryCloseCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onInventoryClose), &MantleEventApi::onInventoryClose)) return ScopedListener();
        return ScopedListener(api_, api_->onInventoryClose(cb, priority, userData));
    }
    ScopedListener onInventoryClose(std::function<void(MantleInventoryCloseEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onInventoryClose), &MantleEventApi::onInventoryClose)) return ScopedListener();
        return on(&MantleEventApi::onInventoryClose, std::move(fn), priority);
    }

    ScopedListener onPlayerButtonInput(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerButtonInput), &MantleEventApi::onPlayerButtonInput)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerButtonInput(cb, priority, userData));
    }
    ScopedListener onPlayerButtonInput(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerButtonInput), &MantleEventApi::onPlayerButtonInput)) return ScopedListener();
        return on(&MantleEventApi::onPlayerButtonInput, std::move(fn), priority);
    }

    ScopedListener onPlayerJump(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerJump), &MantleEventApi::onPlayerJump)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerJump(cb, priority, userData));
    }
    ScopedListener onPlayerJump(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerJump), &MantleEventApi::onPlayerJump)) return ScopedListener();
        return on(&MantleEventApi::onPlayerJump, std::move(fn), priority);
    }

    ScopedListener onPlayerStopUsingItem(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerStopUsingItem), &MantleEventApi::onPlayerStopUsingItem)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerStopUsingItem(cb, priority, userData));
    }
    ScopedListener onPlayerStopUsingItem(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerStopUsingItem), &MantleEventApi::onPlayerStopUsingItem)) return ScopedListener();
        return on(&MantleEventApi::onPlayerStopUsingItem, std::move(fn), priority);
    }

    ScopedListener onEntityRegainHealth(MantleEntityCombatCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityRegainHealth), &MantleEventApi::onEntityRegainHealth)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityRegainHealth(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityRegainHealth(std::function<void(MantleEntityCombatEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityRegainHealth), &MantleEventApi::onEntityRegainHealth)) return ScopedListener();
        return on(&MantleEventApi::onEntityRegainHealth, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityHealthChanged(MantleEntityCombatCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityHealthChanged), &MantleEventApi::onEntityHealthChanged)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityHealthChanged(cb, priority, userData));
    }
    ScopedListener onEntityHealthChanged(std::function<void(MantleEntityCombatEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityHealthChanged), &MantleEventApi::onEntityHealthChanged)) return ScopedListener();
        return on(&MantleEventApi::onEntityHealthChanged, std::move(fn), priority);
    }

    ScopedListener onPlayerItemDamage(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemDamage), &MantleEventApi::onPlayerItemDamage)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemDamage(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemDamage(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemDamage), &MantleEventApi::onPlayerItemDamage)) return ScopedListener();
        return on(&MantleEventApi::onPlayerItemDamage, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerItemBreak(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemBreak), &MantleEventApi::onPlayerItemBreak)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemBreak(cb, priority, userData));
    }
    ScopedListener onPlayerItemBreak(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerItemBreak), &MantleEventApi::onPlayerItemBreak)) return ScopedListener();
        return on(&MantleEventApi::onPlayerItemBreak, std::move(fn), priority);
    }

    ScopedListener onPlayerBreakBlockDrops(MantleBlockBreakDropsCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBreakBlockDrops), &MantleEventApi::onPlayerBreakBlockDrops)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBreakBlockDrops(cb, priority, userData));
    }
    ScopedListener onPlayerBreakBlockDrops(std::function<void(MantleBlockBreakDropsEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBreakBlockDrops), &MantleEventApi::onPlayerBreakBlockDrops)) return ScopedListener();
        return on(&MantleEventApi::onPlayerBreakBlockDrops, std::move(fn), priority);
    }

    ScopedListener onButtonPush(MantleRedstoneMechanismCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onButtonPush), &MantleEventApi::onButtonPush)) return ScopedListener();
        return ScopedListener(api_, api_->onButtonPush(cb, priority, userData));
    }
    ScopedListener onButtonPush(std::function<void(MantleRedstoneMechanismEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onButtonPush), &MantleEventApi::onButtonPush)) return ScopedListener();
        return on(&MantleEventApi::onButtonPush, std::move(fn), priority);
    }

    ScopedListener onLeverAction(MantleRedstoneMechanismCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLeverAction), &MantleEventApi::onLeverAction)) return ScopedListener();
        return ScopedListener(api_, api_->onLeverAction(cb, priority, userData));
    }
    ScopedListener onLeverAction(std::function<void(MantleRedstoneMechanismEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onLeverAction), &MantleEventApi::onLeverAction)) return ScopedListener();
        return on(&MantleEventApi::onLeverAction, std::move(fn), priority);
    }

    ScopedListener onPressurePlatePush(MantleRedstoneMechanismCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPressurePlatePush), &MantleEventApi::onPressurePlatePush)) return ScopedListener();
        return ScopedListener(api_, api_->onPressurePlatePush(cb, priority, userData));
    }
    ScopedListener onPressurePlatePush(std::function<void(MantleRedstoneMechanismEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPressurePlatePush), &MantleEventApi::onPressurePlatePush)) return ScopedListener();
        return on(&MantleEventApi::onPressurePlatePush, std::move(fn), priority);
    }

    ScopedListener onTripWireTrip(MantleRedstoneMechanismCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onTripWireTrip), &MantleEventApi::onTripWireTrip)) return ScopedListener();
        return ScopedListener(api_, api_->onTripWireTrip(cb, priority, userData));
    }
    ScopedListener onTripWireTrip(std::function<void(MantleRedstoneMechanismEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onTripWireTrip), &MantleEventApi::onTripWireTrip)) return ScopedListener();
        return on(&MantleEventApi::onTripWireTrip, std::move(fn), priority);
    }

    ScopedListener onEntityHitBlock(MantleEntityBlockInteractionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityHitBlock), &MantleEventApi::onEntityHitBlock)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityHitBlock(cb, priority, userData));
    }
    ScopedListener onEntityHitBlock(std::function<void(MantleEntityBlockInteractionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityHitBlock), &MantleEventApi::onEntityHitBlock)) return ScopedListener();
        return on(&MantleEventApi::onEntityHitBlock, std::move(fn), priority);
    }

    ScopedListener onEntityHitEntity(MantleEntityCombatCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityHitEntity), &MantleEventApi::onEntityHitEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityHitEntity(cb, priority, userData));
    }
    ScopedListener onEntityHitEntity(std::function<void(MantleEntityCombatEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityHitEntity), &MantleEventApi::onEntityHitEntity)) return ScopedListener();
        return on(&MantleEventApi::onEntityHitEntity, std::move(fn), priority);
    }

    ScopedListener onPlayerSpawn(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerSpawn), &MantleEventApi::onPlayerSpawn)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerSpawn(cb, priority, userData));
    }
    ScopedListener onPlayerSpawn(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerSpawn), &MantleEventApi::onPlayerSpawn)) return ScopedListener();
        return on(&MantleEventApi::onPlayerSpawn, std::move(fn), priority);
    }

    ScopedListener onItemStartUse(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemStartUse), &MantleEventApi::onItemStartUse)) return ScopedListener();
        return ScopedListener(api_, api_->onItemStartUse(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onItemStartUse(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemStartUse), &MantleEventApi::onItemStartUse)) return ScopedListener();
        return on(&MantleEventApi::onItemStartUse, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onItemCompleteUse(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemCompleteUse), &MantleEventApi::onItemCompleteUse)) return ScopedListener();
        return ScopedListener(api_, api_->onItemCompleteUse(cb, priority, userData));
    }
    ScopedListener onItemCompleteUse(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemCompleteUse), &MantleEventApi::onItemCompleteUse)) return ScopedListener();
        return on(&MantleEventApi::onItemCompleteUse, std::move(fn), priority);
    }

    ScopedListener onItemReleaseUse(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemReleaseUse), &MantleEventApi::onItemReleaseUse)) return ScopedListener();
        return ScopedListener(api_, api_->onItemReleaseUse(cb, priority, userData));
    }
    ScopedListener onItemReleaseUse(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onItemReleaseUse), &MantleEventApi::onItemReleaseUse)) return ScopedListener();
        return on(&MantleEventApi::onItemReleaseUse, std::move(fn), priority);
    }

    ScopedListener onPlayerEmote(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerEmote), &MantleEventApi::onPlayerEmote)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerEmote(cb, priority, userData));
    }
    ScopedListener onPlayerEmote(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerEmote), &MantleEventApi::onPlayerEmote)) return ScopedListener();
        return on(&MantleEventApi::onPlayerEmote, std::move(fn), priority);
    }

    ScopedListener onPlayerInputModeChange(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerInputModeChange), &MantleEventApi::onPlayerInputModeChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerInputModeChange(cb, priority, userData));
    }
    ScopedListener onPlayerInputModeChange(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerInputModeChange), &MantleEventApi::onPlayerInputModeChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerInputModeChange, std::move(fn), priority);
    }

    ScopedListener onTargetBlockHit(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onTargetBlockHit), &MantleEventApi::onTargetBlockHit)) return ScopedListener();
        return ScopedListener(api_, api_->onTargetBlockHit(cb, priority, userData));
    }
    ScopedListener onTargetBlockHit(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onTargetBlockHit), &MantleEventApi::onTargetBlockHit)) return ScopedListener();
        return on(&MantleEventApi::onTargetBlockHit, std::move(fn), priority);
    }

    ScopedListener onPressurePlatePop(MantleRedstoneMechanismCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPressurePlatePop), &MantleEventApi::onPressurePlatePop)) return ScopedListener();
        return ScopedListener(api_, api_->onPressurePlatePop(cb, priority, userData));
    }
    ScopedListener onPressurePlatePop(std::function<void(MantleRedstoneMechanismEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPressurePlatePop), &MantleEventApi::onPressurePlatePop)) return ScopedListener();
        return on(&MantleEventApi::onPressurePlatePop, std::move(fn), priority);
    }

    ScopedListener onBrewEvent(MantleCraftingStationCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBrewEvent), &MantleEventApi::onBrewEvent)) return ScopedListener();
        return ScopedListener(api_, api_->onBrewEvent(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBrewEvent(std::function<void(MantleCraftingStationEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBrewEvent), &MantleEventApi::onBrewEvent)) return ScopedListener();
        return on(&MantleEventApi::onBrewEvent, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEnchantItem(MantleCraftingStationCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEnchantItem), &MantleEventApi::onEnchantItem)) return ScopedListener();
        return ScopedListener(api_, api_->onEnchantItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEnchantItem(std::function<void(MantleCraftingStationEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEnchantItem), &MantleEventApi::onEnchantItem)) return ScopedListener();
        return on(&MantleEventApi::onEnchantItem, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerRiptide(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerRiptide), &MantleEventApi::onPlayerRiptide)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerRiptide(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerRiptide(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerRiptide), &MantleEventApi::onPlayerRiptide)) return ScopedListener();
        return on(&MantleEventApi::onPlayerRiptide, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerShearEntity(MantlePlayerEntityActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerShearEntity), &MantleEventApi::onPlayerShearEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerShearEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerShearEntity(std::function<void(MantlePlayerEntityActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerShearEntity), &MantleEventApi::onPlayerShearEntity)) return ScopedListener();
        return on(&MantleEventApi::onPlayerShearEntity, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerElytraBoost(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerElytraBoost), &MantleEventApi::onPlayerElytraBoost)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerElytraBoost(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerElytraBoost(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerElytraBoost), &MantleEventApi::onPlayerElytraBoost)) return ScopedListener();
        return on(&MantleEventApi::onPlayerElytraBoost, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onSlimeSplit(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSlimeSplit), &MantleEventApi::onSlimeSplit)) return ScopedListener();
        return ScopedListener(api_, api_->onSlimeSplit(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSlimeSplit(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSlimeSplit), &MantleEventApi::onSlimeSplit)) return ScopedListener();
        return on(&MantleEventApi::onSlimeSplit, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onSheepDyeWool(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSheepDyeWool), &MantleEventApi::onSheepDyeWool)) return ScopedListener();
        return ScopedListener(api_, api_->onSheepDyeWool(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSheepDyeWool(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSheepDyeWool), &MantleEventApi::onSheepDyeWool)) return ScopedListener();
        return on(&MantleEventApi::onSheepDyeWool, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityEnterLoveMode(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEnterLoveMode), &MantleEventApi::onEntityEnterLoveMode)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEnterLoveMode(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityEnterLoveMode(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEnterLoveMode), &MantleEventApi::onEntityEnterLoveMode)) return ScopedListener();
        return on(&MantleEventApi::onEntityEnterLoveMode, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockCook(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockCook), &MantleEventApi::onBlockCook)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockCook(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockCook(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockCook), &MantleEventApi::onBlockCook)) return ScopedListener();
        return on(&MantleEventApi::onBlockCook, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onSpongeAbsorb(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSpongeAbsorb), &MantleEventApi::onSpongeAbsorb)) return ScopedListener();
        return ScopedListener(api_, api_->onSpongeAbsorb(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSpongeAbsorb(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSpongeAbsorb), &MantleEventApi::onSpongeAbsorb)) return ScopedListener();
        return on(&MantleEventApi::onSpongeAbsorb, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onCauldronLevelChange(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onCauldronLevelChange), &MantleEventApi::onCauldronLevelChange)) return ScopedListener();
        return ScopedListener(api_, api_->onCauldronLevelChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onCauldronLevelChange(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onCauldronLevelChange), &MantleEventApi::onCauldronLevelChange)) return ScopedListener();
        return on(&MantleEventApi::onCauldronLevelChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onNotePlay(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onNotePlay), &MantleEventApi::onNotePlay)) return ScopedListener();
        return ScopedListener(api_, api_->onNotePlay(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onNotePlay(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onNotePlay), &MantleEventApi::onNotePlay)) return ScopedListener();
        return on(&MantleEventApi::onNotePlay, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onRaidFinish(MantleEnvironmentCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onRaidFinish), &MantleEventApi::onRaidFinish)) return ScopedListener();
        return ScopedListener(api_, api_->onRaidFinish(cb, priority, userData));
    }
    ScopedListener onRaidFinish(std::function<void(MantleEnvironmentEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onRaidFinish), &MantleEventApi::onRaidFinish)) return ScopedListener();
        return on(&MantleEventApi::onRaidFinish, std::move(fn), priority);
    }

    ScopedListener onEntityDropItem(MantleItemEntityCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDropItem), &MantleEventApi::onEntityDropItem)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDropItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityDropItem(std::function<void(MantleItemEntityEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityDropItem), &MantleEventApi::onEntityDropItem)) return ScopedListener();
        return on(&MantleEventApi::onEntityDropItem, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityEnterBlock(MantleEntityBlockInteractionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEnterBlock), &MantleEventApi::onEntityEnterBlock)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEnterBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityEnterBlock(std::function<void(MantleEntityBlockInteractionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEnterBlock), &MantleEventApi::onEntityEnterBlock)) return ScopedListener();
        return on(&MantleEventApi::onEntityEnterBlock, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityAirChange(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityAirChange), &MantleEventApi::onEntityAirChange)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityAirChange(cb, priority, userData));
    }
    ScopedListener onEntityAirChange(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityAirChange), &MantleEventApi::onEntityAirChange)) return ScopedListener();
        return on(&MantleEventApi::onEntityAirChange, std::move(fn), priority);
    }

    ScopedListener onEntityPoseChange(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityPoseChange), &MantleEventApi::onEntityPoseChange)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityPoseChange(cb, priority, userData));
    }
    ScopedListener onEntityPoseChange(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityPoseChange), &MantleEventApi::onEntityPoseChange)) return ScopedListener();
        return on(&MantleEventApi::onEntityPoseChange, std::move(fn), priority);
    }

    ScopedListener onTrialSpawnerSpawn(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onTrialSpawnerSpawn), &MantleEventApi::onTrialSpawnerSpawn)) return ScopedListener();
        return ScopedListener(api_, api_->onTrialSpawnerSpawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onTrialSpawnerSpawn(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onTrialSpawnerSpawn), &MantleEventApi::onTrialSpawnerSpawn)) return ScopedListener();
        return on(&MantleEventApi::onTrialSpawnerSpawn, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onVaultDisplayItem(MantleEntityTradeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVaultDisplayItem), &MantleEventApi::onVaultDisplayItem)) return ScopedListener();
        return ScopedListener(api_, api_->onVaultDisplayItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVaultDisplayItem(std::function<void(MantleEntityTradeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVaultDisplayItem), &MantleEventApi::onVaultDisplayItem)) return ScopedListener();
        return on(&MantleEventApi::onVaultDisplayItem, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onVillagerAcquireTrade(MantleEntityTradeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVillagerAcquireTrade), &MantleEventApi::onVillagerAcquireTrade)) return ScopedListener();
        return ScopedListener(api_, api_->onVillagerAcquireTrade(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVillagerAcquireTrade(std::function<void(MantleEntityTradeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVillagerAcquireTrade), &MantleEventApi::onVillagerAcquireTrade)) return ScopedListener();
        return on(&MantleEventApi::onVillagerAcquireTrade, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onVillagerCareerChange(MantleEntityTradeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVillagerCareerChange), &MantleEventApi::onVillagerCareerChange)) return ScopedListener();
        return ScopedListener(api_, api_->onVillagerCareerChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVillagerCareerChange(std::function<void(MantleEntityTradeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVillagerCareerChange), &MantleEventApi::onVillagerCareerChange)) return ScopedListener();
        return on(&MantleEventApi::onVillagerCareerChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onCreeperPower(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onCreeperPower), &MantleEventApi::onCreeperPower)) return ScopedListener();
        return ScopedListener(api_, api_->onCreeperPower(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onCreeperPower(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onCreeperPower), &MantleEventApi::onCreeperPower)) return ScopedListener();
        return on(&MantleEventApi::onCreeperPower, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityCombustByEntity(MantleEntityCombatCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityCombustByEntity), &MantleEventApi::onEntityCombustByEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityCombustByEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityCombustByEntity(std::function<void(MantleEntityCombatEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityCombustByEntity), &MantleEventApi::onEntityCombustByEntity)) return ScopedListener();
        return on(&MantleEventApi::onEntityCombustByEntity, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityCombustByBlock(MantleEntityCombatCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityCombustByBlock), &MantleEventApi::onEntityCombustByBlock)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityCombustByBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityCombustByBlock(std::function<void(MantleEntityCombatEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityCombustByBlock), &MantleEventApi::onEntityCombustByBlock)) return ScopedListener();
        return on(&MantleEventApi::onEntityCombustByBlock, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onWorldLoad(MantleWorldLifecycleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onWorldLoad), &MantleEventApi::onWorldLoad)) return ScopedListener();
        return ScopedListener(api_, api_->onWorldLoad(cb, priority, userData));
    }
    ScopedListener onWorldLoad(std::function<void(MantleWorldLifecycleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onWorldLoad), &MantleEventApi::onWorldLoad)) return ScopedListener();
        return on(&MantleEventApi::onWorldLoad, std::move(fn), priority);
    }

    ScopedListener onPlayerMapInitialize(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerMapInitialize), &MantleEventApi::onPlayerMapInitialize)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerMapInitialize(cb, priority, userData));
    }
    ScopedListener onPlayerMapInitialize(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerMapInitialize), &MantleEventApi::onPlayerMapInitialize)) return ScopedListener();
        return on(&MantleEventApi::onPlayerMapInitialize, std::move(fn), priority);
    }

    ScopedListener onBlockShearEntity(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockShearEntity), &MantleEventApi::onBlockShearEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockShearEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockShearEntity(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockShearEntity), &MantleEventApi::onBlockShearEntity)) return ScopedListener();
        return on(&MantleEventApi::onBlockShearEntity, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityJump(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityJump), &MantleEventApi::onEntityJump)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityJump(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityJump(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityJump), &MantleEventApi::onEntityJump)) return ScopedListener();
        return on(&MantleEventApi::onEntityJump, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onRaidTrigger(MantleEnvironmentCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onRaidTrigger), &MantleEventApi::onRaidTrigger)) return ScopedListener();
        return ScopedListener(api_, api_->onRaidTrigger(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onRaidTrigger(std::function<void(MantleEnvironmentEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onRaidTrigger), &MantleEventApi::onRaidTrigger)) return ScopedListener();
        return on(&MantleEventApi::onRaidTrigger, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEnderDragonChangePhase(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEnderDragonChangePhase), &MantleEventApi::onEnderDragonChangePhase)) return ScopedListener();
        return ScopedListener(api_, api_->onEnderDragonChangePhase(cb, priority, userData));
    }
    ScopedListener onEnderDragonChangePhase(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEnderDragonChangePhase), &MantleEventApi::onEnderDragonChangePhase)) return ScopedListener();
        return on(&MantleEventApi::onEnderDragonChangePhase, std::move(fn), priority);
    }

    ScopedListener onAsyncChatDecorate(MantleChatDecorateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onAsyncChatDecorate), &MantleEventApi::onAsyncChatDecorate)) return ScopedListener();
        return ScopedListener(api_, api_->onAsyncChatDecorate(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onAsyncChatDecorate(std::function<void(MantleChatDecorateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onAsyncChatDecorate), &MantleEventApi::onAsyncChatDecorate)) return ScopedListener();
        return on(&MantleEventApi::onAsyncChatDecorate, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockPhysics(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockPhysics), &MantleEventApi::onBlockPhysics)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockPhysics(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockPhysics(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockPhysics), &MantleEventApi::onBlockPhysics)) return ScopedListener();
        return on(&MantleEventApi::onBlockPhysics, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onFurnaceStartSmelt(MantleFurnaceCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFurnaceStartSmelt), &MantleEventApi::onFurnaceStartSmelt)) return ScopedListener();
        return ScopedListener(api_, api_->onFurnaceStartSmelt(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onFurnaceStartSmelt(std::function<void(MantleFurnaceEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFurnaceStartSmelt), &MantleEventApi::onFurnaceStartSmelt)) return ScopedListener();
        return on(&MantleEventApi::onFurnaceStartSmelt, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBrewingStart(MantleCraftingStationCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBrewingStart), &MantleEventApi::onBrewingStart)) return ScopedListener();
        return ScopedListener(api_, api_->onBrewingStart(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBrewingStart(std::function<void(MantleCraftingStationEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBrewingStart), &MantleEventApi::onBrewingStart)) return ScopedListener();
        return on(&MantleEventApi::onBrewingStart, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPiglinBarter(MantleEntityTradeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPiglinBarter), &MantleEventApi::onPiglinBarter)) return ScopedListener();
        return ScopedListener(api_, api_->onPiglinBarter(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPiglinBarter(std::function<void(MantleEntityTradeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPiglinBarter), &MantleEventApi::onPiglinBarter)) return ScopedListener();
        return on(&MantleEventApi::onPiglinBarter, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onSheepRegrowWool(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSheepRegrowWool), &MantleEventApi::onSheepRegrowWool)) return ScopedListener();
        return ScopedListener(api_, api_->onSheepRegrowWool(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSheepRegrowWool(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSheepRegrowWool), &MantleEventApi::onSheepRegrowWool)) return ScopedListener();
        return on(&MantleEventApi::onSheepRegrowWool, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBatToggleSleep(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBatToggleSleep), &MantleEventApi::onBatToggleSleep)) return ScopedListener();
        return ScopedListener(api_, api_->onBatToggleSleep(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBatToggleSleep(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBatToggleSleep), &MantleEventApi::onBatToggleSleep)) return ScopedListener();
        return on(&MantleEventApi::onBatToggleSleep, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerRecipeDiscover(MantleCraftingStationCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerRecipeDiscover), &MantleEventApi::onPlayerRecipeDiscover)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerRecipeDiscover(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerRecipeDiscover(std::function<void(MantleCraftingStationEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerRecipeDiscover), &MantleEventApi::onPlayerRecipeDiscover)) return ScopedListener();
        return on(&MantleEventApi::onPlayerRecipeDiscover, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onVehicleMove(MantleVehicleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVehicleMove), &MantleEventApi::onVehicleMove)) return ScopedListener();
        return ScopedListener(api_, api_->onVehicleMove(cb, priority, userData));
    }
    ScopedListener onVehicleMove(std::function<void(MantleVehicleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onVehicleMove), &MantleEventApi::onVehicleMove)) return ScopedListener();
        return on(&MantleEventApi::onVehicleMove, std::move(fn), priority);
    }

    ScopedListener onPlayerBedFailEnter(MantlePlayerBlockActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBedFailEnter), &MantleEventApi::onPlayerBedFailEnter)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBedFailEnter(cb, priority, userData));
    }
    ScopedListener onPlayerBedFailEnter(std::function<void(MantlePlayerBlockActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerBedFailEnter), &MantleEventApi::onPlayerBedFailEnter)) return ScopedListener();
        return on(&MantleEventApi::onPlayerBedFailEnter, std::move(fn), priority);
    }

    ScopedListener onPrepareSmithing(MantleCraftingStationCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPrepareSmithing), &MantleEventApi::onPrepareSmithing)) return ScopedListener();
        return ScopedListener(api_, api_->onPrepareSmithing(cb, priority, userData));
    }
    ScopedListener onPrepareSmithing(std::function<void(MantleCraftingStationEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPrepareSmithing), &MantleEventApi::onPrepareSmithing)) return ScopedListener();
        return on(&MantleEventApi::onPrepareSmithing, std::move(fn), priority);
    }

    ScopedListener onGrindstoneUse(MantleCraftingStationCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onGrindstoneUse), &MantleEventApi::onGrindstoneUse)) return ScopedListener();
        return ScopedListener(api_, api_->onGrindstoneUse(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onGrindstoneUse(std::function<void(MantleCraftingStationEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onGrindstoneUse), &MantleEventApi::onGrindstoneUse)) return ScopedListener();
        return on(&MantleEventApi::onGrindstoneUse, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onStonecutterUse(MantleCraftingStationCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onStonecutterUse), &MantleEventApi::onStonecutterUse)) return ScopedListener();
        return ScopedListener(api_, api_->onStonecutterUse(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onStonecutterUse(std::function<void(MantleCraftingStationEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onStonecutterUse), &MantleEventApi::onStonecutterUse)) return ScopedListener();
        return on(&MantleEventApi::onStonecutterUse, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityInsideBlock(MantleEntityBlockInteractionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityInsideBlock), &MantleEventApi::onEntityInsideBlock)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityInsideBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityInsideBlock(std::function<void(MantleEntityBlockInteractionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityInsideBlock), &MantleEventApi::onEntityInsideBlock)) return ScopedListener();
        return on(&MantleEventApi::onEntityInsideBlock, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerStatisticIncrement(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerStatisticIncrement), &MantleEventApi::onPlayerStatisticIncrement)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerStatisticIncrement(cb, priority, userData));
    }
    ScopedListener onPlayerStatisticIncrement(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerStatisticIncrement), &MantleEventApi::onPlayerStatisticIncrement)) return ScopedListener();
        return on(&MantleEventApi::onPlayerStatisticIncrement, std::move(fn), priority);
    }

    ScopedListener onPlayerLecternPageChange(MantlePlayerBlockActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLecternPageChange), &MantleEventApi::onPlayerLecternPageChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLecternPageChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerLecternPageChange(std::function<void(MantlePlayerBlockActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLecternPageChange), &MantleEventApi::onPlayerLecternPageChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerLecternPageChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntitySpellCast(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntitySpellCast), &MantleEventApi::onEntitySpellCast)) return ScopedListener();
        return ScopedListener(api_, api_->onEntitySpellCast(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntitySpellCast(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntitySpellCast), &MantleEventApi::onEntitySpellCast)) return ScopedListener();
        return on(&MantleEventApi::onEntitySpellCast, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBellRing(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBellRing), &MantleEventApi::onBellRing)) return ScopedListener();
        return ScopedListener(api_, api_->onBellRing(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBellRing(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBellRing), &MantleEventApi::onBellRing)) return ScopedListener();
        return on(&MantleEventApi::onBellRing, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onComposterFill(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onComposterFill), &MantleEventApi::onComposterFill)) return ScopedListener();
        return ScopedListener(api_, api_->onComposterFill(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onComposterFill(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onComposterFill), &MantleEventApi::onComposterFill)) return ScopedListener();
        return on(&MantleEventApi::onComposterFill, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onWorldUnload(MantleWorldLifecycleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onWorldUnload), &MantleEventApi::onWorldUnload)) return ScopedListener();
        return ScopedListener(api_, api_->onWorldUnload(cb, priority, userData));
    }
    ScopedListener onWorldUnload(std::function<void(MantleWorldLifecycleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onWorldUnload), &MantleEventApi::onWorldUnload)) return ScopedListener();
        return on(&MantleEventApi::onWorldUnload, std::move(fn), priority);
    }

    ScopedListener onPlayerPickItem(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerPickItem), &MantleEventApi::onPlayerPickItem)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerPickItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerPickItem(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerPickItem), &MantleEventApi::onPlayerPickItem)) return ScopedListener();
        return on(&MantleEventApi::onPlayerPickItem, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onSculkBloom(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSculkBloom), &MantleEventApi::onSculkBloom)) return ScopedListener();
        return ScopedListener(api_, api_->onSculkBloom(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSculkBloom(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onSculkBloom), &MantleEventApi::onSculkBloom)) return ScopedListener();
        return on(&MantleEventApi::onSculkBloom, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onCopperOxidize(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onCopperOxidize), &MantleEventApi::onCopperOxidize)) return ScopedListener();
        return ScopedListener(api_, api_->onCopperOxidize(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onCopperOxidize(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onCopperOxidize), &MantleEventApi::onCopperOxidize)) return ScopedListener();
        return on(&MantleEventApi::onCopperOxidize, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onCopperWax(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onCopperWax), &MantleEventApi::onCopperWax)) return ScopedListener();
        return ScopedListener(api_, api_->onCopperWax(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onCopperWax(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onCopperWax), &MantleEventApi::onCopperWax)) return ScopedListener();
        return on(&MantleEventApi::onCopperWax, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onDimensionTickPost(MantleWorldLifecycleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onDimensionTickPost), &MantleEventApi::onDimensionTickPost)) return ScopedListener();
        return ScopedListener(api_, api_->onDimensionTickPost(cb, priority, userData));
    }
    ScopedListener onDimensionTickPost(std::function<void(MantleWorldLifecycleEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onDimensionTickPost), &MantleEventApi::onDimensionTickPost)) return ScopedListener();
        return on(&MantleEventApi::onDimensionTickPost, std::move(fn), priority);
    }

    ScopedListener onPlayerRotate(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerRotate), &MantleEventApi::onPlayerRotate)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerRotate(cb, priority, userData));
    }
    ScopedListener onPlayerRotate(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerRotate), &MantleEventApi::onPlayerRotate)) return ScopedListener();
        return on(&MantleEventApi::onPlayerRotate, std::move(fn), priority);
    }

    ScopedListener onPlayerEggThrow(MantlePlayerItemActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerEggThrow), &MantleEventApi::onPlayerEggThrow)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerEggThrow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerEggThrow(std::function<void(MantlePlayerItemActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerEggThrow), &MantleEventApi::onPlayerEggThrow)) return ScopedListener();
        return on(&MantleEventApi::onPlayerEggThrow, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onExpBottleSplash(MantleEntityEffectStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onExpBottleSplash), &MantleEventApi::onExpBottleSplash)) return ScopedListener();
        return ScopedListener(api_, api_->onExpBottleSplash(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onExpBottleSplash(std::function<void(MantleEntityEffectStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onExpBottleSplash), &MantleEventApi::onExpBottleSplash)) return ScopedListener();
        return on(&MantleEventApi::onExpBottleSplash, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerLocaleChange(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLocaleChange), &MantleEventApi::onPlayerLocaleChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLocaleChange(cb, priority, userData));
    }
    ScopedListener onPlayerLocaleChange(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLocaleChange), &MantleEventApi::onPlayerLocaleChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerLocaleChange, std::move(fn), priority);
    }

    ScopedListener onFurnaceExtract(MantleFurnaceCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFurnaceExtract), &MantleEventApi::onFurnaceExtract)) return ScopedListener();
        return ScopedListener(api_, api_->onFurnaceExtract(cb, priority, userData));
    }
    ScopedListener onFurnaceExtract(std::function<void(MantleFurnaceEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFurnaceExtract), &MantleEventApi::onFurnaceExtract)) return ScopedListener();
        return on(&MantleEventApi::onFurnaceExtract, std::move(fn), priority);
    }

    ScopedListener onAreaEffectCloudApply(MantleEntityEffectStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onAreaEffectCloudApply), &MantleEventApi::onAreaEffectCloudApply)) return ScopedListener();
        return ScopedListener(api_, api_->onAreaEffectCloudApply(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onAreaEffectCloudApply(std::function<void(MantleEntityEffectStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onAreaEffectCloudApply), &MantleEventApi::onAreaEffectCloudApply)) return ScopedListener();
        return on(&MantleEventApi::onAreaEffectCloudApply, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockReceiveGameEvent(MantleBlockStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockReceiveGameEvent), &MantleEventApi::onBlockReceiveGameEvent)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockReceiveGameEvent(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockReceiveGameEvent(std::function<void(MantleBlockStateChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockReceiveGameEvent), &MantleEventApi::onBlockReceiveGameEvent)) return ScopedListener();
        return on(&MantleEventApi::onBlockReceiveGameEvent, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onWardenAngerChange(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onWardenAngerChange), &MantleEventApi::onWardenAngerChange)) return ScopedListener();
        return ScopedListener(api_, api_->onWardenAngerChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onWardenAngerChange(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onWardenAngerChange), &MantleEventApi::onWardenAngerChange)) return ScopedListener();
        return on(&MantleEventApi::onWardenAngerChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityEffectModify(MantleEntityEffectStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEffectModify), &MantleEventApi::onEntityEffectModify)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEffectModify(cb, priority, userData));
    }
    ScopedListener onEntityEffectModify(std::function<void(MantleEntityEffectStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityEffectModify), &MantleEventApi::onEntityEffectModify)) return ScopedListener();
        return on(&MantleEventApi::onEntityEffectModify, std::move(fn), priority);
    }

    ScopedListener onPistonPushEntity(MantleRedstoneMechanismCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPistonPushEntity), &MantleEventApi::onPistonPushEntity)) return ScopedListener();
        return ScopedListener(api_, api_->onPistonPushEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPistonPushEntity(std::function<void(MantleRedstoneMechanismEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPistonPushEntity), &MantleEventApi::onPistonPushEntity)) return ScopedListener();
        return on(&MantleEventApi::onPistonPushEntity, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerSignBook(MantlePlayerBlockActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerSignBook), &MantleEventApi::onPlayerSignBook)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerSignBook(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerSignBook(std::function<void(MantlePlayerBlockActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerSignBook), &MantleEventApi::onPlayerSignBook)) return ScopedListener();
        return on(&MantleEventApi::onPlayerSignBook, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onProjectileDeflect(MantleEntityCombatCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onProjectileDeflect), &MantleEventApi::onProjectileDeflect)) return ScopedListener();
        return ScopedListener(api_, api_->onProjectileDeflect(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onProjectileDeflect(std::function<void(MantleEntityCombatEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onProjectileDeflect), &MantleEventApi::onProjectileDeflect)) return ScopedListener();
        return on(&MantleEventApi::onProjectileDeflect, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onEntityLoadCrossbow(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityLoadCrossbow), &MantleEventApi::onEntityLoadCrossbow)) return ScopedListener();
        return ScopedListener(api_, api_->onEntityLoadCrossbow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityLoadCrossbow(std::function<void(MantleEntityLifecycleActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onEntityLoadCrossbow), &MantleEventApi::onEntityLoadCrossbow)) return ScopedListener();
        return on(&MantleEventApi::onEntityLoadCrossbow, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerShearBlock(MantlePlayerBlockActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerShearBlock), &MantleEventApi::onPlayerShearBlock)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerShearBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerShearBlock(std::function<void(MantlePlayerBlockActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerShearBlock), &MantleEventApi::onPlayerShearBlock)) return ScopedListener();
        return on(&MantleEventApi::onPlayerShearBlock, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockDispenseArmor(MantleRedstoneMechanismCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockDispenseArmor), &MantleEventApi::onBlockDispenseArmor)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockDispenseArmor(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockDispenseArmor(std::function<void(MantleRedstoneMechanismEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockDispenseArmor), &MantleEventApi::onBlockDispenseArmor)) return ScopedListener();
        return on(&MantleEventApi::onBlockDispenseArmor, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerLoomPatternSelect(MantleCraftingStationCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLoomPatternSelect), &MantleEventApi::onPlayerLoomPatternSelect)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLoomPatternSelect(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerLoomPatternSelect(std::function<void(MantleCraftingStationEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerLoomPatternSelect), &MantleEventApi::onPlayerLoomPatternSelect)) return ScopedListener();
        return on(&MantleEventApi::onPlayerLoomPatternSelect, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onChunkRadiusChange(MantleChunkRadiusChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onChunkRadiusChange), &MantleEventApi::onChunkRadiusChange)) return ScopedListener();
        return ScopedListener(api_, api_->onChunkRadiusChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onChunkRadiusChange(std::function<void(MantleChunkRadiusChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onChunkRadiusChange), &MantleEventApi::onChunkRadiusChange)) return ScopedListener();
        return on(&MantleEventApi::onChunkRadiusChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerAuthInput(MantlePlayerAuthInputCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerAuthInput), &MantleEventApi::onPlayerAuthInput)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerAuthInput(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerAuthInput(std::function<void(MantlePlayerAuthInputEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerAuthInput), &MantleEventApi::onPlayerAuthInput)) return ScopedListener();
        return on(&MantleEventApi::onPlayerAuthInput, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerAction(MantlePlayerActionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerAction), &MantleEventApi::onPlayerAction)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerAction(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerAction(std::function<void(MantlePlayerActionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerAction), &MantleEventApi::onPlayerAction)) return ScopedListener();
        return on(&MantleEventApi::onPlayerAction, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerSkinChange(MantlePlayerSkinChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerSkinChange), &MantleEventApi::onPlayerSkinChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerSkinChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerSkinChange(std::function<void(MantlePlayerSkinChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerSkinChange), &MantleEventApi::onPlayerSkinChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerSkinChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onPlayerAbilitiesChange(MantlePlayerAbilitiesChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerAbilitiesChange), &MantleEventApi::onPlayerAbilitiesChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerAbilitiesChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerAbilitiesChange(std::function<void(MantlePlayerAbilitiesChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerAbilitiesChange), &MantleEventApi::onPlayerAbilitiesChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerAbilitiesChange, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockActorData(MantleBlockActorDataCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockActorData), &MantleEventApi::onBlockActorData)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockActorData(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockActorData(std::function<void(MantleBlockActorDataEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockActorData), &MantleEventApi::onBlockActorData)) return ScopedListener();
        return on(&MantleEventApi::onBlockActorData, std::move(fn), priority, ignoreCancelled);
    }

    size_t unregisterPluginListeners(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, unregisterPluginListeners), &MantleEventApi::unregisterPluginListeners)) {
            return 0;
        }
        return api_->unregisterPluginListeners(pluginName.c_str());
    }
    const MantleEventApi* raw() const { return api_; }

private:
    const MantleEventApi* api_ = nullptr;
};

} // namespace mantle::sdk
