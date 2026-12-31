# 03. Sistem Event (`MantleEventApi` & Event Structs)

Sistem event MantleBDS mengikuti arsitektur **Paper / Bukkit EventBus** dengan **6 tingkat prioritas** (`LOWEST` → `LOW` → `NORMAL` → `HIGH` → `HIGHEST` → `MONITOR`), dukungan `ignoreCancelled`, pembatalan event (`ev->cancelled = true`), serta modifikasi nilai event secara langsung (*mutable events*).

### Urutan Eksekusi Prioritas
1. `MANTLE_PRIORITY_LOWEST` (0) — Dijalankan paling awal; cocok untuk menyediakan nilai default.
2. `MANTLE_PRIORITY_LOW` (1)
3. `MANTLE_PRIORITY_NORMAL` (2) — Default untuk sebagian besar listener.
4. `MANTLE_PRIORITY_HIGH` (3) — Cocok untuk proteksi/override.
5. `MANTLE_PRIORITY_HIGHEST` (4) — Keputusan final pembatalan/modifikasi.
6. `MANTLE_PRIORITY_MONITOR` (5) — **Read-only** untuk logging/analytics; jangan ubah `cancelled` di sini.

### Kontrak ABI Event Struct (`structSize`)
- Setiap event struct (`Mantle*Event`) diawali `uint32_t structSize` pada offset 0. Host selalu mengisi `structSize = sizeof(...)` sebelum memanggil listener; listener tidak perlu mengisinya sendiri.
- Field baru hanya boleh ditambahkan di **akhir** struct (*append-only*) tanpa menghapus, mengubah tipe, atau mengubah urutan field lama.
- Plugin yang dikompilasi dengan header SDK lebih lama tetap aman karena host mengetahui ukuran struct-nya sendiri; plugin yang lebih baru dan berjalan di host lebih lama wajib memeriksa `ev->structSize` sebelum membaca field yang ditambahkan setelah versi host tersebut:
```c
if (ev->structSize >= offsetof(MantlePlayerMoveEvent, newField) + sizeof(ev->newField)) {
    // field baru tersedia
}
```
- Untuk `MantleCustomEvent` yang dibuat plugin lalu dikirim ke `events->fireCustomEvent()`, host yang mengisi `structSize` sebelum meneruskan event ke listener.

---

## Fungsi Registrasi & Manajemen Event (`ctx->events`, 270 Fungsi)

Setiap fungsi `on*` mengembalikan `uint64_t listenerId` (`0` jika gagal). Panggil `ctx->events->unregister(listenerId)` saat `Mantle_OnUnload()`, atau bungkus dengan `mantle::sdk::ScopedListener` di C++17.

### Contoh Penggunaan
```cpp
// C++17 RAII Event Registration (otomatis unregister saat ScopedListener hancur)
mantle::sdk::ScopedListener chatListener = server.events().onPlayerChat(
    [](MantleChatEvent* ev) {
        if (!ev || !ev->message) return;
        if (std::string_view(ev->message).find("spam") != std::string_view::npos) {
            ev->cancelled = true; // Batalkan pengiriman chat
        }
    },
    MANTLE_PRIORITY_HIGH,
    true // ignoreCancelled
);
```

### Manajemen Listener & Utilitas (1 fungsi)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `unregister` | `bool` | `uint64_t listenerId` | Unregister listener by listenerId |

### Server, Tick & Lifecycle (8 fungsi)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `onTick` | `uint64_t` | `MantleTickCallback cb, void* userData` | Server Lifecycle |
| `onConfigReload` | `uint64_t` | `MantleLifecycleCallback cb, void* userData` | - |
| `onServerStopping` | `uint64_t` | `MantleLifecycleCallback cb, void* userData` | - |
| `onServerStarted` | `uint64_t` | `MantleLifecycleCallback cb, void* userData` | Server Lifecycle & Chunk Events (API-10) |
| `onServerTickEnd` | `uint64_t` | `MantleTickCallback cb, void* userData` | - |
| `onPluginStateChange` | `uint64_t` | `MantlePluginStateChangeCallback cb, MantleEventPriority priority, void* userData` | P1 Batch 5: Final Core C++ Pure Events (API-U66, U252, U371, U409, U410) |
| `onServerLoad` | `uint64_t` | `MantleServerLoadCallback cb, MantleEventPriority priority, void* userData` | - |
| `onServerListPing` | `uint64_t` | `MantleServerListPingCallback cb, MantleEventPriority priority, void* userData` | P1 Native Batch 5: All 39 Remaining MantleEventApi Native Events (100% P1 Native Done!) (API-U74, U156, U158..U165, U170, U175, U178, U185, U207, U208, U228, U229, U253..U255, U270..U272, U289..U291, U312, U314, U317, U330, U332, U351, U352, U391, U412, U427, U443, U463) |

