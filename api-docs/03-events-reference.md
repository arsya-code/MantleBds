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

### `struct MantleTickEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `uint64_t tickCount;` | - |
| `double   lastMspt;` | - |

### `struct MantlePlayerJoinEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int64_t     uniqueId;` | - |
| `uint64_t    runtimeId;` | - |

### `struct MantlePlayerQuitEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantlePlayerRespawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantlePlayerPreLoginEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* ipAddress;` | - |
| `int32_t     deviceOS;` | - |
| `const char* clientVersion;` | - |
| `bool        cancelled;` | - |
| `char        kickReason[256];` | - |
| `const char* uuid;` | - |
| `const char* deviceId;` | - |

### `struct MantleChatEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* senderName;` | - |
| `const char* senderXuid;` | - |
| `const char* message;` | - |
| `char        modifiedMessage[512];` | - |
| `bool        messageModified;` | - |
| `bool        cancelled;` | - |
| `char        recipients[64][64];` | daftar gamertag penerima jika recipientsModified == true |
| `size_t      recipientCount;` | - |
| `bool        recipientsModified;` | - |

### `struct MantlePlayerDeathEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* cause;` | - |
| `const char* killerName;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantlePlayerMoveEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      fromX;` | - |
| `double      fromY;` | - |
| `double      fromZ;` | - |
| `double      toX;` | - |
| `double      toY;` | - |
| `double      toZ;` | - |
| `bool        cancelled;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantleDimensionChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* fromDimension;` | - |
| `const char* toDimension;` | - |
| `double      toX;` | - |
| `double      toY;` | - |
| `double      toZ;` | - |
| `bool        cancelled;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantleCommandPreprocessEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `bool        isConsole;` | - |
| `const char* rawCommand;` | - |
| `bool        cancelled;` | - |

### `struct MantleBlockEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     x;` | - |
| `int32_t     y;` | - |
| `int32_t     z;` | - |
| `const char* blockId;` | - |
| `const char* itemId;` | - |
| `bool        cancelled;` | - |

### `struct MantlePistonMoveEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     pistonX;` | - |
| `int32_t     pistonY;` | - |
| `int32_t     pistonZ;` | - |
| `int32_t     attachedBlockCount;` | - |
| `bool        isExpanding;` | - |
| `bool        cancelled;` | - |

### `struct MantleExplosionEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* sourceTypeId;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `int32_t     impactedBlockCount;` | - |
| `bool        cancelled;` | - |

### `struct MantleEntityInteractEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* targetTypeId;` | - |
| `const char* targetName;` | - |
| `const char* itemId;` | - |
| `bool        cancelled;` | - |
| `int64_t     targetUniqueId;` | - |
| `uint64_t    targetRuntimeId;` | - |

### `struct MantleEntityDamageEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* victimTypeId;` | - |
| `const char* victimName;` | - |
| `const char* victimXuid;` | - |
| `const char* attackerTypeId;` | - |
| `const char* attackerName;` | - |
| `const char* attackerXuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `float       damage;` | dapat dimodifikasi oleh listener sebelum damage diterapkan |
| `const char* cause;` | - |
| `bool        cancelled;` | - |
| `int64_t     victimUniqueId;` | - |
| `uint64_t    victimRuntimeId;` | - |
| `int64_t     attackerUniqueId;` | - |
| `uint64_t    attackerRuntimeId;` | - |

### `struct MantleEntityDeathEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     uniqueId;` | - |
| `uint64_t    runtimeId;` | - |
| `const char* entityTypeId;` | - |
| `const char* entityName;` | - |
| `const char* killerTypeId;` | - |
| `const char* killerName;` | - |
| `const char* killerXuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* cause;` | - |

### `struct MantleMobSpawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*       entityTypeId;` | - |
| `const char*       dimension;` | - |
| `double            x;` | - |
| `double            y;` | - |
| `double            z;` | - |
| `bool              isNatural;` | - |
| `bool              cancelled;` | - |
| `int64_t           uniqueId;` | - |
| `uint64_t          runtimeId;` | - |
| `MantleSpawnReason spawnReason;` | - |

### `struct MantleItemUseEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* itemId;` | - |
| `bool        cancelled;` | - |

### `struct MantleItemStackRequestEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int32_t     actionType;` | - |
| `const char* itemId;` | - |
| `int32_t     count;` | - |
| `int32_t     srcContainerId;` | - |
| `int32_t     srcSlot;` | - |
| `int32_t     dstContainerId;` | - |
| `int32_t     dstSlot;` | - |
| `bool        cancelled;` | - |

### `struct MantleItemTransferEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* itemId;` | - |
| `int32_t     count;` | - |
| `bool        cancelled;` | - |

### `struct MantleContainerOpenEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     x;` | - |
| `int32_t     y;` | - |
| `int32_t     z;` | - |
| `const char* containerType;` | - |
| `const char* targetId;` | - |
| `bool        isEntityContainer;` | - |
| `bool        cancelled;` | - |

### `struct MantleProjectileHitEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* projectileTypeId;` | - |
| `const char* shooterName;` | - |
| `const char* shooterXuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* hitBlockId;` | - |
| `const char* hitEntityTypeId;` | - |
| `const char* hitEntityName;` | - |
| `int64_t     projectileUniqueId;` | - |
| `int64_t     hitEntityUniqueId;` | - |

### `struct MantleProjectileLaunchEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     projectileUniqueId;` | - |
| `const char* projectileTypeId;` | - |
| `int64_t     shooterUniqueId;` | - |
| `const char* shooterName;` | - |
| `const char* shooterXuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `bool        cancelled;` | - |

