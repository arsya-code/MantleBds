# Referensi API MantleBDS (`MantleAPI v1` — Modular Native SDK)

Dokumen ini merupakan referensi teknis lengkap untuk **Mantle C ABI SDK** (`MantleBDS v1.0.0`, `MANTLE_API_VERSION = 1`) pada [`sdk/include/mantle/MantleAPI.h`](../sdk/include/mantle/MantleAPI.h) beserta header-only C++17 wrapper [`sdk/include/mantle/MantleAPI.hpp`](../sdk/include/mantle/MantleAPI.hpp).

Seluruh tipe data, struct, callback, dan sub-interface menggunakan `extern "C"` (**C ABI stabil**) dengan arsitektur modular per domain untuk Linux x64 (C, C++, Rust, Zig, Go cgo).

---

## 1. Arsitektur Modular (`MantleServerContext`)

Alih-alih satu struct flat besar, `MantleServerContext` memisahkan API ke dalam **27 sub-interface domain** (`MANTLE_API_VERSION = 1`), masing-masing diawali `uint32_t structSize` agar aman diperluas secara *append-only*. Seluruh struct event (`Mantle*Event`) mengikuti kontrak yang sama: `structSize` selalu berada di offset 0 dan diisi host sebelum dispatch (lihat `api-docs/03-events-reference.md`):

| Sub-Interface | Domain | Fokus Utama |
|---|---|---|
| `ctx->logger` | Logging | Logging terformat (`info`, `warn`, `error`, `debug`) |
| `ctx->events` | Event Bus | 65+ event seragam (Protection, Combat, Player Granular, World/Redstone, Gameplay/ResourcePack), Custom Event Bus (`registerCustomEvent`/`fireCustomEvent`/`onCustomEvent`), 6-level `MantleEventPriority`, `ignoreCancelled`, & `unregister(listenerId)` |
| `ctx->commands` | Commands | Native `/slash` command + soft-enum + auto permission check, console/chat command, `dispatchCommand(cmd, silent)` |
| `ctx->permissions` | Permissions | Built-in Permission Engine (`TRUE`/`FALSE`/`OP`/`NOT_OP`, wildcard, children, `permissions.json` read-only, attachments) + `registerProvider` |
| `ctx->services` | Services | Paper-grade Inter-Plugin Service Registry (`registerService(const MantleServiceDescriptor*)`, `getServiceChecked` dengan validasi `minVersion` & `structSize`, `hasService`, `getServiceProviders`, `listServices`, `onServiceEvent` / `unregisterServiceEvent`, ownership tracking & auto-cleanup sebelum `dlclose`) |
| `ctx->scheduler` | Scheduler | Main-thread `runTask`/`Later`/`Timer`, `runTaskAsync` (worker pool), `isPrimaryThread`, `runEntityTaskLater`/`Timer`, `runRegionTaskLater`, `cancelTask` |
| `ctx->players` | Players | Live state/network/movement, pesan/toast/title/broadcast, per-slot inventory & sync, player control (`setImmobile`/`setScale`/`setInvisible`/`hidePlayerFrom`/`setMaxHealth`/`setRespawnPos`), offline XUID lookup, serta Paper-style primitives (`banPlayer`/`banIp`/`whitelist*`/`itemCooldown`/`playerTime`/`playerWeather`/`inputPermissions`) |
| `ctx->worlds` | Worlds & Chunks | Sync/async block & blockState R/W, container & sign R/W, native chunk query & thread-safe `ChunkSnapshot`, `raycastBlock`/`raycastEntity`, `dropItem`/`createExplosion`/`playSoundAt`, TickingArea & Structure, fake block/entity visuals, biome/light, Paper-style `WorldBorder`, spawn location, `saveAll`, fake seed & anti-xray |
| `ctx->entities` | Entities | `spawn() -> int64_t uniqueId`, remove, nameTag, teleport, `queryInRadius`/`queryInRadiusSync`, attributes, `setAI`/`hasAI`, gravity/silent/velocity/fireTicks/lookAt, passengers, scoreboard tags, & equipment |
| `ctx->ui` | Bedrock UI | Unified `showActionForm`, `showMessageForm`, `showModalForm`, BossBar, Camera (`fade`/`preset`/`shake`), Fog (`push`/`pop`), & Virtual Chest GUI (`openVirtualChest`/`updateVirtualChestSlot`/`closeVirtualChest`) |
| `ctx->scoreboard` | Scoreboard | Sidebar, BelowName (`setBelowName`/`clearBelowName`), List (`setListScore`), & score objective query/set |
| `ctx->messenger` | Messenger | Komunikasi dua arah Behavior Pack ↔ Plugin (`sendScriptEvent`, `registerIncomingChannel`) |
| `ctx->diagnostics` | Diagnostics | TPS/MSPT/RAM stats, memory trim, MOTD, max players, plugin data dir, deteksi kapabilitas hook |
| `ctx->unsafe` | Low-Level | Privileged `scanSignature` & `installHook` (diblokir default oleh Safe API) |
| `ctx->storage` | Persistent Data | Dynamic Properties persisten per `WORLD`, `PLAYER`, atau `ENTITY` (`setProperty`/`getProperty`/`removeProperty`) |
| `ctx->packets` | Packet Hook | Safe filtered network packet interception (`onPacketReceive`/`onPacketSend`/`unregister`) |
| `ctx->plugins` | Plugin & Config | Inspeksi plugin terpasang (`getPluginInfo`/`isPluginEnabled`/`getLoadedPlugins`) + built-in JSON/YAML config helper (`loadPluginConfig`/`saveDefaultConfig`/`get/setConfig*`) |
| `ctx->recipes` | Custom Recipes | Registrasi resep crafting & smelting runtime (`addShapedRecipe`/`addShapelessRecipe`/`addFurnaceRecipe`/`removeRecipe`/`syncRecipesToPlayer`) |
| `ctx->text` | Text Formatter | Parser MiniMessage (`<red><bold>...</bold></red>` → Bedrock `§`) & `stripFormatting` |
| `ctx->http` | HTTP Client | Async POSIX HTTP/1.1 client (`requestAsync`, `getPendingRequestCount`, `cancelRequest`) |
| `ctx->database` | Database | FIFO-queued async SQLite3 (WAL, `execParamsAsync`, `queryParamsAsync`, `runTransactionAsync`, `setMainThreadCallbacks`, `checkpoint`, `getPendingQueryCount`) & opsional MySQL/MariaDB pool (`openMysql`, `isMysqlDriverAvailable`) |
| `ctx->websocket` | WebSocket | Async WebSocket client (`connect`, `sendText`, `sendBinary`, `close`, `isOpen`, `getLastError`) |
| `ctx->httpServer` | HTTP Server | Route registration & response writer untuk webhook/aplikasi HTTP ringan |
| `ctx->packs` | Packs | Inspeksi resource & behavior pack terpasang (`getInstalledPacks`, `getPluginPackUuids`) |
| `ctx->worldGen` | World Generation | Generator kustom, structure template, block/biome handle resolution |
| `ctx->crypto` | Cryptography | Hashing, HMAC, Base64, CSPRNG, dan UUID v4 |
| `ctx->nbt` | NBT | Codec NBT little-endian Bedrock & JSON compound |

