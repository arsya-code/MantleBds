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
- `getInputPermissions(playerName, outEnabledMask)`: membaca bitmask `MantleInputPermission` aktif milik player.
- `isPlayerFireImmune(playerName)` / `isPlayerFreezeImmune(playerName)`: membaca status imunitas api/beku player.
- `getPlayerRegenMultiplier(playerName)` / `getPlayerMaxAir(playerName)` / `getCameraTargetEntity(playerName)`: getter simetris untuk regen multiplier, kapasitas udara maksimum, dan target kamera player.


---

## Async Teleport, Visibility Symmetry & Offline/Ban Inspection (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `teleportAsync` | `bool teleportAsync(const char* playerName, const char* dimension, double x, double y, double z, float yaw, float pitch, MantleTeleportAsyncCallback cb, void* userData, MantleDestroyUserDataFn destroyUserData)` | Melakukan preload chunk target sebelum memindahkan player, lalu memanggil callback saat selesai. |
| `canSeePlayer` | `bool canSeePlayer(const char* viewerPlayer, const char* targetPlayer)` | Getter simetris untuk `hidePlayerFrom`. |
| `canSeeEntity` | `bool canSeeEntity(const char* viewerPlayer, int64_t entityUniqueId)` | Getter simetris untuk `hideEntityFrom`. |
| `isPlayerListed` | `bool isPlayerListed(const char* targetPlayer, const char* viewerPlayer)` | Getter simetris untuk `setPlayerListed`. |
| `getOfflinePlayerLocation` | `bool getOfflinePlayerLocation(const char* nameOrXuid, char* outDim, size_t dimSize, double* outX, double* outY, double* outZ)` | Mengambil dimensi dan posisi terakhir yang tercatat untuk player online maupun offline. |
| `getBanInfo` | `bool getBanInfo(const char* nameOrXuidOrIp, MantleBanInfo* outInfo)` | Mengambil detail ban aktif (`target`, `reason`, `source`, `createdAtEpochSec`, `expiresAtEpochSec`, `isIpBan`). |
| `getKnownPlayers` | `size_t getKnownPlayers(MantleStringVisitorCallback cb, void* userData)` | Mengenumerasi seluruh pemain yang pernah tercatat pada identity cache dan pemain online saat ini. |


---

## Per-Viewer NameTag, Pre-Login Inventory Mask & EnderChest Slot APIs (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `setNameTagFor` | `bool setNameTagFor(const char* targetPlayer, const char* viewerPlayer, const char* nameTag)` | Menetapkan override nametag `targetPlayer` khusus bagi `viewerPlayer`. |
| `clearNameTagFor` | `bool clearNameTagFor(const char* targetPlayer, const char* viewerPlayer)` | Menghapus override nametag per-viewer. |
| `getNameTagFor` | `size_t getNameTagFor(const char* targetPlayer, const char* viewerPlayer, char* outBuf, size_t bufSize)` | Mengambil override nametag per-viewer (pola two-pass buffer). |
| `setInventoryHidden` | `bool setInventoryHidden(const char* playerName, bool hidden)` | Menyembunyikan inventori sebelum login (AuthMe) dan memulihkan via `syncInventory` saat `hidden=false`. |
| `isInventoryHidden` | `bool isInventoryHidden(const char* playerName)` | Getter simetris untuk `setInventoryHidden`. |
| `getEnderChestSlot` | `bool getEnderChestSlot(const char* playerName, int32_t slot, MantleSlotItem* outItem)` | Membaca isi slot EnderChest (`0..26`) milik player. |
| `setEnderChestSlot` | `bool setEnderChestSlot(const char* playerName, int32_t slot, const MantleItemStack* item)` | Menulis/mengosongkan slot EnderChest (`0..26`) dan menyinkronkan via `replaceitem entity ... slot.enderchest`. |
| `getEnderChestContents` | `size_t getEnderChestContents(const char* playerName, MantleSlotItem* out27, size_t maxCount)` | Membaca seluruh 27 slot EnderChest milik player. |
| `setEnderChestContents` | `bool setEnderChestContents(const char* playerName, const MantleItemStack* items, size_t count)` | Menimpa seluruh 27 slot EnderChest sekaligus. |
| `clearEnderChest` | `bool clearEnderChest(const char* playerName)` | Mengosongkan seluruh 27 slot EnderChest milik player. |


