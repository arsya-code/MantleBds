// ============================================================================
// MantleBDS WorldGenStarter Plugin (v1.4.0 — Full WWOO-Style .mpl Bundle)
// Uses MantleWorldGenApi (Domain #25) + MantleNoise.hpp (WwooClimateNoise):
//   - Overworld: 6-parameter WWOO multi-noise climate (Continentalness, Erosion,
//                Weirdness / Peaks & Valleys, Temperature, Humidity, River Carving),
//                3D Cheese+Spaghetti caves, slope-aware WWOO surface (cliffs,
//                terracotta badlands, river gravel/sand, alpine snow), multi-species
//                trees, and Chunk-Sliced 80x16x80 Mega-Structure Citadel.
//   - Nether:    Full replacement custom volcanic cavern (floor + ceiling + lava).
//   - The End:   Full replacement outer floating islands with optional
//                MANTLE_WG_PRESERVE_END_CENTRAL_ISLAND for Ender Dragon safety.
//   - .mpl Ready: Reads defaults/config.json extracted automatically by MantleBDS.
// ============================================================================

#include "mantle/MantleAPI.hpp"
#include "mantle/MantleNoise.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>

namespace {

struct WwooPluginConfig {
    bool enableOverworld = true;
    bool enableNether = true;
    bool enableEnd = true;
    bool preserveEndCentralIsland = true;
    bool enable3dCaves = true;
    double mountainScale = 1.15;
    double riverWidth = 0.065;
    double riverDepth = 10.0;
    int32_t treeAttemptsPerChunk = 4;
};

struct WorldGenState {
    mantle::sdk::Server server;
    WwooPluginConfig cfg{};
    MantleBuiltinBlocks blocks{};

    MantleBlockHandle podzol = 0;
    MantleBlockHandle terracotta = 0;
    MantleBlockHandle redSand = 0;
    MantleBlockHandle sandstone = 0;
    MantleBlockHandle mud = 0;
    MantleBlockHandle stoneBricks = 0;
    MantleBlockHandle packedIce = 0;

    MantleBiomeHandle biomeNetherBasalt = 0;
    MantleBiomeHandle biomeEndHighlands = 0;

    std::mutex climateMu;
    int64_t cachedSeed = 0;
    bool climateReady = false;
    std::shared_ptr<mantle::noise::WwooClimateNoise> climate;

    mantle::sdk::ScopedWorldGenerator overworldGen;
    mantle::sdk::ScopedWorldGenerator netherGen;
    mantle::sdk::ScopedWorldGenerator endGen;
    mantle::sdk::ScopedStructureTemplate citadelTemplate;
    uint64_t citadelPlanId = 0;