---

## 2. Simbol Ekspor Plugin & Dependency Ordering (`depend` / `softDepend`)

Setiap plugin `.so` di `mantle/plugins/` mengekspor simbol `extern "C"` berikut:

```c
const MantlePluginInfo* Mantle_GetInfo(void);                     // Direkomendasikan (metadata + depend/softDepend)
bool                    Mantle_OnLoad(const MantleServerContext* ctx);     // Wajib
void                    Mantle_OnPostLoad(const MantleServerContext* ctx); // Opsional
void                    Mantle_OnUnload(void);                    // Direkomendasikan
```

`MantlePluginInfo` mendukung `depend` (hard dependency — plugin dilewati jika tidak ada) dan `softDepend` (dimuat lebih dulu jika tersedia), diurutkan secara deterministik (*topological sort*) oleh `PluginLoader` sebelum memanggil `Mantle_OnLoad()`.

---

## 3. Built-in Permission API (`ctx->permissions`)

Sistem permission bawaan bekerja ***out-of-the-box* tanpa plugin eksternal**, sekaligus memungkinkan plugin permission (seperti **MantlePerms**) menggantikan backend secara transparan lewat `registerProvider`.

### Urutan Evaluasi `hasPermission(nameOrXuid, permission)`
1. **`CONSOLE`**: selalu `true`.
2. **External Provider Chain** (`registerProvider`, urut `priority` tertinggi): jika provider mengembalikan `MANTLE_TRISTATE_TRUE` / `FALSE`, langsung dipakai; jika `MANTLE_TRISTATE_UNDEFINED`, lanjut ke fallback.
3. **Built-in Attachments** (`addAttachment`): mendukung *children inheritance* dan *wildcard* bertingkat (`a.b.c` → `a.b.*` → `a.*` → `*`), di mana nilai eksplisit lebih spesifik mengalahkan wildcard umum.
4. **Node Default (`MantlePermDefault`)**: `TRUE`, `FALSE`, `OP` (default jika node belum terdaftar), atau `NOT_OP`. Status OP dibaca *read-only* dari `permissions.json` BDS (auto-refresh berbasis `mtime`) + runtime `setOp`.

