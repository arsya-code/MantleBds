# Domain #25: Native World Generation & Mega-Structure API (`ctx->worldGen`)

`MantleWorldGenApi` (diperkenalkan di **MantleBDS `1.4.0`**, Append-Only ABI v1) menyediakan pipeline generasi dunia native untuk **Overworld**, **Nether**, **The End**, dan **Custom Dimensions**, dirancang untuk **menggantikan worldgen vanilla sepenuhnya (`MANTLE_WORLDGEN_REPLACE_VANILLA` — bukan timpaan/overwrite)** serta mendukung **Mega-Structure tanpa batas 64×64**.

---

## 1. Mode Operasi & Pipeline 6-Stage

- **`MANTLE_WORLDGEN_REPLACE_VANILLA`:** Melewati 100% kalkulasi noise, terrain, gua, pohon, dan dekorasi vanilla (`0` panggilan ke generator vanilla) sehingga tidak ada CPU terbuang dan tidak ada sisa blok vanilla.
- **`MANTLE_WORLDGEN_MODIFY_VANILLA`:** Menjalankan vanilla terlebih dahulu lalu plugin memodifikasi hasilnya (atau gunakan kombinasi `MantleWorldGenStageFlags` per-stage).
- **`MANTLE_WG_PRESERVE_END_CENTRAL_ISLAND`:** Flag opsional khusus dimensi `the_end` untuk mempertahankan pulau pusat Ender Dragon & Exit Portal (radius 128 blok sekitar `(0, 0)`) sembari mengganti total seluruh outer end islands.

### 6 Stage Callback (`MantleWorldGenDescriptor`)
1. `onGenerateBiomes(MantleChunkGenContext*)` — Penulisan biome 3D cepat (`setBiome3D`, `fillBiomeColumn`).
2. `onGenerateTerrain(MantleChunkGenContext*)` — Penulisan terrain langsung (`setBlock`, `fillColumn`, `fillBox`, `setExtraBlock`).
3. `onCarveCaves(MantleChunkGenContext*)` — Carving gua & aquifer opsional.
4. `onBuildSurface(MantleChunkGenContext*)` — Lapisan permukaan berbasis ketinggian & kemiringan (*slope*).
   - *Catatan Native Engine:* Pada `MANTLE_WORLDGEN_REPLACE_VANILLA` (saat struktur vanilla diizinkan), setelah Stage 4 MantleBDS otomatis merencanakan blueprint struktur vanilla, menunggu blueprint async selesai (`waitForStructureBlueprints`), dan menjalankan **Native Vanilla Beardifier** (Jigsaw + Legacy `BeardAndShaver`) di atas terrain custom sebelum menulis chunk — sehingga **Ancient City** otomatis memiliki rongga gua dan **Village / Mansion / Outpost / Temple** otomatis rata dengan bukit & memiliki fondasi (*fast-path skip* 0% overhead untuk chunk tanpa struktur).
5. `onPlaceStructures(MantlePostProcessContext*)` — Penempatan struktur plugin (plus auto-rasterize Chunk-Sliced Mega-Structures). Pada `MANTLE_WORLDGEN_REPLACE_VANILLA`, struktur vanilla (`postProcessStructures` + `postProcessJigsaw`) dijalankan **lebih dulu** di atas terrain bersih sebelum Stage 5 & 6 agar bangunan vanilla tidak pernah melayang di atas pohon plugin.
6. `onPostProcess(MantlePostProcessContext*)` — Akses aman 3×3 lintas batas chunk (`placeTreeFast`, `placeOreVeinFast`, `placeDiskFast`, `setBlockWorld`, `setBlockEntityNbtWorld`, `spawnEntityInChunk`).

Tambahan callback opsional:
- `onQueryPreliminaryHeight(MantleHeightQueryEvent*)` — Menjawab ketinggian permukaan awal agar struktur vanilla tidak melayang/terkubur (sekaligus disinkronkan via vtable hook `getPreliminarySurfaceLevel` ke `/locate` & `exploration_map`).
- `onQueryBiome(MantleBiomeQueryEvent*)` — Menjawab bioma 3D deterministik di koordinat `(x, y, z)` untuk *lookahead* lintas chunk (`CustomBiomeSource` proxy persisten via vtable hook `WorldGenerator::getBiomeSource()`), sehingga struktur vanilla (Desert Pyramid, Jungle Temple, Ocean Monument, varian Village, Outpost, Trail Ruins, dll.), loot `exploration_map` (peta Buried Treasure, Monument, Mansion), dan `/locate structure` & `/locate biome` semuanya akurat mengikuti bioma custom.
- `onVanillaStructureCheck(MantleVanillaStructureCheckEvent*)` — Memfilter struktur vanilla (`ALLOW` / `DENY` / `ADJUST_Y`).

