# Changelog MantleBDS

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

## [1.0.2] - Native Fake Seed & Anti-Xray (Ore Obfuscation Engine)
### Diperbaiki
- **[BUG-013] Perbaikan Reveal Permukaan Kawah TNT Masif pada Anti-Xray Mode 2 (`mantle_inspector` v1.10.4):**
  - Memecah logika neighbor reveal ke modul ES `addons/mantle_inspector/scripts/antixray/` (`blocks.js`, `reveal_queue.js`, `index.js`) dengan *boundary extraction* 6-sisi pada seluruh `getImpactedBlocks()` ledakan (menghapus batas keras 16 blok) dan antrean reveal lintas-tick berbasis budget (`64` write / `256` read per tick, 0% overhead saat idle/nonaktif).
  - Menjaga prioritas reveal langsung untuk mining manual (`playerBreakBlock`), mengantrekan tetangga blok gravitasi (`sand`/`red_sand`/`gravel`), menyinkronkan 7 blok replaceable yang sebelumnya terlewat (`polished_deepslate`, `deepslate_bricks`, `cracked_deepslate_bricks`, `deepslate_tiles`, `cracked_deepslate_tiles`, `stonebrick`, `sculk_catalyst`), serta meneruskan `max_y_nether` dari `CoreRuntime.cpp`.
- **[BUG-012] Native CrashGuard `MountPathingGoal::tick()` (`SIGSEGV FaultAddr=0x238`) & Hardening Shutdown `ConsoleInterceptor`:**
  - Menambahkan Auto-Calibrator vtable lintas versi `SignatureScanner::autoResolveGoalTickAndCanContinue("MountPathing")` (`vtable[7]` `tick` & `vtable[3]` `canContinueToUse`) tanpa hardcode offset struct internal BDS.
  - Memasang hook `MountPathingGoal::tick[CrashGuard]` (selalu aktif) yang memvalidasi `canContinueToUse()` sebelum menjalankan `tick()`, mencegah null-pointer dereference (`FaultAddr=0x238`) saat target mob tunggangan/jockey mati/despawn/terhapus, lengkap dengan counter `CrashGuards` di `mantle stats` & verifikasi di `tests/mock_bds.cpp`.
  - Menambahkan guard `!isEnabled()` pada `ConsoleInterceptor::injectBdsCommand()` dan `injectBdsCommandSilent()` agar panggilan command dari `Mantle_OnUnload()` plugin saat shutdown menjadi no-op aman.
- **[BUG-011] Auto-Guard `FakeSeed` (`client-side-chunk-generation-enabled`) & Trailing-Bytes `AntiXrayEngine`:**
  - Membaca `server.properties` secara *read-only*; bila `client-side-chunk-generation-enabled=true` (atau belum diset/default BDS), aktivasi `FakeSeed` otomatis ditolak di semua jalur (`config`, `API`, `mantle fakeseed`, & `hookStartGamePacketWrite`) dengan `[WARN]` eksplisit dan status `BLOCKED` hingga admin menyetel `client-side-chunk-generation-enabled=false` lalu restart server.
  - Menambahkan `[WARN]` rekomendasi pada `AntiXray` bila `client-side-chunk-generation-enabled=true`.
  - Menyalin ulang *trailing bytes* (Block Entity NBT) setelah layer blok pada `tryProcessSubChunkPacketCerealLayout` & `tryProcessSubChunkPacketLayout` di `AntiXrayEngine`, diverifikasi di `tests/mock_bds.cpp`.
### Ditambahkan
- **Fake World Seed (`fake_seed` di `mantle/config.json` & `mantle fakeseed`):**
  - Konfigurasi bawaan `fake_seed` (`enabled`, `mode`: `"random"` / `"fixed"`, `seed` 64-bit number/string, `per_player_random`) yang langsung dimuat saat startup & `mantle reload`.
  - Perintah console `mantle fakeseed [status|on|off|set <seed>|random]` serta counter statistik `patched` pada `mantle info`.
  - Tetap 100% sinkron dengan `MantleAPI v1` (`ctx->worlds->setFakeSeed` / `getFakeSeed` / `isFakeSeedAvailable`).
- **Native Anti-Xray / Ore Obfuscation (`core/anti_xray/BlockRuntimeHasher.{h,cpp}` & `AntiXrayEngine.{h,cpp}`):**
  - Mengganti stub `hookSubChunkPacketWrite` menjadi engine obfuscation C++17 penuh dan menambahkan hook `LevelChunkPacket::write` untuk chunk non-SubChunkRequest.
  - Implementasi resmi **Bedrock FNV-1a 32-bit Block State Runtime ID** (`block_network_ids_are_hashes = true`) untuk BDS 1.19.80–1.26+.
  - **Engine Mode 1 (Hide Ores):** menyembunyikan ore berharga yang tertutup 6 sisi oleh blok occluder padat menjadi `stone` (Overworld `Y >= 0`), `deepslate` (`Y < 0`), `netherrack` (Nether), atau `end_stone` (End).
  - **Engine Mode 2 (Obfuscate / Fake Ores):** menyembunyikan ore asli yang tertutup sekaligus menyuntikkan fake ore deterministik pada 51 jenis blok gua & bawah tanah yang tertutup penuh (`tuff`, `calcite`, `dripstone_block`, `smooth_basalt`, `amethyst_block`, `sculk`, `terracotta`, dll., default `fake_ore_density: 1.0`).
  - **Kompatibilitas Penuh Live BDS 1.26:** mendukung layout Cereal `SubChunkPacket` BDS 1.26 (termasuk `HeightMapData` 272-byte) serta hook `ClientCacheStatusPacket::_read` (menonaktifkan Client Blob Cache saat Anti-Xray aktif agar 0% disconnect `"Block"`).
  - **Occluder Whitelist (100% Add-on Safe) & Strict Boundary Check:** ore yang menyentuh udara/air/lava/kaca/blok custom add-on tidak pernah disembunyikan; paket `cache_enabled = true` atau format tak dikenal dilewati utuh tanpa korupsi.
  - **Neighbor Block Reveal (`mantle_inspector` v1.10.2):** otomatis me-refresh blok tetangga non-container saat `playerBreakBlock`, `explosion`, atau `pistonActivate` ketika Anti-Xray aktif (0% beban saat mati) via `scriptevent mantle:antixray`.
  - Konfigurasi `anti_xray` di `mantle/config.json`, perintah console `mantle antixray [status|on|off|mode <1|2>|stats]`, sinkronisasi `ctx->worlds->setAntiXrayConfig`, serta verifikasi end-to-end di `tests/mock_bds.cpp` (Mode 1 + Cache-Safety).

## [1.0.1] - Ekspansi Unified `MantleAPI v1` (19 Modular Domain Sub-Interfaces, Tetap `MANTLE_API_VERSION = 1`)
### Ditambahkan
- **5 Sub-Interface Domain Baru (`MantleServerContext` kini memiliki 19 Modular Domains):**
  - `storage` (`MantleStorageApi`): Persistent Dynamic Properties untuk `WORLD`, `PLAYER`, dan `ENTITY` (`setProperty`, `getProperty`, `removeProperty`).
  - `packets` (`MantlePacketApi`): Safe Filtered Network Packet Hooks (`onPacketReceive`, `onPacketSend`, `unregister`).
  - `plugins` (`MantlePluginApi`): Inspeksi metadata plugin runtime (`getPluginInfo`, `isPluginEnabled`, `getLoadedPlugins`) + built-in JSON/YAML Config Helper (`loadPluginConfig`, `saveDefaultConfig`, `get/setConfig*`).
  - `recipes` (`MantleRecipeApi`): Custom Recipe Registry (`addShapedRecipe`, `addShapelessRecipe`, `addFurnaceRecipe`, `removeRecipe`, `syncRecipesToPlayer`).
  - `text` (`MantleTextApi`): Rich Text MiniMessage-style Formatter (`formatMiniText` `<red><bold>...</bold></red>` → `§`, `stripFormatting`).
