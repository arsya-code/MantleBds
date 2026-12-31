#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// @stability stable @backend hybrid (native + bridge)
typedef struct MantlePlayerApi {
    uint32_t structSize;

    // Inspection
    bool (*getState)(const char* nameOrXuid, MantlePlayerState* outState);
    bool (*getNetworkInfo)(const char* nameOrXuid, MantlePlayerNetworkInfo* outInfo);
    bool (*getMovementFlags)(const char* nameOrXuid, MantlePlayerMovementFlags* outFlags);
    size_t (*getOnlinePlayers)(MantlePlayerState* outArray, size_t maxCount);

    // Messaging
    bool (*sendMessage)(const char* playerName, const char* message);
    bool (*sendActionBar)(const char* playerName, const char* message);
    bool (*sendTitle)(const char* playerName, const char* title, const char* subtitle,
                      int fadeInTicks, int stayTicks, int fadeOutTicks);
    bool (*sendToast)(const char* playerName, const char* title, const char* body);

    // Actions & State Control
    bool (*teleport)(const char* playerName, const char* dimension,
                     double x, double y, double z, float yaw, float pitch);
    bool (*kick)(const char* playerName, const char* reason);
    bool (*transfer)(const char* playerName, const char* host, uint16_t port);
    bool (*setGamemode)(const char* playerName, MantleGamemode gamemode);
    bool (*setHealth)(const char* playerName, float health);
    bool (*setFlight)(const char* playerName, bool allowFlight, bool isFlying);
    bool (*setNameTag)(const char* playerName, const char* nameTag);
    bool (*addEffect)(const char* playerName, const char* effectId, int32_t durationSec,
                      int32_t amplifier, bool showParticles);
    bool (*clearEffects)(const char* playerName);
    bool (*addXp)(const char* playerName, int32_t amount, bool isLevels);
    bool (*applyKnockback)(const char* playerName, float dirX, float dirZ,
                           float horizontalStrength, float verticalStrength);
    bool (*playSound)(const char* playerName, const char* soundId, float volume, float pitch);

    // Inventory & Unified ItemStack
    bool (*queryInventory)(const char* playerName, MantleInventoryQueryCallback cb, void* userData,
                           MantleDestroyUserDataFn destroyUserData);
    bool (*giveItem)(const char* playerName, const MantleItemStack* item);
    bool (*clearItem)(const char* playerName, const char* itemId, int32_t maxCount);

    // Per-Slot Inventory & Sync (API-03, API-18)
    bool (*getSlotItem)(const char* playerName, MantleInventorySlotType container,
                        int32_t slot, MantleSlotItem* outItem);
    bool (*setSlotItem)(const char* playerName, MantleInventorySlotType container,
                        int32_t slot, const MantleItemStack* item);
    bool (*clearInventory)(const char* playerName, bool includeArmor, bool includeOffhand);
    bool (*syncInventory)(const char* playerName);
    size_t (*queryInventorySync)(const char* playerName, MantleSlotItem* outArray, size_t maxCount);

    // Advanced Player Control (API-11)
    bool (*setImmobile)(const char* playerName, bool immobile);
    bool (*setScale)(const char* playerName, float scale);
    bool (*setInvisible)(const char* playerName, bool invisible);
    bool (*hidePlayerFrom)(const char* targetPlayer, const char* viewerPlayer, bool hidden);
    bool (*setMaxHealth)(const char* playerName, float maxHealth);
    bool (*setRespawnPos)(const char* playerName, const char* dimension,
                          double x, double y, double z);
    bool (*broadcastMessage)(const char* message);

    // Offline Player Lookup (API-12)
    bool (*getXuidByName)(const char* playerName, char* outXuid, size_t bufSize);
    bool (*getNameByXuid)(const char* xuid, char* outName, size_t bufSize);

    // Server Primitives: BanList, Whitelist, Cooldown, Per-Player Env & Input Lock (API-33)
    bool (*banPlayer)(const char* nameOrXuid, const char* reason,
                      int64_t expiresAtEpochSec, const char* source);
    bool (*banIp)(const char* ipAddress, const char* reason,
                  int64_t expiresAtEpochSec, const char* source);
    bool (*unbanPlayer)(const char* nameOrXuidOrIp);
    bool (*isBanned)(const char* nameOrXuidOrIp, char* outReason, size_t bufSize);
    bool (*setWhitelistEnabled)(bool enabled);
    bool (*isWhitelistEnabled)(void);
    bool (*setWhitelisted)(const char* playerName, const char* xuid, bool whitelisted);
    bool (*isWhitelisted)(const char* nameOrXuid);
    bool (*setItemCooldown)(const char* playerName, const char* category, int32_t ticks);
    int32_t (*getItemCooldown)(const char* playerName, const char* category);
    bool (*setPlayerTime)(const char* playerName, int32_t timeTicks, bool relative);
    bool (*resetPlayerTime)(const char* playerName);
    bool (*setPlayerWeather)(const char* playerName, const char* weather);
    bool (*resetPlayerWeather)(const char* playerName);
    bool (*setInputPermissions)(const char* playerName, uint32_t permissionMask, bool enabled);

    // Broadcast Permission, Combat Invulnerability & Collidable
    size_t (*broadcastPermission)(const char* message, const char* permission);
    bool (*setNoDamageTicks)(const char* playerName, int32_t ticks);
    int32_t (*getNoDamageTicks)(const char* playerName);
    bool (*setPlayerCollidable)(const char* playerName, bool collidable);
    bool (*isPlayerCollidable)(const char* playerName);
    bool (*setPlayerInvulnerable)(const char* playerName, bool invulnerable);
    bool (*isPlayerInvulnerable)(const char* playerName);

    // Item Base64 Serialization & Safe Shop/Quest Inventory Helpers
    size_t (*serializeItemToBase64)(const MantleItemStack* item, char* outBuf, size_t bufSize);
    bool (*deserializeItemFromBase64)(const char* base64, MantleSlotItem* outItem);
    bool (*giveOrDropItem)(const char* playerName, const MantleItemStack* item);
    int32_t (*takeItem)(const char* playerName, const char* itemId, int32_t count, const char* optionalCustomTag);

    // Bridge @minecraft/server Player APIs
    bool (*getHunger)(const char* playerName, int32_t* outFood, float* outSaturation);
    bool (*getXp)(const char* playerName, int32_t* outLevel, float* outProgress, int32_t* outTotalXp);
    bool (*setXp)(const char* playerName, int32_t level, float progress);
    bool (*removeEffect)(const char* playerName, const char* effectId);
    bool (*hasEffect)(const char* playerName, const char* effectId);
    int32_t (*getSelectedSlot)(const char* playerName);
    bool (*setSelectedSlot)(const char* playerName, int32_t slot);
    MantleInputMode (*getClientInputMode)(const char* playerName);
    int32_t (*getClientMemoryTier)(const char* playerName);
    bool (*getTargetBlockExact)(const char* playerName, double maxDistance, bool includeFluids,
                                MantleBlockRaycastHit* outHit);
    bool (*getTargetEntity)(const char* playerName, double maxDistance, MantleEntityRaycastHit* outHit);
    bool (*addItem)(const char* playerName, const MantleItemStack* item, int32_t* outOverflow);
    int32_t (*getEmptySlotCount)(const char* playerName);
    bool (*containsItem)(const char* playerName, const char* itemId, int32_t minCount);
    bool (*giveItemWithFlags)(const char* playerName, const MantleItemStack* item,
                              const MantleItemAdventureFlags* flags);
    bool (*getEquippedItem)(const char* playerName, MantleEquipmentSlot slot, MantleSlotItem* outItem);
    bool (*setEquippedItem)(const char* playerName, MantleEquipmentSlot slot, const MantleItemStack* item);

    // Atomic Inventory/Armor, CloseContainer, MultiBlockChange & Pickup Toggle
    size_t (*getInventoryContents)(const char* playerName, MantleSlotItem* out36, size_t maxCount);
    bool (*setInventoryContents)(const char* playerName, const MantleItemStack* items, size_t count);
    size_t (*getArmorContents)(const char* playerName, MantleSlotItem* out4);
    bool (*setArmorContents)(const char* playerName, const MantleItemStack* armor4);
    bool (*closeContainer)(const char* playerName);
    bool (*sendMultiBlockChange)(const char* viewerPlayer, const MantleBlockPlacement* placements, size_t count);
    bool (*setPlayerCanPickupItems)(const char* playerName, bool canPickup);
    bool (*isPlayerCanPickupItems)(const char* playerName);

    // Broadcast Helpers & Ban/Whitelist/Operator Inspection
    bool (*broadcastActionBar)(const char* message);
    bool (*broadcastTitle)(const char* title, const char* subtitle,
                           int fadeInTicks, int stayTicks, int fadeOutTicks);
    bool (*broadcastSound)(const char* soundId, float volume, float pitch);
    size_t (*getBanList)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getWhitelist)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getOperators)(MantleStringVisitorCallback cb, void* userData);

    // DisplayName, PlayerTime, TitleTimings, KickAsync, Cooldowns, LastIp, Facing & CountItem
    bool (*setDisplayName)(const char* playerName, const char* displayName);
    size_t (*getDisplayName)(const char* playerName, char* outBuf, size_t bufSize);
    bool (*getPlayerTime)(const char* playerName, int32_t* outTimeTicks, bool* outRelative);
    bool (*resetTitle)(const char* playerName);
    bool (*kickAsync)(const char* playerName, const char* reason);
    bool (*sendTitleTimings)(const char* playerName, int fadeInTicks, int stayTicks, int fadeOutTicks);
    size_t (*resetAllItemCooldowns)(const char* playerName);
    bool (*getLastKnownIp)(const char* nameOrXuid, char* outBuf, size_t bufSize);
    int32_t (*countItem)(const char* playerName, const char* itemId, const char* customTagJson);
    size_t (*getPlayerFacing)(const char* playerName, char* outBuf, size_t bufSize);

    // Activity, Combat Stats, Inventory Space, Session, LastSeen & Hand Shortcuts
    uint64_t (*getPlayerLastActivityTick)(const char* playerName);
    bool (*getPlayerCombatStats)(const char* nameOrXuid, int32_t* outKills, int32_t* outDeaths, int32_t* outMobKills);
    bool (*hasInventorySpaceFor)(const char* playerName, const MantleItemStack* item);
    uint64_t (*getSessionDurationSec)(const char* playerName);
    int64_t (*getLastSeenEpoch)(const char* nameOrXuid);
    bool (*getMainHandItem)(const char* playerName, MantleSlotItem* outItem);
    bool (*getOffhandItem)(const char* playerName, MantleSlotItem* outItem);

    // Offline Player Info & Playtime
    bool (*getOfflinePlayerInfo)(const char* nameOrXuid, int64_t* outFirstPlayedEpoch,
                                 int64_t* outLastPlayedEpoch, uint64_t* outTotalPlaytimeTicks);
    uint64_t (*getPlaytimeTicks)(const char* nameOrXuid);

    // Player Network, Movement, Visibility, Abilities & Spoof Helpers
    size_t (*getLocale)(const char* playerName, char* outBuf, size_t bufSize);
    bool (*setViewDistance)(const char* playerName, int32_t chunkRadius);
    bool (*setWalkSpeed)(const char* playerName, float speed);
    bool (*setFlySpeed)(const char* playerName, float speed);
    bool (*hideEntityFrom)(int64_t entityUniqueId, const char* viewerPlayer, bool hidden);
    bool (*resendChunksInRadius)(const char* playerName, int32_t chunkRadius);
    bool (*getNetworkTelemetry)(const char* playerName, float* outPacketLoss, float* outJitterMs, int32_t* outAvgPingMs);
    bool (*setAbilityFlags)(const char* playerName, uint32_t abilityMask, bool value);
    bool (*getAbilityFlags)(const char* playerName, uint32_t* outAbilityMask);
    bool (*setPlayerListed)(const char* targetPlayer, const char* viewerPlayer, bool listed);
    bool (*getAllowFlight)(const char* playerName);
    float (*getWalkSpeed)(const char* playerName);
    float (*getFlySpeed)(const char* playerName);
    size_t (*getClientVersion)(const char* playerName, char* outBuf, size_t bufSize);
    int32_t (*getExpToLevel)(const char* playerName);
    bool (*playSoundAtToPlayer)(const char* playerName, const char* soundId,
                                double x, double y, double z, float volume, float pitch);
    bool (*sendFakeExperience)(const char* playerName, int32_t fakeLevel, float fakeProgress);
    bool (*sendFakeHealth)(const char* playerName, float fakeHealth, float fakeMaxHealth);
    int32_t (*getCommandPermissionLevel)(const char* playerName);
    bool (*setCommandPermissionLevel)(const char* playerName, int32_t level);

    // Additional Native Player Controls
    size_t (*getSkinData)(const char* playerName, char* outBuf, size_t bufSize);
    bool (*setSkinData)(const char* playerName, const char* skinJson);
    bool (*resetSkin)(const char* playerName);
    bool (*sendEquipmentChange)(const char* viewerPlayer, int64_t entityUniqueId,
                                MantleEquipmentSlot slot, const MantleItemStack* fakeItem);
    bool (*sendSignChange)(const char* viewerPlayer, int32_t x, int32_t y, int32_t z,
                           bool backSide, const char* text);
    bool (*attackEntity)(const char* playerName, int64_t targetUniqueId);
    bool (*breakBlockAsPlayer)(const char* playerName, const char* dimension, int32_t x, int32_t y, int32_t z);
    float (*getExhaustion)(const char* playerName);
    bool (*setExhaustion)(const char* playerName, float exhaustion);
    bool (*setFoodLevel)(const char* playerName, int32_t foodLevel);
    bool (*setSaturation)(const char* playerName, float saturation);
    bool (*dropPlayerItem)(const char* playerName, bool dropAll);
    bool (*openEnderChest)(const char* playerName);
    int32_t (*getOpenContainerType)(const char* playerName);
    bool (*getCursorItem)(const char* playerName, MantleSlotItem* outItem);
    bool (*setCursorItem)(const char* playerName, const MantleItemStack* item);
    bool (*getExtendedMovementFlags)(const char* playerName, bool* outInLava, bool* outInRain,
                                     bool* outInPowderSnow, bool* outIsClimbing);
    bool (*getLastDeathLocation)(const char* nameOrXuid, char* outDim, size_t dimSize,
                                 double* outX, double* outY, double* outZ);
    bool (*setLastDeathLocation)(const char* nameOrXuid, const char* dimension, double x, double y, double z);
    bool (*getCurrentInputVector)(const char* playerName, float* outMoveX, float* outMoveZ,
                                  bool* outJump, bool* outSneak);
    bool (*isInVehicle)(const char* playerName);
    int64_t (*getVehicleId)(const char* playerName);
    bool (*ejectFromVehicle)(const char* playerName);
    bool (*sendPlayerParticle)(const char* playerName, const char* particleId,
                               double x, double y, double z, const char* molangVarsJson);
    bool (*setRespawnPosition)(const char* playerName, const char* dimension,
                               double x, double y, double z, bool forced, bool isRespawnAnchor);

    // Hybrid & Bridge Player APIs
    float (*getAbsorption)(const char* playerName);
    bool (*setAbsorption)(const char* playerName, float absorption);
    int32_t (*getRemainingAir)(const char* playerName);
    bool (*setRemainingAir)(const char* playerName, int32_t airTicks);
    float (*getFallDistance)(const char* playerName);
    bool (*setFallDistance)(const char* playerName, float fallDistance);
    bool (*getRespawnPos)(const char* playerName, char* outDim, size_t dimSize, double* outX, double* outY, double* outZ);
    bool (*stopSound)(const char* playerName, const char* soundId);
    bool (*stopAllSounds)(const char* playerName);
    bool (*swapInventorySlots)(const char* playerName, int32_t slotA, int32_t slotB);
    bool (*isOnFire)(const char* playerName);
    bool (*isEmoting)(const char* playerName);
    bool (*resetLevel)(const char* playerName);
    int32_t (*getTotalXp)(const char* playerName);
    bool (*healPlayer)(const char* playerName, float amount);
    bool (*resetPlayerHealth)(const char* playerName);
    bool (*isBlocking)(const char* playerName);
    bool (*isUsingItem)(const char* playerName);
    bool (*getItemInUse)(const char* playerName, MantleSlotItem* outItem);

    // Extended Player Controls, Animations, Immunity & Telemetry
    bool (*setCompassTarget)(const char* playerName, int32_t x, int32_t y, int32_t z);
    bool (*setSleepingIgnored)(const char* playerName, bool ignored);
    bool (*playMusic)(const char* playerName, const char* trackId, float volume, float fadeSec, bool loop);
    bool (*queueMusic)(const char* playerName, const char* trackId, float volume, float fadeSec, bool loop);
    bool (*stopMusic)(const char* playerName);
    bool (*sleep)(const char* playerName, int32_t x, int32_t y, int32_t z, bool force);
    bool (*wakeup)(const char* playerName, bool setSpawn);
    bool (*sendBlockDamage)(const char* viewerName, int32_t x, int32_t y, int32_t z, float progress);
    bool (*setSprinting)(const char* playerName, bool sprinting);
    bool (*setSneaking)(const char* playerName, bool sneaking);
    bool (*sendHurtAnimation)(const char* playerName, float yaw);
    bool (*playPickupAnimation)(const char* viewerName, int64_t itemEntityId, int64_t collectorId);
    bool (*setFreezeTicks)(const char* playerName, int32_t ticks);
    int32_t (*getFreezeTicks)(const char* playerName);
    bool (*setPortalCooldown)(const char* playerName, int32_t ticks);
    int32_t (*getPortalCooldown)(const char* playerName);
    bool (*swingMainHand)(const char* playerName);
    bool (*isPlayerSleeping)(const char* playerName);
    bool (*getBedLocation)(const char* playerName, char* outDim, size_t dimSize, int32_t* outX, int32_t* outY, int32_t* outZ);
    bool (*setPlayerVisualFire)(const char* playerName, bool visualFire);
    float (*getPlayerEyeHeight)(const char* playerName);
    bool (*showElderGuardian)(const char* playerName, bool silent);
    bool (*showWinScreen)(const char* playerName);
    bool (*playTotemEffect)(const char* playerName);
    bool (*setPlayerFireImmune)(const char* playerName, bool immune);
    bool (*setCameraTargetEntity)(const char* playerName, int64_t targetEntityId);
    bool (*clearCameraTarget)(const char* playerName);
    int32_t (*getPlayerClientPort)(const char* playerName);
    float (*getEffectiveAttackDamage)(const char* playerName);
    int32_t (*getTimeSinceRest)(const char* playerName);
    bool (*resetTimeSinceRest)(const char* playerName);
    bool (*setPlayerMaxAir)(const char* playerName, int32_t maxAirTicks);
    size_t (*getPlayerPingHistory)(const char* playerName, int32_t* outSamples, size_t maxCount);
    double (*getPingJitterMs)(const char* playerName);
    bool (*giveEffectsBatch)(const char* playerName, const char* const* effectIds, const int32_t* durationsSec,
                             const int32_t* amplifiers, size_t count);
    bool (*setPlayerFreezeImmune)(const char* playerName, bool immune);
    bool (*setPlayerRegenMultiplier)(const char* playerName, float multiplier);
    // Per-Player Environment (Native Packet Delivery) & Full-Metadata Slot Restore
    bool (*getPlayerWeather)(const char* playerName, char* outWeather, size_t bufSize);
    bool (*isPerPlayerEnvironmentAvailable)(void);
    bool (*setSlotItemJson)(const char* playerName, MantleInventorySlotType container, int32_t slot,
                            const char* itemMetaJson);
    // Two-pass full metadata getters
    size_t (*getSlotItemMetadataJson)(const char* playerName, MantleInventorySlotType container, int32_t slot,
                                      char* outBuf, size_t bufSize);
    size_t (*getSlotItemCustomTagJson)(const char* playerName, MantleInventorySlotType container, int32_t slot,
                                       char* outBuf, size_t bufSize);
    size_t (*getSlotItemNbtBase64)(const char* playerName, MantleInventorySlotType container, int32_t slot,
                                   char* outBuf, size_t bufSize);
    // Symmetric player permission, immunity, air & camera target getters
    bool (*getInputPermissions)(const char* playerName, uint32_t* outEnabledMask);
    bool (*isPlayerFireImmune)(const char* playerName);
    bool (*isPlayerFreezeImmune)(const char* playerName);
    float (*getPlayerRegenMultiplier)(const char* playerName);
    int32_t (*getPlayerMaxAir)(const char* playerName);
    int64_t (*getCameraTargetEntity)(const char* playerName);

    // Async chunk-preloaded teleport, visibility symmetry & offline/ban inspection
    bool (*teleportAsync)(const char* playerName, const char* dimension,
                          double x, double y, double z, float yaw, float pitch,
                          MantleTeleportAsyncCallback cb, void* userData,
                          MantleDestroyUserDataFn destroyUserData);
    bool (*canSeePlayer)(const char* viewerPlayer, const char* targetPlayer);
    bool (*canSeeEntity)(const char* viewerPlayer, int64_t entityUniqueId);
    bool (*isPlayerListed)(const char* targetPlayer, const char* viewerPlayer);
    bool (*getOfflinePlayerLocation)(const char* nameOrXuid, char* outDim, size_t dimSize,
                                     double* outX, double* outY, double* outZ);
    bool (*getBanInfo)(const char* nameOrXuidOrIp, MantleBanInfo* outInfo);
    size_t (*getKnownPlayers)(MantleStringVisitorCallback cb, void* userData);

    // Per-viewer nametags, pre-login inventory mask & EnderChest slot APIs
    bool (*setNameTagFor)(const char* targetPlayer, const char* viewerPlayer, const char* nameTag);
    bool (*clearNameTagFor)(const char* targetPlayer, const char* viewerPlayer);
    size_t (*getNameTagFor)(const char* targetPlayer, const char* viewerPlayer, char* outBuf, size_t bufSize);
    bool (*setInventoryHidden)(const char* playerName, bool hidden);
    bool (*isInventoryHidden)(const char* playerName);
    bool (*getEnderChestSlot)(const char* playerName, int32_t slot, MantleSlotItem* outItem);
    bool (*setEnderChestSlot)(const char* playerName, int32_t slot, const MantleItemStack* item);
    size_t (*getEnderChestContents)(const char* playerName, MantleSlotItem* out27, size_t maxCount);
    bool (*setEnderChestContents)(const char* playerName, const MantleItemStack* items, size_t count);
    bool (*clearEnderChest)(const char* playerName);

    // Safe offline inventory & EnderChest snapshot/pending-sync queue
    size_t (*getOfflinePlayerInventory)(const char* nameOrXuid, MantleSlotItem* out36, size_t maxCount);
    bool (*setOfflinePlayerInventory)(const char* nameOrXuid, const MantleItemStack* items, size_t count);
    size_t (*getOfflinePlayerEnderChest)(const char* nameOrXuid, MantleSlotItem* out27, size_t maxCount);
    bool (*setOfflinePlayerEnderChest)(const char* nameOrXuid, const MantleItemStack* items, size_t count);
    bool (*hasPendingOfflineInventory)(const char* nameOrXuid);

    // UUID identity lookup, IP bans, offline state, item metadata/books/shulkers & filtered broadcast
    size_t (*getUuidByName)(const char* playerName, char* outBuf, size_t bufSize);
    size_t (*getNameByUuid)(const char* uuid, char* outBuf, size_t bufSize);
    size_t (*getXuidByUuid)(const char* uuid, char* outBuf, size_t bufSize);
    size_t (*getIpBanList)(MantleStringVisitorCallback cb, void* userData);
    bool (*unbanIp)(const char* ipAddress);
    bool (*getOfflinePlayerState)(const char* nameOrXuid, MantleOfflinePlayerState* outState);
    size_t (*getSlotItemLore)(const char* playerName, MantleInventorySlotType container,
                              int32_t slot, char* outBuf, size_t bufSize);
    bool (*setSlotItemLore)(const char* playerName, MantleInventorySlotType container,
                            int32_t slot, const char* const* loreLines, size_t lineCount);
    size_t (*getSlotItemEnchants)(const char* playerName, MantleInventorySlotType container,
                                  int32_t slot, char* outBuf, size_t bufSize);
    bool (*setSlotItemEnchants)(const char* playerName, MantleInventorySlotType container,
                                int32_t slot, const MantleItemEnchantment* enchants, size_t enchantCount);
    bool (*setSlotItemDurability)(const char* playerName, MantleInventorySlotType container,
                                  int32_t slot, int32_t damage);
    int32_t (*getItemMaxDurability)(const char* itemId);
    size_t (*getBookContents)(const char* playerName, int32_t slot,
                              char* outTitle, size_t titleSize,
                              char* outAuthor, size_t authorSize,
                              char* outPagesJson, size_t pagesSize);
    bool (*setBookContents)(const char* playerName, int32_t slot,
                            const char* title, const char* author, const char* pagesJson);
    size_t (*getShulkerBoxItems)(const char* playerName, int32_t slot,
                                 MantleSlotItem* out27, size_t maxCount);
    bool (*setShulkerBoxItems)(const char* playerName, int32_t slot,
                               const MantleItemStack* items, size_t count);
    bool (*broadcastMessageExcept)(const char* message,
                                   const char* const* excludedPlayers, size_t excludedCount);

    // Visibility list symmetry, filtered toast & offline armor/offhand
    size_t (*getHiddenPlayersFor)(const char* viewerPlayer, MantleStringVisitorCallback cb, void* userData);
    size_t (*getViewersHidingPlayer)(const char* targetPlayer, MantleStringVisitorCallback cb, void* userData);
    bool (*broadcastToastExcept)(const char* title, const char* body,
                                 const char* const* excludedPlayers, size_t excludedCount);
    size_t (*getOfflinePlayerArmor)(const char* nameOrXuid, MantleSlotItem* out4, size_t maxCount);
    bool (*setOfflinePlayerArmor)(const char* nameOrXuid, const MantleItemStack* items, size_t count);
    bool (*getOfflinePlayerOffhand)(const char* nameOrXuid, MantleSlotItem* outItem);
    bool (*setOfflinePlayerOffhand)(const char* nameOrXuid, const MantleItemStack* item);

    // Effect enumeration, online queries, state symmetry, tags, motion, combat, spatial & bulk ops
    size_t (*getEffects)(const char* playerName, MantleEffectInfo* outArray, size_t maxCount);
    bool (*isOnline)(const char* nameOrXuid);
    size_t (*getOnlinePlayerCount)(void);
    int32_t (*getViewDistance)(const char* playerName);
    float (*getScale)(const char* playerName);
    bool (*isImmobile)(const char* playerName);
    bool (*isInvisible)(const char* playerName);
    bool (*getCompassTarget)(const char* playerName, int32_t* outX, int32_t* outY, int32_t* outZ);
    bool (*isSleepingIgnored)(const char* playerName);
    bool (*isPlayerVisualFire)(const char* playerName);
    bool (*addTag)(const char* playerName, const char* tag);
    bool (*removeTag)(const char* playerName, const char* tag);
    bool (*hasTag)(const char* playerName, const char* tag);
    size_t (*getTags)(const char* playerName, MantleStringVisitorCallback cb, void* userData);
    bool (*setVelocity)(const char* playerName, float vx, float vy, float vz);
    bool (*setRotation)(const char* playerName, float yaw, float pitch);
    bool (*damage)(const char* playerName, float amount, const char* cause, const char* attackerName);
    bool (*kill)(const char* playerName);
    bool (*setOnFire)(const char* playerName, int32_t seconds, bool useEffects);
    bool (*extinguishFire)(const char* playerName);
    size_t (*getPlayersInRadius)(const char* dimension, double x, double y, double z,
                                 double radius, MantlePlayerState* outArray, size_t maxCount);
    bool (*getNearestPlayer)(const char* dimension, double x, double y, double z,
                             double maxRadius, MantlePlayerState* outState);
    bool (*broadcastActionBarExcept)(const char* message,
                                     const char* const* excludedPlayers, size_t excludedCount);
    bool (*broadcastTitleExcept)(const char* title, const char* subtitle,
                                 int fadeInTicks, int stayTicks, int fadeOutTicks,
                                 const char* const* excludedPlayers, size_t excludedCount);
    bool (*broadcastSoundExcept)(const char* soundId, float volume, float pitch,
                                 const char* const* excludedPlayers, size_t excludedCount);
    size_t (*kickAll)(const char* reason);
    size_t (*transferAll)(const char* host, uint16_t port);
} MantlePlayerApi;

#ifdef __cplusplus
}
#endif