### `struct MantleEntityEffectEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `const char* playerName;` | - |
| `const char* effectId;` | - |
| `int32_t     durationTicks;` | - |
| `int32_t     amplifier;` | - |
| `bool        cancelled;` | - |

### `struct MantleLiquidFlowEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     fromX, fromY, fromZ;` | - |
| `int32_t     toX, toY, toZ;` | - |
| `const char* liquidBlockId;` | - |
| `bool        cancelled;` | - |

### `struct MantleHopperTransferEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     srcX, srcY, srcZ;` | - |
| `int32_t     dstX, dstY, dstZ;` | - |
| `const char* itemId;` | - |
| `int32_t     count;` | - |
| `bool        cancelled;` | - |

### `struct MantleEntityGriefEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `const char* blockId;` | - |
| `bool        cancelled;` | - |

### `struct MantleBlockChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `const char* oldBlockId;` | - |
| `const char* newBlockId;` | - |
| `int32_t     sourceX, sourceY, sourceZ;` | - |
| `bool        cancelled;` | - |

### `struct MantleFarmlandTrampleEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `const char* playerName;` | - |
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `bool        cancelled;` | - |

### `struct MantleSignChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `bool        backSide;` | - |
| `const char* oldText;` | - |
| `const char* newText;` | - |
| `char        modifiedText[512];` | - |
| `bool        textModified;` | - |
| `bool        cancelled;` | - |

### `struct MantleHeldSlotChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int32_t     previousSlot;` | - |
| `int32_t     newSlot;` | - |
| `bool        cancelled;` | - |

### `struct MantleGamemodeChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*    playerName;` | - |
| `const char*    xuid;` | - |
| `MantleGamemode oldGamemode;` | - |
| `MantleGamemode newGamemode;` | - |
| `bool           cancelled;` | - |

### `struct MantleCraftEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* recipeId;` | - |
| `const char* resultItemId;` | - |
| `int32_t     resultCount;` | - |
| `bool        cancelled;` | - |

### `struct MantleAnvilUseEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* baseItemId;` | - |
| `const char* materialItemId;` | - |
| `const char* resultItemId;` | - |
| `const char* renameText;` | - |
| `int32_t     xpCost;` | - |
| `bool        cancelled;` | - |

### `struct MantleChunkEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     chunkX;` | - |
| `int32_t     chunkZ;` | - |
| `bool        newlyGenerated;` | - |

### `struct MantleCustomEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* eventName;` | - |
| `uint32_t    eventTypeId;` | - |
| `const char* sourcePlugin;` | - |
| `void*       payload;` | - |
| `size_t      payloadSize;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerArmorChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*         playerName;` | - |
| `const char*         xuid;` | - |
| `MantleEquipmentSlot slot;` | - |
| `const char*         oldItemId;` | - |
| `const char*         newItemId;` | - |
| `bool                cancelled;` | - |