- **Perluasan 14 Sub-Interface Existing (34 API & 24 Job Roadmap):**
  - **Entity Identity & Control (`MantleEntityApi`):** `spawn()` kini mengembalikan `int64_t` ActorUniqueID; tambah `uniqueId`/`runtimeId` pada `MantlePlayerState` & struct event; `queryInRadiusSync`, `get/setAttribute`, `setAI`/`hasAI`, `setGravity`, `setSilent`, `get/setVelocity`, `setFireTicks`, `lookAt`, `addPassenger`/`ejectPassengers`, `add/remove/hasScoreboardTag`, `setEntityEquipment`.
  - **Async & Lifecycle-Bound Scheduler (`MantleSchedulerApi`):** `runTaskAsync` (worker thread pool C++), `isPrimaryThread`, `runEntityTaskLater`/`Timer` (auto-cancel saat entity despawn/mati), `runRegionTaskLater` (validasi chunk aktif).
  - **Per-Slot Inventory, Item NBT, Player Control & Paper Primitives (`MantlePlayerApi`):** `getHeldItem`, `get/setSlotItem`, `clearInventory`, `syncInventory`, `queryInventorySync`, `customTagJson`/`nbtBase64` pada `MantleItemStack`, `setImmobile`, `setScale`, `setInvisible`, `hidePlayerFrom`, `setMaxHealth`, `setRespawnPos`, `broadcastMessage`, offline cache `getXuidByName`/`getNameByXuid`, serta Paper-style server primitives (`banPlayer`, `banIp`, `unbanPlayer`, `isBanned`, `setWhitelistEnabled`/`setWhitelisted`/`isWhitelisted`, `set/getItemCooldown`, `set/resetPlayerTime`, `set/resetPlayerWeather`, `setInputPermissions`).
  - **World, BlockState, Structures, Raycast, ChunkSnapshot, Fake Visuals & WorldBorder (`MantleWorldApi`):** `get/setContainerItem`, `get/setSignText`, `get/setBlockStateSync`, `getHighestBlockY`, `get/setGamerule`, `dropItem`, `createExplosion`, `playSoundAt`, `add/removeTickingArea`, `save/loadStructure`, `sendFakeBlock`/`clearFakeBlocks`, `spawn/update/removeFakeEntity`, `raycastBlock`/`raycastEntity`, thread-safe `getChunkSnapshot`/`freeChunkSnapshot`, `get/setBiomeAt`, `getLightLevel`, Paper-style `get/setWorldBorder`, `get/setSpawnLocation`, `saveAll`.
  - **UI Camera, Fog & Virtual Chest GUI (`MantleUiApi`) & Scoreboard (`MantleScoreboardApi`):** `setCameraFade`, `setCameraPreset`, `cameraShake`, `pushFog`/`popFog`, `openVirtualChest`/`updateVirtualChestSlot`/`closeVirtualChest`, serta `setBelowName`/`clearBelowName`/`setListScore`.
  - **EventBus & Custom Event Bus (`MantleEventApi`):** `registerCustomEvent`/`fireCustomEvent`/`onCustomEvent`, `MantleSpawnReason`, `recipients` di `MantleChatEvent`, editable `damage` di `hookActorHurt`, serta 40+ event baru (Protection/Anti-Grief, Combat, Lifecycle, Player Granular, World/Redstone, Gameplay & ResourcePack).
  - **Logger & C++17 SDK (`MantleAPI.hpp`):** `logger->debug()`, RAII `ScopedTask` & `ScopedAttachment`, lambda overloads `std::function<void()>`, serta wrapper `StorageManager`, `PluginManager`, dan `TextFormatter`.

## [1.0.0] - Fresh Public Debut (`MantleBDS v1.0.0`, Clean Rewrite Paper-Style `MantleAPI v1`)
### Ditambahkan
- **Paper-Style Modular `MantleAPI v1` (`sdk/include/mantle/MantleAPI.h` + `MantleAPI.hpp`):**
  - Merombak `MantleServerContext` dari flat struct menjadi **14 modular domain sub-interfaces** (`logger`, `events`, `commands`, `permissions`, `services`, `scheduler`, `players`, `worlds`, `entities`, `ui`, `scoreboard`, `messenger`, `diagnostics`, `unsafe`), masing-masing diawali `uint32_t structSize`.
  - **C++17 Header-Only Wrapper (`sdk/include/mantle/MantleAPI.hpp`):** `mantle::sdk::Server`, `ScopedListener` (RAII), `ItemStackBuilder`, `PermissionManager`, `CommandManager`, `EventManager`, `Scheduler`, `ServiceManager`, dan `PlayerManager`.
  - **Built-in Paper-Style Permission Engine (`core/permissions/PermissionManager.{h,cpp}`):** `registerPermission` (`TRUE`/`FALSE`/`OP`/`NOT_OP` + recursive `children`), `hasPermission`, `getPermissionValue`, `isOp`/`setOp`, runtime `PermissionAttachment` (dengan *wildcard* bertingkat `a.b.*`/`*` & explicit negation), pembacaan *read-only* `permissions.json` BDS dengan auto-refresh `mtime`, serta **External Provider Hook** (`registerProvider`/`unregisterProvider`, model LuckPerms/MantlePerms).
  - **Integrasi Command Permission:** `commands->setNativePermission` & `commands->setChatCommandPermission` otomatis mengecek izin sebelum mengeksekusi command (console selalu bypass).
  - **EventBus Seragam ala Paper:** 6-level `MantleEventPriority` (`LOWEST`..`MONITOR`), `bool ignoreCancelled`, struct event seragam (`MantleTickEvent`, `MantlePlayerJoinEvent`, `MantlePlayerQuitEvent`, `MantlePlayerRespawnEvent`), serta `events->unregister(listenerId)`.
  - **Plugin Dependency Ordering (`PluginLoader`):** dukungan `depend` & `softDepend` pada `MantlePluginInfo` dengan *topological sort* deterministik.
  - **Service Priority:** `services->registerService(..., MantleServicePriority)` + `unregisterService`.
  - **Governance Rules (`AI_RULES.md`):** menambahkan aturan arsitektur Paper-style untuk menjaga kebersihan SDK ke depan.
### Diubah / Dihapus
- **Pembersihan Fitur Domain Plugin dari Core & Behavior Pack (`mantle_inspector` v1.9.0):**
  - Menghapus `MantleProtectionRegion`, `MANTLE_REGION_FLAG_DENY_*`, `upsert/remove/clearProtectionRegion`, dan `setPlayerChatMuted` dari `MantleAPI.h`, `EventBus`, `core/main.cpp`, dan `addons/mantle_inspector/scripts/main.js` agar core murni *event-based* seperti Paper.
- **Penyatuan Duplikasi API:**
  - `giveItem` + `giveCustomItem` + `giveCustomItemEx` digabung menjadi `players->giveItem(playerName, const MantleItemStack*)`.
  - `showActionForm` + `showActionFormWithIcons` digabung menjadi `ui->showActionForm(...)` (`iconPath` opsional `NULL`).
  - `executeBdsCommand` + `executeBdsCommandSilent` digabung menjadi `commands->dispatchCommand(cmd, bool silent)`.
