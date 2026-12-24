# Domain: Players (`MantlePlayerApi`)

Mengelola seluruh interaksi dengan player online/offline: posisi, teleport, inventory & armor, health/hunger/XP, efek potion, kemampuan (capabilities), HUD, BossBar/Title/Toast/Sound/Particle, jaringan/ping/kick/transfer, serta pembuatan item via `ItemStackBuilder`.

---

## MantlePlayerApi (`ctx->players`)

Interface utama manajemen player (`222` fungsi C ABI). Seluruh fungsi mutasi wajib dipanggil di Main Server Thread.

**Total Fungsi C ABI:** `222` (didefinisikan di `sdk/include/mantle/MantleAPI.h` baris 2237)

### Contoh Penggunaan
```cpp
// Kirim pesan, beri efek, dan berikan item kustom via C++17 SDK
server.players().sendMessage("Steve", "§aKamu menerima starter kit!");
server.players().giveItem(
    "Steve",
    mantle::sdk::ItemStackBuilder("minecraft:diamond_sword", 1)
        .name("§bPedang Mantle")
        .addLore("§7Item resmi MantleAPI v1")
        .addEnchant("sharpness", 5)
        .keepOnDeath(true)
);
```

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `getState` | `bool` | `const char* nameOrXuid, MantlePlayerState* outState` | Inspection |
| `getNetworkInfo` | `bool` | `const char* nameOrXuid, MantlePlayerNetworkInfo* outInfo` | - |
| `getMovementFlags` | `bool` | `const char* nameOrXuid, MantlePlayerMovementFlags* outFlags` | - |
| `getOnlinePlayers` | `size_t` | `MantlePlayerState* outArray, size_t maxCount` | - |
| `sendMessage` | `bool` | `const char* playerName, const char* message` | Messaging |
| `sendActionBar` | `bool` | `const char* playerName, const char* message` | - |
| `sendTitle` | `bool` | `const char* playerName, const char* title, const char* subtitle, int fadeInTicks, int stayTicks, int fadeOutTicks` | - |
| `sendToast` | `bool` | `const char* playerName, const char* title, const char* body` | - |
| `teleport` | `bool` | `const char* playerName, const char* dimension, double x, double y, double z, float yaw, float pitch` | Actions & State Control |
| `kick` | `bool` | `const char* playerName, const char* reason` | - |
| `transfer` | `bool` | `const char* playerName, const char* host, uint16_t port` | - |
| `setGamemode` | `bool` | `const char* playerName, MantleGamemode gamemode` | - |
| `setHealth` | `bool` | `const char* playerName, float health` | - |
| `setHunger` | `bool` | `const char* playerName, int32_t food, float saturation` | - |
| `setFlight` | `bool` | `const char* playerName, bool allowFlight, bool isFlying` | - |
| `setNameTag` | `bool` | `const char* playerName, const char* nameTag` | - |
| `addEffect` | `bool` | `const char* playerName, const char* effectId, int32_t durationSec, int32_t amplifier, bool showParticles` | - |
| `clearEffects` | `bool` | `const char* playerName` | - |
| `addXp` | `bool` | `const char* playerName, int32_t amount, bool isLevels` | - |
| `applyKnockback` | `bool` | `const char* playerName, float dirX, float dirZ, float horizontalStrength, float verticalStrength` | - |
| `playSound` | `bool` | `const char* playerName, const char* soundId, float volume, float pitch` | - |
| `queryInventory` | `bool` | `const char* playerName, MantleInventoryQueryCallback cb, void* userData` | Inventory & Unified ItemStack |
| `giveItem` | `bool` | `const char* playerName, const MantleItemStack* item` | - |
| `clearItem` | `bool` | `const char* playerName, const char* itemId, int32_t maxCount` | - |
| `getHeldItem` | `bool` | `const char* playerName, MantleSlotItem* outItem` | Per-Slot Inventory & Sync (API-03, API-18) |
| `getSlotItem` | `bool` | `const char* playerName, MantleInventorySlotType container, int32_t slot, MantleSlotItem* outItem` | - |
| `setSlotItem` | `bool` | `const char* playerName, MantleInventorySlotType container, int32_t slot, const MantleItemStack* item` | - |
| `clearInventory` | `bool` | `const char* playerName, bool includeArmor, bool includeOffhand` | - |
| `syncInventory` | `bool` | `const char* playerName` | - |
| `queryInventorySync` | `size_t` | `const char* playerName, MantleSlotItem* outArray, size_t maxCount` | - |
| `setImmobile` | `bool` | `const char* playerName, bool immobile` | Advanced Player Control (API-11) |
| `setScale` | `bool` | `const char* playerName, float scale` | - |
| `setInvisible` | `bool` | `const char* playerName, bool invisible` | - |
| `hidePlayerFrom` | `bool` | `const char* targetPlayer, const char* viewerPlayer, bool hidden` | - |
| `setMaxHealth` | `bool` | `const char* playerName, float maxHealth` | - |
| `setRespawnPos` | `bool` | `const char* playerName, const char* dimension, double x, double y, double z` | - |
| `broadcastMessage` | `bool` | `const char* message` | - |
| `getXuidByName` | `bool` | `const char* playerName, char* outXuid, size_t bufSize` | Offline Player Lookup (API-12) |
| `getNameByXuid` | `bool` | `const char* xuid, char* outName, size_t bufSize` | - |
| `banPlayer` | `bool` | `const char* nameOrXuid, const char* reason, int64_t expiresAtEpochSec, const char* source` | Server Primitives: BanList, Whitelist, Cooldown, Per-Player Env & Input Lock (API-33) |
| `banIp` | `bool` | `const char* ipAddress, const char* reason, int64_t expiresAtEpochSec, const char* source` | - |
| `unbanPlayer` | `bool` | `const char* nameOrXuidOrIp` | - |
| `isBanned` | `bool` | `const char* nameOrXuidOrIp, char* outReason, size_t bufSize` | - |
| `setWhitelistEnabled` | `bool` | `bool enabled` | - |
| `isWhitelistEnabled` | `bool` | `void` | - |
| `setWhitelisted` | `bool` | `const char* playerName, const char* xuid, bool whitelisted` | - |
| `isWhitelisted` | `bool` | `const char* nameOrXuid` | - |
| `setItemCooldown` | `bool` | `const char* playerName, const char* category, int32_t ticks` | - |
| `getItemCooldown` | `int32_t` | `const char* playerName, const char* category` | - |
| `setPlayerTime` | `bool` | `const char* playerName, int32_t timeTicks, bool relative` | - |
| `resetPlayerTime` | `bool` | `const char* playerName` | - |
| `setPlayerWeather` | `bool` | `const char* playerName, const char* weather` | - |
| `resetPlayerWeather` | `bool` | `const char* playerName` | - |
| `setInputPermissions` | `bool` | `const char* playerName, uint32_t permissionMask, bool enabled` | - |
| `broadcastPermission` | `size_t` | `const char* message, const char* permission` | Batch 1A: Broadcast Permission, Combat Invulnerability & Collidable (API-U11, U20, U301, U344) |
| `setNoDamageTicks` | `bool` | `const char* playerName, int32_t ticks` | - |
| `getNoDamageTicks` | `int32_t` | `const char* playerName` | - |
| `setPlayerCollidable` | `bool` | `const char* playerName, bool collidable` | - |
| `isPlayerCollidable` | `bool` | `const char* playerName` | - |
| `setPlayerInvulnerable` | `bool` | `const char* playerName, bool invulnerable` | - |
| `isPlayerInvulnerable` | `bool` | `const char* playerName` | - |
| `serializeItemToBase64` | `size_t` | `const MantleItemStack* item, char* outBuf, size_t bufSize` | Batch 1C: Item Base64 Serialization & Safe Shop/Quest Inventory Helpers (API-U15, API-U401) |
| `deserializeItemFromBase64` | `bool` | `const char* base64, MantleSlotItem* outItem` | - |
| `giveOrDropItem` | `bool` | `const char* playerName, const MantleItemStack* item` | - |
| `takeItem` | `int32_t` | `const char* playerName, const char* itemId, int32_t count, const char* optionalCustomTag` | - |
| `getHunger` | `bool` | `const char* playerName, int32_t* outFood, float* outSaturation` | Batch 2: Bridge @minecraft/server P0 Player APIs (API-U01..U04, U06, U07, U09, U16, U136) |
| `getXp` | `bool` | `const char* playerName, int32_t* outLevel, float* outProgress, int32_t* outTotalXp` | - |
| `setXp` | `bool` | `const char* playerName, int32_t level, float progress` | - |
| `removeEffect` | `bool` | `const char* playerName, const char* effectId` | - |
| `hasEffect` | `bool` | `const char* playerName, const char* effectId` | - |
| `getSelectedSlot` | `int32_t` | `const char* playerName` | - |
| `setSelectedSlot` | `bool` | `const char* playerName, int32_t slot` | - |
| `getClientInputMode` | `MantleInputMode` | `const char* playerName` | - |
| `getClientMemoryTier` | `int32_t` | `const char* playerName` | - |
| `getTargetBlockExact` | `bool` | `const char* playerName, double maxDistance, bool includeFluids, MantleBlockRaycastHit* outHit` | - |
| `getTargetEntity` | `bool` | `const char* playerName, double maxDistance, MantleEntityRaycastHit* outHit` | - |
| `addItem` | `bool` | `const char* playerName, const MantleItemStack* item, int32_t* outOverflow` | - |
| `getEmptySlotCount` | `int32_t` | `const char* playerName` | - |
| `containsItem` | `bool` | `const char* playerName, const char* itemId, int32_t minCount` | - |
| `giveItemWithFlags` | `bool` | `const char* playerName, const MantleItemStack* item, const MantleItemAdventureFlags* flags` | - |
| `getEquippedItem` | `bool` | `const char* playerName, MantleEquipmentSlot slot, MantleSlotItem* outItem` | - |
| `setEquippedItem` | `bool` | `const char* playerName, MantleEquipmentSlot slot, const MantleItemStack* item` | - |
| `getInventoryContents` | `size_t` | `const char* playerName, MantleSlotItem* out36, size_t maxCount` | Batch 3A: Atomic Inventory/Armor, CloseContainer, MultiBlockChange & Pickup Toggle (API-U19, U261, U301, U376, U377) |
| `setInventoryContents` | `bool` | `const char* playerName, const MantleItemStack* items, size_t count` | - |
| `getArmorContents` | `size_t` | `const char* playerName, MantleSlotItem* out4` | - |
| `setArmorContents` | `bool` | `const char* playerName, const MantleItemStack* armor4` | - |
| `closeContainer` | `bool` | `const char* playerName` | - |
| `sendMultiBlockChange` | `bool` | `const char* viewerPlayer, const MantleBlockPlacement* placements, size_t count` | - |
| `setPlayerCanPickupItems` | `bool` | `const char* playerName, bool canPickup` | - |
| `isPlayerCanPickupItems` | `bool` | `const char* playerName` | - |
| `broadcastActionBar` | `bool` | `const char* message` | P1 Batch 1: Broadcast Helpers & Ban/Whitelist/Operator Inspection (API-U12, API-U14) |
| `broadcastTitle` | `bool` | `const char* title, const char* subtitle, int fadeInTicks, int stayTicks, int fadeOutTicks` | - |
| `broadcastSound` | `bool` | `const char* soundId, float volume, float pitch` | - |
| `getBanList` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `getWhitelist` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `getOperators` | `size_t` | `MantleStringVisitorCallback cb, void* userData` | - |
| `setDisplayName` | `bool` | `const char* playerName, const char* displayName` | P1 Batch 2: DisplayName, PlayerTime, TitleTimings, KickAsync, Cooldowns, LastIp, Facing & CountItem (API-U17, API-U195, API-U283, API-U362, API-U402) |
| `getDisplayName` | `size_t` | `const char* playerName, char* outBuf, size_t bufSize` | - |
| `getPlayerTime` | `bool` | `const char* playerName, int32_t* outTimeTicks, bool* outRelative` | - |
| `resetTitle` | `bool` | `const char* playerName` | - |
| `kickAsync` | `bool` | `const char* playerName, const char* reason` | - |
| `sendTitleTimings` | `bool` | `const char* playerName, int fadeInTicks, int stayTicks, int fadeOutTicks` | - |
| `resetAllItemCooldowns` | `size_t` | `const char* playerName` | - |
| `getLastKnownIp` | `bool` | `const char* nameOrXuid, char* outBuf, size_t bufSize` | - |
| `countItem` | `int32_t` | `const char* playerName, const char* itemId, const char* customTagJson` | - |
| `getPlayerFacing` | `size_t` | `const char* playerName, char* outBuf, size_t bufSize` | - |
| `getPlayerLastActivityTick` | `uint64_t` | `const char* playerName` | P1 Batch 3: Activity, Combat Stats, Inventory Space, Session, LastSeen & Hand Shortcuts (API-U123, API-U264, API-U424, API-U451) |
| `getPlayerCombatStats` | `bool` | `const char* nameOrXuid, int32_t* outKills, int32_t* outDeaths, int32_t* outMobKills` | - |
| `hasInventorySpaceFor` | `bool` | `const char* playerName, const MantleItemStack* item` | - |
| `getSessionDurationSec` | `uint64_t` | `const char* playerName` | - |
| `getLastSeenEpoch` | `int64_t` | `const char* nameOrXuid` | - |
| `getMainHandItem` | `bool` | `const char* playerName, MantleSlotItem* outItem` | - |
| `getOffhandItem` | `bool` | `const char* playerName, MantleSlotItem* outItem` | - |
| `getOfflinePlayerInfo` | `bool` | `const char* nameOrXuid, int64_t* outFirstPlayedEpoch, int64_t* outLastPlayedEpoch, uint64_t* outTotalPlaytimeTicks` | P1 Batch 4: Offline Player Info & Playtime (API-U13) |
| `getPlaytimeTicks` | `uint64_t` | `const char* nameOrXuid` | - |
| `getLocale` | `size_t` | `const char* playerName, char* outBuf, size_t bufSize` | P1 Native Batch 1: Player Network, Movement, Visibility, Abilities & Spoof Helpers (API-U18, U21, U22, U24, U25, U168, U181, U182, U236, U237, U239, U262, U281, U379) |
| `setViewDistance` | `bool` | `const char* playerName, int32_t chunkRadius` | - |
| `setWalkSpeed` | `bool` | `const char* playerName, float speed` | - |
| `setFlySpeed` | `bool` | `const char* playerName, float speed` | - |
| `hideEntityFrom` | `bool` | `int64_t entityUniqueId, const char* viewerPlayer, bool hidden` | - |
| `resendChunksInRadius` | `bool` | `const char* playerName, int32_t chunkRadius` | - |
| `getNetworkTelemetry` | `bool` | `const char* playerName, float* outPacketLoss, float* outJitterMs, int32_t* outAvgPingMs` | - |
| `setAbilityFlags` | `bool` | `const char* playerName, uint32_t abilityMask, bool value` | - |
| `getAbilityFlags` | `bool` | `const char* playerName, uint32_t* outAbilityMask` | - |
| `setItemCooldownNative` | `bool` | `const char* playerName, const char* category, int32_t ticks` | - |
| `getItemCooldownNative` | `int32_t` | `const char* playerName, const char* category` | - |
| `setPlayerListed` | `bool` | `const char* targetPlayer, const char* viewerPlayer, bool listed` | - |
| `getAllowFlight` | `bool` | `const char* playerName` | - |
| `getWalkSpeed` | `float` | `const char* playerName` | - |
| `getFlySpeed` | `float` | `const char* playerName` | - |
| `getClientVersion` | `size_t` | `const char* playerName, char* outBuf, size_t bufSize` | - |
| `getExpToLevel` | `int32_t` | `const char* playerName` | - |
| `giveExpLevels` | `bool` | `const char* playerName, int32_t levels` | - |
| `playSoundAtToPlayer` | `bool` | `const char* playerName, const char* soundId, double x, double y, double z, float volume, float pitch` | - |
| `sendFakeExperience` | `bool` | `const char* playerName, int32_t fakeLevel, float fakeProgress` | - |
| `sendFakeHealth` | `bool` | `const char* playerName, float fakeHealth, float fakeMaxHealth` | - |
| `getCommandPermissionLevel` | `int32_t` | `const char* playerName` | - |
| `setCommandPermissionLevel` | `bool` | `const char* playerName, int32_t level` | - |
| `getSkinData` | `size_t` | `const char* playerName, char* outBuf, size_t bufSize` | P1 Native Batch 2: Remaining 13 MantlePlayerApi Native Controls (100% MantlePlayerApi P1 Done!) (API-U166, U189, U191, U192, U193, U214, U238, U304, U321, U323, U361, U425, U439) |
| `setSkinData` | `bool` | `const char* playerName, const char* skinJson` | - |
| `resetSkin` | `bool` | `const char* playerName` | - |
| `sendEquipmentChange` | `bool` | `const char* viewerPlayer, int64_t entityUniqueId, MantleEquipmentSlot slot, const MantleItemStack* fakeItem` | - |
| `sendSignChange` | `bool` | `const char* viewerPlayer, int32_t x, int32_t y, int32_t z, bool backSide, const char* text` | - |
| `attackEntity` | `bool` | `const char* playerName, int64_t targetUniqueId` | - |
| `breakBlockAsPlayer` | `bool` | `const char* playerName, const char* dimension, int32_t x, int32_t y, int32_t z` | - |
| `getExhaustion` | `float` | `const char* playerName` | - |
| `setExhaustion` | `bool` | `const char* playerName, float exhaustion` | - |
| `setFoodLevel` | `bool` | `const char* playerName, int32_t foodLevel` | - |
| `setSaturation` | `bool` | `const char* playerName, float saturation` | - |
| `dropPlayerItem` | `bool` | `const char* playerName, bool dropAll` | - |
| `openEnderChest` | `bool` | `const char* playerName` | - |
| `getOpenContainerType` | `int32_t` | `const char* playerName` | - |
| `getCursorItem` | `bool` | `const char* playerName, MantleSlotItem* outItem` | - |
| `setCursorItem` | `bool` | `const char* playerName, const MantleItemStack* item` | - |
| `updateInventorySlot` | `bool` | `const char* playerName, int32_t slot, const MantleItemStack* item` | - |
| `getExtendedMovementFlags` | `bool` | `const char* playerName, bool* outInLava, bool* outInRain, bool* outInPowderSnow, bool* outIsClimbing` | - |
| `getLastDeathLocation` | `bool` | `const char* nameOrXuid, char* outDim, size_t dimSize, double* outX, double* outY, double* outZ` | - |
| `setLastDeathLocation` | `bool` | `const char* nameOrXuid, const char* dimension, double x, double y, double z` | - |
| `getCurrentInputVector` | `bool` | `const char* playerName, float* outMoveX, float* outMoveZ, bool* outJump, bool* outSneak` | - |
| `isInVehicle` | `bool` | `const char* playerName` | - |
| `getVehicleId` | `int64_t` | `const char* playerName` | - |
| `ejectFromVehicle` | `bool` | `const char* playerName` | - |
| `sendPlayerParticle` | `bool` | `const char* playerName, const char* particleId, double x, double y, double z, const char* molangVarsJson` | - |
| `setRespawnPosition` | `bool` | `const char* playerName, const char* dimension, double x, double y, double z, bool forced, bool isRespawnAnchor` | - |
| `getAbsorption` | `float` | `const char* playerName` | P1 Final Batch (Hybrid U26 + Bridge U05, U08, U10, U112, U135, U194) |
| `setAbsorption` | `bool` | `const char* playerName, float absorption` | - |
| `getRemainingAir` | `int32_t` | `const char* playerName` | - |
| `setRemainingAir` | `bool` | `const char* playerName, int32_t airTicks` | - |
| `getFallDistance` | `float` | `const char* playerName` | - |
| `setFallDistance` | `bool` | `const char* playerName, float fallDistance` | - |
| `getRespawnPos` | `bool` | `const char* playerName, char* outDim, size_t dimSize, double* outX, double* outY, double* outZ` | - |
| `stopSound` | `bool` | `const char* playerName, const char* soundId` | - |
| `stopAllSounds` | `bool` | `const char* playerName` | - |
| `swapInventorySlots` | `bool` | `const char* playerName, int32_t slotA, int32_t slotB` | - |
| `isOnFire` | `bool` | `const char* playerName` | - |
| `isEmoting` | `bool` | `const char* playerName` | - |
| `resetLevel` | `bool` | `const char* playerName` | - |
| `getTotalXp` | `int32_t` | `const char* playerName` | - |
| `healPlayer` | `bool` | `const char* playerName, float amount` | - |
| `resetPlayerHealth` | `bool` | `const char* playerName` | - |
| `isBlocking` | `bool` | `const char* playerName` | - |
| `isUsingItem` | `bool` | `const char* playerName` | - |
| `getItemInUse` | `bool` | `const char* playerName, MantleSlotItem* outItem` | - |
| `setCompassTarget` | `bool` | `const char* playerName, int32_t x, int32_t y, int32_t z` | Extended Player Controls, Animations, Immunity & Telemetry |
| `setSleepingIgnored` | `bool` | `const char* playerName, bool ignored` | - |
| `playMusic` | `bool` | `const char* playerName, const char* trackId, float volume, float fadeSec, bool loop` | - |
| `queueMusic` | `bool` | `const char* playerName, const char* trackId, float volume, float fadeSec, bool loop` | - |
| `stopMusic` | `bool` | `const char* playerName` | - |
| `sleep` | `bool` | `const char* playerName, int32_t x, int32_t y, int32_t z, bool force` | - |
| `wakeup` | `bool` | `const char* playerName, bool setSpawn` | - |
| `sendBlockDamage` | `bool` | `const char* viewerName, int32_t x, int32_t y, int32_t z, float progress` | - |
| `setSprinting` | `bool` | `const char* playerName, bool sprinting` | - |
| `setSneaking` | `bool` | `const char* playerName, bool sneaking` | - |
| `sendHurtAnimation` | `bool` | `const char* playerName, float yaw` | - |
| `playPickupAnimation` | `bool` | `const char* viewerName, int64_t itemEntityId, int64_t collectorId` | - |
| `setFreezeTicks` | `bool` | `const char* playerName, int32_t ticks` | - |
| `getFreezeTicks` | `int32_t` | `const char* playerName` | - |
| `setPortalCooldown` | `bool` | `const char* playerName, int32_t ticks` | - |
| `getPortalCooldown` | `int32_t` | `const char* playerName` | - |
| `swingMainHand` | `bool` | `const char* playerName` | - |
| `isPlayerSleeping` | `bool` | `const char* playerName` | - |
| `getBedLocation` | `bool` | `const char* playerName, char* outDim, size_t dimSize, int32_t* outX, int32_t* outY, int32_t* outZ` | - |
| `setPlayerVisualFire` | `bool` | `const char* playerName, bool visualFire` | - |
| `getPlayerEyeHeight` | `float` | `const char* playerName` | - |
| `showElderGuardian` | `bool` | `const char* playerName, bool silent` | - |
| `showWinScreen` | `bool` | `const char* playerName` | - |
| `playTotemEffect` | `bool` | `const char* playerName` | - |
| `setPlayerFireImmune` | `bool` | `const char* playerName, bool immune` | - |
| `getHeldItemCooldown` | `int32_t` | `const char* playerName` | - |
| `setCameraTargetEntity` | `bool` | `const char* playerName, int64_t targetEntityId` | - |
| `clearCameraTarget` | `bool` | `const char* playerName` | - |
| `getPlayerClientPort` | `int32_t` | `const char* playerName` | - |
| `getEffectiveAttackDamage` | `float` | `const char* playerName` | - |
| `getTimeSinceRest` | `int32_t` | `const char* playerName` | - |
| `resetTimeSinceRest` | `bool` | `const char* playerName` | - |
| `getPlayerRemainingAir` | `int32_t` | `const char* playerName` | - |
| `setPlayerMaxAir` | `bool` | `const char* playerName, int32_t maxAirTicks` | - |
| `getPlayerPingHistory` | `size_t` | `const char* playerName, int32_t* outSamples, size_t maxCount` | - |
| `getPingJitterMs` | `double` | `const char* playerName` | - |
| `giveEffectsBatch` | `bool` | `const char* playerName, const char* const* effectIds, const int32_t* durationsSec, const int32_t* amplifiers, size_t count` | - |
| `setPlayerFreezeImmune` | `bool` | `const char* playerName, bool immune` | - |
| `setPlayerRegenMultiplier` | `bool` | `const char* playerName, float multiplier` | - |
| `getPlayerWeather` | `bool` | `const char* playerName, char* outWeather, size_t bufSize` | Per-Player Environment (Native Packet Delivery) & Full-Metadata Slot Restore |
| `isPerPlayerEnvironmentAvailable` | `bool` | `void` | - |
| `setSlotItemJson` | `bool` | `const char* playerName, MantleInventorySlotType container, int32_t slot, const char* itemMetaJson` | - |

