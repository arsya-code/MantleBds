# Changelog MantleBDS

## [1.4.1] - 2026-12-31
### Optimasi Performa & Manajemen Server
- **Adaptive Dynamic View-Distance (Live Tanpa Restart):**
  - Menambahkan `core/optimizer/DynamicViewDistance.{h,cpp}` dengan hook native `ServerNetworkHandler::handleRequestChunkRadius` (terverifikasi 100% unik pada BDS `1.26.70–1.26.71`).
  - Otomatis menurunkan radius render chunk saat MSPT berada di zona **YELLOW** (`default=7`, `smp=6`, `anarchy=5`) / **RED** (`5`) setelah jeda stabilisasi 10 detik, lalu memulihkannya bertahap saat kembali ke **GREEN** (jeda 20 detik, ramah client HP tanpa spam reset).
  - Menambahkan command konsol live `mantle viewdistance <status|auto|on|off|5..32>` (alias `mantle vd`) serta toggle lengkap `dynamic_view_distance_*` di `mantle/config/optimizer.json`.
- **Preset Baru & Auto-Setup 1 Perintah:**
  - Merapikan preset ke `<default|smp|anarchy|vanilla>` dan menambahkan `mantle setup [default|smp|anarchy]` (otomatis backup & patch `server.properties` ke `snappy` + `view-distance`/`tick-distance` optimal + `web_viewer.bind_address = 0.0.0.0`) serta `mantle profiler port <port>`.
- **Hot-Path & Lock-Free Optimizations:**
  - Menambahkan *0-plugin fast-path* pada seluruh 26 hook gameplay, 18 hook packet (`RuntimeHooksPacketsRead.cpp`, termasuk `PlayerAuthInputPacket`), dan `Mob::_hurt`/`Player::_hurt`.
  - Mengubah statistik `PacketBridge::dispatchPacket` ke **lock-free atomic array** (512 slot) + zero-lock fast-path saat tidak ada packet listener aktif.
  - Optimasi `TpsMonitor` lock-free `O(1)`, `EarDistanceOptimizer` thread-local pool cache, `EntityOptimizer` ring array bebas alokasi, serta tuning `mimalloc` & `MemoryTrimmer` agar tidak memicu *stall* saat MSPT tinggi.
- **Perbaikan Jalur Asli `Spawner::tickMobSpawning` & Smart Mob-Spawn Throttle:**
  - Memperbaiki signature `Spawner::tickMobSpawning` ke jalur asli per-chunk per-tick `LevelChunk::tick -> level->getSpawner()->tick(...)` + auto-invalidasi `sig_cache.dat` lama, dilengkapi `mob_spawn_green_divisor` + Emergency Pause saat MSPT >= 55 ms dan Fast Far-Mob Despawn di `chunk_guard.js`.
- **Perbaikan Stabilitas:**
  - Memperbaiki parameter ke-7 (`firePosPtr`) pada hook `FireBlock::checkBurn` di BDS `1.26.71` (0 crash pada uji 50 bot).
- **Plugin API & WorldGen (Termasuk Wave 2–3):**
  - Total **1.512 fungsi API** lintas **27 domain** (`100.0%` C++17 SDK parity), **88 native hook aktif** (`Installed=88, Skipped=0, Failed=0`), **42 native sync-cancel events**, native wire packets (`BossEvent`, `UpdateAbilities`, `ChunkRadiusUpdated`, NPC/hologram multi-viewer), serta WorldGen `onQueryBiome`, `CustomBiomeSource`, dan Native Vanilla Beardifier pass.
- **Hasil Benchmark Live 50 Bot RTP (World Fresh, BDS 1.26.71):**
  - **MantleBDS v1.4.1** vs **Vanilla BDS 1.26.71**: **31.919 vs 24.958 chunks (+27,9%)**, **CPU Peak 436,0% vs 540,7% (-19,4%)**, **CPU Avg 302,6% vs 357,2% (-15,3%)**, **MSPT Avg 27,22 ms**, **TPS 20,00 solid (min 20,00)**, 50/50 bot bertahan tanpa crash.

## [Unreleased] - WorldGen Native Vanilla Beardifier & PostProcess Ordering Fix
### Diperbaiki & Ditambahkan
- **Native Vanilla Beardifier Pass di `loadChunk` (`core/worldgen/NativeBeardifier.h`, `NativeBeardifier.cpp`, `BdsAbiOffsets.h/.cpp`):**
  - Menambahkan resolver runtime fail-safe (tanpa AOB baru di `default_signatures.json`) terhadap `OverworldGeneratorMultinoise::prepareHeights` untuk `WorldGenerator::waitForStructureBlueprints`, **Jigsaw Beardifier** (`gatherJigsawBeard` + `jigsawBeardCompute`), dan **Legacy BeardAndShaver** (`Dimension::mBeardAndShaverStorage`).
  - Pada mode `MANTLE_WORLDGEN_REPLACE_VANILLA`, perencanaan struktur (`prepareStructureBlueprints` + `prepareStructureFeatureBlueprints`), sinkronisasi `waitForStructureBlueprints`, dan **Vanilla Beardifier pass** kini dijalankan sebelum `LevelChunk::setBlockVolume` & `changeState(Generating -> Generated)`:
    - Memahat rongga gua **Ancient City**, **Trial Chambers**, dan **Trail Ruins** secara native agar tidak terkubur di terrain custom.
    - Meratakan bukit dan membangun fondasi (*skirt* berumput) secara native di bawah **Village**, **Woodland Mansion**, **Pillager Outpost**, dan **Temple**.
    - Menghilangkan *race condition* blueprint async yang sebelumnya bisa membuat lokasi `/locate structure village` kosong tanpa bangunan.
    - *Fast-path skip* (0% overhead) pada chunk yang tidak beririsan dengan struktur (~95%+ chunk).
- **Urutan `postProcess` Vanilla Sebelum Dekorasi Plugin (`core/worldgen/WorldGenManager.h/.cpp`, `NativeWorldGenBridgeHooks.cpp`):**
  - `WorldGenerator::postProcessStructures` + `WorldGenerator::postProcessJigsaw` (+ `recomputeHeightMap`) kini dijalankan **sebelum** callback `onPlaceStructures` & `onPostProcess` milik plugin (pohon/flora), sehingga rumah Village tidak lagi membaca puncak kanopi pohon di heightmap dan tidak melayang.
- **Verifikasi:**
  - `NativeBeardifier` resolver terverifikasi 11/11 simbol tepat pada ELF64 `bedrock_server` `1.26.71`.
  - `./build.sh` (WSL): sukses (`0` error), `audit_api_domains.py --strict-ci`: PASS (`27/27` domain, `0` stub/silentTrue/orphan), `smoke_test_bds.sh --worldgen`: PASS (`Booted: 1`, `Failure Count: 0`).

## [Unreleased] - WorldGen CustomBiomeSource Proxy & `onQueryBiome` (Vanilla Structure ↔ Custom Biome Alignment)
### Ditambahkan
- **WorldGen Stateless Biome Query (`MantleBiomeQueryEvent` & `MantleWorldGenDescriptor::onQueryBiome`):**
  - Menambahkan struct append-only `MantleBiomeQueryEvent` dan callback `onQueryBiome` pada `MantleWorldGenDescriptor` ([WorldGen.h](sdk/include/mantle/c_api/WorldGen.h)), serta dispatch `WorldGenManager::dispatchBiomeQuery` & `hasBiomeQueryCallback`.
- **Native `CustomBiomeSource` Proxy & `WorldGenerator` Vtable Hooks (`core/worldgen/NativeWorldGenBridgeDetail.h` & `NativeWorldGenBridgeHooks.cpp`):**
  - Mengimplementasikan proxy 14-slot vtable `BiomeSource` BDS (`getBiome`, `containsOnly`, `getBiomeArea`, `hasById`, `hasByHashId`, + delegasi aman ke vanilla `BiomeSource`) yang thread-safe dan persisten per-dimensi.
  - Memasang runtime vtable hook pada `WorldGenerator::getBiomeSource()` (`slot[50]`), `WorldGenerator::getPreliminarySurfaceLevel()` (`slot[53]`), dan secondary vtable `IPreliminarySurfaceProvider` (`+0x70`, `slot[2]`) menggunakan offset di `BdsAbiOffsets.h` (tanpa AOB tambahan, otomatis fallback ke vanilla jika `onQueryBiome` tidak terdaftar).
  - Seluruh jalur — perencanaan struktur (`prepareStructureBlueprints` / `prepareStructureFeatureBlueprints`), loot `exploration_map` (Buried Treasure / Monument / Mansion), dan `/locate` — kini 100% sinkron dengan bioma & elevasi custom plugin.
- **Integrasi & Verifikasi Live Mojang BDS `1.26.71`:**
  - `WorldGenStarter` (`examples/worldgen_starter/WorldGenStarter.cpp`) diperbarui untuk memasang `onQueryBiome`.
  - Unit & integration test (`./build.sh --test`): PASS (`1512/1512` SDK parity & API-Docs coverage, `0` stub/silentTrue/orphan).
  - Live Mojang BDS `1.26.71` (uji A/B vanilla vs custom + verifikasi fisik chest): `getBiomeSource=OK, prelimSurface=OK`, `buried_treasure` & `monument` berpindah mengikuti bioma custom WWOO, `fill ... gold_block replace chest` di koordinat hasil `/locate structure buried_treasure` mengonfirmasi **`1 blocks filled`** (chest fisik benar-benar ada di tanda X), `0` crash (`Quit correctly`, exit `0`).

## [Unreleased] - Player Domain API Expansion (+28 Append-Only APIs/Events, Native Wire Abilities/ViewDistance & Internal Cache Hygiene)
### Ditambahkan
- **28 simbol append-only baru di 2 domain (`1484` → `1512` fungsi total, 27 domain, `100.0%` C++17, Multi-SDK & API-Docs parity):**
  - **`MantlePlayerApi` (+27):** `getEffects`, `isOnline`, `getOnlinePlayerCount`, `getViewDistance`, `getScale`, `isImmobile`, `isInvisible`, `getCompassTarget`, `isSleepingIgnored`, `isPlayerVisualFire`, `addTag`, `removeTag`, `hasTag`, `getTags`, `setVelocity`, `setRotation`, `damage`, `kill`, `setOnFire`, `extinguishFire`, `getPlayersInRadius`, `getNearestPlayer`, `broadcastActionBarExcept`, `broadcastTitleExcept`, `broadcastSoundExcept`, `kickAll`, `transferAll`.
  - **`MantleEventApi` (+1):** `onPlayerInputPermissionChange` (terhubung ke `world.afterEvents.playerInputPermissionCategoryChange` via `MANTLE_INSPECTOR_EVT_INPUT_PERM_CHANGE = 1 << 29`).
- **Native Wire Packet Delivery (`BedrockWirePackets`):**
  - `setViewDistance` kini mengirim `ChunkRadiusUpdatedPacket` (ID `70`) secara native ke klien online.
  - `setWalkSpeed` & `setFlySpeed` kini mengirim `UpdateAbilitiesPacket` (ID `187`, `AbilityData` + `AbilityLayer` Protocol `944`) secara native ke klien online.
  - `setVelocity` mengirim `SetActorMotionPacket` (ID `40`) dengan fallback JS Bridge `applyImpulse`.
- **Kebersihan Kode & Komentar Internal (`core/api/`):**
  - Seluruh cache/helper internal berlabel fase/batch (`batch2Cache`, `batch3Cache`, `p1NativePlayerCache`, `p1Batch3..5Cache`, `p1FinalCache`, dll.) diganti ke nama berbasis domain (`bridgeVitalsCache`, `entityExtrasCache`, `playerSessionCache`, `playerControlCache`, dll.) dan 7 komentar proses tersisa dibersihkan (`audit_comment_hygiene.py`: `0` flagged lines).
- **Verifikasi Live Mojang BDS `1.26.71` + Tier C Go Bot:**
  - `check_sdk_parity.py --check-docs`: `1512/1512 (100.0%)` C++17 SDK parity & `1512/1512 (100.0%)` API-Docs coverage.
  - `audit_api_contracts.py --strict-ci` & `audit_api_domains.py --strict-ci`: `0` stub, `0` silentTrue, `0` orphan event, `0` missing JS ops (`40/40`), `112/112` wired EventBus dispatches.
  - Strict Header Check (`gcc -std=c11 -Wall -Wextra -Werror` & `g++ -std=c++17 -Wall -Wextra -Werror`): `0` warning.
  - Headless Conformance (`dist/ApiConformance.mpl`): `PASS=126 FAIL=0 SKIP=0 TIMEOUT=0`.
  - Tier C Go Bot Conformance: `PASS=29 FAIL=0 SKIP=1 TIMEOUT=0`, **0 protocol disconnect** pada `ChunkRadiusUpdated`/`UpdateAbilities`/`SetActorMotion`, `Failure Count: 0 | Result: PASS`.

## [Unreleased] - Plugin Ecosystem API Gap Wave 3 (Selected Primitives: +21 Append-Only APIs, Multi-Viewer NPC/Hologram Wire Packets & Native Sync-Cancel 26 -> 42)
### Ditambahkan
- **21 fungsi append-only baru di 5 domain + 1 struct baru `MantleFakeEntityInfo` (`1463` → `1484` fungsi total, 27 domain, `100.0%` C++17, Multi-SDK & API-Docs parity):**
  - **`MantlePlayerApi` (+7):** `getHiddenPlayersFor`, `getViewersHidingPlayer`, `broadcastToastExcept`, `getOfflinePlayerArmor`, `setOfflinePlayerArmor`, `getOfflinePlayerOffhand`, `setOfflinePlayerOffhand`.
  - **`MantleWorldApi` (+10):** `setContainerItems` (atomic batch write + `world_op:set_container_batch`), `spawnParticleExcept`, `getFakeEntityInfo` (`MantleFakeEntityInfo`), `setFakeEntityNameTag`, `setFakePlayerCape`, `setFakeEntityVelocity` (`SetActorMotionPacket` ID 40), `playFakeEntityHurt` (`ActorEventPacket` ID 27), `showFakeEntityTo`, `hideFakeEntityFrom`, `updateFakeItemEntity` (anti-flicker `AddItemActor` / metadata update).
  - **`MantleEntityApi` (+2):** `setFloatingTextScale`, `setFloatingTextClickable` (`SetActorDataPacket` keys `38`, `53`, `54` terhubung ke `onFakeEntityInteract`).
  - **`MantleUiApi` (+1):** `openPlayerArmorView` (virtual mirror 27-slot untuk armor 0..3 + offhand slot 4).
  - **`MantleServiceApi` (+1):** `getServiceLeaseCount` (delegasi ke `ServiceRegistry::activeLeaseCount`).