Tambahan callback **v1.4**:
- `onStructurePlaced(MantleStructurePlacedEvent*)` — Notifikasi setiap bounding box struktur direkam (custom/template/vanilla-filter), berisi dimensi, typeId, box AABB, seed, dan flag `fromVanilla`.
- `onSpawnFind(MantleSpawnFindEvent*)` — Filter spawn mob natural per-dimensi; plugin dapat menandai `handled = true` untuk membatalkan spawn (detour BDS kandidat spawn dijadwalkan menyusul; dispatch sudah tersedia di `WorldGenManager::dispatchSpawnFind`).

---

## 2. Multi-Format Mega-Structure Engine (Tanpa Limit 64×64)

Seluruh format di-parse langsung di C++ native tanpa menggunakan *Structure Block* vanilla:

| Format | Enum `MantleStructureFormat` | Keterangan |
|---|---|---|
| **Sponge Schematic v2 & v3** (`.schem`) | `MANTLE_STRUCT_FMT_SCHEM` | Standar WorldEdit / FAWE / Axiom (gzip NBT, ukuran bebas). |
| **Litematica** (`.litematic`) | `MANTLE_STRUCT_FMT_LITEMATIC` | Multi-region bit-packed mega-builds. |
| **Java Structure NBT** (`.nbt`) | `MANTLE_STRUCT_FMT_JAVA_NBT` | Dilengkapi **Java→Bedrock Block & State Auto-Mapper** (kompatibel aset datapack Java seperti WWOO/Terralith). |
| **Bedrock Structure** (`.mcstructure`) | `MANTLE_STRUCT_FMT_MCSTRUCTURE` | Format native Bedrock tanpa limit 64×64. |
| **Programmatic Builder** | `createStructureTemplate(name, sx, sy, sz)` | Bangun template langsung dari kode C++/Rust/Zig. |

### Chunk-Sliced Streaming Placement
Untuk struktur raksasa (> 48×48, misal kastil `256×120×256`):
1. Panggil `planStructurePlacement(dimension, structureTypeId, templateId, opts)` — mendaftarkan bounding box (0 chunk force-load) sekaligus otomatis terindeks oleh `locateCustomStructure` dan `ctx->worlds->isPositionInStructure`.
2. Saat chunk `(cx, cz)` mana pun masuk ke `postProcess`, Mantle otomatis memotong (*clip*) dan hanya menulis irisan `16×H×16` yang masuk ke chunk tersebut, lengkap dengan rotasi `0/90/180/270`, mirror, `integrity`, palette swap, dan **Terrain Adaptation** (`MANTLE_TERRAIN_ADAPT_BEARD_THIN` / `BEARD_BOX` / `BURY`).

---

## 3. Referensi Lengkap 22 Fungsi `MantleWorldGenApi` (`ctx->worldGen`)