---

## Safe Offline Inventory & EnderChest Snapshot / Pending-Sync Queue (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `getOfflinePlayerInventory` | `size_t getOfflinePlayerInventory(const char* nameOrXuid, MantleSlotItem* out36, size_t maxCount)` | Membaca snapshot 36 slot inventori utama terakhir dari pemain online maupun offline. |
| `setOfflinePlayerInventory` | `bool setOfflinePlayerInventory(const char* nameOrXuid, const MantleItemStack* items, size_t count)` | Memperbarui inventori pemain (langsung jika online, atau masuk antrean pending-sync jika offline). |
| `getOfflinePlayerEnderChest` | `size_t getOfflinePlayerEnderChest(const char* nameOrXuid, MantleSlotItem* out27, size_t maxCount)` | Membaca snapshot 27 slot EnderChest terakhir dari pemain online maupun offline. |
| `setOfflinePlayerEnderChest` | `bool setOfflinePlayerEnderChest(const char* nameOrXuid, const MantleItemStack* items, size_t count)` | Memperbarui EnderChest pemain (langsung jika online, atau masuk antrean pending-sync jika offline). |
| `hasPendingOfflineInventory` | `bool hasPendingOfflineInventory(const char* nameOrXuid)` | Memeriksa apakah pemain offline memiliki perubahan inventori/EnderChest tertunda. |


---

## Wave 2 Fase W2-1: UUID Identity, IP Ban, Offline State, Item/Book/Shulker & Filtered Broadcast (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `getUuidByName` | `size_t getUuidByName(const char* playerName, char* outBuf, size_t bufSize)` | Two-pass lookup UUID dari nama player (online & cache). |
| `getNameByUuid` | `size_t getNameByUuid(const char* uuid, char* outBuf, size_t bufSize)` | Two-pass lookup nama player dari UUID. |
| `getXuidByUuid` | `size_t getXuidByUuid(const char* uuid, char* outBuf, size_t bufSize)` | Two-pass lookup XUID player dari UUID. |
| `getIpBanList` | `size_t getIpBanList(MantleStringVisitorCallback cb, void* userData)` | Mengenumerasi daftar IP yang sedang di-ban. |
| `unbanIp` | `bool unbanIp(const char* ipAddress)` | Mencabut ban IP tertentu. |
| `getOfflinePlayerState` | `bool getOfflinePlayerState(const char* nameOrXuid, MantleOfflinePlayerState* outState)` | Membaca gamemode, XP, dan lokasi respawn terakhir player (online maupun offline). |
| `getSlotItemLore` | `size_t getSlotItemLore(const char* playerName, MantleInventorySlotType container, int32_t slot, char* outBuf, size_t bufSize)` | Membaca JSON array lore item pada slot tertentu. |
| `setSlotItemLore` | `bool setSlotItemLore(const char* playerName, MantleInventorySlotType container, int32_t slot, const char* const* loreLines, size_t lineCount)` | Menetapkan baris lore item pada slot tertentu. |
| `getSlotItemEnchants` | `size_t getSlotItemEnchants(const char* playerName, MantleInventorySlotType container, int32_t slot, char* outBuf, size_t bufSize)` | Membaca JSON array enchant `[{"id","level"}]` pada slot tertentu. |
| `setSlotItemEnchants` | `bool setSlotItemEnchants(const char* playerName, MantleInventorySlotType container, int32_t slot, const MantleItemEnchantment* enchants, size_t enchantCount)` | Menetapkan daftar enchant pada slot tertentu. |
| `setSlotItemDurability` | `bool setSlotItemDurability(const char* playerName, MantleInventorySlotType container, int32_t slot, int32_t damage)` | Mengatur damage/durability item pada slot tertentu. |
| `getItemMaxDurability` | `int32_t getItemMaxDurability(const char* itemId)` | Mengembalikan durability maksimum item vanilla (mis. `diamond_sword=1561`, `netherite_pickaxe=2031`). |
| `getBookContents` | `size_t getBookContents(const char* playerName, int32_t slot, char* outTitle, size_t titleSize, char* outAuthor, size_t authorSize, char* outPagesJson, size_t pagesSize)` | Membaca judul, penulis, dan halaman JSON buku pada slot inventory. |
| `setBookContents` | `bool setBookContents(const char* playerName, int32_t slot, const char* title, const char* author, const char* pagesJson)` | Menetapkan judul, penulis, dan halaman JSON buku pada slot inventory. |
| `getShulkerBoxItems` | `size_t getShulkerBoxItems(const char* playerName, int32_t slot, MantleSlotItem* out27, size_t maxCount)` | Membaca isi hingga 27 slot Shulker Box pada slot inventory. |
| `setShulkerBoxItems` | `bool setShulkerBoxItems(const char* playerName, int32_t slot, const MantleItemStack* items, size_t count)` | Mengatur isi hingga 27 slot Shulker Box pada slot inventory. |
| `broadcastMessageExcept` | `bool broadcastMessageExcept(const char* message, const char* const* excludedPlayers, size_t excludedCount)` | Mengirim pesan broadcast ke seluruh player online kecuali daftar `excludedPlayers`. |


