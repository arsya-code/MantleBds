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