| Fungsi C ABI | Kegunaan |
|---|---|
| `isNativeWorldGenAvailable()` | Mengecek apakah hook native `WorldGenerator` aktif. |
| `getStats(outStats)` | Mengambil metrik `MantleWorldGenStats` (jumlah chunk, vanilla skipped, rata-rata ms, struktur). |
| `resolveBlockHandle(blockId, statesJson)` | Resolve blok + state ke `MantleBlockHandle` cepat (zero-string inner loop). |
| `getBlockIdFromHandle(handle, outBuf, bufSize)` | Reverse lookup `blockId` dari `MantleBlockHandle`. |
| `resolveBiomeHandle(biomeId)` | Resolve nama biome ke `MantleBiomeHandle`. |
| `getBiomeIdFromHandle(handle, outBuf, bufSize)` | Reverse lookup nama biome dari `MantleBiomeHandle`. |
| `getBuiltinBlocks(outBlocks)` | Mengambil kumpulan handle blok vanilla inti (`air`, `stone`, `deepslate`, `netherrack`, `endStone`, dll.). |
| `registerGenerator(desc)` | Mendaftarkan generator untuk Overworld, Nether, The End, atau Custom Dimension. |
| `unregisterGenerator(generatorId)` | Melepas generator (otomatis dibersihkan oleh RAII `ScopedWorldGenerator`). |
| `getRegisteredGeneratorCount(optionalDimension)` | Menghitung generator aktif (total atau per dimensi). |
| `loadStructureTemplateFromFile(name, filePath, format)` | Memuat file `.schem`, `.litematic`, `.nbt`, atau `.mcstructure` dari disk. |
| `loadStructureTemplateFromBytes(name, data, len, format)` | Memuat buffer biner `.schem`/`.litematic`/`.nbt`/`.mcstructure` dari memori. |
| `createStructureTemplate(name, sizeX, sizeY, sizeZ)` | Membuat template struktur prosedural berukuran bebas (tanpa limit 64×64). |
| `setStructureTemplateBlock(templateId, x, y, z, block)` | Mengisi blok pada template struktur prosedural. |
| `setStructureTemplateBlockEntity(templateId, x, y, z, nbtBase64)` | Menempelkan BlockEntity NBT (chest loot, spawner, sign) pada template. |
| `unregisterStructureTemplate(templateId)` | Menghapus template dari memori (otomatis via RAII `ScopedStructureTemplate`). |
| `getStructureTemplateSize(templateId, outX, outY, outZ)` | Mengambil dimensi `(sizeX, sizeY, sizeZ)` sebuah template. |
| `planStructurePlacement(dimension, structureTypeId, templateId, opts)` | Mendaftarkan rencana Mega-Structure untuk Chunk-Sliced Streaming Rasterizer. |
| `cancelStructurePlacement(placementId)` | Membatalkan rencana penempatan Mega-Structure. |
| `computeStructureGrid(worldSeed, salt, spacingChunks, separationChunks, chunkX, chunkZ, outOriginCx, outOriginCz)` | Menghitung sel grid struktur deterministik ala vanilla. |
| `registerCustomStructureType(structureTypeId, displayName)` | Mendaftarkan tipe struktur custom ke registry `/locate`. |
| `locateCustomStructure(dimension, structureTypeId, originX, originZ, maxRadiusBlocks, outX, outY, outZ)` | Mencari koordinat struktur custom terdekat. |

### Tambahan v1.4 — Block Flags, Tags & State Variants

| Fungsi C ABI | Kegunaan |
|---|---|
| `getBlockFlags(handle)` | Bitmask `MantleBlockFlags` (`AIR`, `LIQUID`, `SOLID`, `REPLACEABLE`, `ORE`, `WOOD`, `LEAVES`, `GLASS`) untuk filtering cepat tanpa string. |
| `withBlockState(handle, statesJson)` | Variasi state dari handle dasar (mis. `minecraft:oak_log` + `{"facing":"east"}`) → handle baru. |
| `rotateBlockHandle(handle, quarterTurns)` | Rotasi 90° state kardinal (`north→east→south→west`) untuk template yang diputar. |
| `getBlockStateHash(handle)` | Hash FNV-1a 64-bit deterministik dari `blockId + statesJson`. |
| `registerBlockTag(tagId, members, count)` | Mendaftarkan tag blok custom ala Java (`#minecraft:logs`). |
| `blockHasTag(handle, tagId)` | Cek keanggotaan tag O(1) lookup. |
| `getTagMembers(tagId, outHandles, maxCount)` | Anggota tag (panggil dengan `outHandles=nullptr` untuk query jumlah). |

### Tambahan v1.4 — Structure Query

| Fungsi C ABI | Kegunaan |
|---|---|
| `hasStructureInBox(dimension, minX..maxZ, optionalTypeId)` | Cek AABB struktur (custom/template) overlap dengan box dunia. |
| `getPlannedStructuresInChunk(dimension, cx, cz, outBoxes, maxCount)` | Semua box struktur yang mengiris chunk (entry 9×int32; `outBoxes=nullptr` untuk query jumlah). |
| `getPlannedStructureTypeId(boxIndex, outBuf, bufSize)` | Type id string dari box hasil query (indeks global record). |

### Tambahan v1.4 — Bulk Sub-Chunk & Worker (ChunkGenContext)

| Fungsi C ABI | Kegunaan |
|---|---|
| `setSubChunkBuffer(ctx, subY, buffer)` / `getSubChunkBuffer(ctx, subY, outBuffer)` | Tulis/baca buffer blok 4096-entry (16×16×16) sekaligus (indeks `(y*16+z)*16+x`; `subY*16` harus dalam `[minY..maxY]`). |
| `setSubChunkUniform(ctx, subY, handle)` | Isi satu sub-chunk penuh dengan satu handle blok. |
| `setBiomeVolume4x4(ctx, buffer)` | Tulis volume biome 4×4×4 (64 sel, indeks `(cy*4+cz)*4+cx`). |
| `getWorkerThreadIndex(ctx)` | Indeks thread worker worldgen saat ini. |
| `getWorkerScratchBuffer(ctx, outSize)` | Scratch buffer per-worker (bebas dipakai plugin antar stage). |