---

## Wave 3: Visibility List Symmetry, Filtered Toast & Offline Armor/Offhand (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `getHiddenPlayersFor` | `size_t getHiddenPlayersFor(const char* viewerPlayer, MantleStringVisitorCallback cb, void* userData)` | Mengenumerasi daftar player yang disembunyikan dari `viewerPlayer`. |
| `getViewersHidingPlayer` | `size_t getViewersHidingPlayer(const char* targetPlayer, MantleStringVisitorCallback cb, void* userData)` | Mengenumerasi daftar viewer yang sedang menyembunyikan `targetPlayer`. |
| `broadcastToastExcept` | `bool broadcastToastExcept(const char* title, const char* body, const char* const* excludedPlayers, size_t excludedCount)` | Mengirim toast ke seluruh player online kecuali daftar `excludedPlayers`. |
| `getOfflinePlayerArmor` | `size_t getOfflinePlayerArmor(const char* nameOrXuid, MantleSlotItem* out4, size_t maxCount)` | Membaca 4 slot armor terakhir dari player (online maupun offline). |
| `setOfflinePlayerArmor` | `bool setOfflinePlayerArmor(const char* nameOrXuid, const MantleItemStack* items, size_t count)` | Memperbarui 4 slot armor player (langsung jika online, atau antrean pending-sync jika offline). |
| `getOfflinePlayerOffhand` | `bool getOfflinePlayerOffhand(const char* nameOrXuid, MantleSlotItem* outItem)` | Membaca item offhand terakhir dari player (online maupun offline). |
| `setOfflinePlayerOffhand` | `bool setOfflinePlayerOffhand(const char* nameOrXuid, const MantleItemStack* item)` | Memperbarui item offhand player (langsung jika online, atau antrean pending-sync jika offline). |

---

