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