- **Ekspansi Native 0-Tick Sync-Cancel Tier 1 + Tier 2 (`26` → `42` event aktif, `EXACT=61, RECOVERED_REL32=1, FAIL=0` pada BDS `1.26.71`):**
  - **Tier 1 (+5 pada hook `GameMode::*`):** `onHangingBreak`, `onPlayerArmorStandManipulate`, `onVehicleDamage`, `onVehicleDestroy`, `onPlayerTeleport`.
  - **Tier 2 (+11 AOB ELF64 terkalibrasi `unique=1` di `signatures/default_signatures.json`):** `DispenserBlock::dispenseFrom` (`onBlockDispense`), `Player::changeDimension` (`onPlayerPortal`), `GrassBlock::randomTick` (`onBlockSpread`), `BasePressurePlateBlock::entityInside` (`onPressurePlatePush`), `TripWireBlock::entityInside` (`onTripWireTrip`), `VibrationListenerSystem::tick` (`onBlockReceiveGameEvent`), `FarmBlock::transformOnFall` (`onFarmlandTrample`), `LeafBlock::randomTick` (`onLeavesDecay`), `CropBlock::grow` (`onBlockGrow`), `LiquidBlock::onPlace` (`onBlockForm`), dan `IceBlock::randomTick` (`onBlockFade`).
  - Seluruh 42 event dilaporkan secara jujur oleh `isEventSyncCancellable` & `getSyncCancellableEvents` berdasarkan flag hook native aktif; hanya `onEntityGrief`/`onEntityChangeBlock` (Enderman/mob grief goals) yang tetap jujur `false`.
- **Verifikasi Live Mojang BDS `1.26.71` + Tier C Go Bot:**
  - `check_sdk_parity.py --check-docs`: `1484/1484 (100.0%)` C++17 SDK parity & `1484/1484 (100.0%)` API-Docs coverage.
  - `audit_api_contracts.py --strict-ci` & `audit_api_domains.py --strict-ci`: `0` stub, `0` silentTrue, `0` orphan event, `0` missing JS ops (`44/44`), `100.0%` combined test coverage (`1484/1484`).
  - Headless Conformance: `PASS=124 FAIL=0 SKIP=0 TIMEOUT=0`.
  - Tier C Go Bot Conformance (`gophertunnel v1.64.1`): `PASS=28 FAIL=0 SKIP=1 TIMEOUT=0`, **0 protocol disconnect**, `Failure Count: 0 | Result: PASS`.

## [Unreleased] - Plugin Ecosystem API Gap Wave 2 (Fase W2-4: +5 Advanced Server Primitives — Virtual Anvil Input, Vanilla Command Override & Async Pre-Login Deferral)
### Ditambahkan
- **5 fungsi append-only baru di 3 domain (`1458` → `1463` fungsi total, 27 domain, `100.0%` C++17, Multi-SDK & API-Docs parity):**
  - **`MantleUiApi` (+1):** `openAnvilInput` (`MantleAnvilInputCallback` — membuka Virtual Anvil `ContainerOpenPacket` tipe `ANVIL = 5` dengan callback submit teks).
  - **`MantleCommandApi` (+2):** `setVanillaCommandPermission`, `unregisterVanillaCommand` (override izin & blokir command vanilla BDS tanpa mutasi memori `CommandRegistry`).
  - **`MantleEventApi` (+2):** `deferPreLogin`, `completePreLogin` (bounded async pre-login deferral token `100..30000 ms` dengan auto-kick bila ditolak).
- **Verifikasi Live Mojang BDS `1.26.71` + Tier C Go Bot:**
  - `MockBDS LULUS`, `1463/1463 (100.0%)` C++17 SDK parity & API-docs coverage, `cargo check` Rust SDK lulus, `0` stub, `0` silentTrue, `0` orphan event.
  - Headless Conformance: `PASS=118 FAIL=0 SKIP=0 TIMEOUT=0`.
  - Tier C Go Bot Conformance: `PASS=27 FAIL=0 SKIP=1 TIMEOUT=0`, `Failure Count: 0 | Result: PASS`.

## [Unreleased] - Plugin Ecosystem API Gap Wave 2 (Fase W2-3: +7 Native 0-Tick Sync-Cancel Events -> 26 Total)
### Ditambahkan
- **Ekspansi Native 0-Tick Sync-Cancel (`19` → `26` event aktif)** berbasis hook ELF64 terverifikasi (`EXACT=50, RECOVERED_REL32=1, FAIL=0` pada BDS `1.26.71`) tanpa menambah risiko offset ABI baru:
  - `onHopperTransfer` (pre-call 0-tick cancel pada `HopperSystem::tick` di `core/hooks/RuntimeHooksEcsOpt.cpp`).
  - `onEntitySpawn` (pre-call 0-tick cancel natural mob spawning pada `Spawner::tickMobSpawning` di `core/hooks/RuntimeHooksEcsOpt.cpp`).
  - `onProjectileLaunch` (0-tick cancel lempar/tembak proyektil pada `GameMode::useItem` di `core/hooks/RuntimeHooksGameplay.cpp`).
  - `onPlayerBucketFill`, `onPlayerBucketEmpty`, `onPlayerItemFrameChange`, dan `onHangingPlace` (0-tick cancel pada `GameMode::useItemOn` di `core/hooks/RuntimeHooksGameplay.cpp`).
- **Introspeksi Jujur (`BridgeEventsCore.cpp`):** `isEventSyncCancellable` & `getSyncCancellableEvents` diperbarui dan hanya melaporkan event aktif bila hook nativenya benar-benar terpasang.
- **Verifikasi Live Mojang BDS `1.26.71` + Tier C Go Bot:** `Headless PASS=115 FAIL=0 TIMEOUT=0` (`syncCnt >= 26`), `Tier C PASS=27 FAIL=0 TIMEOUT=0`, `Failure Count: 0 | Result: PASS`.

## [Unreleased] - Plugin Ecosystem API Gap Wave 2 (Fase W2-2: Native Wire-Packet Delivery Upgrade — Bedrock `1.26.71` / Protocol `944`)
### Ditambahkan & Di-upgrade
- **Modul Encoder Wire-Packet Native Baru (`core/packets/BedrockWirePackets.{h,cpp}`)** berbasis `NativePacketSender::sendRawPacketToPlayer` / `broadcastRawPacket` dengan tata letak bit-exact Bedrock `1.26.71` (Protocol `944`, terverifikasi terhadap `gophertunnel v1.64.1`):
  - **W2-2.1 Native BossBar (`BossEventPacket` ID 74):** `apiSetBossBar`, `apiRemoveBossBar`, `apiSetBossBarOverlay` kini mengirim paket `BossEvent` asli (`SHOW`, `HIDE`, `TEXTURE` dengan `color` & `overlay` native, fallback ke `titleraw` hanya bila tidak ada sesi native).
  - **W2-2.2 Fake Blocks (`UpdateBlockPacket` ID 21):** `apiSendFakeBlocksScoped`, `apiClearFakeBlockAt`, `apiClearFakeBlocksScoped` kini mengirim `UpdateBlockPacket` ke viewer.
  - **W2-2.3 Per-Viewer NameTag (`SetActorDataPacket` ID 39):** `apiSetNameTagFor` dan `apiClearNameTagFor` kini mengirim metadata `EntityDataKeyName` (4) + `EntityDataKeyAlwaysShowNameTag` (81) per-viewer.
  - **W2-2.4 Fake Entity / Fake Player / Fake Item / Hologram (`PacketBridge`):** mengirim `AddActorPacket` (13), `AddItemActorPacket` (15), `SetActorDataPacket` (39), `MoveActorAbsolutePacket` (18), `AnimatePacket` (44), dan `RemoveActorPacket` (14).
  - **W2-2.5 Virtual Chest & Inventory Mask (`PacketBridge` + `BridgePlayerPart4`):** mengirim `BlockActorDataPacket` (56, NetworkLittleEndian NBT judul chest) + `ContainerOpenPacket` (46) + `InventoryContentPacket` (49) + `InventorySlotPacket` (50) + `ContainerClosePacket` (47), serta `InventoryContentPacket` kosong (`WindowIDInventory = 0`, 36 slot) untuk `setInventoryHidden(true)`.
- **Verifikasi Live Mojang BDS `1.26.71` + Tier C Go Bot (`gophertunnel v1.64.1`):**
  - Headless Conformance: `PASS=115 FAIL=0 SKIP=0 TIMEOUT=0`.
  - Tier C Player Conformance (termasuk `wave2W22WirePacketDeliveryLive`): `PASS=27 FAIL=0 SKIP=1 TIMEOUT=0`, **0 protocol disconnect**.

## [Unreleased] - Plugin Ecosystem API Gap Wave 2 (Fase W2-1: +41 Append-Only Core, Item/Book/Shulker, UUID, Block-State Batch & Symmetry APIs)
### Ditambahkan
- **41 fungsi append-only baru di 6 domain (`1417` → `1458` fungsi total, 27 domain, `100.0%` C++17 & Multi-SDK parity):**
  - **`MantlePlayerApi` (+17):** `getUuidByName`, `getNameByUuid`, `getXuidByUuid`, `getIpBanList`, `unbanIp`, `getOfflinePlayerState` (`MantleOfflinePlayerState`), `getSlotItemLore`, `setSlotItemLore`, `getSlotItemEnchants`, `setSlotItemEnchants`, `setSlotItemDurability`, `getItemMaxDurability`, `getBookContents`, `setBookContents`, `getShulkerBoxItems`, `setShulkerBoxItems`, `broadcastMessageExcept`.
  - **`MantleWorldApi` (+10):** `getBlockStatesInBoxSync` (`MantleBlockStateSample`), `getBiomesInChunkSync`, `exportSchematicBytes`, `setFakePlayerSkin`, `setFakeEntityFlags` (`MantleFakeEntityFlags`), `setFakeEntityPassenger`, `getFakeEntityIds`, `clearFakeEntities`, `clearPluginFakeEntities`, `playSoundAtExcept`.
  - **`MantleEntityApi` (+3):** `getFloatingTextInfo` (`MantleFloatingTextInfo`), `listFloatingTexts`, `clearPluginFloatingTexts`.
  - **`MantlePermissionApi` (+1):** `registerContextualProvider` (`MantleContextualPermissionProvider` — evaluasi konteks native sebelum fallback string).
  - **`MantleScoreboardApi` (+5):** `updateSidebarTitle`, `setBelowNameFor`, `clearBelowNameFor`, `setListScoreFor`, `clearListScoreFor`.
  - **`MantleUiApi` (+5 + Append-Only Event):** `getOpenVirtualChestId`, `isVirtualChestOpen`, `hasBossBar`, `getPlayerBossBars`, `setBossBarOverlay` (`MantleBossBarOverlay`), serta append-only `clickType` (`MantleClickType`) & `cursorItem` pada `MantleVirtualChestClickEvent`.
- **Verifikasi Lengkap:**
  - C11 (`gcc -std=c11 -Wall -Wextra -Werror`) & C++17 (`g++ -std=c++17 -Wall -Wextra -Werror`) 0 warning, `cargo check` Rust SDK lulus.
  - Audit 27 domain (`1458/1458 = 100.0%`, `0` stub, `0` silent no-op, `0` orphan event, `100.0%` combined test coverage).
  - **Live Mojang BDS (`1.26.71`) Conformance + Tier C Go Bot:** `Headless PASS=109 FAIL=0 TIMEOUT=0`, `Tier C PASS=25 FAIL=0 TIMEOUT=0`, `Failure Count: 0 | Result: PASS`.

## [Unreleased] - Plugin Ecosystem API Gap Closure (Fase 3B: +8 Native 0-Tick Sync-Cancel Hooks & `teleportCause`)
### Ditambahkan
- **8 Native 0-Tick Sync-Cancel Detour Hooks baru pada BDS `1.26.71`** (seluruh AOB terverifikasi `unique=1` via `scripts/bds_audit_signatures.py` — `EXACT=50, RECOVERED_REL32=1, FAIL=0`, dan seluruh offset terpusat di `core/hooks/BdsAbiOffsets.h`):
  - `Mob::setTarget` (`onEntityTarget` — 0-tick cancel mob targeting).
  - `Player::drop` (`onPlayerItemDrop` — 0-tick cancel item drop dengan `itemStackCountOffset`).
  - `Level::explode` (`onExplosion` & `onBlockExplode` — 0-tick cancel seluruh ledakan TNT/Creeper/End Crystal/Bed/Wither/Script API).
  - `PistonBlockActor::tick` (`onPistonMove` — 0-tick cancel piston extend/retract dengan `blockActorPosOffset`, `pistonIsStickyOffset`, `pistonNewStateOffset`).
  - `ItemActor::playerTouch` (`onItemPickup` — 0-tick cancel item pickup dengan `itemActorItemOffset`, `itemActorThrowTimeOffset`, `itemActorPickupDelayOffset`).
  - `FireBlock::checkBurn` (`onBlockBurn` — 0-tick cancel blok terbakar api pada koordinat `(x, y, z)` persis).
  - `FireBlock::tick` (`onFireSpread` — 0-tick cancel penyebaran api dengan `queuedTickEventPosOffset`).
  - `LiquidBlockDynamic::_spread` (`onLiquidFlow` — 0-tick cancel aliran air/lava).
- **Propagasi `MantleTeleportCause` Lengkap:** `onPlayerTeleport` kini otomatis membedakan `MANTLE_TP_PLUGIN`, `MANTLE_TP_NETHER_PORTAL`, `MANTLE_TP_END_PORTAL` (di `ConsoleBridgeParserEvents.cpp`), serta `MANTLE_TP_ENDER_PEARL` dan `MANTLE_TP_CHORUS_FRUIT` dengan native 0-tick cancel di `hookGameModeUseItem` (`RuntimeHooksGameplay.cpp`).
- **Cakupan Native 0-Tick Sync-Cancel (`getSyncCancellableEvents`):** meningkat dari 9 → **19 event aktif** (`Active Hooks: 76` pada Live Mojang BDS `1.26.71`).
- **Verifikasi Live Mojang BDS (`1.26.71`):** `Headless PASS=109 FAIL=0 TIMEOUT=0`, `Tier C Go Bot PASS=25 FAIL=0 TIMEOUT=0`, `Failure Count: 0 | Result: PASS`.

## [Unreleased] - Plugin Ecosystem API Gap Closure (Fase 3: WorldEdit Fast-Batch, Offline Inventory & Native Sync-Cancel)
### Ditambahkan
- **`MantleWorldApi` (+3):** `setBlocksBatchWithFlags` (`MantleBlockUpdateFlags` termasuk `MANTLE_BLOCK_UPDATE_NONE` / NO_PHYSICS), `regenerateChunk`, `flushChunkToViewers`.
- **`MantlePlayerApi` (+5 Safe Offline Inventory/EnderChest Queue):** `getOfflinePlayerInventory`, `setOfflinePlayerInventory`, `getOfflinePlayerEnderChest`, `setOfflinePlayerEnderChest`, `hasPendingOfflineInventory` (menggunakan persistent snapshot + pending-sync queue di `CoreDataStore`, 0 risiko korupsi LevelDB BDS).
- **`MantleEventApi` (+2 + Native 0-Tick Sync-Cancel):**
  - `onBlockExplode` (`MantleBlockExplodeEvent` untuk bed/respawn anchor) dan `getSyncCancellableEvents` (introspeksi jujur daftar event sync-cancellable aktif).
  - Native 0-tick synchronous cancel untuk `onPlayerContainerOpen` dan `onBlockExplode` langsung di `GameMode::useItemOn` (`RuntimeHooksGameplay.cpp`), memperluas cakupan native sync-cancel menjadi **11 event aktif**.