### Player Lifecycle, Movement & Interaction (47 fungsi)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `onPlayerPreLogin` | `uint64_t` | `MantlePlayerPreLoginCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | Player Events (Core) |
| `onPlayerJoin` | `uint64_t` | `MantlePlayerJoinCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerRespawn` | `uint64_t` | `MantlePlayerRespawnCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerMove` | `uint64_t` | `MantlePlayerMoveCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerDimensionChange` | `uint64_t` | `MantleDimensionChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerGamemodeChange` | `uint64_t` | `MantleGamemodeChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerToggleSprint` | `uint64_t` | `MantlePlayerToggleCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerToggleSneak` | `uint64_t` | `MantlePlayerToggleCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerToggleGlide` | `uint64_t` | `MantlePlayerToggleCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerToggleSwim` | `uint64_t` | `MantlePlayerToggleCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerToggleFlight` | `uint64_t` | `MantlePlayerToggleCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerResourcePackStatus` | `uint64_t` | `MantleResourcePackStatusCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerKick` | `uint64_t` | `MantlePlayerKickCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | Batch 1A & 1B: Core & Native Packet Vtable Events (Append-Only) |
| `onPlayerArmSwing` | `uint64_t` | `MantlePlayerArmSwingCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerRespawnMutable` | `uint64_t` | `MantlePlayerRespawnMutableCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerLogin` | `uint64_t` | `MantlePlayerLoginCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerTeleport` | `uint64_t` | `MantlePlayerTeleportCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerPostRespawn` | `uint64_t` | `MantlePlayerPostRespawnCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerLevelChange` | `uint64_t` | `MantlePlayerLevelChangeCallback cb, MantleEventPriority priority, void* userData` | - |
| `onVehicleCreate` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerTakeLecternBook` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerVelocity` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerFailMove` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerEditBook` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerSetSpawn` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerShieldDisable` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerExpChange` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | P1 Final Batch (Hybrid U69 + Bridge U68, U71, U72, U75, U76, U78, U118, U119, U121, U138) |
| `onPlayerFoodLevelChange` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerButtonInput` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerJump` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerSpawn` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerEmote` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | Extended Gameplay, World & Interaction Events |
| `onPlayerInputModeChange` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerRiptide` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerElytraBoost` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerMapInitialize` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onBatToggleSleep` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerRecipeDiscover` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onVehicleMove` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerStatisticIncrement` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerLecternPageChange` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onDimensionTickPost` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerRotate` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerEggThrow` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onExpBottleSplash` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerLocaleChange` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerLoomPatternSelect` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |

### Chat, Command & Sign (8 fungsi)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `onPlayerChat` | `uint64_t` | `MantleChatCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerCommandPreprocess` | `uint64_t` | `MantleCommandPreprocessCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onSignChange` | `uint64_t` | `MantleSignChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerCommandSend` | `uint64_t` | `MantlePlayerCommandSendCallback cb, MantleEventPriority priority, void* userData` | - |
| `onServerCommand` | `uint64_t` | `MantleServerCommandCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerOpenSign` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onAsyncChatDecorate` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerSignBook` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |

