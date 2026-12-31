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