### Fitur Inti Lainnya pada Baseline `MantleAPI v1`
- **Perluasan `MantleAPI v1` (10 Kelompok Fitur Append-Only, Tetap `MANTLE_API_VERSION = 1`):**
  - **Plugin Lifecycle Events:** `registerConfigReloadCallback` (terpicu saat `mantle reload`) & `registerServerStoppingCallback` (terpicu tepat sebelum `stop` / `Mantle_Exit()` dengan guard *at-most-once*).
  - **ActionForm dengan Icon & UI Modern:** `showActionFormWithIcons` (`MantleActionFormButton` dengan `iconPath` via `mantle_inspector` v1.8.0), `isNativeUiPacketsAvailable`, `setBossBar`, `removeBossBar`, `sendToast`.
  - **Native Synchronous Block Read/Write:** `isNativeBlockAccessAvailable`, `getBlockAtSync`, `setBlockAtSync`, `fillBlocksSync` (batas aman `32.768` blok/panggilan) + kalibrasi AOB `BlockSource::getBlock` (`unique=1`) pada BDS `1.26-35c6d72d`.
  - **Pre-Login, Network Info & Movement Flags:** `isNativePreLoginAvailable`, `registerPlayerPreLoginCallback` (cancelable + `kickReason`), `getPlayerNetworkInfo` (IP, `MantleDeviceOS`, ping), dan `getPlayerMovementFlags` (`onGround`, `sprinting`, `sneaking`, `gliding`, `swimming`, `flying`, `inWater`).
  - **Fake World Seed & Anti-Xray:** `isFakeSeedAvailable`, `setFakeWorldSeed`, `getFakeWorldSeed` (hook `StartGamePacket::write` terkalibrasi `unique=1` pada BDS `1.26-35c6d72d`, patching 8-byte seed in-place di `BinaryStream` tanpa menyentuh seed server asli), serta `isAntiXrayAvailable`, `setAntiXrayConfig` (hook `SubChunkPacket::write` terkalibrasi `unique=1`).
  - **Anti-Dupe & Proteksi Lanjutan:** `isNativeAntiDupeAvailable`, `registerItemStackRequestCallback`, `registerItemDropCallback`, `registerItemPickupCallback`, `registerContainerOpenCallback`, `registerPlayerDimensionChangeCallback`, `registerPistonMoveCallback`, `registerMobSpawnCallback` (lazy-enabled di `mantle_inspector` v1.8.0).
  - **Essentials, Transfer & MOTD:** `setPlayerFlight`, `setPlayerHunger`, `transferPlayer`, `setServerMotd`, `setMaxPlayers`.
  - **Entity Control, Enhanced Item & Scoreboard:** `queryEntitiesInRadius`, `removeEntity`, `setEntityNameTag`, `teleportEntity`, `giveCustomItemEx` (enchantments, durability, keepOnDeath, lockMode), `queryScore`, `setScore`.
  - **Diagnostics & Integration Tests:** Status `BlockAccess`, `PreLoginHook`, `FakeSeedHook`, `AntiDupeHook`, dan `AntiXrayHook` pada `mantle info`, plus uji *end-to-end* penuh di `tests/mock_bds.cpp`, `tests/test_plugin.cpp`, dan `build.sh`.
- **Chunk Generation & Load State Query (`sdk/include/mantle/MantleAPI.h`, `core/main.cpp`, `core/scanner/SignatureScanner.{h,cpp}`, `core/config/Config.cpp`):**
  - Menambahkan 3 fungsi query status chunk native langsung ke fresh **`MantleAPI v1`** (`MANTLE_API_VERSION = 1`): `isNativeChunkQueryAvailable()`, `isChunkLoaded(dimension, chunkX, chunkZ)`, dan `areChunksLoaded(dimension, minChunkX, minChunkZ, maxChunkX, maxChunkZ)`.
  - **Kalibrasi AOB/ABI Live BDS `1.26-35c6d72d` (`unique=1`):** Menggunakan `Dimension::tick` (`vtable+0x20` → `mDimensionId`, `dim+0xd0` → `BlockSource*`) + AOB `BlockSource::getChunk(const ChunkPos&)` (`41 57 41 56 41 54 53 48 83 EC 18 48 89 F2 48 89 FB 48 8B 87 C8 00 00 00`) yang non-blocking dan otomatis memverifikasi `mLoadState >= 0xb` (`ChunkState::Loaded`) tanpa alokasi/load baru, serta fallback simbol ELF untuk `mock_bds` dan *zero-crash fallback* (`isNativeChunkQueryAvailable() == false`) bila AOB belum cocok pada versi BDS lain.
  - Guard shutdown aman (`g_shuttingDown`, pembersihan `g_levelPtr` & `g_dimensions[]`) di `Mantle_Exit()` serta status `ChunkQuery    : ACTIVE/FALLBACK` pada output console `mantle info`.
- **Aturan Wajib Sinkronisasi Dokumentasi `.md` (`AI_RULES.md`):**
  - Menambahkan aturan wajib agar setiap update fitur/API/hook/konfigurasi turut memperbarui seluruh file dokumentasi `.md` terkait.
### Diubah
- **Pemisahan `SamplePlugin` Khusus Referensi Bacaan (`examples/sample_plugin/SamplePlugin.cpp`, `tests/test_plugin.cpp`, `CMakeLists.txt`, `build.sh`, `.github/workflows/build.yml`):**
  - `examples/sample_plugin/SamplePlugin.cpp` kini murni contoh referensi bacaan developer (tidak di-build ke `dist/`, tidak dipaketkan ke rilis `.zip`/CI artifact, dan tidak dipasang di server produksi).
  - Seluruh harness uji integrasi `--test` (termasuk pengujian Chunk State Query & `static_assert(MANTLE_API_VERSION == 1)`) dipindahkan ke `tests/test_plugin.cpp` (di-compile sementara di `$TEST_DIR`).
- **Pembersihan Placeholder Username (`tests/mock_bds.cpp`, `examples/sample_plugin/SamplePlugin.cpp`, `sdk/include/mantle/MantleAPI.h`, `core/commands/NativeCommandBridge.cpp`, `BUGS.md`, `CHANGELOG.md`):**
  - Mengganti seluruh contoh username & XUID pribadi dengan placeholder generik (`Steve` / `2535000000000001`).
- **Sinkronisasi Dokumentasi Fresh `MantleBDS v1.0.0` / `MantleAPI v1`:**
  - Seluruh dokumen (`README.md`, `ROADMAP.md`, `PLUGIN_DEV_GUIDE.md`, `docs/README.md`, `docs/API_REFERENCE.md`, `docs/PLUGIN_DEVELOPMENT.md`, `docs/WORLD_BRIDGE_AND_HTTP_API.md`, `MANTLE_API_V8_CHUNK_STATE_SPEC.md`) disatukan dan disinkronkan ke baseline fresh `MantleAPI v1` (`MANTLE_API_VERSION = 1`).

## [Unreleased] - Historical Pre-Debut Notes (CommandPreprocess, Native Pre-Damage Hook & Lazy Inspector Events)
### Ditambahkan
- `sdk/include/mantle/MantleAPI.h` (`MANTLE_API_VERSION = 7`, 100% kompatibel mundur dengan plugin v1–v6):
  - Struct & callback baru `MantleCommandPreprocessEvent` dan `MantleCommandPreprocessCallback(MantleCommandPreprocessEvent* ev, void* userData)`.
  - Dua fungsi baru di akhir `MantleServerContext`: `registerCommandPreprocessCallback(cb, priority, userData)` dan `isNativePreDamageHookAvailable(void)`.