- **Multi-SDK Parity & Verifikasi Live Mojang BDS (`1.26.71`):**
  - Disinkronkan ke C ABI, C++17 RAII (`1417/1417 = 100.0%`), Rust (`rustc --edition 2021 --crate-type lib`), Zig (`mantle.zig`), TypeScript/JS (`mantle_js`), dan Lua (`mantle_lua`).
  - Lulus audit 27 domain (`0` stub, `0` silent no-op, `0` orphan event `111/111` wired, `100.0%` combined coverage) dan **Live Mojang BDS Conformance + Tier C Go Bot** (`Headless PASS=109 FAIL=0 TIMEOUT=0`, `Tier C PASS=25 FAIL=0 TIMEOUT=0`).

## [Unreleased] - Plugin Ecosystem API Gap Closure (Fase 2: 18 Append-Only APIs + EnderChest Fix)
### Ditambahkan & Diperbaiki
- **`MantleWorldApi` (+7 Fake NPC & Hologram Item):** `spawnFakePlayer` (`MantleFakePlayerConfig`), `setFakeEntityEquipment`, `setFakeEntityPose`, `setFakeEntityScale`, `setFakeEntityHeadYaw`, `animateFakeEntity`, `spawnFakeItemEntity`.
- **`MantleEventApi` (+1):** `onFakeEntityInteract` (`MantleFakeEntityInteractEvent`, `MantleFakeEntityAction`) untuk interaksi klik/serang pada Fake NPC & clickable hologram.
- **`MantlePlayerApi` (+10 + Fix No-Op):**
  - Per-viewer nametag: `setNameTagFor`, `clearNameTagFor`, `getNameTagFor`.
  - AuthMe pre-login inventory mask: `setInventoryHidden`, `isInventoryHidden`.
  - **Fix `apiOpenEnderChest` no-op** (kini membuka virtual EnderChest mirror + sinkronisasi `MANTLE_INV_ENDERCHEST`) + `getEnderChestSlot`, `setEnderChestSlot`, `getEnderChestContents`, `setEnderChestContents`, `clearEnderChest`.
- **Multi-SDK Parity & Verifikasi Live Mojang BDS (`1.26.71`):**
  - Disinkronkan ke C ABI, C++17 RAII (`1407/1407 = 100.0%`), Rust (`rustc --edition 2021 --crate-type lib` lulus), Zig (`mantle.zig`), TypeScript/JS (`mantle_js`), dan Lua (`mantle_lua`).
  - Lulus audit 27 domain (`0` stub, `0` silent no-op, `0` orphan event `110/110` wired, `100.0%` combined coverage) dan **Live Mojang BDS Conformance + Tier C Go Bot** (`Headless PASS=106 FAIL=0 TIMEOUT=0`, `Tier C PASS=25 FAIL=0 TIMEOUT=0`).

## [Unreleased] - Plugin Ecosystem API Gap Closure (Fase 1: 35 Append-Only APIs)
### Ditambahkan
- **`MantleWorldApi` (+7):** `getBlocksInBoxSync`, `getBlocksBatchSync`, `exportStructureNbt`, `importStructureNbt` (binary `.mcstructure` berbasis `NbtEngine`), `clearFakeBlockAt`, `sendFakeBlocksScoped`, `clearFakeBlocksScoped`.
- **`MantlePlayerApi` (+7):** `teleportAsync` (preload chunk + callback), `canSeePlayer`, `canSeeEntity`, `isPlayerListed`, `getOfflinePlayerLocation`, `getBanInfo` (`MantleBanInfo`), `getKnownPlayers`.
- **`MantlePermissionApi` (+1) & `MantleEventApi` (+4):** `hasPermissionInContext` (`MantlePermissionContext`), `onPermissionChange`, `onPlayerOpChange`, `onPlayerMoveBlock`, `onContainerTransaction`.
- **`MantleScoreboardApi` (+6):** `setTeamPrefix`, `setTeamSuffix`, `setTeamFriendlyFire`, `setTeamOptions`, `getTeamOptions` (`MantleTeamOptions`), `setSidebarWithScores` (`MantleSidebarEntry`).
- **`MantleEntityApi` (+4):** `moveFloatingText`, `showFloatingTextTo`, `hideFloatingTextFrom`, `updateFloatingTextFor`.
- **`MantleUiApi` (+6):** `updateVirtualChestSlots`, `updateVirtualChestTitle`, `getVirtualChestSlot`, `openContainerSilently`, `openPlayerInventory`, `openPlayerEnderChest`, serta enum `MantleClickType`.
- **Multi-SDK Parity & Verifikasi Live Mojang BDS (`1.26.71`):**
  - Disinkronkan ke C ABI, C++17 RAII (`1389/1389 = 100%`), Rust (`ffi.rs`), Zig (`mantle.zig`), TypeScript/JS (`mantle_js`), dan Lua (`mantle_lua`).
  - Lulus kompilasi C11 & C++17 (`-Wall -Wextra -Werror`), audit 27 domain (`0` stub, `0` silent no-op, `0` orphan event, `100.0%` combined coverage), serta **Live Mojang BDS Conformance + Tier C Go Bot** (`Headless PASS=104 FAIL=0 TIMEOUT=0`, `Tier C PASS=25 FAIL=0 TIMEOUT=0`).

## [Unreleased] - MantleAPI v1 Gap Closure (30 Append-Only APIs)
### Ditambahkan
- **`MantleNbtApi` (+8 Pure C++):** `listKeys`, `getTagType`, `setBool`, `getBool`, `setByteArray`, `getByteArray`, `setCompound`, dan `getCompound` (pada C ABI, `NbtManager`/`ScopedNbt`, Rust, Zig, JS/TS, dan Lua).
- **`MantleCryptoApi` (+5 Pure C++):** `base64UrlEncode`, `base64UrlDecode`, `hexEncode`, `hexDecode`, dan `pbkdf2Sha256` (RFC 4648 / RFC 2898, pada C ABI, `CryptoManager`, Rust, Zig, JS/TS, dan Lua).
- **Simetri & Inspeksi 6 Domain (+17):**
  - `Command`: `unregisterConsole`, `unregisterDynamicTabComplete`, `getCommandCooldown`.
  - `Scoreboard`: `clearListScore`, `getTeamList`, `getPlayerTeam`.
  - `World`: `getAntiXrayConfig`, `isAutoSaveEnabled`.
  - `HttpServer`: `getBindAddress`, `isAuthEnabled`.
  - `Entity`: `getScoreboardTags`.
  - `Player`: `getInputPermissions`, `isPlayerFireImmune`, `isPlayerFreezeImmune`, `getPlayerRegenMultiplier`, `getPlayerMaxAir`, `getCameraTargetEntity`.
- **Verifikasi Live Mojang BDS (`1.26.71.1`):** Seluruh 30 API baru diuji roundtrip 1-per-1 pada `ApiConformance.mpl` + Tier C Go Bot (`0` failure, `0` timeout), dan `check_sdk_parity.py` lulus `1354/1354 (100.0%)`.

## [Unreleased] - Paper-Style Native Synchronous Event Cancellation
### Ditambahkan
- **7 Native Synchronous Cancel Hooks (`core/hooks/RuntimeHooksGameplay.cpp`, teraudit pada BDS `1.26.71.1` ELF64):**
  - `GameMode::destroyBlock` (`onBlockBreak`), `GameMode::buildBlock` (`onBlockPlace`), `GameMode::useItem` (`onPlayerItemUse`), `GameMode::useItemOn` (`onPlayerInteractWithBlock`), `GameMode::interact` (`onEntityInteract`), `GameMode::_attack` (`onPlayerAttackEntity`), dan `ServerNetworkHandler::handleTextPacket` (`onPlayerChat`).
  - Menetapkan `ev->cancelled = true` di dalam callback plugin kini langsung membatalkan eksekusi asli BDS secara sinkron (0-tick), dan otomatis menonaktifkan bit duplikat pada `addons/mantle_inspector` untuk mencegah double-fire.
- **API Introspeksi Cancel (`MantleEventApi::isEventSyncCancellable`):** Menambahkan fungsi append-only `isEventSyncCancellable(const char* eventName)` pada C ABI & C++17 RAII `EventManager` agar plugin dapat memverifikasi secara runtime apakah suatu event memiliki native synchronous cancel aktif.
- **ABI Offsets (`BdsAbiOffsets.h`):** Menambahkan `gameModePlayerOffset`, `actorDimensionOffset`, `textPacketPayloadOffset`, dan `textPacketPayloadDiscOffset` (teraudit dari disassembly ELF64 BDS `1.26.71.1`).

## [Unreleased] - API Reliability 100% (`Fase R3c + R2b + R5`)
### Ditambahkan & Diperkuat
- **100% Wired EventBus (`105/105`, `0` Orphan Events — Fase R2b):**
  - Men-wire seluruh 20 `orphan_events` tersisa secara nyata dengan predicate zero-overhead (`has*Listeners()`):
    - `ConsoleInterceptor.cpp`: `PlayerArmorStandManipulate`, `PlayerItemFrameChange`, `LootGenerate`, `EntityTarget`, `EntityGrief`, `SpawnerSpawn` (via native `BlockSource::getBlock`).
    - `RuntimeHooks.cpp`: `PlayerCraft`, `AnvilUse`, `PlayerTrade` (via `ItemStackRequestPacket::_read` + konteks kontainer), `HopperTransfer` (`HopperSystem::tick`), `VillagerReplenishTrade` (`DwellerSystem::tick`), serta 9 event transisi blok (`LiquidFlow`, `FireSpread`, `BlockBurn`, `FarmlandTrample`, `LeavesDecay`, `BlockFade`, `BlockForm`, `BlockGrow`, `StructureGrow`) via read-only `UpdateBlockPacket::write` (ID 21) + bounded 4096-entry cache.
  - Mengaktifkan bitmask JS Bridge yang sesuai di `EventBus::getInspectorEventMask()` + `syncInspectorEventMask()` di `PluginApiBridge.cpp`.
- **100% Combined API Conformance Coverage (`1.323/1.323` — Fase R5):**
  - Menambahkan `TierA.CoreUnsafeAndEventsR5` & `Players.extendedR5` di `tests/api_conformance_plugin.cpp` sehingga cakupan gabungan mencapai `1.323/1.323 (100.0%)` lintas 27 domain (`1.121/1.323 = 84.7%` live-BDS).
  - Mengencangkan CI ratchet pada `scripts/audit_api_contracts.py` & `scripts/audit_api_domains.py` (`MAX_ORPHAN_EVENTS=0`, `MIN_COMBINED_COVERED=1323`).
- **Interactive Teleport Polling (Fase R3c):** Mengubah `TierC.Player.VerifyAndCleanup` menjadi `addPollingStep` untuk menghilangkan flakey teleport lintas chunk via NetherNet pada client Bedrock 1.26.7x asli.

## [1.4.0] - 2026-12-24

### Ditambahkan (Performa & Diagnostik v1.4.0)
- **Bundled Microsoft `mimalloc v2.1.7` (MIT) & Dual-Allocator `MemoryTrimmer`:**
  - `libmimalloc.so` (`~180 KB`, lock-free multi-thread heap) dikompilasi dan dibundel otomatis dalam paket rilis `v1.4.0`.
  - `launcher/main.cpp` otomatis melakukan `LD_PRELOAD` `libmimalloc.so` sebelum `mantle.so` saat `memory_trim.allocator: "auto"` (default), dengan fallback aman ke `glibc` bila file tidak ada (dapat di-override via `MANTLE_ALLOCATOR=glibc`).
  - `MemoryTrimmer` mendeteksi `mimalloc` secara dinamis via `dlsym("mi_collect")`, memanggil `mi_collect(true)` saat trim memori, serta menampilkan status allocator aktif di boot log, `mantle info`, dan Web Profiler.
- **Idle-Server Sleep Mode (`core/hooks/RuntimeHooks.cpp`):** Saat `0` player online selama `> 60` detik (`1200` tick), Mantle otomatis menjeda pekerjaan background periodik (`scoreboard_sync`, player snapshot, prune rutin) dan bangun instan begitu ada player bergabung.
- **ChunkGuard Adaptive Interval & Auto-Clean Projectile (`chunk_guard.js`):** Melewati eksekusi saat 0 player online, mengurangi frekuensi saat entitas dimensi `< 250`, serta memangkas tumpukan proyektil nyangkut (`arrow`, `snowball`, `egg`, maks `64`/dimensi di luar radius `16` blok dari player; `trident` terlindungi).
- **Statistik Baru di `mantle stats` & Web Profiler:** Menambahkan indikator `Allocator` (`[mimalloc v2.1.7]`), `QuickJS(avg)` (pemisahan murni beban script addon dari BDS Internal), dan `MobSpawnSkipped`.

### Diperbaiki (Performa & Stabilitas v1.4.0)
- **Eliminasi Pembacaan `/proc/self/maps` 60Hz di `hookDimensionTick`:** Meng-cache segmen r-x binary utama pada `SignatureScanner::getMainExecutableRegions()` dan menambahkan *fast-path* pointer `Dimension*` di `hookDimensionTick`, memangkas CPU idle dari `~11%` menjadi `~5%` (0 syscall `/proc/self/maps` per tick).
- **Fix Mob Freeze & `SIGSEGV FaultAddr=0x68`:** Mengganti detour per-mob `GoalSelectorUtility::tickGoals` dengan throttling atomik `GoalSelectorSystem::tick` dan menormalkan throttle `NavigationSystem`/`MoveControlSystem` agar mob di dekat player tetap responsif.

### Kontrak ABI `structSize` untuk Seluruh Event Struct
### Diubah (ABI Event Struct)
- Seluruh 114 struct event (`Mantle*Event`) di `sdk/include/mantle/c_api/` kini diawali `uint32_t structSize` di offset 0 (sebelumnya 74 struct lama tidak memilikinya), sehingga event struct dapat diperluas secara append-only tanpa break ABI. Plugin yang sudah terkompilasi dengan header lama perlu dikompilasi ulang terhadap SDK ini.
- Host mengisi `structSize = sizeof(...)` sebelum dispatch di `EventBus` (`dispatchCancellable`, `MANTLE_DISPATCH_PRIORITY`, `dispatchTick`, `dispatchPlayerJoin`/`Quit`/`ProjectileHit`/`BedLeave`/`PlayerCommandSend`/`EntityDeathDrops`, `fireCustomEvent`), `PacketBridge`, `ServiceRegistry`, `WorldGenManager`, dan `PluginApiBridge`.
- Verifikasi layout: `static_assert(offsetof(Event, structSize) == 0)` ditambahkan untuk seluruh event struct di `tests/test_plugin.cpp`; kontrak ABI didokumentasikan di `api-docs/03-events-reference.md` dan `docs/API_REFERENCE.md`.

