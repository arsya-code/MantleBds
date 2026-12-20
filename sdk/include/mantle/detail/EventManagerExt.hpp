// Auto-generated C++17 SDK parity extension for EventManager (MantleEventApi)
// Included directly inside class EventManager in MantleAPI.hpp

    ScopedListener onConfigReload(MantleLifecycleCallback cb, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onConfigReload) + sizeof(api_->onConfigReload) || !api_->onConfigReload) return ScopedListener();
        return ScopedListener(api_, api_->onConfigReload(cb, userData));
    }

    ScopedListener onServerStopping(MantleLifecycleCallback cb, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onServerStopping) + sizeof(api_->onServerStopping) || !api_->onServerStopping) return ScopedListener();
        return ScopedListener(api_, api_->onServerStopping(cb, userData));
    }

    ScopedListener onPlayerPreLogin(MantlePlayerPreLoginCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerPreLogin) + sizeof(api_->onPlayerPreLogin) || !api_->onPlayerPreLogin) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerPreLogin(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerPreLogin(std::function<void(MantlePlayerPreLoginEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerPreLogin) + sizeof(api_->onPlayerPreLogin) || !api_->onPlayerPreLogin) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerPreLoginEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerPreLoginEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerPreLoginEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerPreLogin(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerQuit(MantlePlayerQuitCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerQuit) + sizeof(api_->onPlayerQuit) || !api_->onPlayerQuit) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerQuit(cb, priority, userData));
    }
    ScopedListener onPlayerQuit(std::function<void(const MantlePlayerQuitEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerQuit) + sizeof(api_->onPlayerQuit) || !api_->onPlayerQuit) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantlePlayerQuitEvent*)>>(std::move(fn));
        auto trampoline = [](const MantlePlayerQuitEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantlePlayerQuitEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerQuit(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerRespawn(MantlePlayerRespawnCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerRespawn) + sizeof(api_->onPlayerRespawn) || !api_->onPlayerRespawn) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerRespawn(cb, priority, userData));
    }
    ScopedListener onPlayerRespawn(std::function<void(const MantlePlayerRespawnEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerRespawn) + sizeof(api_->onPlayerRespawn) || !api_->onPlayerRespawn) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantlePlayerRespawnEvent*)>>(std::move(fn));
        auto trampoline = [](const MantlePlayerRespawnEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantlePlayerRespawnEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerRespawn(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerDeath(MantlePlayerDeathCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerDeath) + sizeof(api_->onPlayerDeath) || !api_->onPlayerDeath) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerDeath(cb, priority, userData));
    }
    ScopedListener onPlayerDeath(std::function<void(const MantlePlayerDeathEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerDeath) + sizeof(api_->onPlayerDeath) || !api_->onPlayerDeath) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantlePlayerDeathEvent*)>>(std::move(fn));
        auto trampoline = [](const MantlePlayerDeathEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantlePlayerDeathEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerDeath(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerMove(MantlePlayerMoveCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerMove) + sizeof(api_->onPlayerMove) || !api_->onPlayerMove) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerMove(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerMove(std::function<void(MantlePlayerMoveEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerMove) + sizeof(api_->onPlayerMove) || !api_->onPlayerMove) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerMoveEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerMoveEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerMoveEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerMove(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerDimensionChange(MantleDimensionChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerDimensionChange) + sizeof(api_->onPlayerDimensionChange) || !api_->onPlayerDimensionChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerDimensionChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerDimensionChange(std::function<void(MantleDimensionChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerDimensionChange) + sizeof(api_->onPlayerDimensionChange) || !api_->onPlayerDimensionChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleDimensionChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleDimensionChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleDimensionChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerDimensionChange(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerCommandPreprocess(MantleCommandPreprocessCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerCommandPreprocess) + sizeof(api_->onPlayerCommandPreprocess) || !api_->onPlayerCommandPreprocess) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerCommandPreprocess(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerCommandPreprocess(std::function<void(MantleCommandPreprocessEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerCommandPreprocess) + sizeof(api_->onPlayerCommandPreprocess) || !api_->onPlayerCommandPreprocess) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleCommandPreprocessEvent*)>>(std::move(fn));
        auto trampoline = [](MantleCommandPreprocessEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleCommandPreprocessEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerCommandPreprocess(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerItemUse(MantleItemUseCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemUse) + sizeof(api_->onPlayerItemUse) || !api_->onPlayerItemUse) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemUse(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemUse(std::function<void(MantleItemUseEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemUse) + sizeof(api_->onPlayerItemUse) || !api_->onPlayerItemUse) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleItemUseEvent*)>>(std::move(fn));
        auto trampoline = [](MantleItemUseEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleItemUseEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerItemUse(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerItemDrop(MantleItemTransferCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemDrop) + sizeof(api_->onPlayerItemDrop) || !api_->onPlayerItemDrop) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemDrop(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemDrop(std::function<void(MantleItemTransferEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemDrop) + sizeof(api_->onPlayerItemDrop) || !api_->onPlayerItemDrop) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleItemTransferEvent*)>>(std::move(fn));
        auto trampoline = [](MantleItemTransferEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleItemTransferEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerItemDrop(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerItemPickup(MantleItemTransferCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemPickup) + sizeof(api_->onPlayerItemPickup) || !api_->onPlayerItemPickup) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemPickup(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemPickup(std::function<void(MantleItemTransferEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemPickup) + sizeof(api_->onPlayerItemPickup) || !api_->onPlayerItemPickup) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleItemTransferEvent*)>>(std::move(fn));
        auto trampoline = [](MantleItemTransferEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleItemTransferEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerItemPickup(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerContainerOpen(MantleContainerOpenCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerContainerOpen) + sizeof(api_->onPlayerContainerOpen) || !api_->onPlayerContainerOpen) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerContainerOpen(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerContainerOpen(std::function<void(MantleContainerOpenEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerContainerOpen) + sizeof(api_->onPlayerContainerOpen) || !api_->onPlayerContainerOpen) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleContainerOpenEvent*)>>(std::move(fn));
        auto trampoline = [](MantleContainerOpenEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleContainerOpenEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerContainerOpen(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerItemStackRequest(MantleItemStackRequestCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemStackRequest) + sizeof(api_->onPlayerItemStackRequest) || !api_->onPlayerItemStackRequest) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemStackRequest(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemStackRequest(std::function<void(MantleItemStackRequestEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemStackRequest) + sizeof(api_->onPlayerItemStackRequest) || !api_->onPlayerItemStackRequest) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleItemStackRequestEvent*)>>(std::move(fn));
        auto trampoline = [](MantleItemStackRequestEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleItemStackRequestEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerItemStackRequest(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockBreak(MantleBlockEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockBreak) + sizeof(api_->onBlockBreak) || !api_->onBlockBreak) return ScopedListener();
        return ScopedListener(api_, api_->onBlockBreak(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockBreak(std::function<void(MantleBlockEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockBreak) + sizeof(api_->onBlockBreak) || !api_->onBlockBreak) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleBlockEvent*)>>(std::move(fn));
        auto trampoline = [](MantleBlockEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleBlockEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockBreak(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockPlace(MantleBlockEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockPlace) + sizeof(api_->onBlockPlace) || !api_->onBlockPlace) return ScopedListener();
        return ScopedListener(api_, api_->onBlockPlace(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockPlace(std::function<void(MantleBlockEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockPlace) + sizeof(api_->onBlockPlace) || !api_->onBlockPlace) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleBlockEvent*)>>(std::move(fn));
        auto trampoline = [](MantleBlockEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleBlockEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockPlace(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockInteract(MantleBlockEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockInteract) + sizeof(api_->onBlockInteract) || !api_->onBlockInteract) return ScopedListener();
        return ScopedListener(api_, api_->onBlockInteract(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockInteract(std::function<void(MantleBlockEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockInteract) + sizeof(api_->onBlockInteract) || !api_->onBlockInteract) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleBlockEvent*)>>(std::move(fn));
        auto trampoline = [](MantleBlockEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleBlockEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockInteract(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPistonMove(MantlePistonMoveCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPistonMove) + sizeof(api_->onPistonMove) || !api_->onPistonMove) return ScopedListener();
        return ScopedListener(api_, api_->onPistonMove(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPistonMove(std::function<void(MantlePistonMoveEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPistonMove) + sizeof(api_->onPistonMove) || !api_->onPistonMove) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePistonMoveEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePistonMoveEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePistonMoveEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPistonMove(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onExplosion(MantleExplosionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onExplosion) + sizeof(api_->onExplosion) || !api_->onExplosion) return ScopedListener();
        return ScopedListener(api_, api_->onExplosion(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onExplosion(std::function<void(MantleExplosionEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onExplosion) + sizeof(api_->onExplosion) || !api_->onExplosion) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleExplosionEvent*)>>(std::move(fn));
        auto trampoline = [](MantleExplosionEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleExplosionEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onExplosion(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityInteract(MantleEntityInteractCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityInteract) + sizeof(api_->onEntityInteract) || !api_->onEntityInteract) return ScopedListener();
        return ScopedListener(api_, api_->onEntityInteract(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityInteract(std::function<void(MantleEntityInteractEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityInteract) + sizeof(api_->onEntityInteract) || !api_->onEntityInteract) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleEntityInteractEvent*)>>(std::move(fn));
        auto trampoline = [](MantleEntityInteractEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleEntityInteractEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityInteract(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityDamage(MantleEntityDamageCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityDamage) + sizeof(api_->onEntityDamage) || !api_->onEntityDamage) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDamage(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityDamage(std::function<void(MantleEntityDamageEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityDamage) + sizeof(api_->onEntityDamage) || !api_->onEntityDamage) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleEntityDamageEvent*)>>(std::move(fn));
        auto trampoline = [](MantleEntityDamageEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleEntityDamageEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityDamage(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onMobSpawn(MantleMobSpawnCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onMobSpawn) + sizeof(api_->onMobSpawn) || !api_->onMobSpawn) return ScopedListener();
        return ScopedListener(api_, api_->onMobSpawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onMobSpawn(std::function<void(MantleMobSpawnEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onMobSpawn) + sizeof(api_->onMobSpawn) || !api_->onMobSpawn) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleMobSpawnEvent*)>>(std::move(fn));
        auto trampoline = [](MantleMobSpawnEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleMobSpawnEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onMobSpawn(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onProjectileHit(MantleProjectileHitCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onProjectileHit) + sizeof(api_->onProjectileHit) || !api_->onProjectileHit) return ScopedListener();
        return ScopedListener(api_, api_->onProjectileHit(cb, priority, userData));
    }
    ScopedListener onProjectileHit(std::function<void(const MantleProjectileHitEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onProjectileHit) + sizeof(api_->onProjectileHit) || !api_->onProjectileHit) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantleProjectileHitEvent*)>>(std::move(fn));
        auto trampoline = [](const MantleProjectileHitEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantleProjectileHitEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onProjectileHit(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onServerStarted(MantleLifecycleCallback cb, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onServerStarted) + sizeof(api_->onServerStarted) || !api_->onServerStarted) return ScopedListener();
        return ScopedListener(api_, api_->onServerStarted(cb, userData));
    }

    ScopedListener onChunkLoad(MantleChunkCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onChunkLoad) + sizeof(api_->onChunkLoad) || !api_->onChunkLoad) return ScopedListener();
        return ScopedListener(api_, api_->onChunkLoad(cb, priority, userData));
    }
    ScopedListener onChunkLoad(std::function<void(const MantleChunkEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onChunkLoad) + sizeof(api_->onChunkLoad) || !api_->onChunkLoad) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantleChunkEvent*)>>(std::move(fn));
        auto trampoline = [](const MantleChunkEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantleChunkEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onChunkLoad(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onChunkUnload(MantleChunkCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onChunkUnload) + sizeof(api_->onChunkUnload) || !api_->onChunkUnload) return ScopedListener();
        return ScopedListener(api_, api_->onChunkUnload(cb, priority, userData));
    }
    ScopedListener onChunkUnload(std::function<void(const MantleChunkEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onChunkUnload) + sizeof(api_->onChunkUnload) || !api_->onChunkUnload) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantleChunkEvent*)>>(std::move(fn));
        auto trampoline = [](const MantleChunkEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantleChunkEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onChunkUnload(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityDeath(MantleEntityDeathCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityDeath) + sizeof(api_->onEntityDeath) || !api_->onEntityDeath) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDeath(cb, priority, userData));
    }
    ScopedListener onEntityDeath(std::function<void(const MantleEntityDeathEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityDeath) + sizeof(api_->onEntityDeath) || !api_->onEntityDeath) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantleEntityDeathEvent*)>>(std::move(fn));
        auto trampoline = [](const MantleEntityDeathEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantleEntityDeathEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityDeath(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onProjectileLaunch(MantleProjectileLaunchCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onProjectileLaunch) + sizeof(api_->onProjectileLaunch) || !api_->onProjectileLaunch) return ScopedListener();
        return ScopedListener(api_, api_->onProjectileLaunch(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onProjectileLaunch(std::function<void(MantleProjectileLaunchEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onProjectileLaunch) + sizeof(api_->onProjectileLaunch) || !api_->onProjectileLaunch) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleProjectileLaunchEvent*)>>(std::move(fn));
        auto trampoline = [](MantleProjectileLaunchEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleProjectileLaunchEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onProjectileLaunch(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityEffectAdd(MantleEntityEffectCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEffectAdd) + sizeof(api_->onEntityEffectAdd) || !api_->onEntityEffectAdd) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEffectAdd(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityEffectAdd(std::function<void(MantleEntityEffectEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEffectAdd) + sizeof(api_->onEntityEffectAdd) || !api_->onEntityEffectAdd) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleEntityEffectEvent*)>>(std::move(fn));
        auto trampoline = [](MantleEntityEffectEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleEntityEffectEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityEffectAdd(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onLiquidFlow(MantleLiquidFlowCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onLiquidFlow) + sizeof(api_->onLiquidFlow) || !api_->onLiquidFlow) return ScopedListener();
        return ScopedListener(api_, api_->onLiquidFlow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onLiquidFlow(std::function<void(MantleLiquidFlowEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onLiquidFlow) + sizeof(api_->onLiquidFlow) || !api_->onLiquidFlow) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleLiquidFlowEvent*)>>(std::move(fn));
        auto trampoline = [](MantleLiquidFlowEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleLiquidFlowEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onLiquidFlow(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onHopperTransfer(MantleHopperTransferCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onHopperTransfer) + sizeof(api_->onHopperTransfer) || !api_->onHopperTransfer) return ScopedListener();
        return ScopedListener(api_, api_->onHopperTransfer(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onHopperTransfer(std::function<void(MantleHopperTransferEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onHopperTransfer) + sizeof(api_->onHopperTransfer) || !api_->onHopperTransfer) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleHopperTransferEvent*)>>(std::move(fn));
        auto trampoline = [](MantleHopperTransferEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleHopperTransferEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onHopperTransfer(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityGrief(MantleEntityGriefCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityGrief) + sizeof(api_->onEntityGrief) || !api_->onEntityGrief) return ScopedListener();
        return ScopedListener(api_, api_->onEntityGrief(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityGrief(std::function<void(MantleEntityGriefEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityGrief) + sizeof(api_->onEntityGrief) || !api_->onEntityGrief) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleEntityGriefEvent*)>>(std::move(fn));
        auto trampoline = [](MantleEntityGriefEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleEntityGriefEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityGrief(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onFireSpread(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFireSpread) + sizeof(api_->onFireSpread) || !api_->onFireSpread) return ScopedListener();
        return ScopedListener(api_, api_->onFireSpread(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onFireSpread(std::function<void(MantleBlockChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFireSpread) + sizeof(api_->onFireSpread) || !api_->onFireSpread) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleBlockChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleBlockChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleBlockChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onFireSpread(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockBurn(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockBurn) + sizeof(api_->onBlockBurn) || !api_->onBlockBurn) return ScopedListener();
        return ScopedListener(api_, api_->onBlockBurn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockBurn(std::function<void(MantleBlockChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockBurn) + sizeof(api_->onBlockBurn) || !api_->onBlockBurn) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleBlockChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleBlockChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleBlockChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockBurn(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onFarmlandTrample(MantleFarmlandTrampleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFarmlandTrample) + sizeof(api_->onFarmlandTrample) || !api_->onFarmlandTrample) return ScopedListener();
        return ScopedListener(api_, api_->onFarmlandTrample(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onFarmlandTrample(std::function<void(MantleFarmlandTrampleEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFarmlandTrample) + sizeof(api_->onFarmlandTrample) || !api_->onFarmlandTrample) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleFarmlandTrampleEvent*)>>(std::move(fn));
        auto trampoline = [](MantleFarmlandTrampleEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleFarmlandTrampleEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onFarmlandTrample(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onSignChange(MantleSignChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSignChange) + sizeof(api_->onSignChange) || !api_->onSignChange) return ScopedListener();
        return ScopedListener(api_, api_->onSignChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSignChange(std::function<void(MantleSignChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSignChange) + sizeof(api_->onSignChange) || !api_->onSignChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleSignChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleSignChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleSignChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onSignChange(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerConsumeItem(MantleItemUseCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerConsumeItem) + sizeof(api_->onPlayerConsumeItem) || !api_->onPlayerConsumeItem) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerConsumeItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerConsumeItem(std::function<void(MantleItemUseEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerConsumeItem) + sizeof(api_->onPlayerConsumeItem) || !api_->onPlayerConsumeItem) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleItemUseEvent*)>>(std::move(fn));
        auto trampoline = [](MantleItemUseEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleItemUseEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerConsumeItem(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerChangeHeldSlot(MantleHeldSlotChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerChangeHeldSlot) + sizeof(api_->onPlayerChangeHeldSlot) || !api_->onPlayerChangeHeldSlot) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerChangeHeldSlot(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerChangeHeldSlot(std::function<void(MantleHeldSlotChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerChangeHeldSlot) + sizeof(api_->onPlayerChangeHeldSlot) || !api_->onPlayerChangeHeldSlot) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleHeldSlotChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleHeldSlotChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleHeldSlotChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerChangeHeldSlot(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerGamemodeChange(MantleGamemodeChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerGamemodeChange) + sizeof(api_->onPlayerGamemodeChange) || !api_->onPlayerGamemodeChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerGamemodeChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerGamemodeChange(std::function<void(MantleGamemodeChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerGamemodeChange) + sizeof(api_->onPlayerGamemodeChange) || !api_->onPlayerGamemodeChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGamemodeChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGamemodeChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGamemodeChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerGamemodeChange(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerCraft(MantleCraftCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerCraft) + sizeof(api_->onPlayerCraft) || !api_->onPlayerCraft) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerCraft(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerCraft(std::function<void(MantleCraftEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerCraft) + sizeof(api_->onPlayerCraft) || !api_->onPlayerCraft) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleCraftEvent*)>>(std::move(fn));
        auto trampoline = [](MantleCraftEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleCraftEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerCraft(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onAnvilUse(MantleAnvilUseCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onAnvilUse) + sizeof(api_->onAnvilUse) || !api_->onAnvilUse) return ScopedListener();
        return ScopedListener(api_, api_->onAnvilUse(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onAnvilUse(std::function<void(MantleAnvilUseEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onAnvilUse) + sizeof(api_->onAnvilUse) || !api_->onAnvilUse) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleAnvilUseEvent*)>>(std::move(fn));
        auto trampoline = [](MantleAnvilUseEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleAnvilUseEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onAnvilUse(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerArmorChange(MantlePlayerArmorChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerArmorChange) + sizeof(api_->onPlayerArmorChange) || !api_->onPlayerArmorChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerArmorChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerArmorChange(std::function<void(MantlePlayerArmorChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerArmorChange) + sizeof(api_->onPlayerArmorChange) || !api_->onPlayerArmorChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerArmorChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerArmorChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerArmorChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerArmorChange(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerToggleSprint(MantlePlayerToggleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerToggleSprint) + sizeof(api_->onPlayerToggleSprint) || !api_->onPlayerToggleSprint) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerToggleSprint(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerToggleSprint(std::function<void(MantlePlayerToggleEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerToggleSprint) + sizeof(api_->onPlayerToggleSprint) || !api_->onPlayerToggleSprint) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerToggleEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerToggleEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerToggleEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerToggleSprint(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerToggleSneak(MantlePlayerToggleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerToggleSneak) + sizeof(api_->onPlayerToggleSneak) || !api_->onPlayerToggleSneak) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerToggleSneak(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerToggleSneak(std::function<void(MantlePlayerToggleEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerToggleSneak) + sizeof(api_->onPlayerToggleSneak) || !api_->onPlayerToggleSneak) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerToggleEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerToggleEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerToggleEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerToggleSneak(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerToggleGlide(MantlePlayerToggleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerToggleGlide) + sizeof(api_->onPlayerToggleGlide) || !api_->onPlayerToggleGlide) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerToggleGlide(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerToggleGlide(std::function<void(MantlePlayerToggleEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerToggleGlide) + sizeof(api_->onPlayerToggleGlide) || !api_->onPlayerToggleGlide) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerToggleEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerToggleEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerToggleEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerToggleGlide(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerToggleSwim(MantlePlayerToggleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerToggleSwim) + sizeof(api_->onPlayerToggleSwim) || !api_->onPlayerToggleSwim) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerToggleSwim(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerToggleSwim(std::function<void(MantlePlayerToggleEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerToggleSwim) + sizeof(api_->onPlayerToggleSwim) || !api_->onPlayerToggleSwim) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerToggleEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerToggleEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerToggleEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerToggleSwim(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerToggleFlight(MantlePlayerToggleCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerToggleFlight) + sizeof(api_->onPlayerToggleFlight) || !api_->onPlayerToggleFlight) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerToggleFlight(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerToggleFlight(std::function<void(MantlePlayerToggleEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerToggleFlight) + sizeof(api_->onPlayerToggleFlight) || !api_->onPlayerToggleFlight) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerToggleEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerToggleEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerToggleEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerToggleFlight(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerAttackEntity(MantlePlayerAttackEntityCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerAttackEntity) + sizeof(api_->onPlayerAttackEntity) || !api_->onPlayerAttackEntity) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerAttackEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerAttackEntity(std::function<void(MantlePlayerAttackEntityEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerAttackEntity) + sizeof(api_->onPlayerAttackEntity) || !api_->onPlayerAttackEntity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerAttackEntityEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerAttackEntityEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerAttackEntityEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerAttackEntity(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerBucketFill(MantlePlayerBucketCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBucketFill) + sizeof(api_->onPlayerBucketFill) || !api_->onPlayerBucketFill) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBucketFill(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerBucketFill(std::function<void(MantlePlayerBucketEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBucketFill) + sizeof(api_->onPlayerBucketFill) || !api_->onPlayerBucketFill) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerBucketEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerBucketEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerBucketEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerBucketFill(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerBucketEmpty(MantlePlayerBucketCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBucketEmpty) + sizeof(api_->onPlayerBucketEmpty) || !api_->onPlayerBucketEmpty) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBucketEmpty(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerBucketEmpty(std::function<void(MantlePlayerBucketEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBucketEmpty) + sizeof(api_->onPlayerBucketEmpty) || !api_->onPlayerBucketEmpty) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerBucketEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerBucketEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerBucketEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerBucketEmpty(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerPortal(MantlePlayerPortalCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerPortal) + sizeof(api_->onPlayerPortal) || !api_->onPlayerPortal) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerPortal(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerPortal(std::function<void(MantlePlayerPortalEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerPortal) + sizeof(api_->onPlayerPortal) || !api_->onPlayerPortal) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerPortalEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerPortalEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerPortalEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerPortal(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockRedstone(MantleBlockRedstoneCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockRedstone) + sizeof(api_->onBlockRedstone) || !api_->onBlockRedstone) return ScopedListener();
        return ScopedListener(api_, api_->onBlockRedstone(cb, priority, userData));
    }
    ScopedListener onBlockRedstone(std::function<void(const MantleBlockRedstoneEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockRedstone) + sizeof(api_->onBlockRedstone) || !api_->onBlockRedstone) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantleBlockRedstoneEvent*)>>(std::move(fn));
        auto trampoline = [](const MantleBlockRedstoneEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantleBlockRedstoneEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockRedstone(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockGrow(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockGrow) + sizeof(api_->onBlockGrow) || !api_->onBlockGrow) return ScopedListener();
        return ScopedListener(api_, api_->onBlockGrow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockGrow(std::function<void(MantleBlockChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockGrow) + sizeof(api_->onBlockGrow) || !api_->onBlockGrow) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleBlockChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleBlockChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleBlockChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockGrow(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockForm(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockForm) + sizeof(api_->onBlockForm) || !api_->onBlockForm) return ScopedListener();
        return ScopedListener(api_, api_->onBlockForm(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockForm(std::function<void(MantleBlockChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockForm) + sizeof(api_->onBlockForm) || !api_->onBlockForm) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleBlockChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleBlockChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleBlockChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockForm(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockFade(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockFade) + sizeof(api_->onBlockFade) || !api_->onBlockFade) return ScopedListener();
        return ScopedListener(api_, api_->onBlockFade(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockFade(std::function<void(MantleBlockChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockFade) + sizeof(api_->onBlockFade) || !api_->onBlockFade) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleBlockChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleBlockChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleBlockChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockFade(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onLeavesDecay(MantleBlockChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onLeavesDecay) + sizeof(api_->onLeavesDecay) || !api_->onLeavesDecay) return ScopedListener();
        return ScopedListener(api_, api_->onLeavesDecay(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onLeavesDecay(std::function<void(MantleBlockChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onLeavesDecay) + sizeof(api_->onLeavesDecay) || !api_->onLeavesDecay) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleBlockChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleBlockChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleBlockChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onLeavesDecay(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onStructureGrow(MantleStructureGrowCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onStructureGrow) + sizeof(api_->onStructureGrow) || !api_->onStructureGrow) return ScopedListener();
        return ScopedListener(api_, api_->onStructureGrow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onStructureGrow(std::function<void(MantleStructureGrowEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onStructureGrow) + sizeof(api_->onStructureGrow) || !api_->onStructureGrow) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleStructureGrowEvent*)>>(std::move(fn));
        auto trampoline = [](MantleStructureGrowEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleStructureGrowEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onStructureGrow(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityTarget(MantleEntityTargetCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityTarget) + sizeof(api_->onEntityTarget) || !api_->onEntityTarget) return ScopedListener();
        return ScopedListener(api_, api_->onEntityTarget(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityTarget(std::function<void(MantleEntityTargetEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityTarget) + sizeof(api_->onEntityTarget) || !api_->onEntityTarget) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleEntityTargetEvent*)>>(std::move(fn));
        auto trampoline = [](MantleEntityTargetEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleEntityTargetEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityTarget(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerFish(MantlePlayerFishCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerFish) + sizeof(api_->onPlayerFish) || !api_->onPlayerFish) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerFish(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerFish(std::function<void(MantlePlayerFishEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerFish) + sizeof(api_->onPlayerFish) || !api_->onPlayerFish) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerFishEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerFishEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerFishEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerFish(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerBedEnter(MantlePlayerBedCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBedEnter) + sizeof(api_->onPlayerBedEnter) || !api_->onPlayerBedEnter) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBedEnter(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerBedEnter(std::function<void(MantlePlayerBedEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBedEnter) + sizeof(api_->onPlayerBedEnter) || !api_->onPlayerBedEnter) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerBedEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerBedEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerBedEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerBedEnter(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerBedLeave(MantlePlayerBedCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBedLeave) + sizeof(api_->onPlayerBedLeave) || !api_->onPlayerBedLeave) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBedLeave(cb, priority, userData));
    }
    ScopedListener onPlayerBedLeave(std::function<void(MantlePlayerBedEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBedLeave) + sizeof(api_->onPlayerBedLeave) || !api_->onPlayerBedLeave) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerBedEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerBedEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerBedEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerBedLeave(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerResourcePackStatus(MantleResourcePackStatusCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerResourcePackStatus) + sizeof(api_->onPlayerResourcePackStatus) || !api_->onPlayerResourcePackStatus) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerResourcePackStatus(cb, priority, userData));
    }
    ScopedListener onPlayerResourcePackStatus(std::function<void(const MantleResourcePackStatusEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerResourcePackStatus) + sizeof(api_->onPlayerResourcePackStatus) || !api_->onPlayerResourcePackStatus) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantleResourcePackStatusEvent*)>>(std::move(fn));
        auto trampoline = [](const MantleResourcePackStatusEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantleResourcePackStatusEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerResourcePackStatus(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityTeleport(MantleEntityTeleportCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityTeleport) + sizeof(api_->onEntityTeleport) || !api_->onEntityTeleport) return ScopedListener();
        return ScopedListener(api_, api_->onEntityTeleport(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityTeleport(std::function<void(MantleEntityTeleportEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityTeleport) + sizeof(api_->onEntityTeleport) || !api_->onEntityTeleport) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleEntityTeleportEvent*)>>(std::move(fn));
        auto trampoline = [](MantleEntityTeleportEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleEntityTeleportEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityTeleport(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityMount(MantleEntityMountCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityMount) + sizeof(api_->onEntityMount) || !api_->onEntityMount) return ScopedListener();
        return ScopedListener(api_, api_->onEntityMount(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityMount(std::function<void(MantleEntityMountEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityMount) + sizeof(api_->onEntityMount) || !api_->onEntityMount) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleEntityMountEvent*)>>(std::move(fn));
        auto trampoline = [](MantleEntityMountEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleEntityMountEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityMount(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityDismount(MantleEntityMountCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityDismount) + sizeof(api_->onEntityDismount) || !api_->onEntityDismount) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDismount(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityDismount(std::function<void(MantleEntityMountEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityDismount) + sizeof(api_->onEntityDismount) || !api_->onEntityDismount) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleEntityMountEvent*)>>(std::move(fn));
        auto trampoline = [](MantleEntityMountEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleEntityMountEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityDismount(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerTrade(MantlePlayerTradeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerTrade) + sizeof(api_->onPlayerTrade) || !api_->onPlayerTrade) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerTrade(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerTrade(std::function<void(MantlePlayerTradeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerTrade) + sizeof(api_->onPlayerTrade) || !api_->onPlayerTrade) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantlePlayerTradeEvent*)>>(std::move(fn));
        auto trampoline = [](MantlePlayerTradeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantlePlayerTradeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerTrade(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onVillagerReplenishTrade(MantleVillagerReplenishCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVillagerReplenishTrade) + sizeof(api_->onVillagerReplenishTrade) || !api_->onVillagerReplenishTrade) return ScopedListener();
        return ScopedListener(api_, api_->onVillagerReplenishTrade(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVillagerReplenishTrade(std::function<void(MantleVillagerReplenishEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVillagerReplenishTrade) + sizeof(api_->onVillagerReplenishTrade) || !api_->onVillagerReplenishTrade) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleVillagerReplenishEvent*)>>(std::move(fn));
        auto trampoline = [](MantleVillagerReplenishEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleVillagerReplenishEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onVillagerReplenishTrade(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityPlace(MantleEntityPlaceCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityPlace) + sizeof(api_->onEntityPlace) || !api_->onEntityPlace) return ScopedListener();
        return ScopedListener(api_, api_->onEntityPlace(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityPlace(std::function<void(MantleEntityPlaceEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityPlace) + sizeof(api_->onEntityPlace) || !api_->onEntityPlace) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleEntityPlaceEvent*)>>(std::move(fn));
        auto trampoline = [](MantleEntityPlaceEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleEntityPlaceEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityPlace(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onHangingBreak(MantleHangingCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onHangingBreak) + sizeof(api_->onHangingBreak) || !api_->onHangingBreak) return ScopedListener();
        return ScopedListener(api_, api_->onHangingBreak(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onHangingBreak(std::function<void(MantleHangingEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onHangingBreak) + sizeof(api_->onHangingBreak) || !api_->onHangingBreak) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleHangingEvent*)>>(std::move(fn));
        auto trampoline = [](MantleHangingEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleHangingEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onHangingBreak(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onHangingPlace(MantleHangingCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onHangingPlace) + sizeof(api_->onHangingPlace) || !api_->onHangingPlace) return ScopedListener();
        return ScopedListener(api_, api_->onHangingPlace(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onHangingPlace(std::function<void(MantleHangingEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onHangingPlace) + sizeof(api_->onHangingPlace) || !api_->onHangingPlace) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleHangingEvent*)>>(std::move(fn));
        auto trampoline = [](MantleHangingEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleHangingEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onHangingPlace(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerArmorStandManipulate(MantleArmorStandManipulateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerArmorStandManipulate) + sizeof(api_->onPlayerArmorStandManipulate) || !api_->onPlayerArmorStandManipulate) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerArmorStandManipulate(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerArmorStandManipulate(std::function<void(MantleArmorStandManipulateEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerArmorStandManipulate) + sizeof(api_->onPlayerArmorStandManipulate) || !api_->onPlayerArmorStandManipulate) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleArmorStandManipulateEvent*)>>(std::move(fn));
        auto trampoline = [](MantleArmorStandManipulateEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleArmorStandManipulateEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerArmorStandManipulate(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockPistonExtend(MantleBlockPistonCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockPistonExtend) + sizeof(api_->onBlockPistonExtend) || !api_->onBlockPistonExtend) return ScopedListener();
        return ScopedListener(api_, api_->onBlockPistonExtend(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockPistonExtend(std::function<void(MantleBlockPistonEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockPistonExtend) + sizeof(api_->onBlockPistonExtend) || !api_->onBlockPistonExtend) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleBlockPistonEvent*)>>(std::move(fn));
        auto trampoline = [](MantleBlockPistonEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleBlockPistonEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockPistonExtend(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockPistonRetract(MantleBlockPistonCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockPistonRetract) + sizeof(api_->onBlockPistonRetract) || !api_->onBlockPistonRetract) return ScopedListener();
        return ScopedListener(api_, api_->onBlockPistonRetract(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockPistonRetract(std::function<void(MantleBlockPistonEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockPistonRetract) + sizeof(api_->onBlockPistonRetract) || !api_->onBlockPistonRetract) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleBlockPistonEvent*)>>(std::move(fn));
        auto trampoline = [](MantleBlockPistonEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleBlockPistonEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockPistonRetract(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityShootBow(MantleEntityShootBowCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityShootBow) + sizeof(api_->onEntityShootBow) || !api_->onEntityShootBow) return ScopedListener();
        return ScopedListener(api_, api_->onEntityShootBow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityShootBow(std::function<void(MantleEntityShootBowEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityShootBow) + sizeof(api_->onEntityShootBow) || !api_->onEntityShootBow) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleEntityShootBowEvent*)>>(std::move(fn));
        auto trampoline = [](MantleEntityShootBowEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleEntityShootBowEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityShootBow(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onItemSpawn(MantleItemSpawnCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemSpawn) + sizeof(api_->onItemSpawn) || !api_->onItemSpawn) return ScopedListener();
        return ScopedListener(api_, api_->onItemSpawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onItemSpawn(std::function<void(MantleItemSpawnEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemSpawn) + sizeof(api_->onItemSpawn) || !api_->onItemSpawn) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleItemSpawnEvent*)>>(std::move(fn));
        auto trampoline = [](MantleItemSpawnEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleItemSpawnEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onItemSpawn(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onSpawnerSpawn(MantleSpawnerSpawnCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSpawnerSpawn) + sizeof(api_->onSpawnerSpawn) || !api_->onSpawnerSpawn) return ScopedListener();
        return ScopedListener(api_, api_->onSpawnerSpawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSpawnerSpawn(std::function<void(MantleSpawnerSpawnEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSpawnerSpawn) + sizeof(api_->onSpawnerSpawn) || !api_->onSpawnerSpawn) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleSpawnerSpawnEvent*)>>(std::move(fn));
        auto trampoline = [](MantleSpawnerSpawnEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleSpawnerSpawnEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onSpawnerSpawn(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerItemFrameChange(MantleItemFrameChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemFrameChange) + sizeof(api_->onPlayerItemFrameChange) || !api_->onPlayerItemFrameChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemFrameChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemFrameChange(std::function<void(MantleItemFrameChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemFrameChange) + sizeof(api_->onPlayerItemFrameChange) || !api_->onPlayerItemFrameChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleItemFrameChangeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleItemFrameChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleItemFrameChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerItemFrameChange(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerChunkLoad(MantlePlayerChunkCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerChunkLoad) + sizeof(api_->onPlayerChunkLoad) || !api_->onPlayerChunkLoad) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerChunkLoad(cb, priority, userData));
    }
    ScopedListener onPlayerChunkLoad(std::function<void(const MantlePlayerChunkEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerChunkLoad) + sizeof(api_->onPlayerChunkLoad) || !api_->onPlayerChunkLoad) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantlePlayerChunkEvent*)>>(std::move(fn));
        auto trampoline = [](const MantlePlayerChunkEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantlePlayerChunkEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerChunkLoad(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerChunkUnload(MantlePlayerChunkCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerChunkUnload) + sizeof(api_->onPlayerChunkUnload) || !api_->onPlayerChunkUnload) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerChunkUnload(cb, priority, userData));
    }
    ScopedListener onPlayerChunkUnload(std::function<void(const MantlePlayerChunkEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerChunkUnload) + sizeof(api_->onPlayerChunkUnload) || !api_->onPlayerChunkUnload) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantlePlayerChunkEvent*)>>(std::move(fn));
        auto trampoline = [](const MantlePlayerChunkEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantlePlayerChunkEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerChunkUnload(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPluginStateChange(MantlePluginStateChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPluginStateChange) + sizeof(api_->onPluginStateChange) || !api_->onPluginStateChange) return ScopedListener();
        return ScopedListener(api_, api_->onPluginStateChange(cb, priority, userData));
    }
    ScopedListener onPluginStateChange(std::function<void(const MantlePluginStateChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPluginStateChange) + sizeof(api_->onPluginStateChange) || !api_->onPluginStateChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantlePluginStateChangeEvent*)>>(std::move(fn));
        auto trampoline = [](const MantlePluginStateChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantlePluginStateChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPluginStateChange(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerPostRespawn(MantlePlayerPostRespawnCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerPostRespawn) + sizeof(api_->onPlayerPostRespawn) || !api_->onPlayerPostRespawn) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerPostRespawn(cb, priority, userData));
    }
    ScopedListener onPlayerPostRespawn(std::function<void(const MantlePlayerPostRespawnEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerPostRespawn) + sizeof(api_->onPlayerPostRespawn) || !api_->onPlayerPostRespawn) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantlePlayerPostRespawnEvent*)>>(std::move(fn));
        auto trampoline = [](const MantlePlayerPostRespawnEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantlePlayerPostRespawnEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerPostRespawn(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onServerCommand(MantleServerCommandCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onServerCommand) + sizeof(api_->onServerCommand) || !api_->onServerCommand) return ScopedListener();
        return ScopedListener(api_, api_->onServerCommand(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onServerCommand(std::function<void(MantleServerCommandEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onServerCommand) + sizeof(api_->onServerCommand) || !api_->onServerCommand) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleServerCommandEvent*)>>(std::move(fn));
        auto trampoline = [](MantleServerCommandEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleServerCommandEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onServerCommand(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onServerLoad(MantleServerLoadCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onServerLoad) + sizeof(api_->onServerLoad) || !api_->onServerLoad) return ScopedListener();
        return ScopedListener(api_, api_->onServerLoad(cb, priority, userData));
    }
    ScopedListener onServerLoad(std::function<void(const MantleServerLoadEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onServerLoad) + sizeof(api_->onServerLoad) || !api_->onServerLoad) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantleServerLoadEvent*)>>(std::move(fn));
        auto trampoline = [](const MantleServerLoadEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantleServerLoadEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onServerLoad(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerLevelChange(MantlePlayerLevelChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerLevelChange) + sizeof(api_->onPlayerLevelChange) || !api_->onPlayerLevelChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLevelChange(cb, priority, userData));
    }
    ScopedListener onPlayerLevelChange(std::function<void(const MantlePlayerLevelChangeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerLevelChange) + sizeof(api_->onPlayerLevelChange) || !api_->onPlayerLevelChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(const MantlePlayerLevelChangeEvent*)>>(std::move(fn));
        auto trampoline = [](const MantlePlayerLevelChangeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(const MantlePlayerLevelChangeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerLevelChange(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onServerListPing(MantleServerListPingCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onServerListPing) + sizeof(api_->onServerListPing) || !api_->onServerListPing) return ScopedListener();
        return ScopedListener(api_, api_->onServerListPing(cb, priority, userData));
    }
    ScopedListener onServerListPing(std::function<void(MantleServerListPingEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onServerListPing) + sizeof(api_->onServerListPing) || !api_->onServerListPing) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleServerListPingEvent*)>>(std::move(fn));
        auto trampoline = [](MantleServerListPingEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleServerListPingEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onServerListPing(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onFurnaceSmelt(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFurnaceSmelt) + sizeof(api_->onFurnaceSmelt) || !api_->onFurnaceSmelt) return ScopedListener();
        return ScopedListener(api_, api_->onFurnaceSmelt(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onFurnaceSmelt(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFurnaceSmelt) + sizeof(api_->onFurnaceSmelt) || !api_->onFurnaceSmelt) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onFurnaceSmelt(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onFurnaceBurn(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFurnaceBurn) + sizeof(api_->onFurnaceBurn) || !api_->onFurnaceBurn) return ScopedListener();
        return ScopedListener(api_, api_->onFurnaceBurn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onFurnaceBurn(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFurnaceBurn) + sizeof(api_->onFurnaceBurn) || !api_->onFurnaceBurn) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onFurnaceBurn(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityTame(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityTame) + sizeof(api_->onEntityTame) || !api_->onEntityTame) return ScopedListener();
        return ScopedListener(api_, api_->onEntityTame(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityTame(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityTame) + sizeof(api_->onEntityTame) || !api_->onEntityTame) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityTame(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityBreed(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityBreed) + sizeof(api_->onEntityBreed) || !api_->onEntityBreed) return ScopedListener();
        return ScopedListener(api_, api_->onEntityBreed(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityBreed(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityBreed) + sizeof(api_->onEntityBreed) || !api_->onEntityBreed) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityBreed(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityTransform(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityTransform) + sizeof(api_->onEntityTransform) || !api_->onEntityTransform) return ScopedListener();
        return ScopedListener(api_, api_->onEntityTransform(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityTransform(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityTransform) + sizeof(api_->onEntityTransform) || !api_->onEntityTransform) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityTransform(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onItemDespawn(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemDespawn) + sizeof(api_->onItemDespawn) || !api_->onItemDespawn) return ScopedListener();
        return ScopedListener(api_, api_->onItemDespawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onItemDespawn(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemDespawn) + sizeof(api_->onItemDespawn) || !api_->onItemDespawn) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onItemDespawn(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onItemMerge(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemMerge) + sizeof(api_->onItemMerge) || !api_->onItemMerge) return ScopedListener();
        return ScopedListener(api_, api_->onItemMerge(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onItemMerge(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemMerge) + sizeof(api_->onItemMerge) || !api_->onItemMerge) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onItemMerge(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityResurrect(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityResurrect) + sizeof(api_->onEntityResurrect) || !api_->onEntityResurrect) return ScopedListener();
        return ScopedListener(api_, api_->onEntityResurrect(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityResurrect(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityResurrect) + sizeof(api_->onEntityResurrect) || !api_->onEntityResurrect) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityResurrect(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockDispense(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockDispense) + sizeof(api_->onBlockDispense) || !api_->onBlockDispense) return ScopedListener();
        return ScopedListener(api_, api_->onBlockDispense(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockDispense(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockDispense) + sizeof(api_->onBlockDispense) || !api_->onBlockDispense) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockDispense(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockIgnite(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockIgnite) + sizeof(api_->onBlockIgnite) || !api_->onBlockIgnite) return ScopedListener();
        return ScopedListener(api_, api_->onBlockIgnite(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockIgnite(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockIgnite) + sizeof(api_->onBlockIgnite) || !api_->onBlockIgnite) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockIgnite(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockFertilize(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockFertilize) + sizeof(api_->onBlockFertilize) || !api_->onBlockFertilize) return ScopedListener();
        return ScopedListener(api_, api_->onBlockFertilize(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockFertilize(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockFertilize) + sizeof(api_->onBlockFertilize) || !api_->onBlockFertilize) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockFertilize(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerTrackEntity(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerTrackEntity) + sizeof(api_->onPlayerTrackEntity) || !api_->onPlayerTrackEntity) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerTrackEntity(cb, priority, userData));
    }
    ScopedListener onPlayerTrackEntity(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerTrackEntity) + sizeof(api_->onPlayerTrackEntity) || !api_->onPlayerTrackEntity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerTrackEntity(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerUntrackEntity(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerUntrackEntity) + sizeof(api_->onPlayerUntrackEntity) || !api_->onPlayerUntrackEntity) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerUntrackEntity(cb, priority, userData));
    }
    ScopedListener onPlayerUntrackEntity(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerUntrackEntity) + sizeof(api_->onPlayerUntrackEntity) || !api_->onPlayerUntrackEntity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerUntrackEntity(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityPortalEnter(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityPortalEnter) + sizeof(api_->onEntityPortalEnter) || !api_->onEntityPortalEnter) return ScopedListener();
        return ScopedListener(api_, api_->onEntityPortalEnter(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityPortalEnter(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityPortalEnter) + sizeof(api_->onEntityPortalEnter) || !api_->onEntityPortalEnter) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityPortalEnter(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPortalCreate(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPortalCreate) + sizeof(api_->onPortalCreate) || !api_->onPortalCreate) return ScopedListener();
        return ScopedListener(api_, api_->onPortalCreate(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPortalCreate(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPortalCreate) + sizeof(api_->onPortalCreate) || !api_->onPortalCreate) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPortalCreate(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onChunkPopulate(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onChunkPopulate) + sizeof(api_->onChunkPopulate) || !api_->onChunkPopulate) return ScopedListener();
        return ScopedListener(api_, api_->onChunkPopulate(cb, priority, userData));
    }
    ScopedListener onChunkPopulate(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onChunkPopulate) + sizeof(api_->onChunkPopulate) || !api_->onChunkPopulate) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onChunkPopulate(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onWorldSave(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onWorldSave) + sizeof(api_->onWorldSave) || !api_->onWorldSave) return ScopedListener();
        return ScopedListener(api_, api_->onWorldSave(cb, priority, userData));
    }
    ScopedListener onWorldSave(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onWorldSave) + sizeof(api_->onWorldSave) || !api_->onWorldSave) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onWorldSave(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityChangeBlock(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityChangeBlock) + sizeof(api_->onEntityChangeBlock) || !api_->onEntityChangeBlock) return ScopedListener();
        return ScopedListener(api_, api_->onEntityChangeBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityChangeBlock(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityChangeBlock) + sizeof(api_->onEntityChangeBlock) || !api_->onEntityChangeBlock) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityChangeBlock(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPrepareItemCraft(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPrepareItemCraft) + sizeof(api_->onPrepareItemCraft) || !api_->onPrepareItemCraft) return ScopedListener();
        return ScopedListener(api_, api_->onPrepareItemCraft(cb, priority, userData));
    }
    ScopedListener onPrepareItemCraft(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPrepareItemCraft) + sizeof(api_->onPrepareItemCraft) || !api_->onPrepareItemCraft) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPrepareItemCraft(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPrepareAnvil(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPrepareAnvil) + sizeof(api_->onPrepareAnvil) || !api_->onPrepareAnvil) return ScopedListener();
        return ScopedListener(api_, api_->onPrepareAnvil(cb, priority, userData));
    }
    ScopedListener onPrepareAnvil(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPrepareAnvil) + sizeof(api_->onPrepareAnvil) || !api_->onPrepareAnvil) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPrepareAnvil(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onRedstoneCircuitEvaluate(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onRedstoneCircuitEvaluate) + sizeof(api_->onRedstoneCircuitEvaluate) || !api_->onRedstoneCircuitEvaluate) return ScopedListener();
        return ScopedListener(api_, api_->onRedstoneCircuitEvaluate(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onRedstoneCircuitEvaluate(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onRedstoneCircuitEvaluate) + sizeof(api_->onRedstoneCircuitEvaluate) || !api_->onRedstoneCircuitEvaluate) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onRedstoneCircuitEvaluate(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityCombust(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityCombust) + sizeof(api_->onEntityCombust) || !api_->onEntityCombust) return ScopedListener();
        return ScopedListener(api_, api_->onEntityCombust(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityCombust(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityCombust) + sizeof(api_->onEntityCombust) || !api_->onEntityCombust) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityCombust(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityDamageByBlock(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityDamageByBlock) + sizeof(api_->onEntityDamageByBlock) || !api_->onEntityDamageByBlock) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDamageByBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityDamageByBlock(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityDamageByBlock) + sizeof(api_->onEntityDamageByBlock) || !api_->onEntityDamageByBlock) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityDamageByBlock(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onVehicleCreate(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleCreate) + sizeof(api_->onVehicleCreate) || !api_->onVehicleCreate) return ScopedListener();
        return ScopedListener(api_, api_->onVehicleCreate(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVehicleCreate(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleCreate) + sizeof(api_->onVehicleCreate) || !api_->onVehicleCreate) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onVehicleCreate(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onVehicleDamage(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleDamage) + sizeof(api_->onVehicleDamage) || !api_->onVehicleDamage) return ScopedListener();
        return ScopedListener(api_, api_->onVehicleDamage(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVehicleDamage(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleDamage) + sizeof(api_->onVehicleDamage) || !api_->onVehicleDamage) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onVehicleDamage(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onVehicleDestroy(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleDestroy) + sizeof(api_->onVehicleDestroy) || !api_->onVehicleDestroy) return ScopedListener();
        return ScopedListener(api_, api_->onVehicleDestroy(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVehicleDestroy(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleDestroy) + sizeof(api_->onVehicleDestroy) || !api_->onVehicleDestroy) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onVehicleDestroy(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerLeashEntity(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerLeashEntity) + sizeof(api_->onPlayerLeashEntity) || !api_->onPlayerLeashEntity) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLeashEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerLeashEntity(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerLeashEntity) + sizeof(api_->onPlayerLeashEntity) || !api_->onPlayerLeashEntity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerLeashEntity(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerUnleashEntity(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerUnleashEntity) + sizeof(api_->onPlayerUnleashEntity) || !api_->onPlayerUnleashEntity) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerUnleashEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerUnleashEntity(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerUnleashEntity) + sizeof(api_->onPlayerUnleashEntity) || !api_->onPlayerUnleashEntity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerUnleashEntity(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerInteractEntityAt(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerInteractEntityAt) + sizeof(api_->onPlayerInteractEntityAt) || !api_->onPlayerInteractEntityAt) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerInteractEntityAt(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerInteractEntityAt(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerInteractEntityAt) + sizeof(api_->onPlayerInteractEntityAt) || !api_->onPlayerInteractEntityAt) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerInteractEntityAt(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerBucketEntity(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBucketEntity) + sizeof(api_->onPlayerBucketEntity) || !api_->onPlayerBucketEntity) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBucketEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerBucketEntity(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBucketEntity) + sizeof(api_->onPlayerBucketEntity) || !api_->onPlayerBucketEntity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerBucketEntity(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerTakeLecternBook(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerTakeLecternBook) + sizeof(api_->onPlayerTakeLecternBook) || !api_->onPlayerTakeLecternBook) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerTakeLecternBook(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerTakeLecternBook(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerTakeLecternBook) + sizeof(api_->onPlayerTakeLecternBook) || !api_->onPlayerTakeLecternBook) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerTakeLecternBook(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerHarvestBlock(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerHarvestBlock) + sizeof(api_->onPlayerHarvestBlock) || !api_->onPlayerHarvestBlock) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerHarvestBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerHarvestBlock(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerHarvestBlock) + sizeof(api_->onPlayerHarvestBlock) || !api_->onPlayerHarvestBlock) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerHarvestBlock(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockSpread(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockSpread) + sizeof(api_->onBlockSpread) || !api_->onBlockSpread) return ScopedListener();
        return ScopedListener(api_, api_->onBlockSpread(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockSpread(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockSpread) + sizeof(api_->onBlockSpread) || !api_->onBlockSpread) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockSpread(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockExplode(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockExplode) + sizeof(api_->onBlockExplode) || !api_->onBlockExplode) return ScopedListener();
        return ScopedListener(api_, api_->onBlockExplode(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockExplode(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockExplode) + sizeof(api_->onBlockExplode) || !api_->onBlockExplode) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockExplode(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityExplode(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityExplode) + sizeof(api_->onEntityExplode) || !api_->onEntityExplode) return ScopedListener();
        return ScopedListener(api_, api_->onEntityExplode(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityExplode(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityExplode) + sizeof(api_->onEntityExplode) || !api_->onEntityExplode) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityExplode(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockMultiPlace(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockMultiPlace) + sizeof(api_->onBlockMultiPlace) || !api_->onBlockMultiPlace) return ScopedListener();
        return ScopedListener(api_, api_->onBlockMultiPlace(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockMultiPlace(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockMultiPlace) + sizeof(api_->onBlockMultiPlace) || !api_->onBlockMultiPlace) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockMultiPlace(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityEffectRemove(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEffectRemove) + sizeof(api_->onEntityEffectRemove) || !api_->onEntityEffectRemove) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEffectRemove(cb, priority, userData));
    }
    ScopedListener onEntityEffectRemove(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEffectRemove) + sizeof(api_->onEntityEffectRemove) || !api_->onEntityEffectRemove) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityEffectRemove(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityEffectExpire(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEffectExpire) + sizeof(api_->onEntityEffectExpire) || !api_->onEntityEffectExpire) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEffectExpire(cb, priority, userData));
    }
    ScopedListener onEntityEffectExpire(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEffectExpire) + sizeof(api_->onEntityEffectExpire) || !api_->onEntityEffectExpire) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityEffectExpire(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerSwapHandItems(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerSwapHandItems) + sizeof(api_->onPlayerSwapHandItems) || !api_->onPlayerSwapHandItems) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerSwapHandItems(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerSwapHandItems(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerSwapHandItems) + sizeof(api_->onPlayerSwapHandItems) || !api_->onPlayerSwapHandItems) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerSwapHandItems(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerOpenSign(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerOpenSign) + sizeof(api_->onPlayerOpenSign) || !api_->onPlayerOpenSign) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerOpenSign(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerOpenSign(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerOpenSign) + sizeof(api_->onPlayerOpenSign) || !api_->onPlayerOpenSign) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerOpenSign(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerVelocity(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerVelocity) + sizeof(api_->onPlayerVelocity) || !api_->onPlayerVelocity) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerVelocity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerVelocity(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerVelocity) + sizeof(api_->onPlayerVelocity) || !api_->onPlayerVelocity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerVelocity(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerPickupExperience(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerPickupExperience) + sizeof(api_->onPlayerPickupExperience) || !api_->onPlayerPickupExperience) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerPickupExperience(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerPickupExperience(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerPickupExperience) + sizeof(api_->onPlayerPickupExperience) || !api_->onPlayerPickupExperience) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerPickupExperience(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityPickupItem(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityPickupItem) + sizeof(api_->onEntityPickupItem) || !api_->onEntityPickupItem) return ScopedListener();
        return ScopedListener(api_, api_->onEntityPickupItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityPickupItem(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityPickupItem) + sizeof(api_->onEntityPickupItem) || !api_->onEntityPickupItem) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityPickupItem(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerInventorySlotChange(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerInventorySlotChange) + sizeof(api_->onPlayerInventorySlotChange) || !api_->onPlayerInventorySlotChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerInventorySlotChange(cb, priority, userData));
    }
    ScopedListener onPlayerInventorySlotChange(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerInventorySlotChange) + sizeof(api_->onPlayerInventorySlotChange) || !api_->onPlayerInventorySlotChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerInventorySlotChange(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityBreakDoor(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityBreakDoor) + sizeof(api_->onEntityBreakDoor) || !api_->onEntityBreakDoor) return ScopedListener();
        return ScopedListener(api_, api_->onEntityBreakDoor(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityBreakDoor(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityBreakDoor) + sizeof(api_->onEntityBreakDoor) || !api_->onEntityBreakDoor) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityBreakDoor(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerFailMove(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerFailMove) + sizeof(api_->onPlayerFailMove) || !api_->onPlayerFailMove) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerFailMove(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerFailMove(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerFailMove) + sizeof(api_->onPlayerFailMove) || !api_->onPlayerFailMove) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerFailMove(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onVehicleEnter(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleEnter) + sizeof(api_->onVehicleEnter) || !api_->onVehicleEnter) return ScopedListener();
        return ScopedListener(api_, api_->onVehicleEnter(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVehicleEnter(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleEnter) + sizeof(api_->onVehicleEnter) || !api_->onVehicleEnter) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onVehicleEnter(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onVehicleExit(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleExit) + sizeof(api_->onVehicleExit) || !api_->onVehicleExit) return ScopedListener();
        return ScopedListener(api_, api_->onVehicleExit(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVehicleExit(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleExit) + sizeof(api_->onVehicleExit) || !api_->onVehicleExit) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onVehicleExit(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onThunderChange(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onThunderChange) + sizeof(api_->onThunderChange) || !api_->onThunderChange) return ScopedListener();
        return ScopedListener(api_, api_->onThunderChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onThunderChange(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onThunderChange) + sizeof(api_->onThunderChange) || !api_->onThunderChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onThunderChange(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onLightningStrike(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onLightningStrike) + sizeof(api_->onLightningStrike) || !api_->onLightningStrike) return ScopedListener();
        return ScopedListener(api_, api_->onLightningStrike(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onLightningStrike(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onLightningStrike) + sizeof(api_->onLightningStrike) || !api_->onLightningStrike) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onLightningStrike(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerEditBook(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerEditBook) + sizeof(api_->onPlayerEditBook) || !api_->onPlayerEditBook) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerEditBook(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerEditBook(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerEditBook) + sizeof(api_->onPlayerEditBook) || !api_->onPlayerEditBook) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerEditBook(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerItemMend(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemMend) + sizeof(api_->onPlayerItemMend) || !api_->onPlayerItemMend) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemMend(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemMend(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemMend) + sizeof(api_->onPlayerItemMend) || !api_->onPlayerItemMend) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerItemMend(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPotionSplash(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPotionSplash) + sizeof(api_->onPotionSplash) || !api_->onPotionSplash) return ScopedListener();
        return ScopedListener(api_, api_->onPotionSplash(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPotionSplash(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPotionSplash) + sizeof(api_->onPotionSplash) || !api_->onPotionSplash) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPotionSplash(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onLingeringPotionSplash(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onLingeringPotionSplash) + sizeof(api_->onLingeringPotionSplash) || !api_->onLingeringPotionSplash) return ScopedListener();
        return ScopedListener(api_, api_->onLingeringPotionSplash(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onLingeringPotionSplash(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onLingeringPotionSplash) + sizeof(api_->onLingeringPotionSplash) || !api_->onLingeringPotionSplash) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onLingeringPotionSplash(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockDamageStart(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockDamageStart) + sizeof(api_->onBlockDamageStart) || !api_->onBlockDamageStart) return ScopedListener();
        return ScopedListener(api_, api_->onBlockDamageStart(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockDamageStart(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockDamageStart) + sizeof(api_->onBlockDamageStart) || !api_->onBlockDamageStart) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockDamageStart(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockDamageAbort(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockDamageAbort) + sizeof(api_->onBlockDamageAbort) || !api_->onBlockDamageAbort) return ScopedListener();
        return ScopedListener(api_, api_->onBlockDamageAbort(cb, priority, userData));
    }
    ScopedListener onBlockDamageAbort(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockDamageAbort) + sizeof(api_->onBlockDamageAbort) || !api_->onBlockDamageAbort) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockDamageAbort(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerSetSpawn(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerSetSpawn) + sizeof(api_->onPlayerSetSpawn) || !api_->onPlayerSetSpawn) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerSetSpawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerSetSpawn(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerSetSpawn) + sizeof(api_->onPlayerSetSpawn) || !api_->onPlayerSetSpawn) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerSetSpawn(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerShieldDisable(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerShieldDisable) + sizeof(api_->onPlayerShieldDisable) || !api_->onPlayerShieldDisable) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerShieldDisable(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerShieldDisable(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerShieldDisable) + sizeof(api_->onPlayerShieldDisable) || !api_->onPlayerShieldDisable) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerShieldDisable(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerExpChange(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerExpChange) + sizeof(api_->onPlayerExpChange) || !api_->onPlayerExpChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerExpChange(cb, priority, userData));
    }
    ScopedListener onPlayerExpChange(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerExpChange) + sizeof(api_->onPlayerExpChange) || !api_->onPlayerExpChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerExpChange(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerFoodLevelChange(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerFoodLevelChange) + sizeof(api_->onPlayerFoodLevelChange) || !api_->onPlayerFoodLevelChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerFoodLevelChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerFoodLevelChange(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerFoodLevelChange) + sizeof(api_->onPlayerFoodLevelChange) || !api_->onPlayerFoodLevelChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerFoodLevelChange(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onInventoryClose(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onInventoryClose) + sizeof(api_->onInventoryClose) || !api_->onInventoryClose) return ScopedListener();
        return ScopedListener(api_, api_->onInventoryClose(cb, priority, userData));
    }
    ScopedListener onInventoryClose(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onInventoryClose) + sizeof(api_->onInventoryClose) || !api_->onInventoryClose) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onInventoryClose(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerButtonInput(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerButtonInput) + sizeof(api_->onPlayerButtonInput) || !api_->onPlayerButtonInput) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerButtonInput(cb, priority, userData));
    }
    ScopedListener onPlayerButtonInput(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerButtonInput) + sizeof(api_->onPlayerButtonInput) || !api_->onPlayerButtonInput) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerButtonInput(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerJump(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerJump) + sizeof(api_->onPlayerJump) || !api_->onPlayerJump) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerJump(cb, priority, userData));
    }
    ScopedListener onPlayerJump(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerJump) + sizeof(api_->onPlayerJump) || !api_->onPlayerJump) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerJump(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerStopUsingItem(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerStopUsingItem) + sizeof(api_->onPlayerStopUsingItem) || !api_->onPlayerStopUsingItem) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerStopUsingItem(cb, priority, userData));
    }
    ScopedListener onPlayerStopUsingItem(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerStopUsingItem) + sizeof(api_->onPlayerStopUsingItem) || !api_->onPlayerStopUsingItem) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerStopUsingItem(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityRegainHealth(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityRegainHealth) + sizeof(api_->onEntityRegainHealth) || !api_->onEntityRegainHealth) return ScopedListener();
        return ScopedListener(api_, api_->onEntityRegainHealth(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityRegainHealth(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityRegainHealth) + sizeof(api_->onEntityRegainHealth) || !api_->onEntityRegainHealth) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityRegainHealth(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityHealthChanged(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityHealthChanged) + sizeof(api_->onEntityHealthChanged) || !api_->onEntityHealthChanged) return ScopedListener();
        return ScopedListener(api_, api_->onEntityHealthChanged(cb, priority, userData));
    }
    ScopedListener onEntityHealthChanged(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityHealthChanged) + sizeof(api_->onEntityHealthChanged) || !api_->onEntityHealthChanged) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityHealthChanged(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerItemDamage(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemDamage) + sizeof(api_->onPlayerItemDamage) || !api_->onPlayerItemDamage) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemDamage(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerItemDamage(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemDamage) + sizeof(api_->onPlayerItemDamage) || !api_->onPlayerItemDamage) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerItemDamage(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerItemBreak(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemBreak) + sizeof(api_->onPlayerItemBreak) || !api_->onPlayerItemBreak) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerItemBreak(cb, priority, userData));
    }
    ScopedListener onPlayerItemBreak(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerItemBreak) + sizeof(api_->onPlayerItemBreak) || !api_->onPlayerItemBreak) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerItemBreak(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerInteractWithBlock(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerInteractWithBlock) + sizeof(api_->onPlayerInteractWithBlock) || !api_->onPlayerInteractWithBlock) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerInteractWithBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerInteractWithBlock(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerInteractWithBlock) + sizeof(api_->onPlayerInteractWithBlock) || !api_->onPlayerInteractWithBlock) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerInteractWithBlock(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerBreakBlockDrops(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBreakBlockDrops) + sizeof(api_->onPlayerBreakBlockDrops) || !api_->onPlayerBreakBlockDrops) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBreakBlockDrops(cb, priority, userData));
    }
    ScopedListener onPlayerBreakBlockDrops(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBreakBlockDrops) + sizeof(api_->onPlayerBreakBlockDrops) || !api_->onPlayerBreakBlockDrops) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerBreakBlockDrops(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onButtonPush(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onButtonPush) + sizeof(api_->onButtonPush) || !api_->onButtonPush) return ScopedListener();
        return ScopedListener(api_, api_->onButtonPush(cb, priority, userData));
    }
    ScopedListener onButtonPush(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onButtonPush) + sizeof(api_->onButtonPush) || !api_->onButtonPush) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onButtonPush(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onLeverAction(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onLeverAction) + sizeof(api_->onLeverAction) || !api_->onLeverAction) return ScopedListener();
        return ScopedListener(api_, api_->onLeverAction(cb, priority, userData));
    }
    ScopedListener onLeverAction(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onLeverAction) + sizeof(api_->onLeverAction) || !api_->onLeverAction) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onLeverAction(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPressurePlatePush(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPressurePlatePush) + sizeof(api_->onPressurePlatePush) || !api_->onPressurePlatePush) return ScopedListener();
        return ScopedListener(api_, api_->onPressurePlatePush(cb, priority, userData));
    }
    ScopedListener onPressurePlatePush(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPressurePlatePush) + sizeof(api_->onPressurePlatePush) || !api_->onPressurePlatePush) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPressurePlatePush(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onTripWireTrip(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onTripWireTrip) + sizeof(api_->onTripWireTrip) || !api_->onTripWireTrip) return ScopedListener();
        return ScopedListener(api_, api_->onTripWireTrip(cb, priority, userData));
    }
    ScopedListener onTripWireTrip(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onTripWireTrip) + sizeof(api_->onTripWireTrip) || !api_->onTripWireTrip) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onTripWireTrip(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityHitBlock(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityHitBlock) + sizeof(api_->onEntityHitBlock) || !api_->onEntityHitBlock) return ScopedListener();
        return ScopedListener(api_, api_->onEntityHitBlock(cb, priority, userData));
    }
    ScopedListener onEntityHitBlock(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityHitBlock) + sizeof(api_->onEntityHitBlock) || !api_->onEntityHitBlock) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityHitBlock(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityHitEntity(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityHitEntity) + sizeof(api_->onEntityHitEntity) || !api_->onEntityHitEntity) return ScopedListener();
        return ScopedListener(api_, api_->onEntityHitEntity(cb, priority, userData));
    }
    ScopedListener onEntityHitEntity(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityHitEntity) + sizeof(api_->onEntityHitEntity) || !api_->onEntityHitEntity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityHitEntity(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerSpawn(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerSpawn) + sizeof(api_->onPlayerSpawn) || !api_->onPlayerSpawn) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerSpawn(cb, priority, userData));
    }
    ScopedListener onPlayerSpawn(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerSpawn) + sizeof(api_->onPlayerSpawn) || !api_->onPlayerSpawn) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerSpawn(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onItemStartUse(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemStartUse) + sizeof(api_->onItemStartUse) || !api_->onItemStartUse) return ScopedListener();
        return ScopedListener(api_, api_->onItemStartUse(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onItemStartUse(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemStartUse) + sizeof(api_->onItemStartUse) || !api_->onItemStartUse) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onItemStartUse(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onItemCompleteUse(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemCompleteUse) + sizeof(api_->onItemCompleteUse) || !api_->onItemCompleteUse) return ScopedListener();
        return ScopedListener(api_, api_->onItemCompleteUse(cb, priority, userData));
    }
    ScopedListener onItemCompleteUse(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemCompleteUse) + sizeof(api_->onItemCompleteUse) || !api_->onItemCompleteUse) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onItemCompleteUse(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onItemReleaseUse(MantleP1NativeEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemReleaseUse) + sizeof(api_->onItemReleaseUse) || !api_->onItemReleaseUse) return ScopedListener();
        return ScopedListener(api_, api_->onItemReleaseUse(cb, priority, userData));
    }
    ScopedListener onItemReleaseUse(std::function<void(MantleP1NativeEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onItemReleaseUse) + sizeof(api_->onItemReleaseUse) || !api_->onItemReleaseUse) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleP1NativeEvent*)>>(std::move(fn));
        auto trampoline = [](MantleP1NativeEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleP1NativeEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onItemReleaseUse(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerEmote(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerEmote) + sizeof(api_->onPlayerEmote) || !api_->onPlayerEmote) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerEmote(cb, priority, userData));
    }
    ScopedListener onPlayerEmote(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerEmote) + sizeof(api_->onPlayerEmote) || !api_->onPlayerEmote) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerEmote(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerInputModeChange(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerInputModeChange) + sizeof(api_->onPlayerInputModeChange) || !api_->onPlayerInputModeChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerInputModeChange(cb, priority, userData));
    }
    ScopedListener onPlayerInputModeChange(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerInputModeChange) + sizeof(api_->onPlayerInputModeChange) || !api_->onPlayerInputModeChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerInputModeChange(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onTargetBlockHit(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onTargetBlockHit) + sizeof(api_->onTargetBlockHit) || !api_->onTargetBlockHit) return ScopedListener();
        return ScopedListener(api_, api_->onTargetBlockHit(cb, priority, userData));
    }
    ScopedListener onTargetBlockHit(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onTargetBlockHit) + sizeof(api_->onTargetBlockHit) || !api_->onTargetBlockHit) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onTargetBlockHit(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPressurePlatePop(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPressurePlatePop) + sizeof(api_->onPressurePlatePop) || !api_->onPressurePlatePop) return ScopedListener();
        return ScopedListener(api_, api_->onPressurePlatePop(cb, priority, userData));
    }
    ScopedListener onPressurePlatePop(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPressurePlatePop) + sizeof(api_->onPressurePlatePop) || !api_->onPressurePlatePop) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPressurePlatePop(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBrewEvent(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBrewEvent) + sizeof(api_->onBrewEvent) || !api_->onBrewEvent) return ScopedListener();
        return ScopedListener(api_, api_->onBrewEvent(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBrewEvent(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBrewEvent) + sizeof(api_->onBrewEvent) || !api_->onBrewEvent) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBrewEvent(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEnchantItem(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEnchantItem) + sizeof(api_->onEnchantItem) || !api_->onEnchantItem) return ScopedListener();
        return ScopedListener(api_, api_->onEnchantItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEnchantItem(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEnchantItem) + sizeof(api_->onEnchantItem) || !api_->onEnchantItem) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEnchantItem(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerRiptide(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerRiptide) + sizeof(api_->onPlayerRiptide) || !api_->onPlayerRiptide) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerRiptide(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerRiptide(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerRiptide) + sizeof(api_->onPlayerRiptide) || !api_->onPlayerRiptide) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerRiptide(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerShearEntity(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerShearEntity) + sizeof(api_->onPlayerShearEntity) || !api_->onPlayerShearEntity) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerShearEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerShearEntity(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerShearEntity) + sizeof(api_->onPlayerShearEntity) || !api_->onPlayerShearEntity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerShearEntity(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerElytraBoost(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerElytraBoost) + sizeof(api_->onPlayerElytraBoost) || !api_->onPlayerElytraBoost) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerElytraBoost(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerElytraBoost(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerElytraBoost) + sizeof(api_->onPlayerElytraBoost) || !api_->onPlayerElytraBoost) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerElytraBoost(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onSlimeSplit(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSlimeSplit) + sizeof(api_->onSlimeSplit) || !api_->onSlimeSplit) return ScopedListener();
        return ScopedListener(api_, api_->onSlimeSplit(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSlimeSplit(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSlimeSplit) + sizeof(api_->onSlimeSplit) || !api_->onSlimeSplit) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onSlimeSplit(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onSheepDyeWool(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSheepDyeWool) + sizeof(api_->onSheepDyeWool) || !api_->onSheepDyeWool) return ScopedListener();
        return ScopedListener(api_, api_->onSheepDyeWool(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSheepDyeWool(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSheepDyeWool) + sizeof(api_->onSheepDyeWool) || !api_->onSheepDyeWool) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onSheepDyeWool(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityEnterLoveMode(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEnterLoveMode) + sizeof(api_->onEntityEnterLoveMode) || !api_->onEntityEnterLoveMode) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEnterLoveMode(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityEnterLoveMode(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEnterLoveMode) + sizeof(api_->onEntityEnterLoveMode) || !api_->onEntityEnterLoveMode) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityEnterLoveMode(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockCook(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockCook) + sizeof(api_->onBlockCook) || !api_->onBlockCook) return ScopedListener();
        return ScopedListener(api_, api_->onBlockCook(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockCook(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockCook) + sizeof(api_->onBlockCook) || !api_->onBlockCook) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockCook(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onSpongeAbsorb(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSpongeAbsorb) + sizeof(api_->onSpongeAbsorb) || !api_->onSpongeAbsorb) return ScopedListener();
        return ScopedListener(api_, api_->onSpongeAbsorb(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSpongeAbsorb(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSpongeAbsorb) + sizeof(api_->onSpongeAbsorb) || !api_->onSpongeAbsorb) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onSpongeAbsorb(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onCauldronLevelChange(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onCauldronLevelChange) + sizeof(api_->onCauldronLevelChange) || !api_->onCauldronLevelChange) return ScopedListener();
        return ScopedListener(api_, api_->onCauldronLevelChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onCauldronLevelChange(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onCauldronLevelChange) + sizeof(api_->onCauldronLevelChange) || !api_->onCauldronLevelChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onCauldronLevelChange(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onNotePlay(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onNotePlay) + sizeof(api_->onNotePlay) || !api_->onNotePlay) return ScopedListener();
        return ScopedListener(api_, api_->onNotePlay(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onNotePlay(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onNotePlay) + sizeof(api_->onNotePlay) || !api_->onNotePlay) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onNotePlay(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onRaidFinish(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onRaidFinish) + sizeof(api_->onRaidFinish) || !api_->onRaidFinish) return ScopedListener();
        return ScopedListener(api_, api_->onRaidFinish(cb, priority, userData));
    }
    ScopedListener onRaidFinish(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onRaidFinish) + sizeof(api_->onRaidFinish) || !api_->onRaidFinish) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onRaidFinish(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityDropItem(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityDropItem) + sizeof(api_->onEntityDropItem) || !api_->onEntityDropItem) return ScopedListener();
        return ScopedListener(api_, api_->onEntityDropItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityDropItem(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityDropItem) + sizeof(api_->onEntityDropItem) || !api_->onEntityDropItem) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityDropItem(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityEnterBlock(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEnterBlock) + sizeof(api_->onEntityEnterBlock) || !api_->onEntityEnterBlock) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEnterBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityEnterBlock(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEnterBlock) + sizeof(api_->onEntityEnterBlock) || !api_->onEntityEnterBlock) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityEnterBlock(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityAirChange(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityAirChange) + sizeof(api_->onEntityAirChange) || !api_->onEntityAirChange) return ScopedListener();
        return ScopedListener(api_, api_->onEntityAirChange(cb, priority, userData));
    }
    ScopedListener onEntityAirChange(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityAirChange) + sizeof(api_->onEntityAirChange) || !api_->onEntityAirChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityAirChange(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityPoseChange(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityPoseChange) + sizeof(api_->onEntityPoseChange) || !api_->onEntityPoseChange) return ScopedListener();
        return ScopedListener(api_, api_->onEntityPoseChange(cb, priority, userData));
    }
    ScopedListener onEntityPoseChange(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityPoseChange) + sizeof(api_->onEntityPoseChange) || !api_->onEntityPoseChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityPoseChange(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onTrialSpawnerSpawn(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onTrialSpawnerSpawn) + sizeof(api_->onTrialSpawnerSpawn) || !api_->onTrialSpawnerSpawn) return ScopedListener();
        return ScopedListener(api_, api_->onTrialSpawnerSpawn(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onTrialSpawnerSpawn(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onTrialSpawnerSpawn) + sizeof(api_->onTrialSpawnerSpawn) || !api_->onTrialSpawnerSpawn) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onTrialSpawnerSpawn(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onVaultDisplayItem(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVaultDisplayItem) + sizeof(api_->onVaultDisplayItem) || !api_->onVaultDisplayItem) return ScopedListener();
        return ScopedListener(api_, api_->onVaultDisplayItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVaultDisplayItem(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVaultDisplayItem) + sizeof(api_->onVaultDisplayItem) || !api_->onVaultDisplayItem) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onVaultDisplayItem(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onVillagerAcquireTrade(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVillagerAcquireTrade) + sizeof(api_->onVillagerAcquireTrade) || !api_->onVillagerAcquireTrade) return ScopedListener();
        return ScopedListener(api_, api_->onVillagerAcquireTrade(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVillagerAcquireTrade(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVillagerAcquireTrade) + sizeof(api_->onVillagerAcquireTrade) || !api_->onVillagerAcquireTrade) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onVillagerAcquireTrade(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onVillagerCareerChange(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVillagerCareerChange) + sizeof(api_->onVillagerCareerChange) || !api_->onVillagerCareerChange) return ScopedListener();
        return ScopedListener(api_, api_->onVillagerCareerChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onVillagerCareerChange(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVillagerCareerChange) + sizeof(api_->onVillagerCareerChange) || !api_->onVillagerCareerChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onVillagerCareerChange(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onCreeperPower(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onCreeperPower) + sizeof(api_->onCreeperPower) || !api_->onCreeperPower) return ScopedListener();
        return ScopedListener(api_, api_->onCreeperPower(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onCreeperPower(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onCreeperPower) + sizeof(api_->onCreeperPower) || !api_->onCreeperPower) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onCreeperPower(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityCombustByEntity(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityCombustByEntity) + sizeof(api_->onEntityCombustByEntity) || !api_->onEntityCombustByEntity) return ScopedListener();
        return ScopedListener(api_, api_->onEntityCombustByEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityCombustByEntity(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityCombustByEntity) + sizeof(api_->onEntityCombustByEntity) || !api_->onEntityCombustByEntity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityCombustByEntity(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityCombustByBlock(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityCombustByBlock) + sizeof(api_->onEntityCombustByBlock) || !api_->onEntityCombustByBlock) return ScopedListener();
        return ScopedListener(api_, api_->onEntityCombustByBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityCombustByBlock(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityCombustByBlock) + sizeof(api_->onEntityCombustByBlock) || !api_->onEntityCombustByBlock) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityCombustByBlock(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onWorldLoad(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onWorldLoad) + sizeof(api_->onWorldLoad) || !api_->onWorldLoad) return ScopedListener();
        return ScopedListener(api_, api_->onWorldLoad(cb, priority, userData));
    }
    ScopedListener onWorldLoad(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onWorldLoad) + sizeof(api_->onWorldLoad) || !api_->onWorldLoad) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onWorldLoad(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerMapInitialize(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerMapInitialize) + sizeof(api_->onPlayerMapInitialize) || !api_->onPlayerMapInitialize) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerMapInitialize(cb, priority, userData));
    }
    ScopedListener onPlayerMapInitialize(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerMapInitialize) + sizeof(api_->onPlayerMapInitialize) || !api_->onPlayerMapInitialize) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerMapInitialize(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockShearEntity(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockShearEntity) + sizeof(api_->onBlockShearEntity) || !api_->onBlockShearEntity) return ScopedListener();
        return ScopedListener(api_, api_->onBlockShearEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockShearEntity(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockShearEntity) + sizeof(api_->onBlockShearEntity) || !api_->onBlockShearEntity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockShearEntity(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityJump(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityJump) + sizeof(api_->onEntityJump) || !api_->onEntityJump) return ScopedListener();
        return ScopedListener(api_, api_->onEntityJump(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityJump(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityJump) + sizeof(api_->onEntityJump) || !api_->onEntityJump) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityJump(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onRaidTrigger(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onRaidTrigger) + sizeof(api_->onRaidTrigger) || !api_->onRaidTrigger) return ScopedListener();
        return ScopedListener(api_, api_->onRaidTrigger(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onRaidTrigger(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onRaidTrigger) + sizeof(api_->onRaidTrigger) || !api_->onRaidTrigger) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onRaidTrigger(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEnderDragonChangePhase(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEnderDragonChangePhase) + sizeof(api_->onEnderDragonChangePhase) || !api_->onEnderDragonChangePhase) return ScopedListener();
        return ScopedListener(api_, api_->onEnderDragonChangePhase(cb, priority, userData));
    }
    ScopedListener onEnderDragonChangePhase(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEnderDragonChangePhase) + sizeof(api_->onEnderDragonChangePhase) || !api_->onEnderDragonChangePhase) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEnderDragonChangePhase(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onAsyncChatDecorate(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onAsyncChatDecorate) + sizeof(api_->onAsyncChatDecorate) || !api_->onAsyncChatDecorate) return ScopedListener();
        return ScopedListener(api_, api_->onAsyncChatDecorate(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onAsyncChatDecorate(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onAsyncChatDecorate) + sizeof(api_->onAsyncChatDecorate) || !api_->onAsyncChatDecorate) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onAsyncChatDecorate(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockPhysics(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockPhysics) + sizeof(api_->onBlockPhysics) || !api_->onBlockPhysics) return ScopedListener();
        return ScopedListener(api_, api_->onBlockPhysics(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockPhysics(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockPhysics) + sizeof(api_->onBlockPhysics) || !api_->onBlockPhysics) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockPhysics(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onFurnaceStartSmelt(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFurnaceStartSmelt) + sizeof(api_->onFurnaceStartSmelt) || !api_->onFurnaceStartSmelt) return ScopedListener();
        return ScopedListener(api_, api_->onFurnaceStartSmelt(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onFurnaceStartSmelt(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFurnaceStartSmelt) + sizeof(api_->onFurnaceStartSmelt) || !api_->onFurnaceStartSmelt) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onFurnaceStartSmelt(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBrewingStart(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBrewingStart) + sizeof(api_->onBrewingStart) || !api_->onBrewingStart) return ScopedListener();
        return ScopedListener(api_, api_->onBrewingStart(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBrewingStart(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBrewingStart) + sizeof(api_->onBrewingStart) || !api_->onBrewingStart) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBrewingStart(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPiglinBarter(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPiglinBarter) + sizeof(api_->onPiglinBarter) || !api_->onPiglinBarter) return ScopedListener();
        return ScopedListener(api_, api_->onPiglinBarter(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPiglinBarter(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPiglinBarter) + sizeof(api_->onPiglinBarter) || !api_->onPiglinBarter) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPiglinBarter(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onSheepRegrowWool(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSheepRegrowWool) + sizeof(api_->onSheepRegrowWool) || !api_->onSheepRegrowWool) return ScopedListener();
        return ScopedListener(api_, api_->onSheepRegrowWool(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSheepRegrowWool(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSheepRegrowWool) + sizeof(api_->onSheepRegrowWool) || !api_->onSheepRegrowWool) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onSheepRegrowWool(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBatToggleSleep(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBatToggleSleep) + sizeof(api_->onBatToggleSleep) || !api_->onBatToggleSleep) return ScopedListener();
        return ScopedListener(api_, api_->onBatToggleSleep(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBatToggleSleep(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBatToggleSleep) + sizeof(api_->onBatToggleSleep) || !api_->onBatToggleSleep) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBatToggleSleep(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerRecipeDiscover(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerRecipeDiscover) + sizeof(api_->onPlayerRecipeDiscover) || !api_->onPlayerRecipeDiscover) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerRecipeDiscover(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerRecipeDiscover(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerRecipeDiscover) + sizeof(api_->onPlayerRecipeDiscover) || !api_->onPlayerRecipeDiscover) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerRecipeDiscover(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onVehicleMove(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleMove) + sizeof(api_->onVehicleMove) || !api_->onVehicleMove) return ScopedListener();
        return ScopedListener(api_, api_->onVehicleMove(cb, priority, userData));
    }
    ScopedListener onVehicleMove(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onVehicleMove) + sizeof(api_->onVehicleMove) || !api_->onVehicleMove) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onVehicleMove(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerBedFailEnter(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBedFailEnter) + sizeof(api_->onPlayerBedFailEnter) || !api_->onPlayerBedFailEnter) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerBedFailEnter(cb, priority, userData));
    }
    ScopedListener onPlayerBedFailEnter(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerBedFailEnter) + sizeof(api_->onPlayerBedFailEnter) || !api_->onPlayerBedFailEnter) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerBedFailEnter(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPrepareSmithing(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPrepareSmithing) + sizeof(api_->onPrepareSmithing) || !api_->onPrepareSmithing) return ScopedListener();
        return ScopedListener(api_, api_->onPrepareSmithing(cb, priority, userData));
    }
    ScopedListener onPrepareSmithing(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPrepareSmithing) + sizeof(api_->onPrepareSmithing) || !api_->onPrepareSmithing) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPrepareSmithing(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onGrindstoneUse(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onGrindstoneUse) + sizeof(api_->onGrindstoneUse) || !api_->onGrindstoneUse) return ScopedListener();
        return ScopedListener(api_, api_->onGrindstoneUse(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onGrindstoneUse(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onGrindstoneUse) + sizeof(api_->onGrindstoneUse) || !api_->onGrindstoneUse) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onGrindstoneUse(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onStonecutterUse(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onStonecutterUse) + sizeof(api_->onStonecutterUse) || !api_->onStonecutterUse) return ScopedListener();
        return ScopedListener(api_, api_->onStonecutterUse(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onStonecutterUse(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onStonecutterUse) + sizeof(api_->onStonecutterUse) || !api_->onStonecutterUse) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onStonecutterUse(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityInsideBlock(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityInsideBlock) + sizeof(api_->onEntityInsideBlock) || !api_->onEntityInsideBlock) return ScopedListener();
        return ScopedListener(api_, api_->onEntityInsideBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityInsideBlock(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityInsideBlock) + sizeof(api_->onEntityInsideBlock) || !api_->onEntityInsideBlock) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityInsideBlock(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerStatisticIncrement(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerStatisticIncrement) + sizeof(api_->onPlayerStatisticIncrement) || !api_->onPlayerStatisticIncrement) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerStatisticIncrement(cb, priority, userData));
    }
    ScopedListener onPlayerStatisticIncrement(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerStatisticIncrement) + sizeof(api_->onPlayerStatisticIncrement) || !api_->onPlayerStatisticIncrement) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerStatisticIncrement(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerLecternPageChange(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerLecternPageChange) + sizeof(api_->onPlayerLecternPageChange) || !api_->onPlayerLecternPageChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLecternPageChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerLecternPageChange(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerLecternPageChange) + sizeof(api_->onPlayerLecternPageChange) || !api_->onPlayerLecternPageChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerLecternPageChange(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntitySpellCast(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntitySpellCast) + sizeof(api_->onEntitySpellCast) || !api_->onEntitySpellCast) return ScopedListener();
        return ScopedListener(api_, api_->onEntitySpellCast(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntitySpellCast(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntitySpellCast) + sizeof(api_->onEntitySpellCast) || !api_->onEntitySpellCast) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntitySpellCast(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBellRing(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBellRing) + sizeof(api_->onBellRing) || !api_->onBellRing) return ScopedListener();
        return ScopedListener(api_, api_->onBellRing(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBellRing(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBellRing) + sizeof(api_->onBellRing) || !api_->onBellRing) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBellRing(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onComposterFill(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onComposterFill) + sizeof(api_->onComposterFill) || !api_->onComposterFill) return ScopedListener();
        return ScopedListener(api_, api_->onComposterFill(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onComposterFill(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onComposterFill) + sizeof(api_->onComposterFill) || !api_->onComposterFill) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onComposterFill(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onWorldUnload(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onWorldUnload) + sizeof(api_->onWorldUnload) || !api_->onWorldUnload) return ScopedListener();
        return ScopedListener(api_, api_->onWorldUnload(cb, priority, userData));
    }
    ScopedListener onWorldUnload(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onWorldUnload) + sizeof(api_->onWorldUnload) || !api_->onWorldUnload) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onWorldUnload(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerPickItem(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerPickItem) + sizeof(api_->onPlayerPickItem) || !api_->onPlayerPickItem) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerPickItem(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerPickItem(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerPickItem) + sizeof(api_->onPlayerPickItem) || !api_->onPlayerPickItem) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerPickItem(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onSculkBloom(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSculkBloom) + sizeof(api_->onSculkBloom) || !api_->onSculkBloom) return ScopedListener();
        return ScopedListener(api_, api_->onSculkBloom(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onSculkBloom(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onSculkBloom) + sizeof(api_->onSculkBloom) || !api_->onSculkBloom) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onSculkBloom(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onCopperOxidize(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onCopperOxidize) + sizeof(api_->onCopperOxidize) || !api_->onCopperOxidize) return ScopedListener();
        return ScopedListener(api_, api_->onCopperOxidize(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onCopperOxidize(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onCopperOxidize) + sizeof(api_->onCopperOxidize) || !api_->onCopperOxidize) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onCopperOxidize(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onCopperWax(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onCopperWax) + sizeof(api_->onCopperWax) || !api_->onCopperWax) return ScopedListener();
        return ScopedListener(api_, api_->onCopperWax(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onCopperWax(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onCopperWax) + sizeof(api_->onCopperWax) || !api_->onCopperWax) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onCopperWax(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onDimensionTickPost(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onDimensionTickPost) + sizeof(api_->onDimensionTickPost) || !api_->onDimensionTickPost) return ScopedListener();
        return ScopedListener(api_, api_->onDimensionTickPost(cb, priority, userData));
    }
    ScopedListener onDimensionTickPost(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onDimensionTickPost) + sizeof(api_->onDimensionTickPost) || !api_->onDimensionTickPost) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onDimensionTickPost(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerRotate(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerRotate) + sizeof(api_->onPlayerRotate) || !api_->onPlayerRotate) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerRotate(cb, priority, userData));
    }
    ScopedListener onPlayerRotate(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerRotate) + sizeof(api_->onPlayerRotate) || !api_->onPlayerRotate) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerRotate(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerEggThrow(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerEggThrow) + sizeof(api_->onPlayerEggThrow) || !api_->onPlayerEggThrow) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerEggThrow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerEggThrow(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerEggThrow) + sizeof(api_->onPlayerEggThrow) || !api_->onPlayerEggThrow) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerEggThrow(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onExpBottleSplash(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onExpBottleSplash) + sizeof(api_->onExpBottleSplash) || !api_->onExpBottleSplash) return ScopedListener();
        return ScopedListener(api_, api_->onExpBottleSplash(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onExpBottleSplash(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onExpBottleSplash) + sizeof(api_->onExpBottleSplash) || !api_->onExpBottleSplash) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onExpBottleSplash(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerLocaleChange(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerLocaleChange) + sizeof(api_->onPlayerLocaleChange) || !api_->onPlayerLocaleChange) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLocaleChange(cb, priority, userData));
    }
    ScopedListener onPlayerLocaleChange(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerLocaleChange) + sizeof(api_->onPlayerLocaleChange) || !api_->onPlayerLocaleChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerLocaleChange(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onFurnaceExtract(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFurnaceExtract) + sizeof(api_->onFurnaceExtract) || !api_->onFurnaceExtract) return ScopedListener();
        return ScopedListener(api_, api_->onFurnaceExtract(cb, priority, userData));
    }
    ScopedListener onFurnaceExtract(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onFurnaceExtract) + sizeof(api_->onFurnaceExtract) || !api_->onFurnaceExtract) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onFurnaceExtract(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onAreaEffectCloudApply(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onAreaEffectCloudApply) + sizeof(api_->onAreaEffectCloudApply) || !api_->onAreaEffectCloudApply) return ScopedListener();
        return ScopedListener(api_, api_->onAreaEffectCloudApply(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onAreaEffectCloudApply(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onAreaEffectCloudApply) + sizeof(api_->onAreaEffectCloudApply) || !api_->onAreaEffectCloudApply) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onAreaEffectCloudApply(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockReceiveGameEvent(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockReceiveGameEvent) + sizeof(api_->onBlockReceiveGameEvent) || !api_->onBlockReceiveGameEvent) return ScopedListener();
        return ScopedListener(api_, api_->onBlockReceiveGameEvent(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockReceiveGameEvent(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockReceiveGameEvent) + sizeof(api_->onBlockReceiveGameEvent) || !api_->onBlockReceiveGameEvent) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockReceiveGameEvent(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onWardenAngerChange(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onWardenAngerChange) + sizeof(api_->onWardenAngerChange) || !api_->onWardenAngerChange) return ScopedListener();
        return ScopedListener(api_, api_->onWardenAngerChange(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onWardenAngerChange(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onWardenAngerChange) + sizeof(api_->onWardenAngerChange) || !api_->onWardenAngerChange) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onWardenAngerChange(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityEffectModify(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEffectModify) + sizeof(api_->onEntityEffectModify) || !api_->onEntityEffectModify) return ScopedListener();
        return ScopedListener(api_, api_->onEntityEffectModify(cb, priority, userData));
    }
    ScopedListener onEntityEffectModify(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityEffectModify) + sizeof(api_->onEntityEffectModify) || !api_->onEntityEffectModify) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityEffectModify(trampoline, priority, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPistonPushEntity(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPistonPushEntity) + sizeof(api_->onPistonPushEntity) || !api_->onPistonPushEntity) return ScopedListener();
        return ScopedListener(api_, api_->onPistonPushEntity(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPistonPushEntity(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPistonPushEntity) + sizeof(api_->onPistonPushEntity) || !api_->onPistonPushEntity) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPistonPushEntity(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerSignBook(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerSignBook) + sizeof(api_->onPlayerSignBook) || !api_->onPlayerSignBook) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerSignBook(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerSignBook(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerSignBook) + sizeof(api_->onPlayerSignBook) || !api_->onPlayerSignBook) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerSignBook(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onProjectileDeflect(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onProjectileDeflect) + sizeof(api_->onProjectileDeflect) || !api_->onProjectileDeflect) return ScopedListener();
        return ScopedListener(api_, api_->onProjectileDeflect(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onProjectileDeflect(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onProjectileDeflect) + sizeof(api_->onProjectileDeflect) || !api_->onProjectileDeflect) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onProjectileDeflect(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityLoadCrossbow(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityLoadCrossbow) + sizeof(api_->onEntityLoadCrossbow) || !api_->onEntityLoadCrossbow) return ScopedListener();
        return ScopedListener(api_, api_->onEntityLoadCrossbow(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityLoadCrossbow(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityLoadCrossbow) + sizeof(api_->onEntityLoadCrossbow) || !api_->onEntityLoadCrossbow) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityLoadCrossbow(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerShearBlock(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerShearBlock) + sizeof(api_->onPlayerShearBlock) || !api_->onPlayerShearBlock) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerShearBlock(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerShearBlock(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerShearBlock) + sizeof(api_->onPlayerShearBlock) || !api_->onPlayerShearBlock) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerShearBlock(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onBlockDispenseArmor(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockDispenseArmor) + sizeof(api_->onBlockDispenseArmor) || !api_->onBlockDispenseArmor) return ScopedListener();
        return ScopedListener(api_, api_->onBlockDispenseArmor(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onBlockDispenseArmor(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onBlockDispenseArmor) + sizeof(api_->onBlockDispenseArmor) || !api_->onBlockDispenseArmor) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onBlockDispenseArmor(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onPlayerLoomPatternSelect(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerLoomPatternSelect) + sizeof(api_->onPlayerLoomPatternSelect) || !api_->onPlayerLoomPatternSelect) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerLoomPatternSelect(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onPlayerLoomPatternSelect(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onPlayerLoomPatternSelect) + sizeof(api_->onPlayerLoomPatternSelect) || !api_->onPlayerLoomPatternSelect) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onPlayerLoomPatternSelect(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }

    ScopedListener onEntityKnockback(MantleGameplayEventCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityKnockback) + sizeof(api_->onEntityKnockback) || !api_->onEntityKnockback) return ScopedListener();
        return ScopedListener(api_, api_->onEntityKnockback(cb, priority, ignoreCancelled, userData));
    }
    ScopedListener onEntityKnockback(std::function<void(MantleGameplayEvent*)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!api_ || api_->structSize < offsetof(MantleEventApi, onEntityKnockback) + sizeof(api_->onEntityKnockback) || !api_->onEntityKnockback) return ScopedListener();
        auto owned = std::make_shared<std::function<void(MantleGameplayEvent*)>>(std::move(fn));
        auto trampoline = [](MantleGameplayEvent* ev, void* ud) {
            if (!ud) return;
            auto* f = static_cast<std::function<void(MantleGameplayEvent*)>*>(ud);
            if (*f) (*f)(ev);
        };
        const uint64_t id = api_->onEntityKnockback(trampoline, priority, ignoreCancelled, owned.get());
        if (id == 0) return ScopedListener();
        return ScopedListener(api_, id, std::move(owned));
    }
