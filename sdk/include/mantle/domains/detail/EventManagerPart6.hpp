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

    bool isEventSyncCancellable(const std::string& eventName) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, isEventSyncCancellable), &MantleEventApi::isEventSyncCancellable)) {
            return false;
        }
        return api_->isEventSyncCancellable(eventName.c_str());
    }

    ScopedListener onPermissionChange(MantlePermissionChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPermissionChange), &MantleEventApi::onPermissionChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPermissionChange(cb, priority, userData));
    }

    ScopedListener onPermissionChange(std::function<void(const MantlePermissionChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPermissionChange), &MantleEventApi::onPermissionChange)) return ScopedListener();
        return on(&MantleEventApi::onPermissionChange, std::move(fn), priority);
    }

    ScopedListener onPlayerOpChange(MantlePlayerOpChangeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerOpChange), &MantleEventApi::onPlayerOpChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerOpChange(cb, priority, userData));
    }

    ScopedListener onPlayerOpChange(std::function<void(const MantlePlayerOpChangeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerOpChange), &MantleEventApi::onPlayerOpChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerOpChange, std::move(fn), priority);
    }

    ScopedListener onPlayerMoveBlock(MantlePlayerMoveCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerMoveBlock), &MantleEventApi::onPlayerMoveBlock)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerMoveBlock(cb, priority, ignoreCancelled, userData));
    }

    ScopedListener onPlayerMoveBlock(std::function<void(MantlePlayerMoveEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerMoveBlock), &MantleEventApi::onPlayerMoveBlock)) return ScopedListener();
        return on(&MantleEventApi::onPlayerMoveBlock, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onContainerTransaction(MantleContainerTransactionCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onContainerTransaction), &MantleEventApi::onContainerTransaction)) return ScopedListener();
        return ScopedListener(api_, api_->onContainerTransaction(cb, priority, ignoreCancelled, userData));
    }

    ScopedListener onContainerTransaction(std::function<void(MantleContainerTransactionEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onContainerTransaction), &MantleEventApi::onContainerTransaction)) return ScopedListener();
        return on(&MantleEventApi::onContainerTransaction, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onFakeEntityInteract(MantleFakeEntityInteractCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFakeEntityInteract), &MantleEventApi::onFakeEntityInteract)) return ScopedListener();
        return ScopedListener(api_, api_->onFakeEntityInteract(cb, priority, ignoreCancelled, userData));
    }

    ScopedListener onFakeEntityInteract(std::function<void(MantleFakeEntityInteractEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onFakeEntityInteract), &MantleEventApi::onFakeEntityInteract)) return ScopedListener();
        return on(&MantleEventApi::onFakeEntityInteract, std::move(fn), priority, ignoreCancelled);
    }

    ScopedListener onBlockExplode(MantleBlockExplodeCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockExplode), &MantleEventApi::onBlockExplode)) return ScopedListener();
        return ScopedListener(api_, api_->onBlockExplode(cb, priority, ignoreCancelled, userData));
    }

    ScopedListener onBlockExplode(std::function<void(MantleBlockExplodeEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onBlockExplode), &MantleEventApi::onBlockExplode)) return ScopedListener();
        return on(&MantleEventApi::onBlockExplode, std::move(fn), priority, ignoreCancelled);
    }

    std::vector<std::string> getSyncCancellableEvents() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleEventApi, getSyncCancellableEvents), &MantleEventApi::getSyncCancellableEvents)) return out;
        api_->getSyncCancellableEvents(&detail::collectStringVisitor, &out);
        return out;
    }

    uint64_t deferPreLogin(const std::string& playerName, uint32_t timeoutMs = 5000) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, deferPreLogin), &MantleEventApi::deferPreLogin)) return 0;
        return api_->deferPreLogin(playerName.c_str(), timeoutMs);
    }

    bool completePreLogin(uint64_t token, bool allow, const std::string& kickReason = "") const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, completePreLogin), &MantleEventApi::completePreLogin)) return false;
        return api_->completePreLogin(token, allow, kickReason.empty() ? nullptr : kickReason.c_str());
    }

    ScopedListener onPlayerInputPermissionChange(MantlePlayerStateCallback cb, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerInputPermissionChange), &MantleEventApi::onPlayerInputPermissionChange)) return ScopedListener();
        return ScopedListener(api_, api_->onPlayerInputPermissionChange(cb, priority, userData));
    }

    ScopedListener onPlayerInputPermissionChange(std::function<void(MantlePlayerStateEvent* ev)> fn, MantleEventPriority priority = MANTLE_PRIORITY_NORMAL) const {
        if (!detail::hasFn(api_, offsetof(MantleEventApi, onPlayerInputPermissionChange), &MantleEventApi::onPlayerInputPermissionChange)) return ScopedListener();
        return on(&MantleEventApi::onPlayerInputPermissionChange, std::move(fn), priority);
    }

    const MantleEventApi* raw() const { return api_; }