- `core/events/EventBus.{h,cpp}` & `core/main.cpp`:
  - **CommandPreprocess (`P0`):** Intersepsi slash command player pada `hookMinecraftCommandsExecute` (Live BDS) dan `hookRequestCommandExecution` (`mock_bds`/fallback) berprioritas `LOW -> NORMAL -> HIGH -> MONITOR`. Jika `ev.cancelled == true`, command langsung dibatalkan sebelum diteruskan ke `NativeCommandBridge` maupun BDS. Perintah console (`isConsole == true`) tidak diblokir.
  - **Native Pre-Damage Cancelable Hook (`P1`):** Hook opsional (`required = false`) pada `Actor::hurt` dengan fallback auto-resolver `SignatureScanner::autoResolveActorHurt()`. Membatalkan damage secara sinkron (`return false`) sebelum HP, durability armor, dan knockback diproses engine BDS; jika signature belum tersedia pada versi BDS saat ini, otomatis fallback ke jalur Companion BP tanpa crash.
  - Menampilkan status `PreDamageHook : ACTIVE/FALLBACK` pada output console `mantle info`.
- `addons/mantle_inspector/scripts/main.js`, `core/diagnostics/InspectorAssets.h`, `core/events/EventBus.{h,cpp}`, `core/main.cpp`:
  - **Lazy-Enable Inspector Events (`P1`):** Menambahkan protokol `scriptevent mantle:events <bitmask>` (default `0`) sehingga `mantle_inspector` hanya melakukan serialisasi JSON console `[MANTLE_*]` untuk event yang benar-benar memiliki listener C++ terdaftar (mengeliminasi overhead ganda saat plugin seperti `MantleWorldGuard` memakai Companion BP sendiri).
- `examples/sample_plugin/SamplePlugin.cpp`, `tests/mock_bds.cpp`, `build.sh`:
  - Uji integrasi end-to-end `MantleAPI v7` (`CommandPreprocess` prioritas `LOW -> HIGH`, pembatalan player vs bypass console, `Actor::hurt` 0-knockback cancel vs allowed damage, `static_assert` ABI append-only v6→v7), terverifikasi 0 error & 0 warning di `gcc:12-bookworm` serta deploy live pada BDS `1.26.70.3`.
### Diperbaiki
- **BUG-010 (`core/commands/NativeCommandBridge.{h,cpp}`, `core/main.cpp`):**
  - Resolusi otomatis `nameTag` ber-prefix/warna (`PlayerCommandOrigin::getName()` membaca `ActorDataIDs::NAME`, mis. `"§c[Admin] Steve"`) kembali ke username & XUID asli player online (`"Steve"`), sehingga seluruh native slash command player (`/wand`, `/chunky`, `/rg`, `/mp`) tetap bekerja normal saat plugin rank/nametag aktif.
  - Mendukung perintah *double-slash* (mis. `//wand`, `//set`, `//pos1`) di `NativeCommandBridge::tryExecuteRawCommand()` dengan menghapus seluruh `/` awal (`while`).
  - Menambahkan uji integrasi `[SampleV7] NameTagResolve=OK` pada `tests/mock_bds.cpp`, `SamplePlugin.cpp`, dan `build.sh`.

## [2.2.0-v6] - MantleAPI v6 (Generic Addon-to-Plugin Inbound Message Channel)
### Ditambahkan
- `sdk/include/mantle/MantleAPI.h` (`MANTLE_API_VERSION = 6`, 100% kompatibel mundur dengan plugin v1–v5):
  - Callback baru `MantlePluginMessageCallback(const char* channel, const char* payload, void* userData)` dan fungsi `registerPluginMessageCallback(const char* channel, MantlePluginMessageCallback cb, void* userData)` di akhir `MantleServerContext`.
- `core/console/ConsoleInterceptor.cpp`, `core/events/EventBus.{h,cpp}`, `core/main.cpp`:
  - Intersepsi marker `[MANTLE_PLUGIN_MSG]{"ch":"<channel>","d":"<payload>"}` (juga mendukung alias key `"channel"` & `"data"`), otomatis ditelan dari console server agar tetap bersih, dan di-dispatch secara *case-insensitive* (termasuk wildcard `"*"`) ke listener plugin C++.
- Dokumentasi (`README.md`, `ROADMAP.md`, `PLUGIN_DEV_GUIDE.md`, `docs/README.md`, `docs/API_REFERENCE.md`, `docs/PLUGIN_DEVELOPMENT.md`, `docs/WORLD_BRIDGE_AND_HTTP_API.md`):
  - Diperbarui menyeluruh untuk `MantleBDS v2.2.0` & `MantleAPI v6`.

## [2.2.0] - MantleAPI v5 (Service Registry, Main-Thread Scheduler, Live Player API & Gameplay Events)
### Ditambahkan
- `sdk/include/mantle/MantleAPI.h` (`MANTLE_API_VERSION = 5`, 100% kompatibel mundur dengan plugin v1–v4):
  - Enum & struct baru: `MantleEventPriority`, `MantleGamemode`, `MantlePlayerState`, `MantleChatEvent`, `MantlePlayerDeathEvent`, `MantlePlayerMoveEvent`.
  - Inter-Plugin Service Registry: `registerService`, `getService` + lifecycle opsional `Mantle_OnPostLoad(const MantleServerContext* ctx)` di `PluginLoader`.
  - Main-Thread Task Scheduler: `scheduleMainThreadTask` (di-drain aman di `hookLevelTick`, maks 64 task/tick).
  - Live Player State & Actions: `getPlayerState`, `getOnlinePlayers`, `teleportPlayer`, `kickPlayer`, `sendActionBar`, `sendTitle`.
  - Gameplay Events v5: `registerChatCallback`, `registerPlayerDeathCallback`, `registerPlayerRespawnCallback`, `registerPlayerMoveCallback` dengan prioritas `LOW -> NORMAL -> HIGH -> MONITOR` dan dukungan pembatalan (`cancelled`).
  - Protection Engine v5 (GriefPrevention & WorldGuard ready): `upsertProtectionRegion`, `removeProtectionRegion`, `clearProtectionRegions`, `setPlayerChatMuted`, `registerBlockBreakCallback`, `registerBlockPlaceCallback`, `registerBlockInteractCallback`, `registerEntityInteractCallback`, `registerEntityDamageCallback`, `registerExplosionCallback`.
  - Timer Scheduler (`scheduleDelayedTask`, `scheduleRepeatingTask`, `cancelTask`), Bedrock Native UI Forms (`showActionForm`, `showMessageForm`, `showModalForm` via `@minecraft/server-ui` 1.3.0), Helpers (`spawnParticle`, `playSound`, `giveItem`, `clearItem`, `setPlayerGamemode`, `setPlayerNameTag`, `setSidebar`, `clearSidebar`), `registerItemUseCallback`, `registerProjectileHitCallback`, `queryBlockAt`, serta Inventory/Custom Item/Vitals/World/Knockback (`queryPlayerInventory`, `giveCustomItem`, `setPlayerHealth`, `addEffect`, `clearEffects`, `addPlayerXp`, `setWorldTime`, `setWorldWeather`, `spawnEntity`, `applyKnockback`).
- `core/main.cpp`, `core/events/EventBus.{h,cpp}`, `core/console/ConsoleInterceptor.cpp`, `addons/mantle_inspector` (v1.5.0):
  - Memisahkan hook API (`Level::tick`, `NativeCommandBridge`) dari flag `optimizerEnabled`, menyimpan `g_levelPtr`, dan mengubah `apiSendPlayerMsg()` menjadi silent (`injectBdsCommandSilent`).
  - Menambahkan channel internal zero-spam `[MANTLE_PLAYERS_JSON]`, `[MANTLE_CHAT]`, `[MANTLE_PLAYER_DEATH]`, `[MANTLE_PLAYER_RESPAWN]` + auto-rubberband saat `Move` dibatalkan.