### `struct MantlePlayerToggleEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `bool        newState;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerAttackEntityEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int64_t     targetUniqueId;` | - |
| `const char* targetTypeId;` | - |
| `const char* targetName;` | - |
| `const char* itemId;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerBucketEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `const char* bucketItemId;` | - |
| `const char* blockId;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerPortalEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* fromDimension;` | - |
| `const char* toDimension;` | - |
| `double      x, y, z;` | - |
| `bool        cancelled;` | - |

### `struct MantleBlockRedstoneEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `const char* blockId;` | - |
| `int32_t     oldPower;` | - |
| `int32_t     newPower;` | - |

### `struct MantleStructureGrowEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `const char* species;` | - |
| `const char* playerName;` | NULL jika natural |
| `bool        cancelled;` | - |

### `struct MantleEntityTargetEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `int64_t     targetUniqueId;` | - |
| `const char* targetTypeId;` | - |
| `const char* targetPlayerName;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerFishEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*     playerName;` | - |
| `const char*     xuid;` | - |
| `MantleFishState state;` | - |
| `const char*     caughtItemId;` | - |
| `int64_t         caughtEntityUniqueId;` | - |
| `bool            cancelled;` | - |

### `struct MantlePlayerBedEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     bedX, bedY, bedZ;` | - |
| `bool        cancelled;` | - |

### `struct MantleResourcePackStatusEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*              playerName;` | - |
| `const char*              xuid;` | - |
| `MantleResourcePackStatus status;` | - |

### `struct MantleEntityTeleportEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `const char* fromDimension;` | - |
| `double      fromX, fromY, fromZ;` | - |
| `const char* toDimension;` | - |
| `double      toX, toY, toZ;` | - |
| `bool        cancelled;` | - |

### `struct MantleEntityMountEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     riderUniqueId;` | - |
| `const char* riderTypeId;` | - |
| `const char* riderPlayerName;` | - |
| `int64_t     vehicleUniqueId;` | - |
| `const char* vehicleTypeId;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerTradeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int64_t     villagerUniqueId;` | - |
| `const char* buyItemId;` | - |
| `int32_t     buyCount;` | - |
| `const char* sellItemId;` | - |
| `int32_t     sellCount;` | - |
| `bool        cancelled;` | - |

### `struct MantleVillagerReplenishEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t villagerUniqueId;` | - |
| `int32_t recipeIndex;` | - |
| `bool    cancelled;` | - |

### `struct MantlePacketEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int32_t        packetId;` | - |
| `const char*    playerName;` | - |
| `const char*    xuid;` | - |
| `const uint8_t* payload;` | - |
| `size_t         payloadSize;` | - |
| `bool           isOutgoing;` | - |
| `bool           cancelled;` | - |

### `struct MantleVirtualChestClickEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `uint64_t       chestId;` | - |
| `const char*    playerName;` | - |
| `const char*    xuid;` | - |
| `int32_t        slot;` | - |
| `int32_t        actionType;` | - |
| `MantleSlotItem clickedItem;` | - |
| `bool           cancelled;` | default true untuk menu GUI |

### `struct MantlePlayerKickEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* reason;` | - |
| `char        modifiedReason[256];` | - |
| `bool        reasonModified;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerChunkChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     fromChunkX;` | - |
| `int32_t     fromChunkZ;` | - |
| `int32_t     toChunkX;` | - |
| `int32_t     toChunkZ;` | - |
| `int64_t     uniqueId;` | - |

### `struct MantleInventoryClickEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int32_t     actionType;` | - |
| `const char* itemId;` | - |
| `int32_t     count;` | - |
| `int32_t     srcContainerId;` | - |
| `int32_t     srcSlot;` | - |
| `int32_t     dstContainerId;` | - |
| `int32_t     dstSlot;` | - |
| `bool        isDrag;` | - |
| `bool        cancelled;` | - |

### `struct MantleInventoryCreativeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* itemId;` | - |
| `int32_t     count;` | - |
| `int32_t     dstSlot;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerArmSwingEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int32_t     actionId;` | - |
| `uint64_t    entityRuntimeId;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerClientLoadedEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `uint64_t    runtimeId;` | - |

### `struct MantlePlayerCommandSendEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* commandName;` | - |
| `bool        hidden;` | set true untuk menyembunyikan command ini dari AvailableCommandsPacket |

### `struct MantleWeatherChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* dimension;` | - |
| `const char* oldWeather;` | - |
| `const char* newWeather;` | - |

### `struct MantleEntitySpawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     uniqueId;` | - |
| `const char* typeId;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |

### `struct MantleEntityRemoveEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     uniqueId;` | - |
| `const char* typeId;` | - |
| `const char* dimension;` | - |

### `struct MantleExplosionBlocksEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*     sourceTypeId;` | - |
| `const char*     dimension;` | - |
| `double          x;` | - |
| `double          y;` | - |
| `double          z;` | - |
| `MantleBlockPos* blocks;` | - |
| `size_t          blockCount;` | - |
| `bool            cancelled;` | - |

### `struct MantlePlayerDeathMutableEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |
| `const char* cause;` | - |
| `const char* killerName;` | - |
| `bool        keepInventory;` | - |
| `bool        keepXp;` | - |
| `char        modifiedDeathMessage[256];` | - |
| `bool        deathMessageModified;` | - |

### `struct MantlePlayerRespawnMutableEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `char        respawnDimension[32];` | - |
| `double      respawnX;` | - |
| `double      respawnY;` | - |
| `double      respawnZ;` | - |
| `bool        locationModified;` | - |

### `struct MantleEntityKnockbackEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     victimUniqueId;` | - |
| `const char* victimTypeId;` | - |
| `const char* victimName;` | - |
| `int64_t     attackerUniqueId;` | - |
| `const char* attackerTypeId;` | - |
| `float       dx;` | - |
| `float       dy;` | - |
| `float       dz;` | - |
| `bool        cancelled;` | - |

### `struct MantleLootGenerateEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*     lootTableId;` | - |
| `const char*     dimension;` | - |
| `double          x, y, z;` | - |
| `MantleSlotItem* items;` | - |
| `size_t          itemCount;` | - |
| `size_t          maxItems;` | - |
| `bool            cancelled;` | - |

### `struct MantlePlayerLoginEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* ipAddress;` | - |
| `int64_t     uniqueId;` | - |
| `uint64_t    runtimeId;` | - |
| `bool        cancelled;` | - |
| `char        kickReason[256];` | - |

### `struct MantlePlayerTeleportEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*         playerName;` | - |
| `const char*         xuid;` | - |
| `const char*         fromDimension;` | - |
| `double              fromX, fromY, fromZ;` | - |
| `char                toDimension[32];` | - |
| `double              toX, toY, toZ;` | - |
| `float               toYaw, toPitch;` | - |
| `MantleTeleportCause cause;` | - |
| `bool                cancelled;` | - |

### `struct MantleEntityPlaceEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* entityTypeId;` | - |
| `const char* dimension;` | - |
| `double      x, y, z;` | - |
| `bool        cancelled;` | - |

### `struct MantleHangingEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* hangingTypeId;` | "minecraft:painting" / "minecraft:item_frame" |
| `const char* dimension;` | - |
| `int32_t     x, y, z;` | - |
| `int32_t     face;` | - |
| `bool        cancelled;` | - |

### `struct MantleArmorStandManipulateEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*         playerName;` | - |
| `const char*         xuid;` | - |
| `int64_t             armorStandUniqueId;` | - |
| `MantleEquipmentSlot slot;` | - |
| `const char*         playerItemId;` | - |
| `const char*         armorStandItemId;` | - |
| `bool                cancelled;` | - |

### `struct MantleBlockPistonEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*           dimension;` | - |
| `int32_t               pistonX, pistonY, pistonZ;` | - |
| `int32_t               direction;` | 0=down,1=up,2=north,3=south,4=west,5=east |
| `const MantleBlockPos* movedBlocks;` | - |
| `size_t                movedBlockCount;` | - |
| `bool                  isSticky;` | - |
| `bool                  cancelled;` | - |

### `struct MantleEntityShootBowEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     shooterUniqueId;` | - |
| `const char* shooterTypeId;` | - |
| `const char* shooterName;` | - |
| `const char* bowItemId;` | - |
| `const char* projectileTypeId;` | - |
| `float       force;` | - |
| `bool        cancelled;` | - |

### `struct MantleItemSpawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* itemId;` | - |
| `int32_t     count;` | - |
| `const char* dimension;` | - |
| `double      x, y, z;` | - |
| `bool        cancelled;` | - |

