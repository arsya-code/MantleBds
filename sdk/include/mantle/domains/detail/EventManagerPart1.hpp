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