- `examples/sample_plugin/SamplePlugin.cpp`, `tests/mock_bds.cpp`, `build.sh`, & `docs/`:
  - Suite uji integrasi end-to-end MantleAPI v5 (Service Registry, `Mantle_OnPostLoad`, MainThreadTask, PlayerState, Chat Priority, Death/Respawn, Move cancel rubberband, dan Player Actions).

## [2.1.1] - MantleAPI v4 (Silent BDS Command Execution)
### Ditambahkan
- `sdk/include/mantle/MantleAPI.h` (`MANTLE_API_VERSION = 4`, 100% kompatibel mundur dengan plugin v1–v3):
  - Fungsi baru di akhir `MantleServerContext`: `executeBdsCommandSilent(const char* command)` untuk mengeksekusi perintah internal BDS tanpa membanjiri console server dengan `CommandOutput`.
- `core/console/ConsoleInterceptor.{h,cpp}` & `core/main.cpp`:
  - Dual-layer suppression: antrean FIFO `pendingSilentCmds` (TTL 10 detik, cap 512, normalisasi leading `/`) + `suppressOutput = true` pada hook `MinecraftCommands::executeCommand` & `requestCommandExecution` + RAII guard `ScopedStdoutSuppressor` (`thread_local`) pada interposisi `write`/`fwrite`/`fputs`/`puts`/`vfprintf`.
  - Graceful fallback ke mode normal jika hook command tidak aktif pada versi BDS tertentu.
- `examples/sample_plugin/SamplePlugin.cpp`, `tests/mock_bds.cpp`, `build.sh`, & `docs/API_REFERENCE.md`:
  - Uji end-to-end command normal, silent, interleaved identical commands, dan supresi stdout, serta dokumentasi `MantleAPI v4`.

## [2.1.0] - MantleAPI v3 (Native BDS Command Overloads & Dynamic Soft-Enums)
### Ditambahkan
- `sdk/include/mantle/MantleAPI.h` (`MANTLE_API_VERSION = 3`, 100% kompatibel mundur dengan plugin v1 & v2):
  - Enum & struct baru: `MantleCmdParamType`, `MantleCmdPermLevel`, `MantleCmdParam`, `MantleNativeCmdContext`, dan `MantleNativeCommandHandler`.
  - 5 fungsi baru di akhir `MantleServerContext`: `isNativeCommandBridgeAvailable`, `registerNativeCommand`, `registerNativeCommandEnum`, `updateNativeSoftEnum`, dan `registerNativeCommandOverload`.
- `core/commands/NativeCommandBridge.{h,cpp}`:
  - Registry thread-safe (`std::mutex`) untuk root command, alias, enum statis, soft-enum dinamis, dan multi-overload.
  - Parser & serializer `AvailableCommandsPacket` berbasis bounds-checked BinaryStream dengan auto-kalibrasi `CommandSymbol` dari command vanilla + zero-crash fallback bila format tidak cocok.
  - Builder payload `UpdateSoftEnumPacket` (`0x72`) dan live broadcaster hook.
  - Tokenizer argumen (mendukung tanda kutip `"..."`), overload matcher berbasis skor, resolusi `@s` untuk `PlayerSelector`, tracking XUID player online, dan eksekusi console terpadu (`isConsole = true`).
- `core/main.cpp`, `core/config/Config.cpp`, `core/console/ConsoleInterceptor.cpp`:
  - Hook opsional (`required=false`) pada `AvailableCommandsPacket::write` & `MinecraftCommands::requestCommandExecution`, status `NativeCmds` pada `mantle info`, dan pembersihan `NativeCommandBridge::clear()` sebelum `unloadAll()`.
- `examples/sample_plugin/SamplePlugin.cpp` & `tests/mock_bds.cpp`:
  - Demo `/sample` (alias `/smp`) dengan 3 overload (`user <PlayerSelector>`, `group <SoftEnum>`, `editor [start|stop]`) serta verifikasi end-to-end injeksi paket, intersepsi eksekusi, live soft-enum broadcast, dan kompatibilitas mundur v1/v2.

## [2.0.0] - MantleAPI v2 (In-Game Command Registry, Player Join/Leave Events & Safe World Bridge)
### Ditambahkan
- `sdk/include/mantle/MantleAPI.h` (`MANTLE_API_VERSION = 2`, 100% kompatibel mundur dengan plugin v1):
  - **`registerPlayerCommand(cmd, desc, handler, ud)`**: In-Game Command Registry (player mengetik `!<cmd>` di chat in-game, pesan otomatis dibatalkan agar tidak spam chat publik, dan diteruskan ke handler plugin C++).
  - **`sendPlayerMessage(player, msg)`**: mengirim pesan `tellraw` terformat langsung ke player tertentu atau `@a`.
  - **`executeBdsCommand(cmd)`** & **`sendScriptEvent(id, msg)`**: jembatan aman untuk membangun plugin seperti **Chunky (pre-generator)**, **Mob/Item Stacker**, **Home/Warp**, dan **Economy** tanpa menyentuh alamat memori raw.
  - **`registerPlayerJoinCallback`** & **`registerPlayerLeaveCallback`**: event otomatis saat player masuk/keluar (nama & XUID).
  - **`getLatestWorldJson`** & **`getPluginDataDir`**: akses snapshot entitas/hotspot & folder data khusus per plugin (`mantle/plugins/<Plugin>/`).
- `core/main.cpp` & `examples/sample_plugin/SamplePlugin.cpp`:
  - Perintah in-game bawaan **`!tps`** dan **`!help`**, serta contoh `!hello` + `OnPlayerJoin` di `SamplePlugin v2.0.0`.

## [1.9.0] - Auto-Calibrator Lintas Versi BDS & Plugin Security Hardening (Hosting-Safe)
### Ditambahkan & Ditingkatkan
- `core/scanner/SignatureScanner.{h,cpp}` & `core/main.cpp`:
  - **Runtime Vtable Auto-Resolver (`autoResolveEcsSystemTick`):** saat BDS Mojang update versi dan AOB lama tidak cocok, Mantle otomatis melacak string nama ECS System → instruksi `LEA` → Vtable di memori → alamat fungsi `::tick` baru secara otomatis untuk 7 sistem ECS (`LookControlSystem`, `LookAtSystem`, `EntitySensorSystem`, `EnvironmentSensorSystem`, `CollidableMobNotifierSystem`, `HopperSystem`, `LiquidSplashSystem`).
- `core/loader/PluginLoader.{h,cpp}` & `core/config/Config.{h,cpp}`:
  - **Safe API by Default:** `scanSignature()` dan `installHook()` pada `MantleAPI` diblokir secara default (`plugin_security.allow_privileged_hooks: false`), sehingga plugin hanya memakai hook/event resmi Mantle.
  - **Pure C++17 SHA-256 Hasher + Allowlist (`mantle/trusted_plugins.txt`):** mencetak hash SHA-256 setiap `.so` di log & `mantle plugins`, serta mendukung mode `strict` (hanya hash terdaftar) & `off` via env lock `MANTLE_PLUGIN_MODE=open|strict|off` (tidak bisa diakali customer lewat `config.json`).
  - **Anti-Symlink, Path-Traversal Guard, Tolak `chmod 777` (`o+w`), & Dangerous-Import Audit:** memindai simbol ELF `.so` sebelum `dlopen()` dan memberi peringatan jika mengimpor `system`, `popen`, `execve`, `execl`, `fork`, atau `mprotect`.