### Fungsi `MantlePermissionApi`
| Fungsi | Deskripsi |
|---|---|
| `registerPermission(const MantlePermissionDef* def)` | Mendaftarkan node permission beserta `defaultVal` dan `children[]`. |
| `unregisterPermission(const char* node)` | Menghapus definisi node permission. |
| `hasPermission(nameOrXuid, permission)` | Evaluasi final (`true`/`false`) melalui Provider → Attachment → Default/OP. |
| `getPermissionValue(nameOrXuid, permission)` | Mengembalikan `MantleTriState` eksplisit (`TRUE`/`FALSE`/`UNDEFINED`). |
| `isOp(nameOrXuid)` / `setOp(nameOrXuid, isOp)` | Cek/override status OP runtime (tidak mengubah file `permissions.json` di disk). |
| `addAttachment(nameOrXuid, pluginName)` | Membuat attachment runtime, mengembalikan `attachmentId`. |
| `setAttachmentPermission` / `unsetAttachmentPermission` / `removeAttachment` | Mengatur, menghapus node, atau melepas attachment runtime. |
| `registerProvider(const MantlePermissionProvider* prov)` / `unregisterProvider(name)` | Mendaftarkan/melepas backend permission eksternal. |

### Integrasi Command Permission (`ctx->commands`)
- `ctx->commands->setNativePermission(cmdName, permission, denyMessage)` — otomatis mengecek izin sebelum mengeksekusi native `/cmd` (console selalu bypass).
- `ctx->commands->setChatCommandPermission(cmdName, permission, denyMessage)` — otomatis mengecek izin untuk `!cmd`.

---

## 4. Event System Seragam (`ctx->events`)

- **6 Level `MantleEventPriority`**: `LOWEST (0)` → `LOW (1)` → `NORMAL (2)` → `HIGH (3)` → `HIGHEST (4)` → `MONITOR (5)`.
- **`bool ignoreCancelled`**: tersedia pada seluruh event cancellable; jika `true`, listener dilewati saat `ev->cancelled == true`.
- **Handle & Unregister**: setiap `on*()` mengembalikan `uint64_t listenerId` (0 jika gagal) dan dapat dilepas kapan saja via `ctx->events->unregister(listenerId)` (atau otomatis via `mantle::sdk::ScopedListener` di `MantleAPI.hpp`).
- **Event Tersedia**: `onTick`, `onConfigReload`, `onServerStopping`, `onPlayerPreLogin`, `onPlayerJoin`, `onPlayerQuit`, `onPlayerRespawn`, `onPlayerDeath`, `onPlayerChat`, `onPlayerMove`, `onPlayerDimensionChange`, `onPlayerCommandPreprocess`, `onPlayerItemUse`, `onPlayerItemDrop`, `onPlayerItemPickup`, `onPlayerContainerOpen`, `onPlayerItemStackRequest`, `onBlockBreak`, `onBlockPlace`, `onBlockInteract`, `onPistonMove`, `onExplosion`, `onEntityInteract`, `onEntityDamage`, `onMobSpawn`, `onProjectileHit`.

> **Catatan Arsitektur Modular:** Fitur domain plugin seperti *Protection Region* dan *Chat Mute* tidak berada di core API. Plugin proteksi maupun moderasi chat mengimplementasikannya sendiri di atas event & permission API.

---

## 5. Unified Helpers & C++ Wrapper (`MantleAPI.hpp`)