## [Unreleased] - WorldGen API Roadmap Batch 1 (WG Bulk Sub-Chunk, Flags/Tags, Structure Query)
### Ditambahkan (Append-Only ABI v1.4, Domain #25)
- **Bulk Sub-Chunk & Worker (`MantleChunkGenContext`):** 6 fn pointer baru — `setSubChunkBuffer`/`getSubChunkBuffer` (buffer blok 4096-entry), `setSubChunkUniform`, `setBiomeVolume4x4` (64 sel), `getWorkerThreadIndex`, `getWorkerScratchBuffer`; diimplementasikan & di-wire di `LevelChunkWriter.cpp`, state `workerThreadIndex`/`workerScratch` di `ChunkGenSession`.
- **Block Flags / Tags / State Hash (`MantleWorldGenApi`):** Enum `MantleBlockFlags` + 7 fn pointer (`getBlockFlags`, `withBlockState`, `rotateBlockHandle`, `getBlockStateHash`, `registerBlockTag`, `blockHasTag`, `getTagMembers`); core di `BlockHandleCache` (registry tag, hash FNV-1a 64-bit `blockId+statesJson`, rotasi state kardinal); bridge `apiWg*` di `PluginApiBridge.cpp` dengan `MANTLE_TRACED`.
- **Structure Query & Callbacks (`MantleWorldGenApi` + `MantleWorldGenDescriptor`):** `hasStructureInBox`, `getPlannedStructuresInChunk` (entry 9×int32), `getPlannedStructureTypeId` (core: `VanillaStructureFilter`); callback `onStructurePlaced` (`MantleStructurePlacedEvent`) di-dispatch dari `StructureTemplateEngine` & `LevelChunkWriter::ppRecordPlacedStructureBox`; callback `onSpawnFind` (`MantleSpawnFindEvent`) dengan `dispatchSpawnFind` siap-wire di `WorldGenManager` (detour BDS kandidat spawn menyusul).
- **Loot, Spawner & Helpers Post-Process (`MantleWorldGenApi` + `MantlePostProcessContext`):** 8 fn baru — `setChestLootWorld`, `setSpawnerWorld` (via block-entity NBT path), `setRandomTickSpeedWorld` (gamerule), `fillBlocksWorld`, `getWorldSeed`, `getChunkBiomeName`, `getSurfaceHeightWorld`, `isChunkGenerated`; bridge `apiWg*` di `PluginApiBridge.cpp` dengan `MANTLE_TRACED`.
- **Header-Only Procedural SDK (`mantle/MantleProcedural.hpp`):** WG-37/44/45/52/63/64/65/67/68/72 — `interpolateDensityGrid`, fast rasterizer (ellipsoid/spline-branch/root-system), `sampleScatterPoints2D` (Poisson-disk), `placeSplinePathFast`, SDF/CSG (`evalSdfField`/`placeSdfShapeFast`), `placeCrystalSpireFast`, `StrataPalette`, `applyRuinFracturePass`, `generateGraphNetwork2D` (MST), `solveDungeonLayout` (BSP). Kalkulasi murni, deterministik, nol dependensi.
- **Noise Grid & Domain Warp (`MantleNoise.hpp`, WG-33/62):** `sampleNoise2DGrid`, `sampleNoise3DGrid`, `sampleFbm3DGrid` (batch float row-major untuk plugin Rust/Zig/Go), `evalDomainWarp3D`, `trilinearSampleGrid`.
- **SDK & Docs:** Wrapper C++ `WorldGenManager.hpp` (guard `detail::hasFn` untuk semua fn baru) + dokumentasi `api-docs/domains/worldgen.md` (bagian v1.4).

## [Unreleased] - Native Chat Hook, Profiler Split, TPS Auto-Alert & Phase 2 `destroyUserData`
### Ditambahkan
- **Native Chat Hook Tanpa Beta APIs (BDS 1.26+):** Hook `TextPacket::_read` (vtable+0x80) native untuk `onChat` & opsi console `log_player_chat` (default `false`, live reloadable), parser chat *online-player-matched*, serta aktivasi inspector `EVT_CHAT` bit otomatis saat opsi diaktifkan.
- **QuickJS ScriptEngine::tick Profiler Split & TPS Drop Auto-Alert:** Pemecahan profil tick QuickJS native (skrip vs engine) di `DiagnosticsManager`, auto-alert TPS drop ke konsol + Discord webhook opsional (`tps_alert`: `threshold_tps`, `sustained_sec`, `cooldown_sec`) dengan 0 overhead tick saat normal.
### Diperbaiki
- **ABI `ReadOnlyBinaryStream` (BDS 1.26):** Koreksi offset `mReadPointer` dari `0x08` ke `0x30` sehingga semua pembandingan packet stream akurat.
- **Resolusi `TextPacket::read`:** Perbaikan alamat vtable (`getName+6`) dan penggunaan parser online-player-matched untuk BDS 1.26+.
- **UiManager Virtual Chest Callbacks:** Resolve type mismatch ternary lambda/nullptr pada callback virtual chest C++17.
### Diubah
- **Phase 2 Kontrak `destroyUserData`:** Seluruh registrasi callback async/long-lived di C ABI (`Scheduler` 14, `Http.requestAsync`, `Database` 5, `Ui` 6, `World.queryBlockAsync`, `Entity.queryInRadius`, `Player.queryInventory`, `Scoreboard.queryScore`, `HttpServer` 3) kini menerima `MantleDestroyUserDataFn destroyUserData`; diimplementasikan di `EventBus`, `AsyncWorkerPool`, `HttpClient`, `SqliteDatabase`, `HttpServer`, `PacketBridge`, dan seluruh 32 method `PluginApiBridge` + 10 domain wrapper C++17 — menjamin cleanup userData aman saat cancel/timeout/hot-reload.

## [Unreleased] - Clean-Break Final `MantleAPI v1` (26 Modular Domains, 0 `@deprecated`)
### Diubah & Dihapus (In-Place Clean-Break atas Persetujuan User, `MANTLE_API_VERSION = 1`)
- Menghapus seluruh 25 fungsi `@deprecated` beserta wrapper `detail/*Ext.hpp` dan entri tabel `k*Api` di `PluginApiBridge.cpp`.
- Menyatukan 4 fungsi kembar ke satu nama kanonik:
  - `MantleUiApi::showActionForm` kini langsung memakai `MantleFormResponseCallback` dengan `MantleFormCloseReason`.
  - `MantleMessengerApi::registerIncomingChannel` kini langsung memakai signature biner `(channel, senderPlugin, const uint8_t* payload, size_t size, userData)`.
  - `MantleStorageApi::getProperty` kini langsung memakai pola *two-pass* `size_t` dengan sentinel `SIZE_MAX` (tanpa triple lookup).
  - Menghapus `MantleHttpServerApi::verifyHmacSha256` (satu sumber: `ctx->crypto->verifyHmacSha256`).
- Memperbaiki bug di `MantleAPI.hpp`: `ScopedIncomingChannel` (`std::shared_ptr<void>`), `ScopedDatabase::migrateAsync` MySQL (`CREATE TABLE IF NOT EXISTS` sebelum `SELECT` + pemisahan DDL dari DML), sinkronisasi 7 field baru `PackInfo` / `PackManager::installedPacks()`, alokasi *two-pass* `needed + 1`, inisialisasi `MantleSlotItem::structSize`, guard `structSize` di `CryptoManager`, dan pembaruan `WorldManager` ke nama kanonik (`getGameRuleBool`/`Int`, `dropItemNaturally`, `raycastBlockEx`).
- Merapikan `MantleAPI.h`: memindahkan `MantleHeightmapType` ke Bagian 1 (`getHighestBlockYAt` memakai enum), menambahkan typedef `MantleHttpServerAsyncCallback` / `MantleHttpServerAuthCallback`, memindahkan header `// 6. Root Server Context` tepat di atas `MantleServerContext`, dan membersihkan seluruh komentar histori audit (`KR-*`, `SE-*`, `EV-*`, `DP-*`, `DM-*`, `NB-*`, `Append-Only`, `Batch *`).

