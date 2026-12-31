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