## [1.8.0] - Per-Chunk Mob Cap & Item-Drop Guard + Rilis Stabil Core Optimizer
### Ditambahkan & Ditingkatkan
- `addons/mantle_inspector/scripts/main.js`, `core/config/Config.{h,cpp}`, `core/main.cpp`:
  - **Per-Chunk Mob Cap & Item-Drop Guard (`chunk_guard` di `mantle/config.json`):** membatasi mob biasa (`max_mobs_per_chunk`, default `100`) dan tumpukan item jatuh (`max_items_per_chunk`, default `100`) per chunk setiap `10` detik agar 1 mob farm/ledakan item tidak menjatuhkan TPS seluruh server.
  - **100% Aman untuk Gameplay & Add-on:** otomatis melindungi Player, mob ber-**NameTag**, semua entitas **Add-on non-vanilla**, Villager, Iron Golem, Boss (Wither/Dragon/Warden/Elder Guardian), Pet/Mount (Wolf/Cat/Horse/Allay/Axolotl/Bee), Armor Stand, Minecart/Boat, dan mob uji benchmark (`mantle_bench`).
  - Perintah console baru: `mantle guard [on|off]` + sinkronisasi otomatis saat `mantle reload`.
- `README.md` & `ROADMAP.md`: diperbarui penuh dengan tabel **15 Native Hooks**, hasil **Benchmark A/B Resmi (Vanilla vs MantleBDS)**, dan panduan konfigurasi server survival ramai.

## [1.7.0] - Server-Scale Hardening (15 Native Hooks, Smart RAM Auto-Reclaim & Hotspot Lag Alert)
### Ditambahkan & Ditingkatkan
- `core/main.cpp` & `core/config/Config.cpp`:
  - Hook ke-15 terkalibrasi (`unique=1`): **`LiquidSplashSystem::tick`** (Phase `+3`, Kuning `1/2`, Merah `1/4`) — memangkas beban efek cipratan air/lava pada mob farm aliran air tanpa menyentuh fisika/gameplay.
  - **Smart RAM Auto-Reclaim:** memantau lonjakan RAM privat setiap 30 detik di Zona Hijau; jika naik `≥ 200 MiB` (misal setelah eksplorasi chunk atau mob farm), otomatis menjadwalkan `malloc_trim(0)` asinkron tanpa menunggu interval 5 menit.
- `core/diagnostics/WebProfiler.cpp`:
  - **Hotspot Lag-Machine Console Alert:** otomatis menampilkan peringatan `[Mantle/WARN]` lengkap dengan dimensi, koordinat `(X, Y, Z)`, jumlah entitas, dan tipe mob dominan jika 1 chunk terdeteksi memiliki `≥ 150` entitas (cooldown 60 detik).

## [1.6.0] - Tick Staggering (Anti Yo-Yo Spike), HopperSystem & CollidableMobNotifierSystem (14 Native Hooks)
### Ditambahkan & Ditingkatkan
- `core/main.cpp` & `core/config/Config.cpp`:
  - **Tick Staggering (Phase Offset `+0 / +1 / +2 / +3`):** menyebar giliran eksekusi sistem ECS berat ke tick berbeda sehingga menghilangkan efek yo-yo (`min 27ms ↔ max 96ms`) dan menjaga `p95`/`max` MSPT tetap rata dan mulus saat server ramai.
  - Menambahkan **2 Hook Baru** terkalibrasi (`unique=1`) untuk BDS `1.26.70.3` (total **14 Native Hooks aktif**):
    - **`CollidableMobNotifierSystem::tick`** (pasangan `PushActorsSystem` untuk kandang mob padat: Kuning 1/2, Merah 1/4, Merah Ekstrem 1/6).
    - **`HopperSystem::tick`** (melindungi server survival ramai penuh auto-sorter & farm storage: Hijau 100% normal, Kuning 1/2, Merah 1/3).

## [1.5.0] - Performance Pass (12 Native Hooks, Allocator 4MB Anti-Thrash, Extreme Red-Zone Guard)
### Ditingkatkan & Ditambahkan
- `core/optimizer/MemoryTrimmer.cpp`:
  - Mengubah `M_TRIM_THRESHOLD` dan `M_MMAP_THRESHOLD` dari `128 KB` ke **`4 MB`** berdasarkan hasil profiling `perf` Linux (`glibc malloc_consolidate` & `unlink_chunk` sebelumnya memakan ~8–10% CPU pada beban 1200 mob), sementara `M_ARENA_MAX=4` dan `malloc_trim(0)` berkala tetap menjaga RAM tetap hemat.
- `core/main.cpp` & `core/config/Config.cpp`:
  - Menambahkan **4 Hook ECS Baru** terkalibrasi (`unique=1`) untuk BDS `1.26.70.3` (total **12 Native Hooks aktif**):
    - `LookControlSystem::tick` (Kuning 1/2, Merah 1/4 — aman untuk combat/gameplay).
    - `LookAtSystem::tick` (Kuning 1/2, Merah 1/4).
    - `EntitySensorSystem::tick` (Kuning 1/2, Merah 1/3).
    - `EnvironmentSensorSystem::tick` (Kuning 1/2, Merah 1/3).
  - Meningkatkan adaptivitas Zona Merah Ekstrem (`MSPT ≥ 60 ms`): `PushActorsSystem` → `1/6`, `GoalSelectorSystem` → `1/4`.
  - Semua hook optimizer kini menghormati `optimizer_enabled` secara real-time saat `mantle reload`.
  - Memperbaiki `mantle reload` agar tidak mematikan Web Viewer yang sedang aktif karena `mantle profiler start`.

## [1.4.0] - Tab `Entities & Mobs` (Daftar Mob + Koordinat Hotspot `X, Y, Z`) & Hybrid Spark UI
### Ditambahkan
- `core/diagnostics/WebProfiler.{h,cpp}` & `core/console/ConsoleInterceptor.cpp`:
  - Channel internal `[MANTLE_WORLD_JSON]` (dicegat & disembunyikan otomatis dari console oleh `ConsoleInterceptor`) serta endpoint `POST /api/ingest` untuk menerima snapshot entitas real-time dari **Mantle World Inspector**.
  - **Hybrid Spark UI (4 Tab):** menggabungkan header bersih & **Grafik Multi-Metrik 5-toggle** (`CPU`, `TPS`, `MSPT`, `RAM`) dengan susunan 4 tab rapi (`Profiler`, `Entities & Mobs`, `System & Health`, `Add-ons & Plugins`).
  - Tab **`Entities & Mobs`**: menampilkan **Koordinat Hotspot (`X, Y, Z`)** area/chunk paling padat mob atau item, daftar **Online Players**, serta tabel **Entities by Type**.
- `addons/mantle_inspector/`: Behavior Pack pendamping resmi menggunakan murni **`@minecraft/server` stabil (`1.14.0`)** — **tanpa `@minecraft/server-net` dan tanpa perlu mengaktifkan Beta APIs** di world!

## [1.3.3] - 1:1 Layout `spark.lucko.me` (Header Bersih, Metadata Sub-Tabs, Multi-Metric Toggle Graph)
### Ditingkatkan
- `core/diagnostics/WebProfiler.{h,cpp}`:
  - Merapikan header topbar (hapus teks CPU/BDS panjang di bawah `mantle spark`).
  - Menambahkan panel **Metadata ala Spark** dengan 4 sub-tab (`Platform`, `Memory & Disk`, `Optimizer & Hooks`, `Add-ons / Plugins`).
  - Menambahkan **Multi-Metric Graph** dengan 5 tombol toggle (`CPU (process)`, `CPU (system)`, `TPS`, `MSPT`, `RAM (MiB)`), sumbu ganda kiri/kanan, dan riwayat 60 titik data.