---

## Wrapper C++17 (`MantleAPI.hpp`)

### `class mantle::sdk::PlayerManager`

**Public Methods (79):**
```cpp
explicit PlayerManager(const MantlePlayerApi* api = nullptr) : api_(api);
bool sendMessage(const std::string& playerName, const std::string& msg) const;
bool giveItem(const std::string& playerName, const ItemStackBuilder& builder) const;
bool giveItem(const std::string& playerName, const MantleItemStack& item) const;
size_t broadcastPermission(const std::string& message, const std::string& permission) const;
bool setNoDamageTicks(const std::string& playerName, int32_t ticks) const;
int32_t getNoDamageTicks(const std::string& playerName) const;
bool setCollidable(const std::string& playerName, bool collidable) const;
bool isCollidable(const std::string& playerName) const;
bool setInvulnerable(const std::string& playerName, bool invulnerable) const;
bool isInvulnerable(const std::string& playerName) const;
std::string serializeItemToBase64(const MantleItemStack& item) const;
std::optional<MantleSlotItem> deserializeItemFromBase64(const std::string& base64) const;
bool giveOrDropItem(const std::string& playerName, const MantleItemStack& item) const;
int32_t takeItem(const std::string& playerName, const std::string& itemId, int32_t count, const std::string& optionalCustomTag = "") const;
bool getHunger(const std::string& playerName, int32_t& outFood, float& outSaturation) const;
bool getXp(const std::string& playerName, int32_t& outLevel, float& outProgress, int32_t& outTotal) const;
bool setXp(const std::string& playerName, int32_t level, float progress = 0.0f) const;
bool removeEffect(const std::string& playerName, const std::string& effectId) const;
bool hasEffect(const std::string& playerName, const std::string& effectId) const;
int32_t selectedSlot(const std::string& playerName) const;
bool setSelectedSlot(const std::string& playerName, int32_t slot) const;
MantleInputMode clientInputMode(const std::string& playerName) const;
int32_t clientMemoryTier(const std::string& playerName) const;
bool addItem(const std::string& playerName, const MantleItemStack& item, int32_t* outOverflow = nullptr) const;
int32_t emptySlotCount(const std::string& playerName) const;
bool containsItem(const std::string& playerName, const std::string& itemId, int32_t minCount = 1) const;
bool closeContainer(const std::string& playerName) const;
bool sendMultiBlockChange(const std::string& viewer, const std::vector<MantleBlockPlacement>& placements) const;
bool setCanPickupItems(const std::string& playerName, bool canPickup) const;
bool canPickupItems(const std::string& playerName) const;
bool broadcastActionBar(const std::string& message) const;
bool broadcastTitle(const std::string& title, const std::string& subtitle = "", int fadeInTicks = 10, int stayTicks = 70, int fadeOutTicks = 20) const;
bool broadcastSound(const std::string& soundId, float volume = 1.0f, float pitch = 1.0f) const;
std::vector<std::string> getBanList() const;
std::vector<std::string> getWhitelist() const;
std::vector<std::string> getOperators() const;
bool setDisplayName(const std::string& playerName, const std::string& displayName) const;
std::string getDisplayName(const std::string& playerName) const;
bool getPlayerTime(const std::string& playerName, int32_t& outTimeTicks, bool& outRelative) const;
bool resetTitle(const std::string& playerName) const;
bool kickAsync(const std::string& playerName, const std::string& reason = "") const;
bool sendTitleTimings(const std::string& playerName, int fadeInTicks, int stayTicks, int fadeOutTicks) const;
size_t resetAllItemCooldowns(const std::string& playerName) const;
std::string getLastKnownIp(const std::string& nameOrXuid) const;
int32_t countItem(const std::string& playerName, const std::string& itemId, const std::string& customTagJson = "") const;
std::string getPlayerFacing(const std::string& playerName) const;
uint64_t getLastActivityTick(const std::string& playerName) const;
bool getCombatStats(const std::string& nameOrXuid, int32_t& outKills, int32_t& outDeaths, int32_t& outMobKills) const;
bool hasInventorySpaceFor(const std::string& playerName, const MantleItemStack& item) const;
uint64_t getSessionDurationSec(const std::string& playerName) const;
int64_t getLastSeenEpoch(const std::string& nameOrXuid) const;
bool getMainHandItem(const std::string& playerName, MantleSlotItem& outItem) const;
bool getOffhandItem(const std::string& playerName, MantleSlotItem& outItem) const;
bool getOfflinePlayerInfo(const std::string& nameOrXuid, int64_t& outFirstPlayedEpoch, int64_t& outLastPlayedEpoch, uint64_t& outTotalPlaytimeTicks) const;
uint64_t getPlaytimeTicks(const std::string& nameOrXuid) const;
std::string getLocale(const std::string& playerName) const;
bool setViewDistance(const std::string& playerName, int32_t chunkRadius) const;
bool setWalkSpeed(const std::string& playerName, float speed) const;
bool setFlySpeed(const std::string& playerName, float speed) const;
bool hideEntityFrom(int64_t entityUniqueId, const std::string& viewerPlayer, bool hidden) const;
bool getNetworkTelemetry(const std::string& playerName, float& outPacketLoss, float& outJitterMs, int32_t& outAvgPingMs) const;
bool setAbilityFlags(const std::string& playerName, uint32_t abilityMask, bool value) const;
bool getAbilityFlags(const std::string& playerName, uint32_t& outAbilityMask) const;
bool setCommandPermissionLevel(const std::string& playerName, int32_t level) const;
int32_t getCommandPermissionLevel(const std::string& playerName) const;
std::string getSkinData(const std::string& playerName) const;
bool setSkinData(const std::string& playerName, const std::string& skinJson) const;
bool resetSkin(const std::string& playerName) const;
float getExhaustion(const std::string& playerName) const;
bool setExhaustion(const std::string& playerName, float exhaustion) const;
bool setFoodLevel(const std::string& playerName, int32_t foodLevel) const;
bool setSaturation(const std::string& playerName, float saturation) const;
bool setLastDeathLocation(const std::string& nameOrXuid, const std::string& dim, double x, double y, double z) const;
bool getCurrentInputVector(const std::string& playerName, float& outMoveX, float& outMoveZ, bool& outJump, bool& outSneak) const;
bool isInVehicle(const std::string& playerName) const;
int64_t getVehicleId(const std::string& playerName) const;
bool ejectFromVehicle(const std::string& playerName) const;
bool setPlayerTime(const std::string& playerName, int32_t timeTicks, bool relative = false) const;
bool resetPlayerTime(const std::string& playerName) const;
bool setPlayerWeather(const std::string& playerName, const std::string& weather) const;
bool resetPlayerWeather(const std::string& playerName) const;
std::optional<std::string> getPlayerWeather(const std::string& playerName) const;
bool isPerPlayerEnvironmentAvailable() const;
bool setSlotItemJson(const std::string& playerName, MantleInventorySlotType container, int32_t slot, const std::string& itemMetaJson) const;
const MantlePlayerApi* raw() const;
```