    std::shared_ptr<mantle::noise::WwooClimateNoise> getClimate(int64_t seed) {
        std::lock_guard<std::mutex> lock(climateMu);
        if (!climateReady || cachedSeed != seed) {
            mantle::noise::WwooNoiseConfig ncfg{};
            ncfg.mountainScale = cfg.mountainScale;
            ncfg.riverWidth = cfg.riverWidth;
            ncfg.riverDepth = cfg.riverDepth;
            climate = std::make_shared<mantle::noise::WwooClimateNoise>(seed, ncfg);
            cachedSeed = seed;
            climateReady = true;
        }
        return climate;
    }
};

WorldGenState g_state;

// --- Stage 1: WWOO 6-Parameter Biome Selection ---
void overworldBiomes(MantleChunkGenContext* ctx) {
    auto climate = g_state.getClimate(ctx->worldSeed);
    auto wg = g_state.server.worldGen();
    for (int32_t lz = 0; lz < 16; ++lz) {
        for (int32_t lx = 0; lx < 16; ++lx) {
            const double wx = static_cast<double>(ctx->chunkX * 16 + lx);
            const double wz = static_cast<double>(ctx->chunkZ * 16 + lz);
            const auto c = climate->sampleClimate(wx, wz);
            const int32_t h = climate->computeTerrainHeight(c, ctx->minY + 4, ctx->maxY - 24, ctx->seaLevel);
            const int32_t hx = climate->computeTerrainHeight(climate->sampleClimate(wx + 2.0, wz), ctx->minY + 4, ctx->maxY - 24, ctx->seaLevel);
            const int32_t hz = climate->computeTerrainHeight(climate->sampleClimate(wx, wz + 2.0), ctx->minY + 4, ctx->maxY - 24, ctx->seaLevel);
            const int32_t slope = std::max(std::abs(hx - h), std::abs(hz - h));
            const char* biomeId = mantle::noise::WwooClimateNoise::selectOverworldBiome(c, h, slope, ctx->seaLevel);
            ctx->fillBiomeColumn(ctx, lx, lz, wg.resolveBiome(biomeId));
        }
    }
}

// --- Stage 2: WWOO Base Terrain (Continentalness x Erosion x Peaks & Valleys + Rivers) ---
void overworldTerrain(MantleChunkGenContext* ctx) {
    auto climate = g_state.getClimate(ctx->worldSeed);
    for (int32_t lz = 0; lz < 16; ++lz) {
        for (int32_t lx = 0; lx < 16; ++lx) {
            const double wx = static_cast<double>(ctx->chunkX * 16 + lx);
            const double wz = static_cast<double>(ctx->chunkZ * 16 + lz);
            const auto c = climate->sampleClimate(wx, wz);
            const int32_t topY = climate->computeTerrainHeight(c, ctx->minY + 4, ctx->maxY - 24, ctx->seaLevel);

            ctx->setBlock(ctx, lx, ctx->minY, lz, g_state.blocks.bedrock);
            if (topY > ctx->minY + 1) {
                const int32_t deepTop = std::min(topY, 0);
                if (deepTop > ctx->minY) {
                    ctx->fillColumn(ctx, lx, ctx->minY + 1, deepTop, lz, g_state.blocks.deepslate);
                }
                if (topY > 0) {
                    ctx->fillColumn(ctx, lx, 1, topY, lz, g_state.blocks.stone);
                }
            }
            if (topY < ctx->seaLevel) {
                ctx->fillColumn(ctx, lx, topY + 1, ctx->seaLevel, lz, g_state.blocks.water);
                if (c.temperature < -0.48) {
                    ctx->setBlock(ctx, lx, ctx->seaLevel, lz, g_state.packedIce);
                }
            }
        }
    }
}

// --- Stage 3: 3D Cheese & Spaghetti Cave Carving ---
void overworldCaves(MantleChunkGenContext* ctx) {
    if (!g_state.cfg.enable3dCaves) return;
    auto climate = g_state.getClimate(ctx->worldSeed);
    for (int32_t lz = 0; lz < 16; ++lz) {
        for (int32_t lx = 0; lx < 16; ++lx) {
            const double wx = static_cast<double>(ctx->chunkX * 16 + lx);
            const double wz = static_cast<double>(ctx->chunkZ * 16 + lz);
            const auto c = climate->sampleClimate(wx, wz);
            const int32_t surfY = climate->computeTerrainHeight(c, ctx->minY + 4, ctx->maxY - 24, ctx->seaLevel);
            const int32_t maxCarveY = std::min(surfY - 4, 96);
            for (int32_t y = ctx->minY + 5; y <= maxCarveY; ++y) {
                if (climate->isCaveCarved3D(wx, static_cast<double>(y), wz, surfY, ctx->minY)) {
                    ctx->setBlock(ctx, lx, y, lz, (y <= -54) ? g_state.blocks.lava : g_state.blocks.air);
                }
            }
        }
    }
}

// --- Stage 4: WWOO Slope-Aware & Climate-Driven Surface Builder ---
void overworldSurface(MantleChunkGenContext* ctx) {
    auto climate = g_state.getClimate(ctx->worldSeed);
    for (int32_t lz = 0; lz < 16; ++lz) {
        for (int32_t lx = 0; lx < 16; ++lx) {
            const double wx = static_cast<double>(ctx->chunkX * 16 + lx);
            const double wz = static_cast<double>(ctx->chunkZ * 16 + lz);
            const auto c = climate->sampleClimate(wx, wz);
            const int32_t h = climate->computeTerrainHeight(c, ctx->minY + 4, ctx->maxY - 24, ctx->seaLevel);
            const int32_t hx = climate->computeTerrainHeight(climate->sampleClimate(wx + 1.0, wz), ctx->minY + 4, ctx->maxY - 24, ctx->seaLevel);
            const int32_t hz = climate->computeTerrainHeight(climate->sampleClimate(wx, wz + 1.0), ctx->minY + 4, ctx->maxY - 24, ctx->seaLevel);
            const int32_t slope = std::max(std::abs(hx - h), std::abs(hz - h));

            // Riverbed & underwater banks
            if (h <= ctx->seaLevel) {
                const MantleBlockHandle bed = (c.riverFactor > 0.35 && ((static_cast<int32_t>(wx) + static_cast<int32_t>(wz)) & 3) == 0)
                    ? g_state.blocks.gravel
                    : g_state.blocks.sand;
                ctx->setBlock(ctx, lx, h, lz, bed);
                continue;
            }
            // Steep cliffs expose stone / terracotta / snow
            if (slope >= 3) {
                if (c.temperature > 0.35 && c.humidity < 0.05 && h >= 80) {
                    ctx->fillColumn(ctx, lx, std::max(ctx->minY + 1, h - 5), h, lz, g_state.terracotta);
                } else if (h >= 132) {
                    ctx->setBlock(ctx, lx, h, lz, g_state.blocks.snow);
                }
                continue;
            }
            // High alpine snow caps
            if (h >= 126 || (c.temperature < -0.42 && h >= 70)) {
                ctx->setBlock(ctx, lx, h, lz, g_state.blocks.snow);
                ctx->fillColumn(ctx, lx, std::max(ctx->minY + 1, h - 2), h - 1, lz, g_state.blocks.dirt);
                continue;
            }
            // Arid Desert & Terraced Badlands
            if (c.temperature > 0.35 && c.humidity < 0.05) {
                if (c.erosion < -0.10 || h >= 88) {
                    ctx->setBlock(ctx, lx, h, lz, g_state.redSand);
                    ctx->fillColumn(ctx, lx, std::max(ctx->minY + 1, h - 4), h - 1, lz, g_state.terracotta);
                } else {
                    ctx->fillColumn(ctx, lx, std::max(ctx->minY + 1, h - 3), h, lz, g_state.blocks.sand);
                    ctx->fillColumn(ctx, lx, std::max(ctx->minY + 1, h - 6), h - 4, lz, g_state.sandstone);
                }
                continue;
            }
            // Old-Growth Pine Taiga podzol patches
            if (c.temperature < -0.05 && c.humidity > 0.25) {
                ctx->setBlock(ctx, lx, h, lz, g_state.podzol);
                ctx->fillColumn(ctx, lx, std::max(ctx->minY + 1, h - 3), h - 1, lz, g_state.blocks.dirt);
                continue;
            }
            // Wetlands / Swamps
            if (c.humidity > 0.42 && c.erosion > 0.32 && h <= ctx->seaLevel + 5) {
                ctx->setBlock(ctx, lx, h, lz, g_state.mud);
                continue;
            }
            // Lush WWOO Meadows & Forests
            ctx->setBlock(ctx, lx, h, lz, g_state.blocks.grass);
            ctx->fillColumn(ctx, lx, std::max(ctx->minY + 1, h - 3), h - 1, lz, g_state.blocks.dirt);
        }
    }
}

// --- Stage 6: WWOO Multi-Species Trees & River Disks (3x3 Cross-Chunk Safe) ---
void overworldPostProcess(MantlePostProcessContext* ctx) {
    auto climate = g_state.getClimate(ctx->worldSeed);
    auto rng = mantle::noise::Rng::fromChunk(ctx->worldSeed, ctx->chunkX, ctx->chunkZ, 0x57574F4FULL);
    const int32_t attempts = std::clamp(g_state.cfg.treeAttemptsPerChunk, 0, 16);
    for (int32_t i = 0; i < attempts; ++i) {
        const int32_t wx = ctx->chunkX * 16 + rng.nextInt(2, 13);
        const int32_t wz = ctx->chunkZ * 16 + rng.nextInt(2, 13);
        const auto c = climate->sampleClimate(static_cast<double>(wx), static_cast<double>(wz));
        if (c.humidity < -0.22 || c.continentalness < 0.0 || c.riverFactor > 0.35) continue;
        const int32_t wy = ctx->getHighestYWorld(ctx, wx, wz, MANTLE_HEIGHTMAP_OCEAN_FLOOR);
        if (wy <= ctx->seaLevel + 2 || wy >= 118) continue;

        const char* treeType = "oak";
        if (c.temperature < -0.05 || wy >= 92) treeType = "spruce";
        else if (c.humidity < 0.08) treeType = "birch";
        ctx->placeTreeFast(ctx, wx, wy + 1, wz, treeType, rng.nextU64());
    }
}

void overworldHeightQuery(MantleHeightQueryEvent* ev) {
    auto climate = g_state.getClimate(ev->worldSeed);
    const auto c = climate->sampleClimate(static_cast<double>(ev->x), static_cast<double>(ev->z));
    ev->outHeight = climate->computeTerrainHeight(c);
    ev->handled = true;
}

// --- NETHER: Full Replacement Custom Volcanic Cavern (Y: 0..127) ---
void netherTerrain(MantleChunkGenContext* ctx) {
    mantle::noise::PerlinNoise floorNoise(ctx->worldSeed ^ 0x4E455448ULL);
    mantle::noise::PerlinNoise ceilNoise(ctx->worldSeed ^ 0x4345494CULL);
    for (int32_t lz = 0; lz < 16; ++lz) {
        for (int32_t lx = 0; lx < 16; ++lx) {
            const double wx = static_cast<double>(ctx->chunkX * 16 + lx);
            const double wz = static_cast<double>(ctx->chunkZ * 16 + lz);
            const int32_t floorY = std::clamp(34 + static_cast<int32_t>(floorNoise.fbm2D(wx * 0.015, wz * 0.015, 3) * 18.0), 8, 60);
            const int32_t ceilY = std::clamp(98 + static_cast<int32_t>(ceilNoise.fbm2D(wx * 0.015, wz * 0.015, 3) * 16.0), 75, 122);

            ctx->setBlock(ctx, lx, 0, lz, g_state.blocks.bedrock);
            ctx->fillColumn(ctx, lx, 1, floorY, lz, g_state.blocks.netherrack);
            if (floorY < ctx->seaLevel) {
                ctx->fillColumn(ctx, lx, floorY + 1, ctx->seaLevel, lz, g_state.blocks.lava);
            }
            ctx->fillColumn(ctx, lx, ceilY, 126, lz, g_state.blocks.basalt);
            ctx->setBlock(ctx, lx, 127, lz, g_state.blocks.bedrock);
            ctx->fillBiomeColumn(ctx, lx, lz, g_state.biomeNetherBasalt);
        }
    }
}

// --- THE END: Full Replacement Outer Floating Islands (Central Dragon Island Preserved!) ---
void endTerrain(MantleChunkGenContext* ctx) {
    mantle::noise::PerlinNoise islandNoise(ctx->worldSeed ^ 0x454E4449ULL);
    for (int32_t lz = 0; lz < 16; ++lz) {
        for (int32_t lx = 0; lx < 16; ++lx) {
            const double wx = static_cast<double>(ctx->chunkX * 16 + lx);
            const double wz = static_cast<double>(ctx->chunkZ * 16 + lz);
            const double v = islandNoise.fbm2D(wx * 0.012, wz * 0.012, 3);
            ctx->fillBiomeColumn(ctx, lx, lz, g_state.biomeEndHighlands);
            if (v > 0.18) {
                const int32_t thickness = static_cast<int32_t>((v - 0.18) * 45.0);
                const int32_t topY = 64 + thickness / 2;
                const int32_t botY = std::max(16, 64 - thickness);
                ctx->fillColumn(ctx, lx, botY, topY, lz, g_state.blocks.endStone);
            }
        }
    }
}

void loadPluginConfig() {
    auto plugins = g_state.server.plugins();
    if (!plugins.raw()) return;
    auto cfgHandle = plugins.openConfig("WorldGenStarter", "config.json");
    if (!cfgHandle) return;
    g_state.cfg.enableOverworld = cfgHandle.getBool("enable_overworld", true);
    g_state.cfg.enableNether = cfgHandle.getBool("enable_nether", true);
    g_state.cfg.enableEnd = cfgHandle.getBool("enable_end", true);
    g_state.cfg.preserveEndCentralIsland = cfgHandle.getBool("preserve_end_central_island", true);
    g_state.cfg.enable3dCaves = cfgHandle.getBool("enable_3d_caves", true);
    g_state.cfg.mountainScale = cfgHandle.getDouble("mountain_scale", 1.15);
    g_state.cfg.riverWidth = cfgHandle.getDouble("river_width", 0.065);
    g_state.cfg.riverDepth = cfgHandle.getDouble("river_depth", 10.0);
    g_state.cfg.treeAttemptsPerChunk = static_cast<int32_t>(cfgHandle.getInt("tree_attempts_per_chunk", 4));
}

} // namespace