## [1.3.2] - On-Demand Spark Web Viewer Lifecycle (`profiler start` → hidup, `profiler stop` → simpan & mati)
### Diubah
- `core/main.cpp`: `mantle profiler start` otomatis menyalakan Web Viewer dan mencetak URL live, sedangkan `mantle profiler stop` menyimpan laporan HTML mandiri ke `mantle/reports/` lalu otomatis mematikan Web Viewer (port tidak terbuka terus saat idle).

## [1.3.1] - Redesign UI 1:1 Spark Asli (Flat Monospace 3 Tab, Call Tree, Hardware Specs) & `mantle web on|off`
### Diperbaiki & Ditingkatkan
- `core/diagnostics/WebProfiler.{h,cpp}`: Rombak total Web Viewer menjadi desain datar minimalis *monospace* 1:1 gaya **Spark (`spark.lucko.me`)** dengan 3 tab (`Profiler` dengan *Expandable Call Tree*, `System & Health` dengan model CPU, Physical RAM host, Disk & OS/Kernel, serta `Add-ons & Plugins` yang menyaring pack internal Mojang seperti `@minecraft/*` / `Server Editor` / `offhand_parity`).
- `core/optimizer/TpsMonitor.{h,cpp}`: Membaca model CPU (`/proc/cpuinfo`), RAM fisik host terpakai/total (`/proc/meminfo`), dan info OS/Kernel (`uname`).
- `core/main.cpp`: Menambahkan perintah `mantle web on` dan `mantle web off` untuk menyalakan/mematikan Web Viewer langsung dari console.

## [1.3.0] - Mantle Spark Profiler & Live Web Dashboard (with Hexagonal SVG Logo)
### Ditambahkan
- `core/optimizer/TpsMonitor.{h,cpp}`: Ring buffer 5 menit (`6000` tick) untuk TPS multi-rentang (`10s / 1m / 5m`), riwayat MSPT 120 tick untuk grafik live, pembacaan CPU% proses & sistem (`/proc/self/stat`, `/proc/stat`, `/proc/loadavg`), serta pemakaian Disk (`statvfs`).
- `core/diagnostics/WebProfiler.{h,cpp}`:
  - Pemindai **Add-on (Behavior Packs & Resource Packs)** aktif di world (`manifest.json` + `world_*_packs.json`).
  - Built-in HTTP server ringan non-blocking (`web_viewer.port`, default `19136`) menyajikan **Mantle Spark Live Web Dashboard** (dark mode, **logo SVG heksagon Mantle + favicon**, grafik MSPT interaktif, Health Cards CPU/RAM/Disk, Breakdown ECS/Dim/Net/Other, tabel Add-on, Plugin Mantle, dan 8 Active Hooks).
  - Generator laporan HTML mandiri (`mantle/reports/spark-YYYYMMDD-HHMMSS.html`).
- `core/main.cpp`: Perintah ala Spark: `mantle tps`, `mantle health`, `mantle tickmonitor [ms]`, `mantle profiler start|stop`, dan `mantle web`.

## [1.2.0] - Adaptive Mob Collision (`PushActorsSystem`) & AI Decision (`GoalSelectorSystem`) + Redstone Spike Alert
### Ditambahkan
- `core/main.cpp` & `core/config/Config.cpp`:
  - Hook ke-7: **`PushActorsSystem::tick`** — merem tabrakan fisik *mob farm* padat secara adaptif (Zona Hijau 100%, Zona Kuning 1/2 tick, Zona Merah 1/4 tick).
  - Hook ke-8: **`GoalSelectorSystem::tick`** — merem evaluasi keputusan AI mob saat server sibuk (Zona Hijau 100%, Zona Kuning 1/2 tick, Zona Merah 1/3 tick).
  - **Redstone/Chunk Lag Machine Alert**: Smart Spike Alert kini memberi peringatan khusus bila `Dim/Redstone >= 15 ms`.
  - `mantle stats`: Menampilkan metrik `Push/Goal Skipped` bersama `IdleStroll Skipped` dan `ChunkSaveDeferred` (total **8 Active Hooks** di BDS 1.26).

## [1.1.0] - Smart Idle-Stroll Throttler (`RandomStrollGoal::canUse`) — Hemat Pathfinding Tanpa Bikin Mob Bodoh
### Ditambahkan
- `core/main.cpp` & `core/config/Config.{h,cpp}`: Hook ke-6 untuk BDS 1.26 (`RandomStrollGoal::canUse`) yang secara universal mengurangi frekuensi mob jalan-jalan acak (*idle pathfinding*) menjadi 1/3 di Zona Hijau (otomatis 1/6 di Zona Kuning, 1/12 di Zona Merah; dapat diatur lewat `entity_optimizer.idle_stroll_throttle` & `idle_stroll_divisor`), **tanpa menyentuh** `PanicGoal` (kabur saat kena hit), `MeleeAttackGoal`, Iron Golem mengejar zombie, atau AI tempur lainnya.
- `mantle stats`: Menampilkan metrik real-time `IdleStroll Skipped: X/Y (Z%)` pada mode ECS.

## [1.0.3] - Glibc Allocator Anti-Fragmentation Tuning (`mallopt`) & Hook ke-5 `NetworkSystem::runEvents`
### Ditambahkan
- `core/optimizer/MemoryTrimmer.{h,cpp}` & `core/config/Config.{h,cpp}`: Tuning alokator RAM glibc (`M_ARENA_MAX=4`, `M_TRIM_THRESHOLD=128KB`, `M_MMAP_THRESHOLD=128KB`) saat startup untuk menekan fragmentasi heap multi-thread BDS sejak awal (`memory_trim.tune_allocator`).
- `core/main.cpp`: Hook ke-5 untuk BDS 1.26 (`NetworkSystem::runEvents`) guna memisahkan profil beban **ECS vs Dimension vs Network vs Other** secara real-time di `mantle stats` dan `mantle profile`.

## [1.0.2] - Adaptive ECS Stats & Smart Spike Alert
### Ditambahkan
- `core/main.cpp`: Tampilan `mantle stats` adaptif — pada mode ECS BDS 1.26 menampilkan `ECS(avg)`, `Dim(avg)`, dan `ChunkSaveDeferred` alih-alih counter legacy `0/0`; serta **Smart Spike Alert** (maks 1 peringatan per 30 detik saat tick menembus Zona Merah dengan rincian ECS/Dim/RAM + pemicu *async RAM trim*).

## [1.0.1] - Sinkronisasi Metrik RAM (`RssAnon`) dengan Panel Docker/Calagopus & Release Packager
### Diperbaiki
- `core/optimizer/TpsMonitor.{h,cpp}`, `core/optimizer/MemoryTrimmer.cpp`, `core/main.cpp`: Metrik RAM utama kini membaca `RssAnon` (RAM privat/heap, cocok langsung dengan indikator **Memory Load** di panel Calagopus/Pterodactyl/Docker) sambil tetap menampilkan `Total RSS` (`VmRSS`) dan `Peak` (`VmHWM`).

### Ditambahkan
- `build.sh`: Opsi `--release` untuk menghasilkan paket distribusi siap pakai `dist/MantleBDS-v1.0.1-linux-x64.zip` (kompatibel Debian Bookworm `GLIBC 2.34`).