### `class mantle::sdk::ItemStackBuilder`

**Public Methods (11):**
```cpp
explicit ItemStackBuilder(std::string itemId, int32_t count = 1) : itemId_(std::move(itemId)), count_(count);
ItemStackBuilder& data(int32_t v);
ItemStackBuilder& name(std::string v);
ItemStackBuilder& addLore(std::string line);
ItemStackBuilder& addEnchant(std::string id, int32_t level);
ItemStackBuilder& durabilityDamage(int32_t v);
ItemStackBuilder& keepOnDeath(bool v = true);
ItemStackBuilder& lockMode(std::string v);
ItemStackBuilder& customTagJson(std::string v);
ItemStackBuilder& nbtBase64(std::string v);
MantleItemStack build() const;
```

---

[← Kembali ke Indeks](../README.md)
### Two-Pass Full Slot Metadata
- `getSlotItemMetadataJson(playerName, container, slot, outBuf, bufSize)`: membaca metadata penuh item (lore, enchant, keepOnDeath, lockMode, customTagJson, nbtBase64).
- `getSlotItemCustomTagJson(playerName, container, slot, outBuf, bufSize)`: membaca `customTagJson` penuh tanpa pemotongan.
- `getSlotItemNbtBase64(playerName, container, slot, outBuf, bufSize)`: membaca `nbtBase64` penuh tanpa pemotongan.