### Block, World, Chunk & Explosion (65 fungsi)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `onBlockBreak` | `uint64_t` | `MantleBlockEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | Block & World Events (Core) |
| `onBlockPlace` | `uint64_t` | `MantleBlockEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockInteract` | `uint64_t` | `MantleBlockEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPistonMove` | `uint64_t` | `MantlePistonMoveCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onExplosion` | `uint64_t` | `MantleExplosionCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onChunkLoad` | `uint64_t` | `MantleChunkCallback cb, MantleEventPriority priority, void* userData` | - |
| `onChunkUnload` | `uint64_t` | `MantleChunkCallback cb, MantleEventPriority priority, void* userData` | - |
| `onFireSpread` | `uint64_t` | `MantleBlockChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockBurn` | `uint64_t` | `MantleBlockChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onFarmlandTrample` | `uint64_t` | `MantleFarmlandTrampleCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerPortal` | `uint64_t` | `MantlePlayerPortalCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockRedstone` | `uint64_t` | `MantleBlockRedstoneCallback cb, MantleEventPriority priority, void* userData` | World & Redstone Events (API-27) |
| `onBlockGrow` | `uint64_t` | `MantleBlockChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockFade` | `uint64_t` | `MantleBlockChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onLeavesDecay` | `uint64_t` | `MantleBlockChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onStructureGrow` | `uint64_t` | `MantleStructureGrowCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerBedEnter` | `uint64_t` | `MantlePlayerBedCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerBedLeave` | `uint64_t` | `MantlePlayerBedCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerChunkChange` | `uint64_t` | `MantlePlayerChunkChangeCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerClientLoadedWorld` | `uint64_t` | `MantlePlayerClientLoadedCallback cb, MantleEventPriority priority, void* userData` | - |
| `onWeatherChange` | `uint64_t` | `MantleWeatherChangeCallback cb, MantleEventPriority priority, void* userData` | Batch 2: Bridge @minecraft/server P0 Events (API-U67, API-U139) |
| `onEntityRemoveFromWorld` | `uint64_t` | `MantleEntityRemoveCallback cb, MantleEventPriority priority, void* userData` | - |
| `onExplosionBlocks` | `uint64_t` | `MantleExplosionBlocksCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onHangingBreak` | `uint64_t` | `MantleHangingCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onHangingPlace` | `uint64_t` | `MantleHangingCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockPistonExtend` | `uint64_t` | `MantleBlockPistonCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockPistonRetract` | `uint64_t` | `MantleBlockPistonCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onExplosionPrime` | `uint64_t` | `MantleExplosionPrimeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerChunkLoad` | `uint64_t` | `MantlePlayerChunkCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerChunkUnload` | `uint64_t` | `MantlePlayerChunkCallback cb, MantleEventPriority priority, void* userData` | - |
| `onBlockDispense` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockIgnite` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockFertilize` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityPortalEnter` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPortalCreate` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onChunkPopulate` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onWorldSave` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onEntityChangeBlock` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityDamageByBlock` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerHarvestBlock` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockSpread` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockExplode` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockMultiPlace` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockDamageStart` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockDamageAbort` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerInteractWithBlock` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityHitBlock` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onTargetBlockHit` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onBlockCook` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onSpongeAbsorb` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onCauldronLevelChange` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityEnterBlock` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityCombustByBlock` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onWorldLoad` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onBlockShearEntity` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockPhysics` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onSheepRegrowWool` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerBedFailEnter` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onEntityInsideBlock` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBellRing` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onWorldUnload` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onSculkBloom` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBlockReceiveGameEvent` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPistonPushEntity` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerShearBlock` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |

### Entity, Combat, Mob & Projectile (54 fungsi)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `onPlayerDeath` | `uint64_t` | `MantlePlayerDeathCallback cb, MantleEventPriority priority, void* userData` | - |
| `onEntityInteract` | `uint64_t` | `MantleEntityInteractCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | Entity Events (Core) |
| `onEntityDamage` | `uint64_t` | `MantleEntityDamageCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onMobSpawn` | `uint64_t` | `MantleMobSpawnCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onProjectileHit` | `uint64_t` | `MantleProjectileHitCallback cb, MantleEventPriority priority, void* userData` | - |
| `onEntityDeath` | `uint64_t` | `MantleEntityDeathCallback cb, MantleEventPriority priority, void* userData` | Entity & Combat Events (API-08) |
| `onProjectileLaunch` | `uint64_t` | `MantleProjectileLaunchCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityEffectAdd` | `uint64_t` | `MantleEntityEffectCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityGrief` | `uint64_t` | `MantleEntityGriefCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerAttackEntity` | `uint64_t` | `MantlePlayerAttackEntityCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityTarget` | `uint64_t` | `MantleEntityTargetCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityTeleport` | `uint64_t` | `MantleEntityTeleportCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityMount` | `uint64_t` | `MantleEntityMountCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityDismount` | `uint64_t` | `MantleEntityMountCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntitySpawn` | `uint64_t` | `MantleEntitySpawnCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerDeathMutable` | `uint64_t` | `MantlePlayerDeathMutableCallback cb, MantleEventPriority priority, void* userData` | Batch 3A: Mutable Death/Respawn & Knockback Events (API-U62, U63, U73) |
| `onEntityKnockbackByEntity` | `uint64_t` | `MantleEntityKnockbackCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityPlace` | `uint64_t` | `MantleEntityPlaceCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityShootBow` | `uint64_t` | `MantleEntityShootBowCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onSpawnerSpawn` | `uint64_t` | `MantleSpawnerSpawnCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityTame` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityBreed` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityResurrect` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerTrackEntity` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerUntrackEntity` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onEntityCombust` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onVehicleDamage` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerLeashEntity` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerUnleashEntity` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerInteractEntityAt` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityExplode` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityEffectRemove` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onEntityEffectExpire` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onEntityBreakDoor` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityRegainHealth` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityHealthChanged` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onEntityHitEntity` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerShearEntity` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onSlimeSplit` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityEnterLoveMode` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityAirChange` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onEntityPoseChange` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onTrialSpawnerSpawn` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onCreeperPower` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityCombustByEntity` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityJump` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEnderDragonChangePhase` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPiglinBarter` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntitySpellCast` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onAreaEffectCloudApply` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityEffectModify` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onProjectileDeflect` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityLoadCrossbow` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityKnockback` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |

### Inventory, Item & Container (52 fungsi)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `onPlayerItemUse` | `uint64_t` | `MantleItemUseCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerItemDrop` | `uint64_t` | `MantleItemTransferCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerItemPickup` | `uint64_t` | `MantleItemTransferCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerContainerOpen` | `uint64_t` | `MantleContainerOpenCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerItemStackRequest` | `uint64_t` | `MantleItemStackRequestCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onHopperTransfer` | `uint64_t` | `MantleHopperTransferCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerConsumeItem` | `uint64_t` | `MantleItemUseCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | Player Lifecycle & Anti-Dupe Events (API-10) |
| `onPlayerChangeHeldSlot` | `uint64_t` | `MantleHeldSlotChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerCraft` | `uint64_t` | `MantleCraftCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onAnvilUse` | `uint64_t` | `MantleAnvilUseCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerArmorChange` | `uint64_t` | `MantlePlayerArmorChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | Player Granular Events (API-26) |
| `onPlayerBucketFill` | `uint64_t` | `MantlePlayerBucketCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerBucketEmpty` | `uint64_t` | `MantlePlayerBucketCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerFish` | `uint64_t` | `MantlePlayerFishCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | Gameplay & ResourcePack Events (API-32) |
| `onInventoryClick` | `uint64_t` | `MantleInventoryClickCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onInventoryDrag` | `uint64_t` | `MantleInventoryClickCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onInventoryCreative` | `uint64_t` | `MantleInventoryCreativeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onLootGenerate` | `uint64_t` | `MantleLootGenerateCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | Batch 3B: Final 13 P0 Native Events (API-U184, U204..U206, U227, U232, U251, U269, U292, U310, U368, U389, U390) |
| `onPlayerArmorStandManipulate` | `uint64_t` | `MantleArmorStandManipulateCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onItemSpawn` | `uint64_t` | `MantleItemSpawnCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerItemFrameChange` | `uint64_t` | `MantleItemFrameChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerDeathDrops` | `uint64_t` | `MantleDeathDropsCallback cb, MantleEventPriority priority, void* userData` | - |
| `onEntityDeathDrops` | `uint64_t` | `MantleDeathDropsCallback cb, MantleEventPriority priority, void* userData` | - |
| `onFurnaceSmelt` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onFurnaceBurn` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onItemDespawn` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onItemMerge` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPrepareItemCraft` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPrepareAnvil` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerBucketEntity` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerSwapHandItems` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerPickupExperience` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityPickupItem` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerInventorySlotChange` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerItemMend` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onInventoryClose` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerStopUsingItem` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerItemDamage` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerItemBreak` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPlayerBreakBlockDrops` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onItemStartUse` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onItemCompleteUse` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onItemReleaseUse` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onBrewEvent` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEnchantItem` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityDropItem` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onVaultDisplayItem` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onFurnaceStartSmelt` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onBrewingStart` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPlayerPickItem` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onFurnaceExtract` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onBlockDispenseArmor` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |

### Packet, UI & VirtualChest (5 fungsi)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `onPlayerQuit` | `uint64_t` | `MantlePlayerQuitCallback cb, MantleEventPriority priority, void* userData` | - |
| `onLiquidFlow` | `uint64_t` | `MantleLiquidFlowCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | Protection & Anti-Grief Events (API-09) |
| `onBlockForm` | `uint64_t` | `MantleBlockChangeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onEntityTransform` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onRedstoneCircuitEvaluate` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |

### Villager & Trade (4 fungsi)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `onPlayerTrade` | `uint64_t` | `MantlePlayerTradeCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onVillagerReplenishTrade` | `uint64_t` | `MantleVillagerReplenishCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onVillagerAcquireTrade` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onVillagerCareerChange` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |

### Custom Events (3 fungsi)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `registerCustomEvent` | `uint32_t` | `const char* eventName` | Custom Event Bus (API-20) |
| `fireCustomEvent` | `bool` | `const char* eventName, MantleCustomEvent* ev` | - |
| `onCustomEvent` | `uint64_t` | `const char* eventName, MantleCustomEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |

### Event Lainnya (23 fungsi)

| Fungsi | Return | Parameter | Keterangan |
|---|---|---|---|
| `onVehicleDestroy` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onVehicleEnter` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onVehicleExit` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onThunderChange` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onLightningStrike` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPotionSplash` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onLingeringPotionSplash` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onButtonPush` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onLeverAction` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPressurePlatePush` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onTripWireTrip` | `uint64_t` | `MantleP1NativeEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onPressurePlatePop` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onSheepDyeWool` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onNotePlay` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onRaidFinish` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onRaidTrigger` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onPrepareSmithing` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, void* userData` | - |
| `onGrindstoneUse` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onStonecutterUse` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onComposterFill` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onCopperOxidize` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onCopperWax` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |
| `onWardenAngerChange` | `uint64_t` | `MantleGameplayEventCallback cb, MantleEventPriority priority, bool ignoreCancelled, void* userData` | - |

---

## Daftar Lengkap Event Structs

Daftar lengkap struct event C ABI dipisahkan menjadi 2 dokumen modular agar ringkas dibaca:
- [Event Structs — Part 1](events/event-structs-part1.md)
- [Event Structs — Part 2](events/event-structs-part2.md)

## Wrapper C++17 (`MantleAPI.hpp`)

### `class mantle::sdk::EventManager`

**Public Methods (33):**
```cpp
explicit EventManager(const MantleEventApi* api = nullptr) : api_(api);
bool unregister(uint64_t listenerId) const;
ScopedListener onTick(MantleTickCallback cb, void* userData = nullptr) const;
ScopedListener onPlayerJoin(MantlePlayerJoinCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const;
ScopedListener onPlayerChat(MantleChatCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
uint32_t registerCustomEvent(const std::string& eventName) const;
ScopedListener onCustomEvent(const std::string& eventName, MantleCustomEventCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
bool fireCustomEvent(const std::string& eventName, PayloadT& payload, bool* outCancelled = nullptr) const;
static PayloadT* extractCustomPayload(MantleCustomEvent* ev);
static const PayloadT* extractCustomPayload(const MantleCustomEvent* ev);
ScopedListener onPlayerKick(MantlePlayerKickCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedListener onServerTickEnd(MantleTickCallback cb, void* userData = nullptr) const;
ScopedListener onPlayerChunkChange(MantlePlayerChunkChangeCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const;
ScopedListener onInventoryClick(MantleInventoryClickCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedListener onInventoryDrag(MantleInventoryClickCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedListener onInventoryCreative(MantleInventoryCreativeCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedListener onPlayerArmSwing(MantlePlayerArmSwingCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedListener onPlayerClientLoadedWorld(MantlePlayerClientLoadedCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const;
ScopedListener onPlayerCommandSend(MantlePlayerCommandSendCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const;
ScopedListener onWeatherChange(MantleWeatherChangeCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const;
ScopedListener onEntitySpawn(MantleEntitySpawnCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const;
ScopedListener onEntityRemoveFromWorld(MantleEntityRemoveCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const;
ScopedListener onExplosionBlocks(MantleExplosionBlocksCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedListener onPlayerDeathMutable(MantlePlayerDeathMutableCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const;
ScopedListener onPlayerRespawnMutable(MantlePlayerRespawnMutableCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const;
ScopedListener onEntityKnockbackByEntity(MantleEntityKnockbackCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedListener onPlayerLogin(MantlePlayerLoginCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedListener onPlayerTeleport(MantlePlayerTeleportCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedListener onExplosionPrime(MantleExplosionPrimeCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedListener onLootGenerate(MantleLootGenerateCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, bool ignoreCancelled = false, void* userData = nullptr) const;
ScopedListener onPlayerDeathDrops(MantleDeathDropsCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const;
ScopedListener onEntityDeathDrops(MantleDeathDropsCallback cb, MantleEventPriority prio = MANTLE_PRIORITY_NORMAL, void* userData = nullptr) const;
const MantleEventApi* raw() const;
```

### `class mantle::sdk::ScopedListener`

**Public Methods (9):**
```cpp
ScopedListener() = default;
ScopedListener(const MantleEventApi* api, uint64_t id) : api_(api), id_(id);
ScopedListener(const ScopedListener&) = delete;
ScopedListener& operator=(const ScopedListener&) = delete;
ScopedListener(ScopedListener&& other) noexcept : api_(other.api_), id_(other.id_);
ScopedListener& operator=(ScopedListener&& other) noexcept;
void reset();
uint64_t id() const;
explicit operator bool() const;
```

---
[← Kembali ke Indeks](README.md)


---

## Permission, OP, Block-Granularity Movement & Container Transaction Events (Append-Only)

| Registrasi | Event Struct | Cancellable | Deskripsi |
|---|---|---:|---|
| `onPermissionChange` | `MantlePermissionChangeEvent` | Tidak | Dipicu saat permission attachment berubah (`setAttachmentPermission` / `unsetAttachmentPermission`). |
| `onPlayerOpChange` | `MantlePlayerOpChangeEvent` | Tidak | Dipicu saat status OP player berubah lewat `setOp`. |
| `onPlayerMoveBlock` | `MantlePlayerMoveEvent` | Ya | Dipicu hanya ketika koordinat blok integer (`floor(x/y/z)`) atau dimensi player berubah. |
| `onContainerTransaction` | `MantleContainerTransactionEvent` | Ya | Dipicu saat terjadi perubahan slot kontainer (`setContainerItem` / transaksi kontainer). |
| `onFakeEntityInteract` | `MantleFakeEntityInteractEvent` | Ya | Dipicu saat player berinteraksi/menyerang Fake NPC atau clickable hologram (`fakeEntityId < 0`). |
| `onBlockExplode` | `MantleBlockExplodeEvent` | Ya (Native 0-tick) | Dipicu saat blok meledak (bed di Nether/End atau respawn anchor di Overworld/End). |
| `getSyncCancellableEvents` | `size_t (MantleStringVisitorCallback, void*)` | — | Mengenumerasi daftar event yang memiliki native synchronous cancel hook aktif pada runtime. |

---

## Native 0-Tick Synchronous Cancellation (42 Event Aktif pada BDS `1.26.71`)

Event berikut mendukung pembatalan **0-tick sinkron** langsung di dalam detour hook native C++ (sebelum mutasi dunia/entity terjadi di BDS) dan dilaporkan secara jujur oleh `isEventSyncCancellable()` serta `getSyncCancellableEvents()`:

| Event | Hook Native BDS (`1.26.71`) |
|---|---|
| `onBlockBreak` | `GameMode::destroyBlock` |
| `onBlockPlace` | `GameMode::buildBlock` |
| `onPlayerInteractWithBlock` | `GameMode::useItemOn` |
| `onPlayerContainerOpen` | `GameMode::useItemOn` |
| `onBlockExplode` | `Level::explode` + `GameMode::useItemOn` |
| `onExplosion` | `Level::explode` |
| `onEntityInteract` | `GameMode::interact` |
| `onPlayerItemUse` | `GameMode::useItem` |
| `onPlayerAttackEntity` | `GameMode::_attack` |
| `onPlayerChat` | `ServerNetworkHandler::handleTextPacket` |
| `onEntityDamage` | `Mob::_hurt` / `Player::_hurt` |
| `onPlayerCommandPreprocess` | `MinecraftCommands::executeCommand` |
| `onEntityTarget` | `Mob::setTarget` |
| `onPlayerItemDrop` | `Player::drop` |
| `onPistonMove` | `PistonBlockActor::tick` |
| `onItemPickup` | `ItemActor::playerTouch` |
| `onBlockBurn` | `FireBlock::checkBurn` |
| `onFireSpread` | `FireBlock::tick` |
| `onLiquidFlow` | `LiquidBlockDynamic::_spread` |
| `onHopperTransfer` | `HopperSystem::tick` |
| `onEntitySpawn` | `Spawner::tickMobSpawning` |
| `onProjectileLaunch` | `GameMode::useItem` |
| `onPlayerBucketFill` | `GameMode::useItemOn` |
| `onPlayerBucketEmpty` | `GameMode::useItemOn` |
| `onPlayerItemFrameChange` | `GameMode::useItemOn` |
| `onHangingPlace` | `GameMode::useItemOn` |
| `onHangingBreak` | `GameMode::destroyBlock` + `GameMode::_attack` |
| `onPlayerArmorStandManipulate` | `GameMode::interact` |
| `onVehicleDamage` | `GameMode::_attack` |
| `onVehicleDestroy` | `GameMode::_attack` |
| `onPlayerTeleport` | `GameMode::useItem` |
| `onBlockDispense` | `DispenserBlock::dispenseFrom` |
| `onPlayerPortal` | `Player::changeDimension` |
| `onBlockSpread` | `GrassBlock::randomTick` |
| `onPressurePlatePush` | `BasePressurePlateBlock::entityInside` |
| `onTripWireTrip` | `TripWireBlock::entityInside` |
| `onBlockReceiveGameEvent` | `VibrationListenerSystem::tick` |
| `onFarmlandTrample` | `FarmBlock::transformOnFall` |
| `onLeavesDecay` | `LeafBlock::randomTick` |
| `onBlockGrow` | `CropBlock::grow` |
| `onBlockForm` | `LiquidBlock::onPlace` |
| `onBlockFade` | `IceBlock::randomTick` |

> **Catatan `MantlePlayerTeleportEvent::cause` (`MantleTeleportCause`):** `onPlayerTeleport` otomatis mengisi `MANTLE_TP_PLUGIN` (`players->teleport`), `MANTLE_TP_NETHER_PORTAL` / `MANTLE_TP_END_PORTAL` (perpindahan dimensi/portal), serta `MANTLE_TP_ENDER_PEARL` / `MANTLE_TP_CHORUS_FRUIT` (dengan pembatalan 0-tick native di `GameMode::useItem`).


---

## Wave 2 Fase W2-4: Async Pre-Login Deferral Tokens (Append-Only)

| Fungsi | Signature | Deskripsi |
|---|---|---|
| `deferPreLogin` | `uint64_t deferPreLogin(const char* playerName, uint32_t timeoutMs)` | Membuat token deferral async bounded (`100..30000 ms`) untuk validasi DB/auth/permission saat pre-login. |
| `completePreLogin` | `bool completePreLogin(uint64_t token, bool allow, const char* kickReason)` | Menyelesaikan deferral token; bila `allow == false`, player otomatis di-kick dengan `kickReason`. |
| `onPlayerInputPermissionChange` | `uint64_t onPlayerInputPermissionChange(MantlePlayerStateCallback cb, MantleEventPriority priority, void* userData)` | Dipicu saat kategori izin input player berubah (`world.afterEvents.playerInputPermissionCategoryChange`); `buttonFlags` berisi bit `MantleInputPermBit`, `newValue` berisi `1`/`0`, dan `statisticId` berisi nama kategori. |