## [1.0.0] - Rilis Stabil: ChunkSaveGuard, Async RAM Trim, Built-in BDS 1.26 Signatures & `mantle info`
### Ditambahkan
- `core/hook/HookManager.cpp`: Dukungan relokasi instruksi `CALL rel32` (`E8`) pada trampoline dekat target (`±2GB`).
- `core/main.cpp`: Hook ke-4 untuk BDS 1.26 (`LevelChunkSaveManager::trySaveChunks`) sebagai **ChunkSaveGuard** (menunda autosave sementara saat Zona Merah maksimal 10 detik demi mencegah *lag spike* tanpa mengorbankan keamanan world) serta perintah baru `mantle info`.
- `core/optimizer/MemoryTrimmer.{h,cpp}`: Metode `requestTrimAsync()` untuk memicu *background RAM trim* (terbatasi maks 1x/30 detik) saat terjadi transisi ke Zona Merah.
- `core/config/Config.cpp`: Signature AOB bawaan BDS 1.26 (`1.26-35c6d72d`) otomatis diisikan pada instalasi baru.
- `build.sh`: Pembaruan label versi ke `v1.0.0` dan opsi `--bookworm` (build Docker `gcc:12-bookworm` siap pakai untuk panel Calagopus/Pterodactyl).

## [1.0.0-rc3] - Diagnostik MSPT P95/Peak RSS, Smart MemoryTrimmer & Log Rotation
### Ditambahkan
- `core/optimizer/TpsMonitor.{h,cpp}`: Metrik MSPT `min/avg/p95/max`, pembacaan puncak RAM (`VmHWM`), dan pelacak *uptime* server.
- `core/optimizer/MemoryTrimmer.{h,cpp}` & `core/config/Config.{h,cpp}`: Laporan delta RAM (`before -> after`, `dihemat X.XX MB`) pada trim manual/otomatis serta opsi `memory_trim.high_watermark_mb` untuk trim adaptif saat RAM tinggi.
- `core/utils/Logger.cpp`: Rotasi log otomatis di batas 5 MB (`mantle.log` → `mantle.log.1`) agar disk server produksi aman.
- `core/main.cpp`: Pembaruan tampilan `mantle stats`, `mantle trim`, dan perintah baru `mantle profile` (breakdown avg/max & % beban ECS vs Dimension vs Other + penghitung *lag spike* Kuning/Merah + diagnosis otomatis), banner proporsional (logo heksagon 37-kolom + teks besar `MANTLE`), serta dukungan 3 hook inti BDS 1.26 (`Level::tick`, `EntitySystemsManager::tickEntitySystems`, `Dimension::tick`).

## [1.0.0-rc2] - Hardening Thread-Safety, Crash Safety, Per-Entity Collision Cap & Startup Banner
### Ditambahkan
- `core/main.cpp`: Banner + logo ASCII **MANTLE — MantleBDS v1.0.0-rc2 | by ArsyaDev** saat startup (aman di constructor via `fprintf`).
- `core/hook/HookManager.cpp`: Dukungan relokasi `disp32` untuk instruksi ModRM RIP-relative + alokasi trampoline dekat target (`±2GB`), memungkinkan pemasangan hook `Level::tick` pada binary BDS Mojang asli.

### Diperbaiki
- `core/console/ConsoleInterceptor.cpp` & `core/optimizer/MemoryTrimmer.cpp`: Memperbaiki `[BUG-009]` server stuck saat di-stop di panel PTY (interposisi `select()`/`poll()` untuk buffer `pendingOut`, normalisasi `\r`/`\r\n` → `\n`, dan sinkronisasi mutex sebelum `cv_.notify_all()`).
- `core/loader/PluginLoader.cpp`: Memperbaiki `[BUG-005]` double-call `dlerror()` yang bisa memicu SIGSEGV saat `dlopen()` gagal.
- `core/optimizer/EntityOptimizer.{h,cpp}`: Memperbaiki `[BUG-006]` dengan `std::shared_mutex` untuk *hot-reload* `config_` yang aman lintas thread serta mengubah *collision cap* menjadi per-`entityId` per tick.
- `core/main.cpp`: Memperbaiki `[BUG-007]` dengan `crashSignalHandler` *async-signal-safe* (`open`/`write`/`close`), urutan shutdown aman (`HookManager::removeAll()` & `EventBus::clear()` sebelum `PluginLoader::unloadAll()`), serta pembaruan `MemoryTrimmer` & `ConsoleInterceptor` saat `mantle reload`.
- `core/console/ConsoleInterceptor.cpp`: Memperbaiki `[BUG-008]` dengan proteksi `std::mutex` dan *line buffering* parsial (aman untuk pembacaan 1-byte/PTY).
- `core/hook/HookManager.cpp`: Menetapkan `*originalOut` sebelum patch jump ke target dan mengubah izin trampoline ke `PROT_READ | PROT_EXEC` (W^X).
- `launcher/main.cpp`: Menghapus stale `LOCK` sebelum melepas `flock` untuk menutup celah TOCTOU.
- `tests/mock_bds.cpp`: Menambah verifikasi *per-entity collision cap* dan pembacaan `stdin` per-byte.

## [1.0.0-rc1] - Penyelesaian Lengkap Fase 1 s/d Fase 4 + End-to-End Test
### Ditambahkan
- **Fase 2 (Core Engine & Diagnostics):**
  - `core/config/MiniJson.{h,cpp}`: Parser JSON mandiri mendukung object, nested object, array, string, number, boolean.
  - `core/hook/HookManager.{h,cpp}`: Inline hook engine x86_64 mandiri (decoder panjang instruksi, trampoline, unhook aman, deteksi RIP-relative).
  - `core/scanner/SignatureScanner.{h,cpp}`: Scanner AOB hex wildcard lewat `/proc/self/maps` + fallback resolusi simbol ELF (`dlsym`).
  - `core/optimizer/TpsMonitor.{h,cpp}`: Pengukur MSPT/TPS real-time dan RAM RSS aktual (`/proc/self/status`).
  - `core/console/ConsoleInterceptor.{h,cpp}`: Interposisi POSIX `read()` untuk perintah console `mantle help/stats/reload/trim/plugins` + perintah plugin kustom (Day-1 compatible di semua versi BDS).
- **Fase 3 (Optimizer & Anti-TPS Drop):**
  - `core/optimizer/TpsGuard.{h,cpp}`: Sistem pengereman bertahap Zona Hijau/Kuning/Merah.
  - `core/optimizer/EntityOptimizer.{h,cpp}`: Entity Activation Range (EAR), Collision Cap, dan Addon Safety Filter (`minecraft:` only, `ignored_namespaces`, `nameTag`, `riding/tagged`).
  - `launcher/main.cpp`: Fitur aman *Stale LevelDB LOCK Cleaner* dengan verifikasi `flock`.
- **Fase 4 (Plugin Ecosystem):**
  - `sdk/include/mantle/MantleAPI.h`: C ABI SDK stabil v1 untuk developer plugin eksternal.
  - `core/events/EventBus.{h,cpp}` & `core/loader/PluginLoader.{h,cpp}`: Pemuat otomatis `mantle/plugins/*.so` dan Event Bus.
  - `examples/sample_plugin/SamplePlugin.cpp`: Plugin contoh siap pakai (`SamplePlugin.so`).
- **Pengujian:**
  - `tests/mock_bds.cpp` & `./build.sh --test`: Uji integrasi otomatis seluruh 4 fase (launcher, injeksi, hook 3 fungsi, EAR + proteksi add-on, collision cap, console commands, plugin loader, dan clean shutdown).

## [0.1.1-alpha] - Perbaikan Escape Sequence & Fix SIGSEGV Constructor
- Memperbaiki `[BUG-002]` dan `[BUG-003]`, fallback `g++` di `build.sh`, serta verifikasi smoke test awal.

## [0.1.0-alpha] - Inisialisasi Fondasi Fase 1
- Struktur awal CMake, Launcher `LD_PRELOAD`, Logger, Config, MemoryTrimmer, dan dokumentasi AI Agent.