### `struct MantleSpawnerSpawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t     entityUniqueId;` | - |
| `const char* entityTypeId;` | - |
| `const char* dimension;` | - |
| `int32_t     spawnerX, spawnerY, spawnerZ;` | - |
| `double      spawnX, spawnY, spawnZ;` | - |
| `bool        cancelled;` | - |

### `struct MantleItemFrameChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char*           playerName;` | - |
| `const char*           xuid;` | - |
| `const char*           dimension;` | - |
| `int32_t               x, y, z;` | - |
| `const char*           itemId;` | - |
| `MantleItemFrameAction action;` | - |
| `bool                  cancelled;` | - |

### `struct MantleExplosionPrimeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* sourceTypeId;` | - |
| `const char* dimension;` | - |
| `double      x, y, z;` | - |
| `float       radius;` | - |
| `bool        causesFire;` | - |
| `bool        cancelled;` | - |

### `struct MantlePlayerChunkEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int32_t     chunkX;` | - |
| `int32_t     chunkZ;` | - |

### `struct MantleDeathDropsEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `int64_t         entityUniqueId;` | - |
| `const char*     entityTypeId;` | - |
| `const char*     playerName;` | NULL jika bukan player |
| `const char*     dimension;` | - |
| `double          x, y, z;` | - |
| `MantleSlotItem* drops;` | - |
| `size_t          dropCount;` | - |
| `size_t          maxDrops;` | - |
| `int32_t         droppedExp;` | - |

### `struct MantlePluginStateChangeEvent`
> P1 Batch 5: Final Core C++ Pure Event Structs & Callbacks (API-U66, U252, U371, U409, U410)

| Deklarasi Field | Keterangan |
|---|---|
| `const char* pluginName;` | - |
| `const char* state;` | "enable" \| "disable" \| "reload" |

### `struct MantlePlayerPostRespawnEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `double      x;` | - |
| `double      y;` | - |
| `double      z;` | - |

### `struct MantleServerCommandEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* command;` | - |
| `char        modifiedCommand[512];` | - |
| `bool        commandModified;` | - |
| `bool        cancelled;` | - |

### `struct MantleServerLoadEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* loadType;` | "STARTUP" \| "RELOAD" |

### `struct MantlePlayerLevelChangeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* playerName;` | - |
| `const char* xuid;` | - |
| `int32_t     oldLevel;` | - |
| `int32_t     newLevel;` | - |

### `struct MantleServerListPingEvent`
> P1 Native Batch 5: MantleEventApi Native Events (39 items — 100% P1 Native Complete!)

| Deklarasi Field | Keterangan |
|---|---|
| `char    motd[256];` | - |
| `int32_t onlineCount;` | - |
| `int32_t maxPlayers;` | - |
| `bool    modified;` | - |

### `struct MantleP1NativeEvent`

| Deklarasi Field | Keterangan |
|---|---|
| `const char* actorName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int64_t     entityId;` | - |
| `int64_t     targetEntityId;` | - |
| `int32_t     x;` | - |
| `int32_t     y;` | - |
| `int32_t     z;` | - |
| `double      hitX;` | - |
| `double      hitY;` | - |
| `double      hitZ;` | - |
| `float       floatValue;` | - |
| `int32_t     intValue;` | - |
| `const char* stringValue;` | - |
| `const char* payloadJson;` | - |
| `bool        cancelled;` | - |

### `struct MantleGameplayEvent`
> Extended Gameplay Event, HTTP & Database Helper Types

| Deklarasi Field | Keterangan |
|---|---|
| `const char* actorName;` | - |
| `const char* xuid;` | - |
| `const char* dimension;` | - |
| `int64_t     entityId;` | - |
| `int64_t     targetEntityId;` | - |
| `int32_t     x;` | - |
| `int32_t     y;` | - |
| `int32_t     z;` | - |
| `double      hitX;` | - |
| `double      hitY;` | - |
| `double      hitZ;` | - |
| `float       floatValue;` | - |
| `int32_t     intValue;` | - |
| `int32_t     secondaryInt;` | - |
| `const char* stringValue;` | - |
| `const char* secondaryString;` | - |
| `const char* payloadJson;` | - |
| `bool        flag;` | - |
| `bool        cancelled;` | - |

---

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