### Tambahan v1.4 — Loot, Spawner & Helpers Post-Process

Semua fungsi menerima `MantlePostProcessContext*` dari callback `onPostProcess`.

| Fungsi C ABI | Kegunaan |
|---|---|
| `setChestLootWorld(ctx, wx, wy, wz, lootTableId)` | Pasang loot table vanilla pada block entity container (WG-26/27). |
| `setSpawnerWorld(ctx, wx, wy, wz, entityTypeId, maxNearby, playerRange, spawnRange, delay)` | Konfigurasi mob spawner block entity (WG-71). |
| `setRandomTickSpeedWorld(ctx, value)` | Override gamerule `randomTickSpeed` (0 → default vanilla 3) (WG-18). |
| `fillBlocksWorld(ctx, minX..maxZ, block)` | Fill box lintas-chunk aman (jendela 3×3) (WG-17). |
| `getWorldSeed(ctx)` | Seed dunia dimensi aktif (WG-46). |
| `getChunkBiomeName(ctx, wx, wz, outBuf, bufSize)` | Nama biome kanonik pada posisi dunia (WG-73). |
| `getSurfaceHeightWorld(ctx, wx, wz)` | Y permukaan solid teratas (scan blok solid) (WG-50). |
| `isChunkGenerated(ctx, cx, cz)` | Cek chunk tetangga sudah digenerasi (true di jendela 3×3). |

### Tambahan v1.4 — Header-Only Procedural SDK (`mantle/MantleProcedural.hpp`)

Kalkulasi murni (no BDS symbols), deterministik; rasterizer menerima `MantlePostProcessContext*`.

| Helper | Kegunaan |
|---|---|
| `interpolateDensityGrid(coarse, sx, sy, sz, out4096)` | Trilinear coarse grid → 16×16×16 (WG-37). |
| `placeEllipsoidFast / placeSplineBranchFast / placeRootSystemFast` | Rasterizer pohon raksasa & akar (WG-44). |
| `sampleScatterPoints2D(chunkX, chunkZ, minDistance, jitter, seed, ...)` | Poisson-disk scatter per-chunk (WG-45). |
| `placeSplinePathFast(..., mode, deck, pillar, seed)` | Jalan mengikuti permukaan / jembatan / terowongan (WG-52). |
| `evalSdfField / placeSdfShapeFast` | Primitif SDF/CSG (smooth union/subtract) (WG-63). |
| `placeCrystalSpireFast(..., dirVec, radius, length, shell, core, seed)` | Obelisk kristal miring (WG-64). |
| `StrataPalette::registerPalette / sampleStrataBlock` | Tabel lapisan vertikal offset-noise (WG-65). |
| `applyRuinFracturePass(ctx, box, strength, rubble, vine, seed)` | Erosi tepi bangunan organik (WG-67). |
| `generateGraphNetwork2D(seed, region, salt, radius, ...)` | Graf region deterministik (MST/Voronoi) (WG-68). |
| `solveDungeonLayout(seed, bounds, minRoom, depth, ...)` | Solver dungeon BSP deterministik (WG-72). |

---

## 4. Header Noise Deterministik (`MantleNoise.hpp`) & Contoh Plugin

- Gunakan `#include "mantle/MantleNoise.hpp"` untuk `Rng::fromChunk`, `PerlinNoise` (`sample2D/3D`, `fbm2D/3D`, `ridged2D`, `domainWarp2D`), `CellularNoise` (Voronoi), dan `Spline` (kurva continentalness/erosion).
- Batch grid sampler untuk ABI lintas bahasa (WG-33/62): `sampleNoise2DGrid` / `sampleNoise3DGrid` / `sampleFbm3DGrid` (output float row-major), `evalDomainWarp3D` (warp 3D untuk gua melilit / pulau melayang), dan `trilinearSampleGrid` (resample grid coarse ke posisi kontinu).
- Lihat contoh lengkap multi-dimensi (Overworld + Nether + The End + Mega-Structure 80×16×80) di [WorldGenStarter.cpp](file:///c:/Antigravity/MantleBDS/examples/worldgen_starter/WorldGenStarter.cpp).
- Konfigurasi runtime berada di `mantle/config/worldgen.json` dan perintah konsol `mantle worldgen [status|list|stats|structures]`.