- **Unified `MantleItemStack`**: `ctx->players->giveItem(playerName, &itemStack)` menangani item vanilla maupun custom item (`nameTag`, `loreLines`, `enchants`, `durabilityDamage`, `keepOnDeath`, `lockMode`).
- **Unified `showActionForm`**: `ctx->ui->showActionForm(player, title, body, buttons, count, cb, ud)` memakai `MantleActionFormButton` dengan `iconPath` opsional (`NULL`).
- **Unified `dispatchCommand`**: `ctx->commands->dispatchCommand(cmd, bool silent)` menggabungkan mode normal & silent.
- **C++17 Header-Only SDK (`sdk/include/mantle/MantleAPI.hpp`, `MantleCommandBuilder.hpp`, `MantleBinaryStream.hpp`, `MantleNbt.hpp`):** menyediakan `mantle::sdk::Server` dengan RAII Manager untuk seluruh 27 domain (`WorldManager`, `EntityManager`, `UiManager`, `ScoreboardManager`, `MessengerManager`, `DiagnosticsManager`, `PacketManager`, `RecipeManager`, `HttpClient`, `DatabaseManager`, dll.), `CommandBuilder`/`ScopedCommand`, `ActionFormBuilder`/`ModalFormBuilder`, `ScopedChunkSnapshot`/`ScopedPacketListener`/`ScopedIncomingChannel`/`ScopedVirtualChest`/`ScopedDatabase` (termasuk `migrateAsync`), serta codec `BinaryReader`/`BinaryWriter` & `NbtCompound` tanpa dependensi eksternal.
- **C++-Only Header Helper (tanpa permukaan ABI — jangan dibungkus ke bahasa lain):**
  - `sdk/include/mantle/MantleNoise.hpp` (`mantle::noise`): PRNG deterministik `Rng` (SplitMix64), `PerlinNoise` (Perlin/FBM/Ridged/Domain Warp), `CellularNoise` (Voronoi untuk border biome), `Spline` (Hermite/Smoothstep untuk kurva Continentalness/Erosion/PV), `WwooClimateNoise` (shaper iklim & terrain 6-parameter gaya WWOO), serta grid sampler batch (WG-33) & domain warp 3D + trilinear resample (WG-62) untuk konsumsi ABI lintas bahasa via buffer float row-major.
  - `sdk/include/mantle/MantleProcedural.hpp` (`mantle::procedural`): murni komputasi geometri — `interpolateDensityGrid` (WG-37), rasterizer cepat ellipsoid/spline-branch/root-system (WG-44), scatter Poisson-disk (WG-45), spline path permukaan (WG-52), SDF/CSG primitives (WG-63), crystal spire (WG-64), `StrataPalette` (WG-65), ruin fracture (WG-67), graph network Voronoi/MST (WG-68), dan BSP dungeon solver (WG-72). Output dirasterisasi via `ctx->setBlockWorld`/`setExtraBlockWorld` pada `MantlePostProcessContext`.
  - Keduanya header-only C++17, zero dependency, thread-safe, deterministic; **tidak terekspos di SDK Rust/Zig/TS/Lua** — plugin non-C++ harus memakai grid sampler batch berbasis pointer dari `MantleWorldGenApi`.
- **Konvensi Header SDK (aturan 4.6.1):** seluruh `sdk/include/mantle/**/*.hpp` dilarang mengalokasikan stack buffer manual (`char buf[N]`) — gunakan `mantle::sdk::detail::hasFn` untuk cek ketersediaan fungsi dan `detail::readCStringTwoCall` (two-pass size query) untuk membaca string dari API C. Pengecualian bounded-read terdokumentasi memerlukan marker komentar `MANTLE_STACKBUF_OK` (saat ini hanya `MantleCommandBuilder.hpp` xBuf[64] & 1 tempat di `WorldGenManager.hpp`); guardrail CI (`ci.yml` job 1b + static audit) menegakkan aturan ini.
- **API Debugger Helpers (`MantleDiagnosticsApi`, tetap `MANTLE_API_VERSION = 1`):**
  - `bool isApiDebugEnabled(void)` — mengecek apakah mode `mantle debug` sedang aktif.
  - `size_t getLastApiError(char* outBuf, size_t bufSize)` — membaca pesan error terakhir per-thread dari panggilan API yang gagal (format `<domain>.<fungsi>: <alasan>`).
  - `void traceCustom(const char* pluginName, const char* tag, const char* detail)` — mengirim marker trace custom dari plugin ke ring-buffer, konsol, file `api-debug-*.log`, dan `GET /api/debug`.
  - `size_t getApiDebugSnapshotJson(char* outBuf, size_t bufSize)` — membaca snapshot JSON kapabilitas 19 domain, metrik panggilan API/EventBus, dan trace terbaru secara terprogram.

---

## 6. Status Clean-Break `MantleAPI v1` (27 Modular Domains, 0 `@deprecated`)

Seluruh 25 simbol duplikat/legacy dan 4 fungsi kembar (`showActionFormV2`, `registerIncomingChannelBytes`, `getPropertyUtf8`, `httpServer->verifyHmacSha256`) telah dibersihkan secara *in-place* pada baseline `MANTLE_API_VERSION = 1`. Gunakan simbol kanonik tunggal (`showActionForm` dengan `MantleFormCloseReason`, `registerIncomingChannel` biner, `getProperty` *two-pass* `SIZE_MAX`, `ctx->crypto->verifyHmacSha256`, `getGameRuleBool`/`Int`, `dropItemNaturally`, `raycastBlock`, `spawnParticle`, `setRespawnPosition`, `stripAmpersand`, `registerService(const MantleServiceDescriptor*)`, `getHighestBlockYAt` dengan `MantleHeightmapType`).