## Effect Enumeration, State Symmetry, Tags, Motion, Combat, Spatial Queries & Bulk Controls (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `getEffects` | `size_t getEffects(const char* playerName, MantleEffectInfo* outArray, size_t maxCount)` | Mengenumerasi daftar status effect aktif pada player (two-pass size query). |
| `isOnline` | `bool isOnline(const char* nameOrXuid)` | Mengecek apakah player (nama atau XUID) sedang online tanpa alokasi `MantlePlayerState`. |
| `getOnlinePlayerCount` | `size_t getOnlinePlayerCount(void)` | Mengembalikan jumlah player online saat ini. |
| `getViewDistance` | `int32_t getViewDistance(const char* playerName)` | Membaca chunk render radius per-player (simetri `setViewDistance`, yang juga mengirim `ChunkRadiusUpdatedPacket` ID 70). |
| `getScale` | `float getScale(const char* playerName)` | Membaca skala entitas player terakhir (simetri `setScale`). |
| `isImmobile` | `bool isImmobile(const char* playerName)` | Mengecek apakah input gerak player sedang dikunci (simetri `setImmobile`). |
| `isInvisible` | `bool isInvisible(const char* playerName)` | Mengecek status invisibility player (simetri `setInvisible`). |
| `getCompassTarget` | `bool getCompassTarget(const char* playerName, int32_t* outX, int32_t* outY, int32_t* outZ)` | Membaca koordinat target kompas player (simetri `setCompassTarget`). |
| `isSleepingIgnored` | `bool isSleepingIgnored(const char* playerName)` | Mengecek apakah player diabaikan saat perhitungan tidur malam (simetri `setSleepingIgnored`). |
| `isPlayerVisualFire` | `bool isPlayerVisualFire(const char* playerName)` | Mengecek status visual fire player (simetri `setPlayerVisualFire`). |
| `addTag` | `bool addTag(const char* playerName, const char* tag)` | Menambahkan scoreboard tag ke player via JS Bridge (`@minecraft/server` `1.17.0`). |
| `removeTag` | `bool removeTag(const char* playerName, const char* tag)` | Menghapus scoreboard tag dari player. |
| `hasTag` | `bool hasTag(const char* playerName, const char* tag)` | Mengecek apakah player memiliki tag tertentu. |
| `getTags` | `size_t getTags(const char* playerName, MantleStringVisitorCallback cb, void* userData)` | Mengenumerasi seluruh scoreboard tag milik player. |
| `setVelocity` | `bool setVelocity(const char* playerName, float vx, float vy, float vz)` | Mengirim kecepatan gerak 3D ke player melalui `SetActorMotionPacket` (ID 40) atau fallback `applyImpulse`. |
| `setRotation` | `bool setRotation(const char* playerName, float yaw, float pitch)` | Mengubah arah pandang (`yaw`, `pitch`) player secara in-place tanpa full teleport. |
| `damage` | `bool damage(const char* playerName, float amount, const char* cause, const char* attackerName)` | Memberikan damage langsung ke player dengan penyebab & penyerang opsional. |
| `kill` | `bool kill(const char* playerName)` | Membunuh player secara langsung. |
| `setOnFire` | `bool setOnFire(const char* playerName, int32_t seconds, bool useEffects)` | Membakar player selama `seconds` detik. |
| `extinguishFire` | `bool extinguishFire(const char* playerName)` | Memadamkan api pada player. |
| `getPlayersInRadius` | `size_t getPlayersInRadius(const char* dimension, double x, double y, double z, double radius, MantlePlayerState* outArray, size_t maxCount)` | Mengembalikan daftar player online dalam radius tertentu di suatu dimensi (two-pass). |
| `getNearestPlayer` | `bool getNearestPlayer(const char* dimension, double x, double y, double z, double maxRadius, MantlePlayerState* outState)` | Mencari player online terdekat dari titik `(x, y, z)` (`maxRadius <= 0` = tanpa batas). |
| `broadcastActionBarExcept` | `bool broadcastActionBarExcept(const char* message, const char* const* excludedPlayers, size_t excludedCount)` | Mengirim action bar ke seluruh player online kecuali `excludedPlayers`. |
| `broadcastTitleExcept` | `bool broadcastTitleExcept(const char* title, const char* subtitle, int fadeInTicks, int stayTicks, int fadeOutTicks, const char* const* excludedPlayers, size_t excludedCount)` | Mengirim title/subtitle ke seluruh player online kecuali `excludedPlayers`. |
| `broadcastSoundExcept` | `bool broadcastSoundExcept(const char* soundId, float volume, float pitch, const char* const* excludedPlayers, size_t excludedCount)` | Memutar suara ke seluruh player online kecuali `excludedPlayers`. |
| `kickAll` | `size_t kickAll(const char* reason)` | Mengeluarkan seluruh player online dengan alasan tertentu; mengembalikan jumlah yang dikeluarkan. |
| `transferAll` | `size_t transferAll(const char* host, uint16_t port)` | Memindahkan seluruh player online ke server tujuan `(host, port)`; mengembalikan jumlah yang dipindahkan. |