extern "C" {

const MantlePluginInfo* Mantle_GetInfo(void) {
    static const MantlePluginInfo info = {
        "WorldGenStarter",
        "1.4.0",
        "MantleBDS",
        "WWOO-style 6-parameter multi-noise Overworld, Volcanic Nether, Floating End & Mega-Structure WorldGen plugin",
        nullptr,
        0,
        nullptr,
        0,
        MANTLE_API_VERSION,
        nullptr,
        nullptr,
        0,
        nullptr,
        0,
        nullptr,
        nullptr,
        false
    };
    return &info;
}

bool Mantle_OnLoad(const MantleServerContext* ctx) {
    g_state.server = mantle::sdk::Server(ctx);
    auto wg = g_state.server.worldGen();
    if (!wg) return false;

    loadPluginConfig();

    g_state.blocks = wg.builtinBlocks();
    g_state.podzol = wg.resolveBlock("minecraft:podzol");
    g_state.terracotta = wg.resolveBlock("minecraft:hardened_clay");
    g_state.redSand = wg.resolveBlock("minecraft:red_sand");
    g_state.sandstone = wg.resolveBlock("minecraft:sandstone");
    g_state.mud = wg.resolveBlock("minecraft:mud");
    g_state.stoneBricks = wg.resolveBlock("minecraft:stonebrick");
    g_state.packedIce = wg.resolveBlock("minecraft:packed_ice");
    g_state.biomeNetherBasalt = wg.resolveBiome("minecraft:basalt_deltas");
    g_state.biomeEndHighlands = wg.resolveBiome("minecraft:end_highlands");

    // 1. Overworld WWOO Full Replacement Generator
    if (g_state.cfg.enableOverworld) {
        MantleWorldGenDescriptor ow{};
        ow.structSize = sizeof(ow);
        ow.pluginName = "WorldGenStarter";
        ow.generatorName = "wwoo_overworld";
        ow.dimension = "overworld";
        ow.mode = MANTLE_WORLDGEN_REPLACE_VANILLA;
        ow.stageFlags = MANTLE_WG_STAGE_REPLACE_ALL;
        ow.onGenerateBiomes = &overworldBiomes;
        ow.onGenerateTerrain = &overworldTerrain;
        ow.onCarveCaves = &overworldCaves;
        ow.onBuildSurface = &overworldSurface;
        ow.onPostProcess = &overworldPostProcess;
        ow.onQueryPreliminaryHeight = &overworldHeightQuery;
        g_state.overworldGen = wg.registerGenerator(ow);
    }

    // 2. Nether Full Replacement Generator
    if (g_state.cfg.enableNether) {
        MantleWorldGenDescriptor ne{};
        ne.structSize = sizeof(ne);
        ne.pluginName = "WorldGenStarter";
        ne.generatorName = "volcanic_nether";
        ne.dimension = "nether";
        ne.mode = MANTLE_WORLDGEN_REPLACE_VANILLA;
        ne.stageFlags = MANTLE_WG_STAGE_REPLACE_ALL;
        ne.onGenerateTerrain = &netherTerrain;
        g_state.netherGen = wg.registerGenerator(ne);
    }

    // 3. The End Full Replacement Generator (with optional Central Dragon Island Safeguard)
    if (g_state.cfg.enableEnd) {
        MantleWorldGenDescriptor en{};
        en.structSize = sizeof(en);
        en.pluginName = "WorldGenStarter";
        en.generatorName = "floating_end";
        en.dimension = "the_end";
        en.mode = MANTLE_WORLDGEN_REPLACE_VANILLA;
        en.stageFlags = static_cast<uint32_t>(MANTLE_WG_STAGE_REPLACE_ALL) |
                        (g_state.cfg.preserveEndCentralIsland ? static_cast<uint32_t>(MANTLE_WG_PRESERVE_END_CENTRAL_ISLAND) : 0u);
        en.onGenerateTerrain = &endTerrain;
        g_state.endGen = wg.registerGenerator(en);
    }

    // 4. Chunk-Sliced Mega-Structure Citadel (80x16x80 — beyond Bedrock's 64x64 limit!)
    wg.registerCustomStructureType("worldgen_starter:citadel", "Ancient WWOO Citadel");
    g_state.citadelTemplate = wg.createStructureTemplate("ancient_citadel", 80, 16, 80);
    if (g_state.citadelTemplate) {
        for (int32_t x = 0; x < 80; ++x) {
            for (int32_t z = 0; z < 80; ++z) {
                const bool edge = (x == 0 || x == 79 || z == 0 || z == 79);
                wg.setTemplateBlock(g_state.citadelTemplate.id(), x, 0, z, g_state.stoneBricks);
                if (edge) {
                    for (int32_t y = 1; y < 8; ++y) {
                        wg.setTemplateBlock(g_state.citadelTemplate.id(), x, y, z, g_state.stoneBricks);
                    }
                }
            }
        }
        MantleStructurePlaceOptions opts{};
        opts.structSize = sizeof(opts);
        opts.x = 64;
        opts.y = 82;
        opts.z = 64;
        opts.integrity = 0.94f;
        opts.ignoreAir = true;
        opts.terrainAdaptation = MANTLE_TERRAIN_ADAPT_BEARD_THIN;
        g_state.citadelPlanId = wg.planStructurePlacement(
            "overworld", "worldgen_starter:citadel", g_state.citadelTemplate.id(), opts);
    }

    g_state.server.logger().info(
        "WorldGenStarter",
        "WWOO Multi-Noise WorldGen v1.4.0 aktif (Overworld + Nether + The End + 80x16x80 Mega-Structure)!");
    return true;
}

void Mantle_OnPostLoad(const MantleServerContext* /*ctx*/) {}

void Mantle_OnUnload(const MantleServerContext* /*ctx*/) {
    if (g_state.citadelPlanId != 0 && g_state.server.worldGen()) {
        g_state.server.worldGen().cancelStructurePlacement(g_state.citadelPlanId);
        g_state.citadelPlanId = 0;
    }
    g_state.overworldGen.reset();
    g_state.netherGen.reset();
    g_state.endGen.reset();
    g_state.citadelTemplate.reset();
}

} // extern "C"