## [Unreleased] - Gelombang 3 Domain Baru #26 (`NB-02`: `MantleCryptoApi`)
### Ditambahkan (Append-Only ABI v1)
- **Modular Core (`core/crypto/CryptoEngine.{h,cpp}`):** Implementasi pure C++17 zero-dependency untuk `sha256`, `sha256Hex`, `hmacSha256`, `hmacSha256Hex`, `verifyHmacSha256` (constant-time, mendukung prefix `sha256=`), `constantTimeEquals`, `base64Encode`, `base64Decode`, `randomBytes` (`/dev/urandom` + fallback `std::random_device`), dan `generateUuidV4` (RFC 4122). Terdaftar di `CMakeLists.txt`.
- **Anti-Duplikasi (`core/http/HttpServer.cpp`):** Merefaktor `HttpServer::verifyHmacSha256` agar memanggil `CryptoEngine::verifyHmacSha256` (menghapus duplikasi kode SHA-256/HMAC lokal).
- **ABI, Wrapper & Debugger:** Menambahkan `MantleCryptoApi` (Domain #26, `MANTLE_CAP_CRYPTO = 51`, `structSize` di field pertama) di `MantleAPI.h`, `CryptoManager` (two-pass dynamic buffers) + `Server::valid()` di `MantleAPI.hpp`, `ApiDomain::Crypto` di `ApiDebugger.{h,cpp}`, serta `kCryptoApi` (`MANTLE_TRACED_SOFT`) & `buildApiCapabilityMatrix()` di `PluginApiBridge.cpp`.
- **Sinkronisasi Multi-Language SDK & Aturan:** `sdk/rust/mantle-sdk/src/ffi.rs`, `sdk/zig/mantle.zig`, `sdk/typescript/mantle-api.d.ts`, `sdk/lua/mantle.lua`, dan `AI_RULES.md` §4.1 (25 → 26 domain).

## [Unreleased] - Gelombang 2 Domain Gaps (`DM-19, DM-20, DM-21, DM-23, DM-25, DM-28, DM-29`)
### Ditambahkan (Append-Only ABI v1)
- **DM-19 (`MantlePacketApi`):** Mendokumentasikan kontrak wildcard `packetId = -1` pada `onPacketReceive`/`onPacketSend`.
- **DM-20 (`MantleHttpApi`):** Menambahkan `isTlsAvailable(void)` + wrapper `HttpClient::isTlsAvailable()`.
- **DM-23 (`MantleDatabaseApi`):** Menambahkan `isSqliteDriverAvailable(void)` (simetris dengan `isMysqlDriverAvailable`) + wrapper `DatabaseManager::isSqliteDriverAvailable()`.
- **DM-25 (`MantlePluginApi`):** Menambahkan `enablePlugin(const char* pluginName)` (simetris dengan `disablePlugin`) + wrapper `PluginManager::enablePlugin()`.
- **DM-28 (`MantleLoggerApi`):** Menambahkan `isDebugEnabled(void)` dan `trace(pluginName, message)` + wrapper `Logger::isDebugEnabled()` / `Logger::trace()`.
- **DM-29 (`MantleDiagnosticsApi`):** Menambahkan two-pass `getMantleBuildInfo(outBuf, bufSize)` + wrapper `DiagnosticsManager::getMantleBuildInfo()`.
- *(Item `DM-21` async HTTP responder, `unregisterPluginRoutes`, `setAuthCallback`, dan `verifyHmacSha256` sudah selesai di Gelombang 1.)*

## [Unreleased] - Gelombang 2 Event System (`EV-02..EV-13`)
### Ditambahkan (Append-Only ABI v1)
- **EV-02 (6 Event Terstruktur dari `MantleCapability` Hook):** Menambahkan struct khusus (dengan `structSize` di field pertama), callback, registrasi `MantleEventApi`, `EventBus` (`ScopedEventTrace` + `getListenerSummary()`), `PluginApiBridge.cpp` (`MANTLE_TRACED`), dan `EventManager` `ScopedListener` untuk `onChunkRadiusChange`, `onPlayerAuthInput`, `onPlayerAction`, `onPlayerSkinChange`, `onPlayerAbilitiesChange`, dan `onBlockActorData`.
- **EV-03..EV-06, EV-08..EV-13 (Append-Only Event Structs):** Memperluas `MantlePlayerJoinEvent`, `MantlePlayerQuitEvent`, `MantlePlayerPreLoginEvent`, `MantlePlayerMoveEvent`, `MantleBlockEvent`, `MantleEntityDamageEvent` (+ enum `MantleDamageCause`), `MantleItemStackRequestEvent`, `MantlePlayerTradeEvent`, `MantleExplosionEvent`, `MantleExplosionBlocksEvent`, `MantleItemUseEvent`, dan `MantleItemTransferEvent`. (`EV-07` `MantleChatEvent` sudah selesai di Gelombang 1.)
- **Sinkronisasi Multi-Language SDK:** `sdk/rust/mantle-sdk/src/ffi.rs` (`MantlePlayerJoinEvent`, `MantlePlayerQuitEvent`).

## [Unreleased] - Gelombang 2 Duplikasi API (`DP-01..DP-18`)
### Di-`@deprecated` & Dikonsolidasikan (Append-Only ABI v1)
- Menandai `@deprecated` pada simbol duplikat/tumpang tindih di `sdk/include/mantle/MantleAPI.h` tanpa menghapus simbol lama (`DP-01..DP-05`, `DP-07..DP-18`), memperjelas batas semantik `onPlayerChunkChange` vs `onPlayerChunkLoad/Unload` (`DP-06`), dan mendokumentasikan tabel migrasi lengkap di `docs/API_REFERENCE.md`.
- Mengarahkan delegasi langsung di `core/api/PluginApiBridge.cpp`: `apiSetItemCooldownNative` → `apiSetItemCooldown`, `apiGetItemCooldownNative` → `apiGetItemCooldown`, `apiGetPlayerRemainingAir` → `apiGetRemainingAir` (serta `apiGetBlocksInVolume` sudah mendelegasikan ke `apiCountBlocksInBoxSync`).

## [Unreleased] - Gelombang 2 P1 & Fondasi Tipe ABI (`KR-04..06` + `SE-01..SE-17`)
### Ditambahkan (Append-Only ABI v1)
- **KR-04 (`MantleUiApi::showActionFormV2`):** Menambahkan enum `MantleFormCloseReason` (`NONE`, `USER_CLOSED`, `USER_BUSY`, `DISCONNECTED`), `MantleFormResponseV2Callback`, dan `showActionFormV2` di `MantleAPI.h`, `PluginApiBridge.cpp` (`MANTLE_TRACED`), serta `MantleAPI.hpp`. `showActionFormWithCloseReason` ditandai `@deprecated`.
- **KR-05 (`MantleMessengerApi::registerIncomingChannelBytes`):** Menambahkan `MantlePluginMessageV2Callback(channel, senderPlugin, payload, size, userData)`, `registerIncomingChannelBytes`, dan dukungan dispatch biner di `EventBus` + `MessengerManager::registerIncomingChannelBytes` (`ScopedIncomingChannel`).
- **KR-06 (`MantlePacketEvent`):** Menambahkan field append-only `mutablePayload`, `mutablePayloadCap`, `subClientId`, `ipAddress`, dan `payloadModified`.
- **SE-01..SE-17 (Append-Only Struct & Enum):** Memperluas `MantlePluginInfo`, `MantleLoadedPluginInfo` (+ `MantlePluginLifecycleStatus`), `MantleNativeCmdContext`, `MantleCmdParamType`, `MantlePlayerState`, `MantlePlayerNetworkInfo`, `MantleEntitySnapshot`, `MantleEquipmentSlot` (`MANTLE_EQUIP_BODY`), `MantleInventorySlotType` (`CRAFTING_GRID`, `CURSOR`, `OPEN_CONTAINER`), `MantleSpawnReason`, `MantleBlockPlacement`, `MantleRecipeIngredient`, `MantleFurnaceRecipe` (`xp`, `cookTimeTicks`), `MantleStatsSnapshot`, `MantlePackInfo`, `MantleMysqlConfig`, dan `MantleCapability` (8 capability baru + mapping di `apiHasCapability` & `kCapabilityTable`).
- **Sinkronisasi Multi-Language SDK:** `sdk/rust/mantle-sdk/src/ffi.rs` (`MantlePluginInfo`, `MantleStatsSnapshot`, `MantlePlayerState`) & `lib.rs` (`mantle_plugin!` macro).

## [Unreleased] - Gelombang 1 P0 Kritis & Bug Kontrak MantleAPI v1
### Diperbaiki & Ditambahkan (MantleAPI v1, In-Place atas Persetujuan User)
- **KR-01 (`MantleChunkSnapshot`):** Menambahkan `structSize`, enum eksplisit `MantleChunkBlockLayout` (`YZX`/`XZY`), `blockPaletteStatesJson`, `extraBlockIndices`, `isBiome3D`, `biomeIdsCount`, `biomePaletteCount`, `biomePalette`, `skyLight`, `blockLight`, `heightmap`, dan `MantleChunkBlockEntity` (`blockEntityCount`/`blockEntities`).
- **KR-02 (`MantleSlotItem` vs `MantleItemStack`):** Menambahkan `structSize`, `keepOnDeath`, `lockMode`, `loreCount`, `enchantCount`, `canPlaceOnCount`, `canDestroyCount`, `customTagLen`, `nbtBase64Len`, `truncated` pada `MantleSlotItem`, serta 3 helper two-pass tanpa pemotongan pada `MantlePlayerApi`: `getSlotItemMetadataJson`, `getSlotItemCustomTagJson`, `getSlotItemNbtBase64`.
- **KR-03 (`MantleDiagnosticsApi`):** Menambahkan `unregisterMsptWarn(uint64_t listenerId)` beserta `EventBus::unregisterMsptWarn` dan wrapper `DiagnosticsManager::unregisterMsptWarn`.
- **KR-07 (`structSize`):** Menstandarkan `uint32_t structSize` di field pertama seluruh struct baru/diperluas batch ini (`MantleChunkSnapshot`, `MantleChunkBlockEntity`, `MantleSlotItem`, `MantleChatEvent`).
- **KR-08 (`ServiceClient` Lease Refcount):** Menambahkan `acquireService` / `releaseService` di `MantleServiceApi` & `ServiceRegistry`, plus RAII `ServiceLease<T>` dan `ServiceClient<T>::acquire()` di `MantleAPI.hpp`.
- **KR-09 (`Server::valid()` & Header):** Memperbarui komentar header `MantleAPI.h` dari `21` ke `25` domain dan memperbarui `Server::valid()` di `MantleAPI.hpp` untuk memeriksa seluruh 25 domain dengan guard `structSize`.
- **KR-10 (`ScopedDatabase::migrateAsync`):** Menghapus parsing rapuh `rowsJson.find(':')`, mendukung SQLite (`PRAGMA user_version`) dan MySQL (`_mantle_schema_version`), serta selalu memanggil callback error jika `runTransactionAsync` gagal antre.
- **KR-11 (Two-Pass Size Query):** Menghapus buffer stack tetap (`1024/2048/4096`) pada `TextFormatter::format/strip/escape/toRawTextJson`, `StorageManager::getProperty` (plus `MantleStorageApi::getPropertyUtf8`), dan `ScopedConfig::getString` (memakai `getConfigStringDefault`).
- **KR-12 (Cleanup Per-Plugin & Lifecycle):** Menambahkan fungsi cleanup per-plugin pada 10 domain stateful (`unregisterPluginListeners`, `unregisterPluginServices`, `clearPluginChunkTickets`, `clearPluginUi`, `clearPluginChannels`, `clearPluginRecipes`, `cancelPluginRequests`, `closePluginDatabases`, `closePluginConnections`, `unregisterPluginRoutes`), memperbarui `Mantle_OnUnload(const MantleServerContext* ctx)` secara in-place di core/SDK/adapter/examples/tests, serta menambah dukungan simbol opsional `Mantle_OnEnable`, `Mantle_OnDisable`, `Mantle_OnReload` di `PluginLoader`.
- **EV-07 (`MantleChatEvent`):** Menghapus batas tetap `recipients[64][64]` dan `modifiedMessage[512]` menjadi backing storage dinamis per-dispatch dengan helper `setMessage`, `setRecipients`, dan `clearRecipients`.
- **DM-21 (`MantleHttpServerApi`):** Menambahkan `registerAsyncRoute`, `completeAsyncResponse` (async responder hingga 30 detik), `unregisterPluginRoutes`, `setAuthCallback`, dan `verifyHmacSha256` (pure C++ SHA-256 + HMAC-SHA256 constant-time).

## [Unreleased] - Paper-Grade Plugin-to-Plugin API, Mantle API Debugger, Batch 1A P0 Core & Universal Packet Vtable Hooks
### Diperbaiki
- **Kalibrasi ABI `NativePacketSender` & `SyntheticPacket` untuk BDS 1.26.71.1 (`BUG-020`):** Memperbaiki `serverNetworkHandlerPacketSenderOffset` (`0x10` -> `0xD8`), `packetSenderSendToClientVtableSlot` (`6` -> `7`), `packetSenderSendBroadcastVtableSlot` (`8` -> `9`), ukuran header `SyntheticPacket` (`0x30` byte), serta seluruh 13 slot `kSyntheticVtable` (`getName() -> std::string_view`, `getMaxSize`, `checkSize`, `writeWithSerializationMode`, `write`, `disallowBatching`, `isValid`) berdasarkan binary live BDS 1.26.71.1 agar `NativePacketSender` aktif (`PacketSender=OK`) untuk Anti-Xray player break reveal, Native UI Forms, dan Native Scoreboard.
- **Fix Anti-Xray Player Block-Break Reveal (`BUG-020`):** Menambahkan native deferred neighbor reveal pada `AntiXrayEngine::observeUpdateBlockPacket()` (`UpdateBlockPacket` ID 21) & `AntiXrayEngine::flushPendingBlockReveals()` pada `ServerLevel::tick` sehingga penghancuran blok tunggal oleh player langsung membuka *fake ore* / ore tersembunyi pada 6 sisi tetangga via `UpdateSubChunkBlocksPacket` (ID 172) lewat `NativePacketSender` (anti-reentrancy, anti-ghost-block, *dimension-safe*, *distance-aware*, dan ter-deduplikasi), plus metrik `UBP(ok/fail/clr/rev)` di `mantle antixray` dan unit test di `tests/mock_bds.cpp`.
- **Hapus JS Anti-Xray dari `mantle_inspector` (100% Pure Native C++):** Menghapus seluruh modul JS `addons/mantle_inspector/scripts/antixray/{blocks,index,reveal_queue}.js`, handler `scriptevent mantle:antixray`, serta fungsi C++ `syncAntiXrayInspector()`, meregenerasi `core/diagnostics/InspectorAssets.h`, dan menambahkan pembersihan otomatis folder lama `behavior_packs/mantle_inspector/scripts/antixray` pada `InspectorInstaller`.
- **Fix Ghost Block & Leftover Fake Ores BDS 1.26.71 (`BUG-019`):** Memperbaiki decoding `NetworkBlockPosition.y` pada `UpdateSubChunkBlocksPacket` (ID 172) & `UpdateBlockPacket` (ID 21) agar memprioritaskan **ZigZag VarInt32** (terkonfirmasi via live hex dump BDS 1.26.71: `0x1F = -16`, `0x05 = -3`) dengan validasi ketat batas subchunk `(origin & 15) == 0` dan `e.y ∈ [originY, originY+15]`, mengaktifkan kembali reveal lintas batas subchunk untuk menghilangkan *fake ore* di perbatasan chunk, serta menambahkan runtime debug inspector `mantle antixray debug on|off|status` (0% overhead saat off).
- **Anti-Ghost-Block Native Anti-Xray Reveal (`BUG-018`):** Menambahkan `AntiXrayShadowCache::clearImmediate()` untuk seluruh blok yang benar-benar berubah/hancur di `UpdateSubChunkBlocksPacket` & `UpdateBlockPacket` serta mengunci injeksi neighbor ketat pada subchunk yang sama (`(packetSx, packetSy, packetSz)`) agar ledakan masif 10×10×10 TNT tidak pernah membangkitkan blok `air` kembali sebagai *ghost block* di client (terverifikasi lewat tes regresi *same-tick* di `tests/mock_bds.cpp`).
- **Anti-Xray Mode 2 Reveal Kawah TNT Berantai Masif (`BUG-017`):** Mengoptimalkan `addons/mantle_inspector/scripts/antixray/{reveal_queue,index}.js` dengan *cross-explosion `destroyedKeys` pruning* (membatalkan koordinat interior yang ikut meledak secara `O(1)` tanpa `getBlock()`), *53-bit integer coordinate packing* (0 alokasi string), koalesensi drain via `system.run()`, kapasitas live queue `65536` dengan eviksi entri tertua (dinding luar kawah tidak pernah terbuang), serta *time-sliced budget* `128` write / `512` read / `8 ms` per tick (sinkron ke `core/diagnostics/InspectorAssets.h`).
- **`HookManager` 5-Byte Near Relative Jump Fallback (`BUG-016`):** Menambahkan fallback 5-byte `JMP rel32` (`E9`) menuju relay 14-byte di halaman trampoline dekat (±2GB) pada `core/hook/HookManager.cpp` saat prolog fungsi target terlalu pendek untuk 14-byte absolute jump (memperbaiki `PushActorsSystem::pushActors` yang sebelumnya dilewati karena `ret` di byte ke-12 pada BDS 1.26.71).

### Ditambahkan
- **Native World Generation & Mega-Structure API (`MantleWorldGenApi`, Domain #25, Append-Only ABI v1 — Target `1.4.0`):**
  - **Modular Core Engine (`core/worldgen/`):** `WorldGenManager`, `BlockHandleCache` (zero-string `MantleBlockHandle`/`MantleBiomeHandle` + Java→Bedrock block/state mapper), `LevelChunkWriter` (6-stage chunk & 3×3 cross-chunk post-process context + `placeTreeFast`/`placeOreVeinFast`/`placeDiskFast`), `StructureTemplateEngine`, `VanillaStructureFilter` (terhubung langsung ke `worlds->isPositionInStructure`, `getChunkStructures`, `locateNearestStructure`), dan `WorldGenTelemetry`.
  - **True Full Vanilla Replacement (Overworld, Nether, The End & Custom Dimensions):** Mode `MANTLE_WORLDGEN_REPLACE_VANILLA` melewati 100% kalkulasi noise/terrain/dekorasi vanilla (0 panggilan vanilla terbuang), mendukung per-stage bitmask, flag opsional `MANTLE_WG_PRESERVE_END_CENTRAL_ISLAND` untuk menjaga pulau pusat Ender Dragon (`r<=128`), serta auto-guard `ClientSideChunkGeneration = false`.
  - **Multi-Format Mega-Structure Loader & Chunk-Sliced Streaming Rasterizer (Tanpa Limit 64×64):** Mendukung `.schem` (Sponge v2/v3 gzip NBT via dynamic `dlopen("libz.so.1")`), `.litematic`, Java `.nbt` (dengan auto-mapper Java→Bedrock), `.mcstructure` (tanpa batas 64×64), dan Programmatic Builder, dilengkapi `planStructurePlacement` (rasterisasi per irisan chunk `16×H×16` tanpa force-load/cutoff), rotasi/mirror, `integrity`, palette swap, dan Terrain Adaptation (`BEARD_THIN`/`BEARD_BOX`/`BURY`).
  - **SDK, Config, CLI & Starter:** Header-only `sdk/include/mantle/MantleNoise.hpp`, C++17 RAII `WorldGenManager`/`ScopedWorldGenerator`/`ScopedStructureTemplate` di `MantleAPI.hpp`, sinkronisasi Multi-Language SDK (Rust `mantle-sdk v1.4.0`, Zig `mantle.zig`, TypeScript `mantle-api.d.ts` + `MantleJS`, Lua `mantle.lua` + `MantleLua`), split config `mantle/config/worldgen.json`, CLI `mantle worldgen [status|list|stats|structures]`, `ApiDomain::WorldGen`, `BdsAbiOffsets` (`worldGenStatus`), demo multi-dimensi `examples/worldgen_starter/WorldGenStarter.cpp`, tes integrasi `[TestAPI] WorldGen_MultiDimMegaStructure=OK`, serta dokumentasi `api-docs/domains/worldgen.md`.
- **Multi-Language Plugin Ecosystem (Tier 1 & Tier 2 — Rust, Zig, TypeScript/JS, Lua, 0% overhead di `mantle.so` inti):**
  - **Rust SDK (`sdk/rust/mantle-sdk/` + `examples/rust_starter/`):** Zero-dependency `#[repr(C)]` FFI bindings ke `MantleAPI v1`, wrapper Rust aman (`Server`, `Logger`, `Commands`, `Players`, `Worlds`, `Events` + RAII `ScopedListener`, `Scheduler`, `Permissions`, `Scoreboard`, `Storage`, `Diagnostics`), macro `mantle_plugin!` panic-safe (`catch_unwind`), terverifikasi build & `mantle_sdk_check.py` `PASS` (`GLIBC 2.33`).
  - **Zig SDK (`sdk/zig/mantle.zig` + `examples/zig_starter/`):** Import langsung `MantleAPI.h` via `@cImport` (selalu 100% sinkron) + `build.zig` target universal `x86_64-linux-gnu.2.31`.
  - **TypeScript / JavaScript Adapter (`adapters/mantle_js/` → `MantleJS.mpl` + `sdk/typescript/mantle-api.d.ts` + `examples/ts_starter/`):** Runtime plugin `.mpl` opsional berbasis **QuickJS-NG v0.9.0** (~2–5 MB RAM, 0 GC pause, hot-reload `mantlejs reload`, 2.0 ms PerfGuard), terverifikasi build Docker universal `GLIBC 2.29` & `mantle_sdk_check.py` `PASS` (456 KB, `Audit: Clean`).
  - **Lua 5.4 Adapter (`adapters/mantle_lua/` → `MantleLua.mpl` + `sdk/lua/mantle.lua` + `examples/lua_starter/`):** Runtime plugin `.mpl` opsional berbasis **Lua 5.4.7** (~1–3 MB RAM, hot-reload `mantlelua reload`, 2.0 ms PerfGuard, LuaLS `@meta` types), terverifikasi build Docker universal `GLIBC 2.29` & `mantle_sdk_check.py` `PASS` (137 KB).
  - Menambahkan aturan wajib sinkronisasi Multi-Language SDK pada `AI_RULES.md` §4 poin 8.
- **TPS Desimal Scoreboard (`mantle_tps_dec`) & Pembersihan Built-in Anti-Dupe dari Core:**
  - Menambahkan objective pendamping `tps_dec_objective` (default **`mantle_tps_dec`**, nilai `0–9`) di `scoreboard_sync` (`mantle/config.json`), `PingTelemetry.cpp`, dan `addons/mantle_inspector/scripts/bridge/telemetry_ops.js` sehingga scoreboard/addon pihak ketiga dapat menampilkan TPS asli C++ dengan 1 angka desimal (misal **`19.6`** / **`20.0`** via pasangan `mantle_tps` + `mantle_tps_dec`).
  - Menghapus fitur Built-in Anti-Dupe (`core/antidupe/`, `addons/mantle_inspector/scripts/antidupe/`, perintah `mantle antidupe`, dan pembuatan `mantle/config/anti_dupe.json`) dari MantleBDS Core & Inspector (dengan pembersihan otomatis folder legacy `behavior_packs/mantle_inspector/scripts/antidupe/` oleh `InspectorInstaller`, tanpa menghapus file config/log lama di server). Primitif native `MantleAPI v1` (`onItemStackRequest`, `onPlayerItemDrop`, `onPlayerItemPickup`, `onPlayerContainerOpen`, `MANTLE_CAP_NATIVE_ANTI_DUPE`) tetap dipertahankan 100% untuk mendukung plugin Anti-Dupe `.mpl` eksternal.
- **Standar Bundel Wajib `.mpl`, Companion RP/BP Auto-Installer & `MantlePackApi` (Domain #24, Append-Only ABI v1):**
  - Menetapkan **`.mpl`** sebagai satu-satunya format plugin resmi di `mantle/plugins/` (file `.so` mentah ditolak dengan pesan panduan pengemasan menggunakan `scripts/mantle_sdk_check.py --pack`).
  - Memperluas `core/loader/MpluginBundle.{h,cpp}` dengan auto-install & auto-register `resource_pack/` & `behavior_pack/` ke `resource_packs/mantle_pkg_<nama>/`, `behavior_packs/mantle_pkg_<nama>/`, `world_resource_packs.json`, dan `world_behavior_packs.json` (tanpa menimpa pack lain), pelacakan di `mantle/managed_packs.json`, serta auto-cleanup saat `.mpl` dihapus (`reconcileManagedPacks`).
  - Memperluas audit transparan pada `mantle plugin inspect <file.mpl>` dan `scripts/mantle_sdk_check.py` (mendukung `--behavior-pack`, melaporkan status `resource_pack=YES|NO`, `behavior_pack=YES (data-only)` vs `YES [WARN: contains scripts/*.js]`, ELF64/GLIBC, dan matriks `requiredCapabilities`).
  - Menambahkan Domain #24 **`MantlePackApi` (`ctx->packs`)** (100% pure C++, 0 hook BDS): `getInstalledPacks`, `isPackActive`, `isTexturePackRequired`, `getPluginPackStatus` (`NONE`/`PENDING_RESTART`/`ACTIVE`), `getPluginPackUuids`, capability `MANTLE_CAP_PACKS` (`"packs"`), serta C++17 wrapper `PackManager` (`server.packs()`).
  - Memperbarui `tests/test_plugin.cpp` (`PackApi_ManagedPacks=OK`), `build.sh --test` (mengemas semua plugin uji ke `.mpl` + tes penolakan `.so` mentah + auto-install RP/BP), `examples/community_starter/`, dan `api-docs/packaging-and-validation.md`.
- **HTTP Server & Webhook Route API (`MantleHttpServerApi`, Domain #23, Append-Only ABI v1):**
  - Menambahkan modul `core/http/HttpServer.{h,cpp}` dengan POSIX HTTP/1.1 listener mandiri (`start`/`stop`/`isRunning`/`getPort`, mendukung port ephemeral `0`), integrasi langsung ke `WebProfiler` (route plugin non-reserved otomatis ter-dispatch tanpa konflik dengan `/api/metrics`, `/api/debug`, `/api/ingest`), pencocokan route exact & prefix wildcard (`/api/map/*`), opsi `requireAuth` (`X-Mantle-Token` / `Authorization: Bearer` / `?token=`), opsi `runOnMainThread` (dispatch aman ke main thread dengan timeout 5s anti-deadlock), serta proteksi anti-CRLF header injection.
  - Menambahkan C ABI `MantleHttpServerApi` (`ctx->httpServer`, 12 fungsi), `MantleHttpServerRequest`, `MantleHttpServerResponse`, `MANTLE_CAP_HTTP_SERVER` (`"http_server"`), C++17 RAII wrapper (`HttpServerManager`, `ScopedHttpRoute`, `HttpRequestView`, `HttpResponseWriter`), auto-cleanup per-plugin di `PluginOwnershipRegistry`, instrumentasi `ApiDebugger` (`MANTLE_TRACED`), tes end-to-end loopback di `tests/test_plugin.cpp` (`HttpServer_WebhookRoutes=OK`), serta dokumentasi lengkap di `api-docs/domains/storage-database-http.md`.
- **Dynamic Custom Dimension Registry, Native Per-Player Time/Weather Packets & Full-Metadata Slot API (`MantleAPI v1`):**
  - **Dynamic Custom Dimension Support (`core/world/DimensionRegistry.{h,cpp}`):** Menghapus batasan hardcode 3 dimensi (`dimId < 3`) pada `hookDimensionTick`, `parseDimensionId`, `isChunkLoaded`, `areChunksLoaded`, `getBlockSync`, `setBlockSync`, `fillBlocksSync`, `getPlayersInDimension`, `getNearestPlayer`, `getNearbyPlayers`, `getDimensionList`, dan `getLoadedDimensionsCount` (fast lock-free path untuk dimensi vanilla `0..2` + map dinamis untuk custom dimension Mojang 1.26.50+). Menambahkan C ABI & C++17 `WorldManager` API: `registerCustomDimension`, `unregisterCustomDimension`, dan `getDimensionNumericId`.
  - **Native Per-Player Time & Weather Delivery (`core/world/PlayerEnvironmentBridge.{h,cpp}`):** Merealisasikan `setPlayerTime`/`resetPlayerTime` (`SetTimePacket` ID `10`) dan `setPlayerWeather`/`resetPlayerWeather` (`LevelEventPacket` ID `25` dengan `START_RAIN`/`STOP_RAIN`/`START_THUNDER`/`STOP_THUNDER`) lewat `NativePacketSender` lengkap dengan resync berkala 0%-overhead saat tidak ada override dan auto-cleanup saat player disconnect. Menambahkan `getPlayerWeather`, `isPerPlayerEnvironmentAvailable`, serta C++17 `PlayerManager` wrappers.
  - **Full-Metadata Inventory Slot API (`apiSetSlotItem`, `apiSetSlotItemJson`, `addons/mantle_inspector/scripts/bridge/inventory_ops.js`):** Memperbarui `setSlotItem` agar meneruskan `loreLines`, `enchants`, `durabilityDamage`, `keepOnDeath`, `lockMode`, serta dukungan slot `Armor`/`Offhand`, dan menambahkan `setSlotItemJson` untuk restore slot langsung dari JSON metadata `queryInventory`.
- **Community SDK C++17 Ergonomics & Hardened Database Engine (`MantleAPI v1`):**
  - **10 C++17 RAII Domain Wrappers Baru di `sdk/include/mantle/MantleAPI.hpp`:** Melengkapi seluruh 21 domain di `mantle::sdk::Server` (`WorldManager`, `EntityManager`, `UiManager`, `ScoreboardManager`, `MessengerManager`, `DiagnosticsManager`, `PacketManager`, `RecipeManager`, `HttpClient`, `DatabaseManager`) dengan `ActionFormBuilder`, 5 RAII Scoped Handle (`ScopedChunkSnapshot`, `ScopedPacketListener`, `ScopedIncomingChannel`, `ScopedVirtualChest`, `ScopedDatabase`), dukungan lambda C++17, serta 100% *backward compatibility* via `operator->()` & `raw()`.
  - **Bedrock Wire Codec & NBT Helpers (`sdk/include/mantle/MantleBinaryStream.hpp` & `MantleNbt.hpp`):** Header-only *zero-dependency* `BinaryReader`/`BinaryWriter` (*strict bounds-checking*, ZigZag VarInt32/64, `NetworkBlockPos` sesuai BUG-019, Base64) dan `NbtCompound`/`NbtTag` (12 tipe tag, `DiskLE` & `NetworkVarInt`, anti-NBT-bomb `kMaxDepth = 64`).
  - **Fluent `CommandBuilder` (`sdk/include/mantle/MantleCommandBuilder.hpp`):** Builder gaya Brigadier/Paper dengan subcommand tree, typed argument extractor (`argString`/`argInt`/`argFloat`/`argBool`/`argRest`), smart `ctx.reply()`, permission per-subcommand, `playerOnly()`/`consoleOnly()`, auto-help terfilter izin, auto-register enum tab-completion, dan RAII `ScopedCommand`.
  - **Hardened `MantleDatabaseApi` (`core/database/SqliteDatabase.{h,cpp}`):** Mengganti `std::thread().detach()` menjadi **dedicated sequential FIFO worker thread per handle** + `shutdownAll()` pada `Mantle_Exit()`, pengiriman callback default di **Main Thread** (`setMainThreadCallbacks`), **Parameterized Queries** (`execParamsAsync`/`queryParamsAsync` dengan `MantleDbParam` anti-SQL-injection), **Atomic Transactions** (`runTransactionAsync` dengan `BEGIN IMMEDIATE`/`ROLLBACK` otomatis), auto-tuning `PRAGMA` SQLite (`WAL`, `busy_timeout=5000`, `synchronous=NORMAL`, `foreign_keys=ON`, `temp_store=MEMORY`), hasil JSON bertipe asli + RFC 8259 escape, symlink-escape guard, `checkpoint()`, `getPendingQueryCount()`, helper `ScopedDatabase::migrateAsync()` (`PRAGMA user_version`), serta backend opsional **MySQL/MariaDB Connection Pool** (`openMysql`/`isMysqlDriverAvailable`).
  - **Perbaikan `examples/plugin_api_demo/DemoChatConsumer.cpp` & Penguatan `AI_RULES.md` §4.6:** Memperbaiki field `ev->playerName` → `ev->senderName` dan menambahkan aturan wajib sinkronisasi C++17 RAII wrapper, SDK codec/helper, serta compile-check seluruh `examples/`.
- **Native Packets untuk UI Forms & Scoreboard/Sidebar + Modularisasi Total `scripts/bridge/` + Kelengkapan `@minecraft/server` & `@minecraft/server-ui`:**
  - **Native Packet Transport (`core/packets/NativePacketSender.{h,cpp}`):** Menambahkan wire codec `PacketBinWriter`/`PacketBinReader`, `SyntheticPacket` envelope ke `BinaryStream` BDS via `BdsAbiOffsets` (tanpa magic hex offset, lengkap dengan runtime sanity guard `PacketSender` & auto fail-safe), serta session binding `NetworkIdentifier` dari `ServerNetworkHandler::_onSubClientAuthenticated`.
  - **Native UI Forms (`core/ui/NativeFormPacketBridge.{h,cpp}`):** Memindahkan `ActionForm`, `MessageForm`, dan `ModalForm` (termasuk elemen modern `MANTLE_MODAL_HEADER`, `MANTLE_MODAL_LABEL`, `MANTLE_MODAL_DIVIDER`, `submitButton`, `tooltip`) ke `ModalFormRequestPacket` (ID `100`) dan decoding langsung `ModalFormResponsePacket` (ID `101`) pada `hookModalFormRespRead` (0 ms latensi, 0 QuickJS).
  - **Native Scoreboard & Sidebar (`core/scoreboard/NativeScoreboardPacketBridge.{h,cpp}`):** Memindahkan `setSidebar`, `updateSidebarLine`, `clearSidebar`, `setBelowName`, `clearBelowName`, `setListScore`, dan `setDisplaySlot` ke `RemoveObjectivePacket` (ID `106`), `SetDisplayObjectivePacket` (ID `107`), dan `SetScorePacket` (ID `108`) dengan dukungan **per-player sidebar** sejati dan **flicker-free line diff update**, plus `MantleScoreboardApi::isNativeScoreboardPacketsAvailable()`.
  - **Modularisasi Addon (`addons/mantle_inspector/scripts/bridge/`):** Memecah `main.js` (~1.805 baris) dan mengganti folder legacy `scripts/bridge_p0/` menjadi 12 modul ES terfokus (`index.js`, `shared.js`, `events.js`, `player_sync.js` dengan delta change-detection, `player_ops.js`, `inventory_ops.js`, `entity_ops.js`, `world_ops.js`, `scoreboard_ops.js`, `ui_ops.js`, `telemetry_ops.js`, `chunk_guard.js`, `bench.js`) dengan `ui_ops.js` & `scoreboard_ops.js` bersifat *strictly dormant* (0% resource saat Native Packets aktif), serta pembersihan otomatis `scripts/bridge_p0/` di `InspectorInstaller`.
  - **Kelengkapan `@minecraft/server` & `@minecraft/server-ui` Stable API:** Melengkapi 64-bit lazy event bitmask (30+ event), `BlockPermutation` (`set_block_state`), `BlockVolume` (`fill_blocks`), `structureManager`, `gameRules`, `inputPermissions`, `playMusic`/`queueMusic`/`stopMusic`, `camera`, `raycast` view/block/entity, enriched inventory metadata (`lore`/`enchantments`/`durability`/`lockMode`), serta perbaikan handler `entity_op` `"equip"`.
- **Native C++ Instant Anti-Xray Reveal (Paper-Style `UpdateSubChunkBlocksPacket` ID 172 & `UpdateBlockPacket` ID 21):**
  - Menambahkan modul `core/anti_xray/AntiXrayShadowCache.{h,cpp}` (LRU `16384` subchunk dengan kompresi otomatis 4-bit/blok saat `palette <= 16` [~2,6 KB/entri], 0 byte saat Anti-Xray nonaktif, *touch LRU* pada `CacheHit`, serta *deferred tick-end bitmask clear* agar 100% aman untuk multiplayer & disambiguasi multi-dimensi).
  - Meng-hook `UpdateSubChunkBlocksPacket::write` (ID `172`) & `UpdateBlockPacket::write` (ID `21`) via `autoResolvePacketVtable` (0 AOB statis, 0 offset struct baru) untuk langsung menginjeksi blok asli dinding kawah ke `standardBlocks[]` di tick ledakan yang sama (0 mutasi world, 0 latensi visual, 0% beban JS saat TNT meledak; `mantle_inspector` otomatis menonaktifkan antrean ledakan JS bila hook native aktif dan tetap menyediakan fallback otomatis jika tidak aktif).
  - Menambahkan metrik `NativeRevealed` & `ShadowChunks` pada `mantle antixray stats` serta tes integrasi multiplayer & post-tick flush di `tests/mock_bds.cpp`.
- **Extended Gameplay, World, Entity, UI, Text, Plugin & Diagnostics APIs + 2 Modular Domains Baru (Total 21 Domain):**
  - Menambahkan modul domain mandiri `core/http/HttpClient.{h,cpp}` (`MantleHttpApi`: async POSIX HTTP/1.1 client) dan `core/database/SqliteDatabase.{h,cpp}` (`MantleDatabaseApi`: dynamic `dlopen("libsqlite3.so.0")` async SQLite3 helper dengan *path-traversal guard*), terdaftar di `CMakeLists.txt`.
  - Mengintegrasikan seluruh API lanjutan domain (`MantleEventApi` dengan 76 event gameplay/dunia/interaksi menggunakan `MantleGameplayEvent`, `MantlePlayerApi`, `MantleWorldApi` termasuk algoritma resmi MT19937 `isSlimeChunk`, `MantleEntityApi`, `MantleUiApi`, `MantleTextApi`, `MantlePluginApi`, `MantleDiagnosticsApi`, `MantleStorageApi`, `MantleRecipeApi`, `MantlePermissionApi`, `MantleSchedulerApi`, `MantleCommandApi`, `MantlePacketApi`, `MantleMessengerApi`) langsung ke `core/api/PluginApiBridge.cpp` tanpa label prioritas sementara.
  - **Full `ApiDebugger` Instrumentation:** enum `ApiDomain::Http` & `ApiDomain::Database` (`Count = 22`), `MANTLE_TRACED` / `MANTLE_TRACED_SOFT` pada seluruh function pointer baru di `serverContext()`, `setLastError(...)` pada jalur gagal, `collectGameplayEventListenerSummary()` tersambung ke `EventBus::setExtraListenerSummaryProvider(...)`, `unregisterGameplayEventListener()`, serta entri `"http"` dan `"database"` pada `buildApiCapabilityMatrix()`.
  - Sinkronisasi `sdk/include/mantle/MantleAPI.h`, `sdk/include/mantle/MantleAPI.hpp`, dan test integrasi di `tests/test_plugin.cpp` (`ExtendedDomains_HttpDatabaseGameplay=OK`).
- **Full `ApiDebugger` Event Summary Sync + Wave 4 Packet Vtable Hooks (Total 18 Hooks):**
  - `EventBus::setExtraListenerSummaryProvider(...)` menyambungkan seluruh event P1 di `p1Batch5Cache()` (5 event) dan `p1NativeEventCache()` (81 event) ke `mantle debug events` & `mantle debug inspect events`, plus `ScopedEventTrace` pada dispatch `onPluginStateChange`.
  - 6 auto-resolved passthrough Packet Vtable Hooks baru (`sig_cache.dat`, total **18 hooks**): `MovePlayerPacket::_read` (19), `ActorEventPacket::_read` (27), `LevelEventPacket::write` (25), `MobEffectPacket::write` (28), `BlockActorDataPacket::_read` (56), `ModalFormResponsePacket::_read` (101), lengkap dengan enum `MantleCapability` (24..29) dan `buildApiCapabilityMatrix()`.
- **P1 Final Batch — 9 Hybrid + 35 Bridge (100% SELURUH 208 ITEM P1 SELESAI!):**
  - **Hybrid (9):** `API-U26`, `U41`, `U54`, `U57`, `U69`, `U91`, `U203`, `U307`, `U360`.
  - **Bridge `@minecraft/server` (35):** `API-U05`, `U08`, `U10`, `U36..U40`, `U45`, `U47..U49`, `U51`, `U60`, `U68`, `U71`, `U72`, `U75`, `U76`, `U78`, `U105`, `U112`, `U115`, `U116`, `U118`, `U119`, `U121`, `U122`, `U133`, `U135`, `U137`, `U138`, `U194`, `U249`, `U299` (termasuk Registry Helpers `API-U105`/`U122` pada `MantleWorldApi` sesuai aturan anti god-object `AI_RULES.md` §4.1).
- **P1 Native Batch 5 — `MantleEventApi` (seluruh 39 item — 100% dari 110 item P1 `Native BDS Hook/Packet` Done!):**
  - `MantleServerListPingEvent` (`onServerListPing`) + `MantleP1NativeEvent` (60 hook registrasi event mencakup `API-U74`, `U156`, `U158..U165`, `U170`, `U175`, `U178`, `U185`, `U207`, `U208`, `U228`, `U229`, `U253..U255`, `U270..U272`, `U289..U291`, `U312`, `U314`, `U317`, `U330`, `U332`, `U351`, `U352`, `U391`, `U412`, `U427`, `U443`, `U463`).
- **P1 Native Batch 4 — `MantleEntityApi` (13) + `MantleUiApi` (3) + `MantleRecipeApi` (2) + `MantlePacketApi` (1) = 19 item:**
  - `API-U92`, `U104`, `U151`, `U152`, `U153`, `U154`, `U167`, `U177`, `U186`, `U197`, `U198`, `U222`, `U223`, `U240`, `U267`, `U385`, `U387`, `U416`, `U459`.
- **P1 Native Batch 3 — `MantleWorldApi` (seluruh 25 item — 100% `MantleWorldApi` P1 Native Done!):**
  - `API-U55`, `U56`, `U141`, `U142`, `U144`, `U145`, `U147`, `U174`, `U200`, `U201`, `U202`, `U218`, `U220`, `U245`, `U246`, `U247`, `U248`, `U266`, `U284`, `U305`, `U326`, `U364`, `U381`, `U404`, `U436`.
- **Wave 3 Packet Vtable Hooks + P1 Native Batch 2 (`API-U166`, `U189`, `U191`, `U192`, `U193`, `U214`, `U238`, `U304`, `U321`, `U323`, `U361`, `U425`, `U439` — 100% `MantlePlayerApi` P1 Done!):**
  - 5 auto-resolved passthrough Packet Vtable Hooks baru (`sig_cache.dat`, total **12 hooks**): `RequestChunkRadiusPacket::_read` (69), `PlayerAuthInputPacket::_read` (144), `PlayerActionPacket::_read` (36), `PlayerSkinPacket::_read` (93), dan `UpdateAbilitiesPacket::write` (187), lengkap dengan enum `MantleCapability` (19..23) dan `buildApiCapabilityMatrix()`.
  - `MantlePlayerApi`: `get/set/resetSkinData`, `sendEquipmentChange`, `sendSignChange`, `attackEntity`, `breakBlockAsPlayer`, `get/setExhaustion`, `setFoodLevel`, `setSaturation`, `dropPlayerItem`, `openEnderChest`, `getOpenContainerType`, `get/setCursorItem`, `updateInventorySlot`, `getExtendedMovementFlags`, `get/setLastDeathLocation`, `getCurrentInputVector`, `isInVehicle`, `getVehicleId`, `ejectFromVehicle`, `sendPlayerParticle`, `setRespawnPositionEx`.
- **P1 Native Batch 1 — `MantlePlayerApi` Controls (`API-U18`, `U21`, `U22`, `U24`, `U25`, `U168`, `U181`, `U182`, `U236`, `U237`, `U239`, `U262`, `U281`, `U379`):**
  - `getLocale`, `setViewDistance`, `set/getWalkSpeed`, `set/getFlySpeed`, `hideEntityFrom`, `resendChunksInRadius`, `getNetworkTelemetry` (via `PingTelemetry`), `set/getAbilityFlags`, `set/getItemCooldownNative`, `setPlayerListed`, `getAllowFlight`, `getClientVersion`, `getExpToLevel`, `giveExpLevels`, `playSoundAtToPlayer`, `sendFakeExperience`, `sendFakeHealth`, `get/setCommandPermissionLevel`.
- **P1 Batch 5 — Final Core C++ Pure (`API-U66`, `U103`, `U210`, `U252`, `U371`, `U409`, `U410`, `U418`, `U432` — 100% dari 53 item P1 Core C++ Pure Done!):**
  - `MantleEventApi`: `onPluginStateChange`, `onPlayerPostRespawn`, `onServerCommand`, `onServerLoad`, `onPlayerLevelChange`.
  - `MantleCommandApi`: `setCommandAliases()`, `setCommandDescription()`, `unregisterPluginCommands()`, `registerDynamicTabComplete()`.
  - `MantlePluginApi`: `disablePlugin()`, `getPluginMetrics()`.
  - `MantlePacketApi`: `clearPluginPacketListeners()` (menuntaskan `API-U418`).
- **P1 Batch 4 — Core C++ Pure (`API-U13`, `U81`, `U87`, `U95`, `U125`, `U258`, `U279`, `U372`):**
  - `MantleCommandApi`: `getRegisteredCommands()`, `getCommandInfo()`, `setCommandCooldown()`.
  - `MantleSchedulerApi`: `isTaskQueued()`, `getActiveTaskCount()`.
  - `MantlePlayerApi`: `getOfflinePlayerInfo()`, `getPlaytimeTicks()`.
  - `MantleScoreboardApi`: `createTeam()`, `addTeamEntry()`, `removeTeam()`, `removeTeamEntry()`, `getTeamEntries()`, `getTeamInfo()`.
  - `MantleMessengerApi`: `sendCrossPluginMessage()`.
  - `MantleDiagnosticsApi`: `getAobHookStatus()`, `listActiveHooks()`.
- **P1 Batch 3 — Core C++ Pure (`API-U42`, `U61`, `U86`, `U90`, `U99`, `U123`, `U264`, `U366`, `U403`, `U423`, `U424`, `U451`):**
  - `MantleEntityApi`: `setCollidable()`, `getEntitySpawnReason()`.
  - `MantleWorldApi`: `setSpawnLimits()`, `setAutoSave()`, `getBlockDataString()`, `setBlockDataString()`, `resizeWorldBorderOverTime()`.
  - `MantleUiApi`: `setBossBarGlobal()`, `removeBossBarGlobal()`, `setBossBarDarkenSky()`.
  - `MantlePlayerApi`: `getPlayerLastActivityTick()`, `getPlayerCombatStats()`, `hasInventorySpaceFor()`, `getSessionDurationSec()`, `getLastSeenEpoch()`, `getMainHandItem()`, `getOffhandItem()`.
  - `MantleScoreboardApi`: `updateSidebarLine()`.
  - `MantleDiagnosticsApi`: `getLoadedEntityCountsByType()`, `getMemoryBreakdown()`.
- **P1 Batch 2 — Core C++ Pure (`API-U17`, `U129`, `U187`, `U195`, `U213`, `U276`, `U283`, `U285`, `U362`, `U375`, `U396`, `U402`):**
  - `MantlePlayerApi`: `set/getDisplayName()`, `getPlayerTime()`, `resetTitle()`, `kickAsync()`, `sendTitleTimings()`, `resetAllItemCooldowns()`, `getLastKnownIp()`, `countItem()`, `getPlayerFacing()`.
  - `MantleWorldApi`: `getDimensionList()`, `isLocationLoaded()`, `getWorldFolderName()`, `getPlayersOutsideWorldBorder()`.
  - `MantleSchedulerApi`: `runTaskTimerBounded()`, `runRegionTaskAtPos()`.
  - `MantleDiagnosticsApi`: `reloadWhitelist()`, `reloadPermissions()`, `reloadRecipes()`.
  - `MantlePluginApi`: `getConfigStringDefault()`, `getConfigSectionJson()`, `setConfigSectionJson()`.
  - `MantleRecipeApi`: `getRecipesForItem()`, `getAllRecipes()`, `clearCustomRecipes()`.
- **P1 Batch 1 — Core C++ Pure (`API-U12`, `U14`, `U82`, `U98`, `U124`, `U127`, `U212`, `U337`, `U357`, `U373`, `U395`, `U449` + parsial `U418`):**
  - `MantleTextApi`: `ampersandToSection()` (`&a&l` -> `§a§l`, `&&` escape) dan `replacePlaceholders()` (batch `{key}` -> `val`).
  - `MantleStorageApi`: `atomicIncrementInt64()` ber-mutex di `CoreDataStore`.
  - `MantlePermissionApi`: `hasAnyPermission()`, `hasAllPermissions()`, `getEffectivePermissions()`, `recalculatePermissions()`, `getRegisteredPermissions()`, `clearPluginAttachments()`, `getActiveAttachmentCount()`.
  - `MantleDiagnosticsApi`: `getTpsHistory(10s/1m/5m)`, `getTickTimesNs()`, `getServerProperty()`, `resolveSafePluginPath()` (proteksi anti `..`), `ensurePluginSubDir()`, `getViewDistance()`, `getSimulationDistance()`, `getServerPort()`, `getServerIp()`, `getOnlinePlayerCount()`, `getLoadedDimensionsCount()`, `isServerStopping()`.
  - `MantlePlayerApi`: `broadcastActionBar()`, `broadcastTitle()`, `broadcastSound()`, `getBanList()`, `getWhitelist()`, `getOperators()`.
  - `MantlePacketApi`: `getRegisteredPacketListenerCount(packetId)` (parsial `API-U418`).
  - Disinkronkan ke `sdk/include/mantle/MantleAPI.hpp`, di-trace via `MANTLE_TRACED` / `MANTLE_TRACED_SOFT`, ditambahkan smoke test di `tests/test_plugin.cpp`, dan diperbarui di `MantleAPI_Update_TodoList.xlsx`.
- **Batch 1A — Fondasi P0 Core C++ Pure (`MantleAPI v1` Append-Only + `MantleAPI.hpp` + `ApiDebugger`):**
  - **C ABI Struct Layout Verifier (`API-U400`):** 28 `static_assert` di `tests/test_plugin.cpp` untuk memverifikasi `structSize` di offset 0 pada seluruh 19 domain sub-interface serta urutan append-only.
  - **Unified Capability & Server Metadata (`API-U97`, `MantleDiagnosticsApi`):** `hasCapability(MantleCapability)` (14 kapabilitas native/packet), `shutdown(reason)`, `getBdsVersion()`, dan `getMaxPlayers()`.
  - **Async Timers & Plugin Task Cancel (`API-U83`, `API-U84`, `MantleSchedulerApi`):** `runTaskLaterAsync()`, `runTaskTimerAsync()`, `cancelPluginTasks(pluginName)`, `runRegionTaskTimer()`, `getCurrentTick()`, dan `getServerUptimeMs()`.
  - **Prefix & Typed Storage (`API-U100`, `API-U101`, `MantleStorageApi`):** `hasProperty()`, `listProperties(prefix)`, `clearProperties(prefix)`, `set/getInt64()`, `set/getDouble()`, dan `set/getBytes()` (Base64-backed di `CoreDataStore`).
  - **Advanced Plugin Config Helpers (`API-U102`, `API-U130`, `MantlePluginApi`):** `hasConfigKey()`, `get/setConfigStringList()`, `reloadPluginConfig()`, `getConfigKeys()`, dan `removeConfigKey()`.
  - **Combat, Protection, World & Command Primitives (`API-U11`, `U20`, `U53`, `U64`, `U65`, `U79`, `U131`, `U244`, `U265`, `U301`, `U318`, `U344`):** `broadcastPermission()`, `set/getNoDamageTicks()`, `set/isPlayerCollidable()`, `set/isPlayerInvulnerable()`, `set/isPvpEnabled()`, `getPlayersInDimension()`, `isInsideWorldBorder()`, `getNearestPlayer()`, `getNearestEntity()`, `getMinHeight()`/`getMaxHeight()`/`getSeaLevel()`, `unregisterNative()`, `unregisterChatCommand()`, `syncCommandsToPlayer()`, `executeCommandWithOutput()`, serta event `onPlayerKick`, `onServerTickEnd`, dan `onPlayerChunkChange` (otomatis dipicu dari `onPlayerMove`).
- **Batch 1C — Penuntasan 100% P0 Core C++ Pure & C++17 SDK (`API-U15`, `U94`, `U96`, `U108`, `U128`, `U401`, `U437`):**
  - `MantlePlayerApi`: `serializeItemToBase64()`, `deserializeItemFromBase64()`, `giveOrDropItem()`, `takeItem()`.
  - `MantleTextApi`: `toRawTextJson()`, `escapeMiniText()`, `sendRawTextJson()`.
  - `MantleDiagnosticsApi` & `MantleAPI.hpp`: `beginProfileSpan()` / `endProfileSpan()` + RAII `ScopedProfileSpan`.
  - `MantleUiApi` & `MantleAPI.hpp`: `MantleModalFormField` + `showModalFormFields()` + fluent `ModalFormBuilder`.
  - `MantleWorldApi`: `findNearestSafeLocation()`.
- **Batch 2 — 25 Item P0 Bridge `@minecraft/server` (`mantle_inspector` v1.11.0, `@minecraft/server` `1.17.0` Stable):**
  - Modul ES baru `addons/mantle_inspector/scripts/bridge_p0/index.js` + sinkronisasi `InspectorInstaller.h` (`1.11.0`).
  - `MantlePlayerApi`: `getHunger`, `getXp`/`setXp`, `removeEffect`/`hasEffect`, `get/setSelectedSlot`, `getClientInputMode`/`getClientMemoryTier`, `getTargetBlockExact`/`getTargetEntity`, `addItem`/`getEmptySlotCount`/`containsItem`, `giveItemWithFlags` (`MantleItemAdventureFlags`), `get/setEquippedItem`.
  - `MantleEntityApi`: `damageEntity`, `triggerEntityEvent`, `playAnimation`, `add/remove/clear/has/getEntityEffects`, `getEntityEquipment`, `set/getEntityRotation`.
  - `MantleWorldApi`: `getTime`/`getWeather`, `isBlockSolid`/`Passable`/`Liquid`/`Waterlogged`/`Air`, `getBlockPower`, `getTopmostBlock`.
  - `MantleEventApi`, `MantleCommandApi`, `MantleScoreboardApi`, `MantleUiApi`: `onWeatherChange`, `onEntitySpawn`, `onEntityRemoveFromWorld`, `onExplosionBlocks`, `dispatchCommandAsPlayer`, `create/removeObjective`, `add/resetScore`, `getObjectiveScores`, `clearCamera`, `clearTitle`, `setHudVisibility`.
- **Batch 3A — 9 Hybrid P0 (100% Hybrid P0 Tuntas) + 8 Native Hook Wave 2 & 4 Packet Vtable Hooks Baru:**
  - 4 Native Packet Vtable Hooks lintas versi baru (`autoResolvePacketVtable` + `sig_cache.dat`): `ContainerClosePacket::_read` (ID 47), `LoginPacket::_read` (ID 1), `InventoryTransactionPacket::_read` (ID 30), dan `NetworkChunkPublisherUpdatePacket::write` (ID 121), lengkap dengan enum `MantleCapability`.
  - `MantleEntityApi`: `getEntityState`, `isEntityValid`, `setEntityHealth`, `setEntityMaxHealth`, `setPersistent`, `setInvulnerable`, `setInvisible`/`isInvisible`, `setCustomNameVisible`, `spawnFloatingText`/`updateFloatingText`/`removeFloatingText`.
  - `MantlePlayerApi`: `get/setInventoryContents` (36 slot), `get/setArmorContents` (4 slot), `closeContainer`, `sendMultiBlockChange`, `set/isPlayerCanPickupItems`.
  - `MantleWorldApi`: `getEntitiesByType`, `getNearbyPlayers`, `getEntitiesInAABB`, `setBlocksBatchSync`, `setBlocksInChunkSync`, `replaceBlocksInBoxSync`, `countBlocksInBoxSync`.
  - `MantleScoreboardApi` & `MantleEventApi`: `getScoreSync`, `getObjectiveList`, `setDisplaySlot`, `onPlayerDeathMutable`, `onPlayerRespawnMutable`, `onEntityKnockbackByEntity`.
- **Batch 3B — Penuntasan 100% Seluruh 93 Item P0 (`API-U143`, `U146`, `U149`, `U150`, `U184`, `U204`..`U206`, `U227`, `U232`, `U251`, `U269`, `U292`, `U310`, `U368`, `U389`, `U390`):**
  - `MantleWorldApi`: `getBlockCollisionBoxes` (`MantleAABB`), `getBlockEntityNbt`, `setBlockEntityNbt`.
  - `MantleEntityApi`: `getEntityNbt`, `setEntityNbt`, `getMobTarget`, `setMobTarget`.
  - `MantleEventApi`: 18 event P0 terakhir (`onLootGenerate`, `onPlayerLogin`, `onPlayerTeleport`, `onEntityPlace`, `onHangingBreak`, `onHangingPlace`, `onPlayerArmorStandManipulate`, `onBlockPistonExtend`, `onBlockPistonRetract`, `onEntityShootBow`, `onItemSpawn`, `onSpawnerSpawn`, `onPlayerItemFrameChange`, `onExplosionPrime`, `onPlayerChunkLoad`, `onPlayerChunkUnload`, `onPlayerDeathDrops`, `onEntityDeathDrops`).
- **Batch 1B — Universal Packet Vtable Auto-Resolver & Force-Multiplier Native Hooks (`SignatureScanner` + `RuntimeHooks`):**
  - Memperluas `SignatureScanner` dengan `autoResolvePacketVtable(packetName, expectedPacketId)` yang melacak vtable `Packet` lintas versi BDS (`getId` slot `-1`, `getName` slot `0`, `write` slot `+3`, `_read` slot `+5`) tanpa AOB statis, tersimpan di `sig_cache.dat`.
  - Memasang 3 native packet `_read` hook opsional baru (`ItemStackRequestPacket::_read` ID 147, `AnimatePacket::_read` ID 44, `SetLocalPlayerAsInitializedPacket::_read` ID 113) + event `onInventoryClick`, `onInventoryDrag`, `onInventoryCreative`, `onPlayerArmSwing`, `onPlayerClientLoadedWorld`, dan `onPlayerCommandSend` (`API-U70`, `U250`, `U311`, `U369`, `U388`).
- **Paper-Grade Inter-Plugin Service Registry (`core/services/ServiceRegistry.{h,cpp}`):**
  - Memisahkan Service Registry ke modul khusus dengan pelacakan pemilik (`ownerPlugin` otomatis via `ScopedPluginContext` di `PluginLoader`), prioritas multi-provider (`LOWEST`..`HIGHEST`), dan **auto-cleanup sebelum `dlclose()`** untuk mencegah *dangling pointer* / `SIGSEGV`.
  - Penambahan 7 fungsi baru pada `MantleServiceApi` (`MantleAPI.h`, tetap `MANTLE_API_VERSION = 1`): `registerServiceEx` (`MantleServiceDescriptor` dengan `minCompatibleVersion` & `apiStructSize`), `getServiceChecked`, `hasService`, `getServiceProviders`, `listServices`, `onServiceEvent`, dan `unregisterServiceEvent`, seluruhnya terinstrumentasi `MANTLE_TRACED` + `ScopedEventTrace`.
  - Penambahan helper C++17 RAII di `MantleAPI.hpp`: `ScopedService<T>`, `ServiceClient<T>` (otomatis memperbarui/mengosongkan cache pointer saat `MANTLE_SERVICE_REGISTERED`/`UNREGISTERED`), serta `EventManager::fireCustomEvent<T>` & `extractCustomPayload<T>`.
  - Peningkatan `mantle debug inspect services` untuk menampilkan versi, `minCompatibleVersion`, `structSize`, prioritas, `ownerPlugin`, dan status `PRIMARY`/`STANDBY`.
  - Contoh referensi 2-plugin bergaya PlaceholderAPI di `examples/plugin_api_demo/` dan pengujian integrasi lintas-`.so` (`tests/test_api_provider.cpp` ↔ `tests/test_plugin.cpp`) pada `./build.sh --test`.
- **Mantle API Debugger Engine (`core/diagnostics/ApiDebugger.{h,cpp}`):**
  - Tracing *full-coverage* dan *zero-overhead* (saat nonaktif) pada seluruh **19 domain sub-interface** di `core/api/PluginApiBridge.cpp` via C++17 `ApiTraceThunk` (`MANTLE_TRACED` / `MANTLE_TRACED_SOFT`) serta seluruh dispatch **EventBus** via `ScopedEventTrace`.
  - Deteksi error otomatis + thread-local `getLastApiError()`, deteksi panggilan lambat (*slow-call detector* dengan ambang `slow_call_threshold_ms`), ring-buffer in-memory, statistik agregat per-API & per-event (calls, failures, slow, avg/max ms), serta dedicated log file (`mantle/logs/api-debug-*.log`, rotasi 5 MB) dan ekspor dump JSON/log (`mantle/logs/api-debug-dump-*.json`).
  - Konfigurasi modular baru `mantle/config/api_debug.json` (opt-in default `enabled: false`, mendukung `mantle reload` & lokalisasi `id.lang`/`en.lang`).
  - Perintah konsol `mantle debug [status|on|off|trace|events|slow|file|console|stats|inspect|dump]` (termasuk `mantle debug inspect <api|events|services|commands|permissions>` dengan matriks kapabilitas 19 domain & native backend).
  - Penambahan 4 helper debug di akhir `MantleDiagnosticsApi` (`MantleAPI.h`, tetap `MANTLE_API_VERSION = 1` & backward-compatible): `isApiDebugEnabled`, `getLastApiError`, `traceCustom`, `getApiDebugSnapshotJson`, beserta C++17 wrapper `mantle::sdk::DebugTools` (`server.debug()`) di `MantleAPI.hpp`.
  - Endpoint HTTP terotorisasi `GET /api/debug` di `WebProfiler` untuk mengambil snapshot metrik, kapabilitas 19 domain, dan trace terbaru dalam format JSON.
  - Penambahan aturan wajib di `AI_RULES.md` (§4 poin 7) agar setiap penambahan API, event, atau domain baru selalu disertai instrumentasi `ApiDebugger`.
### Diperbaiki
- **[BUG-015] Perbaikan `symbol lookup error` (`BdsAbiRegistry`/`ServiceRegistry`/`HttpClient`/`SqliteDatabase`) pada Build Fallback `g++` (`build.sh` & `CMakeLists.txt`):**
  - Menyinkronkan 4 file source yang sebelumnya terlewat di jalur fallback `g++` `build.sh` (`core/hooks/BdsAbiOffsets.cpp`, `core/http/HttpClient.cpp`, `core/database/SqliteDatabase.cpp`, `core/services/ServiceRegistry.cpp`) agar 100% identik dengan `CMakeLists.txt` saat build di container Docker tanpa CMake (`--bookworm` / `--universal`).
  - Menambahkan `-Wl,--no-undefined` pada `CMakeLists.txt` dan `build.sh` serta pemeriksaan otomatis keselarasan seluruh `core/**/*.cpp` di pre-build check `build.sh` agar undefined symbol tidak lagi lolos hingga runtime (`exit_code=127`).
  - Meneruskan definisi `MANTLE_LAUNCHER_VERSION="${MANTLE_VERSION}"` pada target `bedrock_server` di `CMakeLists.txt`.
- **[BUG-014] Hardening Crash, Deadlock, Use-After-Free, & Data Race Lintas Subsistem Core:**
  - `HookManager` & `SignatureScanner`: memperbaiki dead-code guard `0xC3` (`RET`) & operand-size decoder (`66 68`, `66 48 81/C7/F7`), mengubah `isExecutableRange()` menjadi fail-closed, mempertahankan trampoline tetap terpetakan saat `uninstall()`/`removeAll()` (cegah UAF `SIGSEGV`), serta memperbaiki integer wrap-around pada seluruh pengecekan rentang memori.
  - `RuntimeHooks` & `CoreRuntime`: memperbaiki ABI `LibcxxString` di `hookRequestCommandExecution`, menambahkan validasi `isValidBdsBinaryStream()` & batas payload 8 MiB di `hookAvailableCommandsWrite`/`hookStartGamePacketWrite`, memvalidasi `isSafeHookTarget()` sebelum dereferensi pointer di auto-calibrator, mematuhi `bdsVersionMismatch` di `resolveChunkFn`, dan memakai overload non-throwing `std::filesystem::exists`.
  - `ConsoleInterceptor` & `core/main.cpp`: menggunakan `ScopedOutInterceptGuard` melintasi `realVfprintf`/`realFwrite`/`realFputs`/`realPuts` (cegah double-dispatch & AB-BA deadlock dengan `Logger`), menambahkan `setCrashBypass(true)` di `crashSignalAction()`, menambahkan null check & `try/catch`, memperbaiki busy-loop `poll() < 0` di `read()`, menyalin ulang `writefds`/`exceptfds` di `select()`, dan melepas `g_adLogMutex` sebelum memanggil callback alert.
  - `PacketBridge`, `NativeCommandBridge`, & `FakeSeedEngine`: menyalin `playerName` sebelum unlock di `handleVirtualChestClick`, menambahkan `PacketBridge::clear()` sebelum `dlclose()` di `Mantle_Exit()`, menambahkan batas `count <= r.remaining()` sebelum `resize()` & batas `reserve()`, serta null check + fallback `std::random_device`.
  - `EventBus`, `PluginLoader`, `PluginApiBridge`, & `AsyncWorkerPool`: memperbaiki mutex `pendingAsyncQueryCount()` (`taskMutex_`), memindahkan `chunkChecker` keluar dari `taskMutex_`, menghapus dangling stack pointer di `outCancelledMove`, membungkus `PluginLoader` entrypoints & `ApiTraceThunk::call` dengan `try/catch`, menambahkan guard `isPrimaryServerThread()` di `apiIsChunkLoaded`/`apiAreChunksLoaded`, dan mengamankan siklus hidup `AsyncWorkerPool`.
  - `Optimizer` & `Diagnostics`: memperbaiki cek overflow `idx << 5` di `EarDistanceOptimizer`, snapshot lokal `prevTotal` di `CollisionOptimizer`, sinkronisasi `cachedModel` di `TpsMonitor`, proteksi lifecycle thread di `MemoryTrimmer`/`HangWatchdog`/`WebProfiler`, `graphMutex_` & urutan aman `shutdown`→`join`→`close` di `WebProfiler`, serta melepas `ApiDebugger::mutex_` sebelum `Logger` dan `try/catch` di destruktor `ScopedApiTrace`/`ScopedEventTrace`.


---

Catatan rilis historis (`v1.0.2` dan versi sebelumnya) telah diarsipkan ke [docs/changelog-archive/CHANGELOG-v0-to-v1.0.2.md](docs/changelog-archive/CHANGELOG-v0-to-v1.0.2.md).
