#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// @stability stable @backend hybrid (native hooks + bridge)
typedef struct MantleEventApi {
    uint32_t structSize;

    // Unregister listener by listenerId
    bool (*unregister)(uint64_t listenerId);

    // Server Lifecycle
    uint64_t (*onTick)(MantleTickCallback cb, void* userData);
    uint64_t (*onConfigReload)(MantleLifecycleCallback cb, void* userData);
    uint64_t (*onServerStopping)(MantleLifecycleCallback cb, void* userData);

    // Player Events (Core)
    uint64_t (*onPlayerPreLogin)(MantlePlayerPreLoginCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerJoin)(MantlePlayerJoinCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerQuit)(MantlePlayerQuitCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerChat)(MantleChatCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerMove)(MantlePlayerMoveCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerDimensionChange)(MantleDimensionChangeCallback cb, MantleEventPriority priority,
                                        bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerCommandPreprocess)(MantleCommandPreprocessCallback cb, MantleEventPriority priority,
                                          bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemUse)(MantleItemUseCallback cb, MantleEventPriority priority,
                                bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemDrop)(MantleItemTransferCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemPickup)(MantleItemTransferCallback cb, MantleEventPriority priority,
                                   bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerContainerOpen)(MantleContainerOpenCallback cb, MantleEventPriority priority,
                                      bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemStackRequest)(MantleItemStackRequestCallback cb, MantleEventPriority priority,
                                         bool ignoreCancelled, void* userData);

    // Block & World Events (Core)
    uint64_t (*onBlockBreak)(MantleBlockEventCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onBlockPlace)(MantleBlockEventCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerInteractWithBlock)(MantleBlockEventCallback cb, MantleEventPriority priority,
                                          bool ignoreCancelled, void* userData);
    uint64_t (*onExplosion)(MantleExplosionCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);

    // Entity Events (Core)
    uint64_t (*onEntityInteract)(MantleEntityInteractCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onEntityDamage)(MantleEntityDamageCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);
    uint64_t (*onEntitySpawn)(MantleEntitySpawnCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onProjectileHit)(MantleProjectileHitCallback cb, MantleEventPriority priority, void* userData);

    // Server Lifecycle & Chunk Events (API-10)
    uint64_t (*onServerStarted)(MantleLifecycleCallback cb, void* userData);
    uint64_t (*onChunkLoad)(MantleChunkCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onChunkUnload)(MantleChunkCallback cb, MantleEventPriority priority, void* userData);

    // Entity & Combat Events (API-08)
    uint64_t (*onEntityDeath)(MantleEntityDeathCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onProjectileLaunch)(MantleProjectileLaunchCallback cb, MantleEventPriority priority,
                                   bool ignoreCancelled, void* userData);
    uint64_t (*onEntityEffectAdd)(MantleEntityEffectCallback cb, MantleEventPriority priority,
                                  bool ignoreCancelled, void* userData);

    // Protection & Anti-Grief Events (API-09)
    uint64_t (*onLiquidFlow)(MantleLiquidFlowCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onHopperTransfer)(MantleHopperTransferCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onEntityGrief)(MantleEntityGriefCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onFireSpread)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onBlockBurn)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);
    uint64_t (*onFarmlandTrample)(MantleFarmlandTrampleCallback cb, MantleEventPriority priority,
                                  bool ignoreCancelled, void* userData);
    uint64_t (*onSignChange)(MantleSignChangeCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);

    // Player Lifecycle & Anti-Dupe Events (API-10)
    uint64_t (*onPlayerConsumeItem)(MantleItemUseCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerChangeHeldSlot)(MantleHeldSlotChangeCallback cb, MantleEventPriority priority,
                                       bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerGamemodeChange)(MantleGamemodeChangeCallback cb, MantleEventPriority priority,
                                       bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerCraft)(MantleCraftCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onAnvilUse)(MantleAnvilUseCallback cb, MantleEventPriority priority,
                           bool ignoreCancelled, void* userData);

    // Custom Event Bus (API-20)
    uint32_t (*registerCustomEvent)(const char* eventName);
    bool (*fireCustomEvent)(const char* eventName, MantleCustomEvent* ev);
    uint64_t (*onCustomEvent)(const char* eventName, MantleCustomEventCallback cb,
                              MantleEventPriority priority, bool ignoreCancelled, void* userData);

    // Player Granular Events (API-26)
    uint64_t (*onPlayerArmorChange)(MantlePlayerArmorChangeCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerToggleSprint)(MantlePlayerToggleCallback cb, MantleEventPriority priority,
                                     bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerToggleSneak)(MantlePlayerToggleCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerToggleGlide)(MantlePlayerToggleCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerToggleSwim)(MantlePlayerToggleCallback cb, MantleEventPriority priority,
                                   bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerToggleFlight)(MantlePlayerToggleCallback cb, MantleEventPriority priority,
                                     bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerAttackEntity)(MantlePlayerAttackEntityCallback cb, MantleEventPriority priority,
                                     bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerBucketFill)(MantlePlayerBucketCallback cb, MantleEventPriority priority,
                                   bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerBucketEmpty)(MantlePlayerBucketCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerPortal)(MantlePlayerPortalCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);

    // World & Redstone Events (API-27)
    uint64_t (*onBlockRedstone)(MantleBlockRedstoneCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onBlockGrow)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);
    uint64_t (*onBlockForm)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);
    uint64_t (*onBlockFade)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);
    uint64_t (*onLeavesDecay)(MantleBlockChangeCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onStructureGrow)(MantleStructureGrowCallback cb, MantleEventPriority priority,
                                bool ignoreCancelled, void* userData);
    uint64_t (*onEntityTarget)(MantleEntityTargetCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);

    // Gameplay & ResourcePack Events (API-32)
    uint64_t (*onPlayerFish)(MantlePlayerFishCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerBedEnter)(MantlePlayerBedCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerBedLeave)(MantlePlayerBedCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerResourcePackStatus)(MantleResourcePackStatusCallback cb,
                                           MantleEventPriority priority, void* userData);
    uint64_t (*onEntityTeleport)(MantleEntityTeleportCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onEntityMount)(MantleEntityMountCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onEntityDismount)(MantleEntityMountCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerTrade)(MantlePlayerTradeCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onVillagerReplenishTrade)(MantleVillagerReplenishCallback cb, MantleEventPriority priority,
                                         bool ignoreCancelled, void* userData);

    // & 1B: Core & Native Packet Vtable Events
    uint64_t (*onPlayerKick)(MantlePlayerKickCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onServerTickEnd)(MantleTickCallback cb, void* userData);
    // Semantik eksplisit: dipanggil saat pemain berpindah batas chunk (from != to), berbeda dari streaming load/unload.
    uint64_t (*onPlayerChunkChange)(MantlePlayerChunkChangeCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onInventoryClick)(MantleInventoryClickCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onInventoryDrag)(MantleInventoryClickCallback cb, MantleEventPriority priority,
                                bool ignoreCancelled, void* userData);
    uint64_t (*onInventoryCreative)(MantleInventoryCreativeCallback cb, MantleEventPriority priority,
                                    bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerArmSwing)(MantlePlayerArmSwingCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerClientLoadedWorld)(MantlePlayerClientLoadedCallback cb, MantleEventPriority priority,
                                          void* userData);
    uint64_t (*onPlayerCommandSend)(MantlePlayerCommandSendCallback cb, MantleEventPriority priority,
                                    void* userData);

    // Bridge @minecraft/server Events
    uint64_t (*onWeatherChange)(MantleWeatherChangeCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityRemoveFromWorld)(MantleEntityRemoveCallback cb, MantleEventPriority priority, void* userData);

    // Mutable Death/Respawn & Knockback Events
    uint64_t (*onPlayerDeath)(MantlePlayerDeathCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerRespawn)(MantlePlayerRespawnCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityKnockbackByEntity)(MantleEntityKnockbackCallback cb, MantleEventPriority priority,
                                          bool ignoreCancelled, void* userData);

    // Additional Native Events
    uint64_t (*onLootGenerate)(MantleLootGenerateCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerLogin)(MantlePlayerLoginCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerTeleport)(MantlePlayerTeleportCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onEntityPlace)(MantleEntityPlaceCallback cb, MantleEventPriority priority,
                              bool ignoreCancelled, void* userData);
    uint64_t (*onHangingBreak)(MantleHangingCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);
    uint64_t (*onHangingPlace)(MantleHangingCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerArmorStandManipulate)(MantleArmorStandManipulateCallback cb, MantleEventPriority priority,
                                             bool ignoreCancelled, void* userData);
    uint64_t (*onPistonMove)(MantlePistonMoveCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onEntityShootBow)(MantleEntityShootBowCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onItemSpawn)(MantleItemSpawnCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);
    uint64_t (*onSpawnerSpawn)(MantleSpawnerSpawnCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemFrameChange)(MantleItemFrameChangeCallback cb, MantleEventPriority priority,
                                        bool ignoreCancelled, void* userData);
    uint64_t (*onExplosionPrime)(MantleExplosionPrimeCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerChunkLoad)(MantlePlayerChunkCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerChunkUnload)(MantlePlayerChunkCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityDeathDrops)(MantleDeathDropsCallback cb, MantleEventPriority priority, void* userData);

    // Core C++ Events
    uint64_t (*onPluginStateChange)(MantlePluginStateChangeCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerPostRespawn)(MantlePlayerPostRespawnCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onServerCommand)(MantleServerCommandCallback cb, MantleEventPriority priority,
                                bool ignoreCancelled, void* userData);
    uint64_t (*onServerLoad)(MantleServerLoadCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerLevelChange)(MantlePlayerLevelChangeCallback cb, MantleEventPriority priority, void* userData);

    // Domain-Typed Extended World, Entity, Player & Mechanism Events
    uint64_t (*onServerListPing)(MantleServerListPingCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onFurnaceSmelt)(MantleFurnaceCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onFurnaceBurn)(MantleFurnaceCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityTame)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityBreed)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityTransform)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onItemDespawn)(MantleItemEntityCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onItemMerge)(MantleItemEntityCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityResurrect)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockDispense)(MantleRedstoneMechanismCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockIgnite)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockFertilize)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerTrackEntity)(MantlePlayerEntityActionCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerUntrackEntity)(MantlePlayerEntityActionCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityPortalEnter)(MantlePortalCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPortalCreate)(MantlePortalCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onChunkPopulate)(MantleWorldLifecycleCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onWorldSave)(MantleWorldLifecycleCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityChangeBlock)(MantleEntityBlockInteractionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPrepareItemCraft)(MantleCraftingStationCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPrepareAnvil)(MantleCraftingStationCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onRedstoneCircuitEvaluate)(MantleRedstoneMechanismCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityCombust)(MantleEntityCombatCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityDamageByBlock)(MantleEntityCombatCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVehicleCreate)(MantleVehicleCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVehicleDamage)(MantleVehicleCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVehicleDestroy)(MantleVehicleCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerLeashEntity)(MantlePlayerEntityActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerUnleashEntity)(MantlePlayerEntityActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerInteractEntityAt)(MantlePlayerEntityActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerBucketEntity)(MantlePlayerEntityActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerTakeLecternBook)(MantlePlayerBlockActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerHarvestBlock)(MantlePlayerBlockActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockSpread)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockMultiPlace)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityEffectRemove)(MantleEntityEffectStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityEffectExpire)(MantleEntityEffectStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerSwapHandItems)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerOpenSign)(MantlePlayerBlockActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerVelocity)(MantlePlayerStateCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerPickupExperience)(MantlePlayerStateCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityPickupItem)(MantleItemEntityCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerInventorySlotChange)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityBreakDoor)(MantleEntityBlockInteractionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerFailMove)(MantlePlayerStateCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onThunderChange)(MantleEnvironmentCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onLightningStrike)(MantleEnvironmentCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerEditBook)(MantlePlayerBlockActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemMend)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPotionSplash)(MantleEntityEffectStateCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onLingeringPotionSplash)(MantleEntityEffectStateCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockDamageStart)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockDamageAbort)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerSetSpawn)(MantlePlayerBlockActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerShieldDisable)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);

    // Hybrid & Bridge Events
    uint64_t (*onPlayerExpChange)(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerFoodLevelChange)(MantlePlayerStateCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onInventoryClose)(MantleInventoryCloseCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerButtonInput)(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerJump)(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerStopUsingItem)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityRegainHealth)(MantleEntityCombatCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityHealthChanged)(MantleEntityCombatCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerItemDamage)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemBreak)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerBreakBlockDrops)(MantleBlockBreakDropsCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onButtonPush)(MantleRedstoneMechanismCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onLeverAction)(MantleRedstoneMechanismCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPressurePlatePush)(MantleRedstoneMechanismCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onTripWireTrip)(MantleRedstoneMechanismCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityHitBlock)(MantleEntityBlockInteractionCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityHitEntity)(MantleEntityCombatCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerSpawn)(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onItemStartUse)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onItemCompleteUse)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onItemReleaseUse)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, void* userData);

    // Extended Gameplay, World & Interaction Events
    uint64_t (*onPlayerEmote)(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerInputModeChange)(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onTargetBlockHit)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPressurePlatePop)(MantleRedstoneMechanismCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onBrewEvent)(MantleCraftingStationCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEnchantItem)(MantleCraftingStationCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerRiptide)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerShearEntity)(MantlePlayerEntityActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerElytraBoost)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onSlimeSplit)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onSheepDyeWool)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityEnterLoveMode)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockCook)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onSpongeAbsorb)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onCauldronLevelChange)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onNotePlay)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onRaidFinish)(MantleEnvironmentCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityDropItem)(MantleItemEntityCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityEnterBlock)(MantleEntityBlockInteractionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityAirChange)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onEntityPoseChange)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onTrialSpawnerSpawn)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVaultDisplayItem)(MantleEntityTradeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVillagerAcquireTrade)(MantleEntityTradeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVillagerCareerChange)(MantleEntityTradeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onCreeperPower)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityCombustByEntity)(MantleEntityCombatCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityCombustByBlock)(MantleEntityCombatCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onWorldLoad)(MantleWorldLifecycleCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerMapInitialize)(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onBlockShearEntity)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityJump)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onRaidTrigger)(MantleEnvironmentCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEnderDragonChangePhase)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onAsyncChatDecorate)(MantleChatDecorateCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockPhysics)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onFurnaceStartSmelt)(MantleFurnaceCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBrewingStart)(MantleCraftingStationCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPiglinBarter)(MantleEntityTradeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onSheepRegrowWool)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBatToggleSleep)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerRecipeDiscover)(MantleCraftingStationCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onVehicleMove)(MantleVehicleCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerBedFailEnter)(MantlePlayerBlockActionCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPrepareSmithing)(MantleCraftingStationCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onGrindstoneUse)(MantleCraftingStationCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onStonecutterUse)(MantleCraftingStationCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityInsideBlock)(MantleEntityBlockInteractionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerStatisticIncrement)(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerLecternPageChange)(MantlePlayerBlockActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntitySpellCast)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBellRing)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onComposterFill)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onWorldUnload)(MantleWorldLifecycleCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerPickItem)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onSculkBloom)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onCopperOxidize)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onCopperWax)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onDimensionTickPost)(MantleWorldLifecycleCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerRotate)(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerEggThrow)(MantlePlayerItemActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onExpBottleSplash)(MantleEntityEffectStateCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerLocaleChange)(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onFurnaceExtract)(MantleFurnaceCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onAreaEffectCloudApply)(MantleEntityEffectStateCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockReceiveGameEvent)(MantleBlockStateChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onWardenAngerChange)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityEffectModify)(MantleEntityEffectStateCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPistonPushEntity)(MantleRedstoneMechanismCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerSignBook)(MantlePlayerBlockActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onProjectileDeflect)(MantleEntityCombatCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onEntityLoadCrossbow)(MantleEntityLifecycleActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerShearBlock)(MantlePlayerBlockActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockDispenseArmor)(MantleRedstoneMechanismCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerLoomPatternSelect)(MantleCraftingStationCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    // Hot-Reload Per-Plugin Cleanup
    size_t (*unregisterPluginListeners)(const char* pluginName);
    // Structured events for existing MantleCapability hooks
    uint64_t (*onChunkRadiusChange)(MantleChunkRadiusChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerAuthInput)(MantlePlayerAuthInputCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerAction)(MantlePlayerActionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerSkinChange)(MantlePlayerSkinChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerAbilitiesChange)(MantlePlayerAbilitiesChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockActorData)(MantleBlockActorDataCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    // Runtime introspection: returns true only when a real native synchronous cancel hook is active for the event
    bool (*isEventSyncCancellable)(const char* eventName);
    // Permission, OP, block-granularity movement & container transaction events
    uint64_t (*onPermissionChange)(MantlePermissionChangeCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerOpChange)(MantlePlayerOpChangeCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerMoveBlock)(MantlePlayerMoveCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onContainerTransaction)(MantleContainerTransactionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onFakeEntityInteract)(MantleFakeEntityInteractCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    uint64_t (*onBlockExplode)(MantleBlockExplodeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData);
    size_t (*getSyncCancellableEvents)(MantleStringVisitorCallback cb, void* userData);

    // Async Pre-Login deferral tokens
    uint64_t (*deferPreLogin)(const char* playerName, uint32_t timeoutMs);
    bool (*completePreLogin)(uint64_t token, bool allow, const char* kickReason);

    // Player input permission category change (Script API world.afterEvents.playerInputPermissionCategoryChange)
    uint64_t (*onPlayerInputPermissionChange)(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData);
} MantleEventApi;

#ifdef __cplusplus
}
#endif
