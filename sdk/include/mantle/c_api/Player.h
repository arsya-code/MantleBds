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

    // Broadcast Permission, Combat Invulnerability & Collidable (API-U11, U20, U301, U344)
    size_t (*broadcastPermission)(const char* message, const char* permission);
    bool (*setNoDamageTicks)(const char* playerName, int32_t ticks);
    int32_t (*getNoDamageTicks)(const char* playerName);
    bool (*setPlayerCollidable)(const char* playerName, bool collidable);
    bool (*isPlayerCollidable)(const char* playerName);
    bool (*setPlayerInvulnerable)(const char* playerName, bool invulnerable);
    bool (*isPlayerInvulnerable)(const char* playerName);

    // Item Base64 Serialization & Safe Shop/Quest Inventory Helpers (API-U15, API-U401)
    size_t (*serializeItemToBase64)(const MantleItemStack* item, char* outBuf, size_t bufSize);
    bool (*deserializeItemFromBase64)(const char* base64, MantleSlotItem* outItem);
    bool (*giveOrDropItem)(const char* playerName, const MantleItemStack* item);
    int32_t (*takeItem)(const char* playerName, const char* itemId, int32_t count, const char* optionalCustomTag);

    // Bridge @minecraft/server P0 Player APIs (API-U01..U04, U06, U07, U09, U16, U136)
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

    // Atomic Inventory/Armor, CloseContainer, MultiBlockChange & Pickup Toggle (API-U19, U261, U301, U376, U377)
    size_t (*getInventoryContents)(const char* playerName, MantleSlotItem* out36, size_t maxCount);
    bool (*setInventoryContents)(const char* playerName, const MantleItemStack* items, size_t count);
    size_t (*getArmorContents)(const char* playerName, MantleSlotItem* out4);
    bool (*setArmorContents)(const char* playerName, const MantleItemStack* armor4);
    bool (*closeContainer)(const char* playerName);
    bool (*sendMultiBlockChange)(const char* viewerPlayer, const MantleBlockPlacement* placements, size_t count);
    bool (*setPlayerCanPickupItems)(const char* playerName, bool canPickup);
    bool (*isPlayerCanPickupItems)(const char* playerName);

    // Broadcast Helpers & Ban/Whitelist/Operator Inspection (API-U12, API-U14)
    bool (*broadcastActionBar)(const char* message);
    bool (*broadcastTitle)(const char* title, const char* subtitle,
                           int fadeInTicks, int stayTicks, int fadeOutTicks);
    bool (*broadcastSound)(const char* soundId, float volume, float pitch);
    size_t (*getBanList)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getWhitelist)(MantleStringVisitorCallback cb, void* userData);
    size_t (*getOperators)(MantleStringVisitorCallback cb, void* userData);

    // DisplayName, PlayerTime, TitleTimings, KickAsync, Cooldowns, LastIp, Facing & CountItem
    // (API-U17, API-U195, API-U283, API-U362, API-U402)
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
    // (API-U123, API-U264, API-U424, API-U451)
    uint64_t (*getPlayerLastActivityTick)(const char* playerName);
    bool (*getPlayerCombatStats)(const char* nameOrXuid, int32_t* outKills, int32_t* outDeaths, int32_t* outMobKills);
    bool (*hasInventorySpaceFor)(const char* playerName, const MantleItemStack* item);
    uint64_t (*getSessionDurationSec)(const char* playerName);
    int64_t (*getLastSeenEpoch)(const char* nameOrXuid);
    bool (*getMainHandItem)(const char* playerName, MantleSlotItem* outItem);
    bool (*getOffhandItem)(const char* playerName, MantleSlotItem* outItem);

    // Offline Player Info & Playtime (API-U13)
    bool (*getOfflinePlayerInfo)(const char* nameOrXuid, int64_t* outFirstPlayedEpoch,
                                 int64_t* outLastPlayedEpoch, uint64_t* outTotalPlaytimeTicks);
    uint64_t (*getPlaytimeTicks)(const char* nameOrXuid);

    // Player Network, Movement, Visibility, Abilities & Spoof Helpers
    // (API-U18, U21, U22, U24, U25, U168, U181, U182, U236, U237, U239, U262, U281, U379)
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

    // Remaining 13 MantlePlayerApi Native Controls (100% MantlePlayerApi P1 Done!)
    // (API-U166, U189, U191, U192, U193, U214, U238, U304, U321, U323, U361, U425, U439)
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

    // P1 Final Batch (Hybrid U26 + Bridge U05, U08, U10, U112, U135, U194)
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
} MantlePlayerApi;

#ifdef __cplusplus
}
#endif
