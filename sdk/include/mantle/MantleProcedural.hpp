#pragma once

// ============================================================================
// MantleBDS Header-Only Procedural Geometry & Layout Library (C++17)
// Pure computation: no BDS symbols, no ABI surface — helpers rasterize via
// MantlePostProcessContext (MantleAPI.hpp) or plain output buffers.
// Zero external dependencies, deterministic, thread-safe.
//
// Roadmap coverage (Domain #25):
//   WG-37  interpolateDensityGrid      — trilinear coarse -> 16^3 grid
//   WG-44  placeEllipsoidFast / placeSplineBranchFast / placeRootSystemFast
//   WG-45  sampleScatterPoints2D       — Poisson-disk / blue-noise scatter
//   WG-52  placeSplinePathFast         — surface-following paths (bridge/tunnel)
//   WG-63  evalSdfField / placeSdfShapeFast — SDF/CSG primitives
//   WG-64  placeCrystalSpireFast       — tilted obelisk rasterizer
//   WG-65  StrataPalette               — vertical strata lookup tables
//   WG-67  applyRuinFracturePass       — organic edge erosion
//   WG-68  generateGraphNetwork2D      — deterministic Voronoi/MST region graph
//   WG-72  solveDungeonLayout          — deterministic BSP dungeon solver
// ============================================================================

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

#include "c_api/WorldGen.h" // MantlePostProcessContext (callback fn pointers only)
#include "MantleNoise.hpp"  // mantle::noise::Rng, detail helpers

namespace mantle::procedural {

using mantle::noise::Rng;

// ============================================================================
// Shared geometry types
// ============================================================================

struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

struct SplinePoint3D {
    Vec3 pos;
    double width = 3.0; // half-width at this control point
};

// ============================================================================
// WG-37: Trilinear density-grid interpolation (coarse grid -> 16x16x16)
// ============================================================================

// Interpolates a coarse grid (sizeX * sizeY * sizeZ, X-major then Z then Y)
// into a full 16*16*16 = 4096-entry output grid using trilinear filtering.
// Returns false on invalid sizes (must be >= 1) or null buffers.
inline bool interpolateDensityGrid(const float* coarseGrid, int32_t sizeX, int32_t sizeY, int32_t sizeZ,
                                   float* outDense4096) {
    if (!coarseGrid || !outDense4096 || sizeX < 1 || sizeY < 1 || sizeZ < 1) return false;
    for (int32_t y = 0; y < 16; ++y) {
        const double fy = (static_cast<double>(y) + 0.5) * sizeY / 16.0 - 0.5;
        const int32_t y0 = std::max(0, std::min(sizeY - 1, static_cast<int32_t>(std::floor(fy))));
        const int32_t y1 = std::min(sizeY - 1, y0 + 1);
        const double ty = std::max(0.0, std::min(1.0, fy - y0));
        for (int32_t z = 0; z < 16; ++z) {
            const double fz = (static_cast<double>(z) + 0.5) * sizeZ / 16.0 - 0.5;
            const int32_t z0 = std::max(0, std::min(sizeZ - 1, static_cast<int32_t>(std::floor(fz))));
            const int32_t z1 = std::min(sizeZ - 1, z0 + 1);
            const double tz = std::max(0.0, std::min(1.0, fz - z0));
            for (int32_t x = 0; x < 16; ++x) {
                const double fx = (static_cast<double>(x) + 0.5) * sizeX / 16.0 - 0.5;
                const int32_t x0 = std::max(0, std::min(sizeX - 1, static_cast<int32_t>(std::floor(fx))));
                const int32_t x1 = std::min(sizeX - 1, x0 + 1);
                const double tx = std::max(0.0, std::min(1.0, fx - x0));
                auto idx = [&](int32_t ix, int32_t iy, int32_t iz) {
                    return (static_cast<size_t>(iy) * sizeZ + iz) * sizeX + ix;
                };
                const double c00 = coarseGrid[idx(x0, y0, z0)] * (1 - tx) + coarseGrid[idx(x1, y0, z0)] * tx;
                const double c10 = coarseGrid[idx(x0, y1, z0)] * (1 - tx) + coarseGrid[idx(x1, y1, z0)] * tx;
                const double c01 = coarseGrid[idx(x0, y0, z1)] * (1 - tx) + coarseGrid[idx(x1, y0, z1)] * tx;
                const double c11 = coarseGrid[idx(x0, y1, z1)] * (1 - tx) + coarseGrid[idx(x1, y1, z1)] * tx;
                const double c0 = c00 * (1 - ty) + c10 * ty;
                const double c1 = c01 * (1 - ty) + c11 * ty;
                outDense4096[(static_cast<size_t>(y) * 16 + z) * 16 + x] =
                    static_cast<float>(c0 * (1 - tz) + c1 * tz);
            }
        }
    }
    return true;
}

// ============================================================================
// WG-44: Fast geometry rasterizers (ellipsoid / spline branch / root system)
// Rasterize via ctx->setBlockWorld / setExtraBlockWorld when present.
// ============================================================================

namespace detail {

inline bool ppCanWrite(const MantlePostProcessContext* ctx) {
    return ctx && ctx->setBlockWorld;
}

inline bool ppSetBlock(MantlePostProcessContext* ctx, int32_t x, int32_t y, int32_t z,
                       MantleBlockHandle h, bool extra) {
    if (h == 0) return true;
    if (extra && ctx->setExtraBlockWorld) return ctx->setExtraBlockWorld(ctx, x, y, z, h);
    return ctx->setBlockWorld(ctx, x, y, z, h);
}

} // namespace detail

// Solid ellipsoid centered at (wx, wy, wz) with radii rx/ry/rz (>= 0).
inline bool placeEllipsoidFast(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz,
                               int32_t rx, int32_t ry, int32_t rz, MantleBlockHandle block) {
    if (!detail::ppCanWrite(ctx) || block == 0) return false;
    if (rx < 0 || ry < 0 || rz < 0) return false;
    if (rx == 0) rx = 1;
    if (ry == 0) ry = 1;
    if (rz == 0) rz = 1;
    const double irx = 1.0 / (rx + 0.5), iry = 1.0 / (ry + 0.5), irz = 1.0 / (rz + 0.5);
    bool ok = true;
    for (int32_t dy = -ry; dy <= ry; ++dy) {
        for (int32_t dz = -rz; dz <= rz; ++dz) {
            for (int32_t dx = -rx; dx <= rx; ++dx) {
                const double nx = dx * irx, ny = dy * iry, nz = dz * irz;
                if (nx * nx + ny * ny + nz * nz <= 1.0) {
                    ok = detail::ppSetBlock(ctx, wx + dx, wy + dy, wz + dz, block, false) && ok;
                }
            }
        }
    }
    return ok;
}

// Catmull-Rom interpolated branch: sweeps a tapering tube along a 3D spline
// through `points`. `baseWidth` is the half-width at the start, tapering to
// `tipWidth` at the end. `extra` writes leaves/decor via setExtraBlockWorld.
inline bool placeSplineBranchFast(MantlePostProcessContext* ctx, const SplinePoint3D* points, size_t pointCount,
                                  MantleBlockHandle logBlock, MantleBlockHandle tipBlock,
                                  bool extraTip) {
    if (!detail::ppCanWrite(ctx) || !points || pointCount < 2) return false;
    auto catmull = [](double p0, double p1, double p2, double p3, double t) {
        const double t2 = t * t, t3 = t2 * t;
        return 0.5 * ((2 * p1) + (-p0 + p2) * t +
                      (2 * p0 - 5 * p1 + 4 * p2 - p3) * t2 +
                      (-p0 + 3 * p1 - 3 * p2 + p3) * t3);
    };
    bool ok = true;
    const size_t segs = pointCount - 1;
    for (size_t i = 0; i < segs; ++i) {
        const SplinePoint3D& a = points[i];
        const SplinePoint3D& b = points[i + 1];
        const SplinePoint3D* pa = (i > 0) ? &points[i - 1] : &points[0];
        const SplinePoint3D* pb = (i + 2 < pointCount) ? &points[i + 2] : &points[pointCount - 1];
        const int32_t steps = std::max(2, static_cast<int32_t>(std::ceil(
            std::sqrt((b.pos.x - a.pos.x) * (b.pos.x - a.pos.x) +
                      (b.pos.y - a.pos.y) * (b.pos.y - a.pos.y) +
                      (b.pos.z - a.pos.z) * (b.pos.z - a.pos.z)) * 3.0)));
        for (int32_t s = 0; s < steps; ++s) {
            const double t = static_cast<double>(s) / steps;
            Vec3 p;
            p.x = catmull(pa->pos.x, a.pos.x, b.pos.x, pb->pos.x, t);
            p.y = catmull(pa->pos.y, a.pos.y, b.pos.y, pb->pos.y, t);
            p.z = catmull(pa->pos.z, a.pos.z, b.pos.z, pb->pos.z, t);
            const double width = a.width + (b.width - a.width) * t;
            const int32_t r = std::max(0, static_cast<int32_t>(width));
            const MantleBlockHandle h = (s == steps - 1 && i == segs - 1 && tipBlock != 0) ? tipBlock : logBlock;
            for (int32_t dy = -r; dy <= r; ++dy) {
                for (int32_t dz = -r; dz <= r; ++dz) {
                    for (int32_t dx = -r; dx <= r; ++dx) {
                        if (dx * dx + dy * dy + dz * dz > width * width + 0.25) continue;
                        const bool tip = (h == tipBlock && tipBlock != 0);
                        ok = detail::ppSetBlock(ctx, static_cast<int32_t>(p.x) + dx,
                                                static_cast<int32_t>(p.y) + dy,
                                                static_cast<int32_t>(p.z) + dz, h, tip && extraTip) && ok;
                    }
                }
            }
        }
    }
    return ok;
}

// Descending tapered root system: branches radiate downward-outward from the
// trunk base, each a thin spline branch with jittered direction.
inline bool placeRootSystemFast(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz,
                                int32_t rootCount, int32_t rootLength,
                                MantleBlockHandle logBlock, uint64_t seed) {
    if (!detail::ppCanWrite(ctx) || rootCount <= 0 || rootLength <= 0) return false;
    Rng rng(seed);
    bool ok = true;
    for (int32_t i = 0; i < rootCount; ++i) {
        const double angle = (static_cast<double>(i) / rootCount) * 6.283185307179586 +
                             (rng.nextDouble() - 0.5) * 0.6;
        std::vector<SplinePoint3D> pts;
        double px = static_cast<double>(wx), py = static_cast<double>(wy), pz = static_cast<double>(wz);
        double dx = std::cos(angle) * 0.9, dy = -0.55 - rng.nextDouble() * 0.25, dz = std::sin(angle) * 0.9;
        for (int32_t s = 0; s <= rootLength; ++s) {
            pts.push_back(SplinePoint3D{{px, py, pz},
                                        std::max(0.0, 2.0 - 2.0 * s / static_cast<double>(rootLength))});
            const double jx = (rng.nextDouble() - 0.5) * 0.5;
            const double jz = (rng.nextDouble() - 0.5) * 0.5;
            px += dx + jx; py += dy; pz += dz + jz;
            dx += jx * 0.3; dz += jz * 0.3; // gentle curve
        }
        ok = placeSplineBranchFast(ctx, pts.data(), pts.size(), logBlock, 0, false) && ok;
    }
    return ok;
}

// ============================================================================
// WG-45: Poisson-disk / blue-noise scatter points per chunk (2D)
// ============================================================================

struct ScatterPoint2D {
    int32_t x = 0;
    int32_t z = 0;
};

// Deterministic minimum-distance scatter within the chunk footprint
// [chunkX*16 .. chunkX*16+15] x [chunkZ*16 .. chunkZ*16+15].
// `jitter` in [0..1]: 0 = strict poisson rejection, 1 = fully random.
inline size_t sampleScatterPoints2D(int32_t chunkX, int32_t chunkZ, int32_t minDistance,
                                    double jitter, uint64_t seed,
                                    ScatterPoint2D* outPoints, size_t maxCount) {
    if (!outPoints || maxCount == 0 || minDistance < 1) return 0;
    Rng rng = Rng::fromChunk(static_cast<int64_t>(seed), chunkX, chunkZ, 0xC0FFEE);
    const int32_t baseX = chunkX * 16, baseZ = chunkZ * 16;
    const double minDistSq = static_cast<double>(minDistance) * minDistance;
    std::vector<ScatterPoint2D> accepted;
    accepted.reserve(16);
    constexpr int32_t kAttempts = 64;
    for (int32_t attempt = 0; attempt < kAttempts && accepted.size() < maxCount; ++attempt) {
        const int32_t px = baseX + rng.nextInt(0, 15);
        const int32_t pz = baseZ + rng.nextInt(0, 15);
        bool tooClose = false;
        if (jitter < 1.0) {
            for (const auto& p : accepted) {
                const double ddx = static_cast<double>(p.x - px), ddz = static_cast<double>(p.z - pz);
                const double d2 = ddx * ddx + ddz * ddz;
                const double threshold = minDistSq * (1.0 - jitter * jitter);
                if (d2 < threshold) { tooClose = true; break; }
            }
        }
        if (!tooClose) accepted.push_back(ScatterPoint2D{px, pz});
    }
    const size_t n = std::min(accepted.size(), maxCount);
    std::copy(accepted.begin(), accepted.begin() + static_cast<long>(n), outPoints);
    return n;
}

// ============================================================================
// WG-52: Surface-following spline path (bridge / tunnel deck builder)
// ============================================================================

enum class SplinePathMode : uint32_t {
    FollowSurface = 0,  // deck sits on top of the surface height
    Bridge        = 1,  // deck holds spline Y, pillars drop to surface below
    Tunnel        = 2,  // carve air shell above deck through terrain
};

inline bool placeSplinePathFast(MantlePostProcessContext* ctx, const SplinePoint3D* points, size_t pointCount,
                                int32_t width, uint32_t modeFlags,
                                MantleBlockHandle deckBlock, MantleBlockHandle pillarBlock, uint64_t seed) {
    if (!detail::ppCanWrite(ctx) || !points || pointCount < 2 || width < 1) return false;
    const SplinePathMode mode = static_cast<SplinePathMode>(modeFlags & 0xFFu);
    Rng rng(seed);
    bool ok = true;
    auto surfaceY = [&](int32_t x, int32_t z, int32_t fallback) -> int32_t {
        if (ctx->getHighestYWorld) {
            const int32_t h = ctx->getHighestYWorld(ctx, x, z, MANTLE_HEIGHTMAP_WORLD_SURFACE);
            if (h != std::numeric_limits<int32_t>::min() && h != 0) return h;
        }
        return fallback;
    };
    for (size_t i = 0; i + 1 < pointCount; ++i) {
        const Vec3& a = points[i].pos;
        const Vec3& b = points[i + 1].pos;
        const int32_t steps = std::max(1, static_cast<int32_t>(std::ceil(
            std::sqrt((b.x - a.x) * (b.x - a.x) + (b.z - a.z) * (b.z - a.z)))));
        for (int32_t s = 0; s <= steps; ++s) {
            const double t = static_cast<double>(s) / steps;
            const int32_t px = static_cast<int32_t>(a.x + (b.x - a.x) * t);
            const int32_t pz = static_cast<int32_t>(a.z + (b.z - a.z) * t);
            int32_t py = static_cast<int32_t>(a.y + (b.y - a.y) * t);
            if (mode == SplinePathMode::FollowSurface) py = surfaceY(px, pz, py) + 1;
            // Deck: square footprint of half-width `width/2`
            const int32_t half = width / 2;
            for (int32_t dz = -half; dz <= half; ++dz) {
                for (int32_t dx = -half; dx <= half; ++dx) {
                    ok = detail::ppSetBlock(ctx, px + dx, py, pz + dz, deckBlock, false) && ok;
                    if (mode == SplinePathMode::Tunnel) {
                        for (int32_t dy = 1; dy <= 3; ++dy) {
                            ok = detail::ppSetBlock(ctx, px + dx, py + dy, pz + dz, 0, false) && ok;
                        }
                    }
                    if (mode == SplinePathMode::Bridge && (dx == 0 && dz == 0) && s % 4 == 0) {
                        const int32_t ground = surfaceY(px, pz, py - 8);
                        for (int32_t yy = ground + 1; yy < py; ++yy) {
                            ok = detail::ppSetBlock(ctx, px, yy, pz, pillarBlock, false) && ok;
                        }
                    }
                }
            }
        }
    }
    return ok;
}

// ============================================================================
// WG-63: Signed Distance Field (SDF/CSG) primitives & placement
// ============================================================================

enum class SdfOp : uint32_t {
    Union          = 0,
    SmoothUnion    = 1,
    Subtract       = 2,
    SmoothSubtract = 3,
    Intersect      = 4,
};

enum class SdfShape : uint32_t {
    Sphere   = 0,
    Box      = 1,
    Cylinder = 2,
    Cone     = 3,
    Torus    = 4,
    Plane    = 5,
};

struct SdfNode {
    SdfShape shape = SdfShape::Sphere;
    SdfOp    op    = SdfOp::Union;
    Vec3     center;
    Vec3     size;          // sphere: size.x=radius; box: half extents; cylinder: r= x, halfH= y;
                           // cone: base r= x, height= y; torus: R= x, r= y; plane: y offset in size.y
    double   smoothK = 2.0; // smoothing radius for smooth ops
};

inline double evalSdfField(const SdfNode* nodes, size_t nodeCount, double x, double y, double z) {
    if (!nodes || nodeCount == 0) return std::numeric_limits<double>::max();
    double acc = std::numeric_limits<double>::max();
    for (size_t i = 0; i < nodeCount; ++i) {
        const SdfNode& n = nodes[i];
        const double dx = x - n.center.x, dy = y - n.center.y, dz = z - n.center.z;
        double d = 0.0;
        switch (n.shape) {
            case SdfShape::Sphere:
                d = std::sqrt(dx * dx + dy * dy + dz * dz) - n.size.x;
                break;
            case SdfShape::Box: {
                const double qx = std::abs(dx) - n.size.x, qy = std::abs(dy) - n.size.y,
                             qz = std::abs(dz) - n.size.z;
                const double ox = std::max(qx, 0.0), oy = std::max(qy, 0.0), oz = std::max(qz, 0.0);
                d = std::sqrt(ox * ox + oy * oy + oz * oz) +
                    std::min(std::max(qx, std::max(qy, qz)), 0.0);
                break;
            }
            case SdfShape::Cylinder: {
                const double radial = std::sqrt(dx * dx + dz * dz) - n.size.x;
                const double ay = std::abs(dy) - n.size.y;
                const double orad = std::max(radial, 0.0), oay = std::max(ay, 0.0);
                d = std::sqrt(orad * orad + oay * oay) + std::min(std::max(radial, ay), 0.0);
                break;
            }
            case SdfShape::Cone: {
                // Cone with base radius n.size.x at y=-n.size.y/2, apex at y=+n.size.y/2
                const double t = (dy + n.size.y * 0.5) / std::max(n.size.y, 1e-9);
                const double r = n.size.x * (1.0 - std::max(0.0, std::min(1.0, t)));
                const double radial = std::sqrt(dx * dx + dz * dz) - r;
                const double ay = std::abs(dy) - n.size.y * 0.5;
                const double orad = std::max(radial, 0.0), oay = std::max(ay, 0.0);
                d = std::sqrt(orad * orad + oay * oay) + std::min(std::max(radial, ay), 0.0);
                break;
            }
            case SdfShape::Torus: {
                const double q = std::sqrt(dx * dx + dz * dz) - n.size.x;
                d = std::sqrt(q * q + dy * dy) - n.size.y;
                break;
            }
            case SdfShape::Plane:
                d = dy + n.size.y;
                break;
        }
        const double k = std::max(0.0001, n.smoothK);
        const double h = 0.5 + 0.5 * (acc - d) / k;
        switch (n.op) {
            case SdfOp::Union:
                acc = std::min(acc, d);
                break;
            case SdfOp::SmoothUnion: {
                const double hh = std::max(0.0, std::min(1.0, h));
                acc = acc * (1.0 - hh) + d * hh - k * hh * (1.0 - hh);
                break;
            }
            case SdfOp::Subtract:
                acc = std::max(acc, -d);
                break;
            case SdfOp::SmoothSubtract: {
                const double hh = std::max(0.0, std::min(1.0, h));
                acc = acc * hh + (-d) * (1.0 - hh) + k * hh * (1.0 - hh);
                break;
            }
            case SdfOp::Intersect:
                acc = std::max(acc, d);
                break;
        }
    }
    return acc;
}

// Rasterize an SDF field into blocks inside the given local bounds.
inline bool placeSdfShapeFast(MantlePostProcessContext* ctx, const SdfNode* nodes, size_t nodeCount,
                              int32_t minX, int32_t minY, int32_t minZ,
                              int32_t maxX, int32_t maxY, int32_t maxZ,
                              MantleBlockHandle block) {
    if (!detail::ppCanWrite(ctx) || block == 0 || !nodes || nodeCount == 0) return false;
    if (minX > maxX || minY > maxY || minZ > maxZ) return false;
    bool ok = true;
    for (int32_t y = minY; y <= maxY; ++y) {
        for (int32_t z = minZ; z <= maxZ; ++z) {
            for (int32_t x = minX; x <= maxX; ++x) {
                if (evalSdfField(nodes, nodeCount, x + 0.5, y + 0.5, z + 0.5) <= 0.0) {
                    ok = detail::ppSetBlock(ctx, x, y, z, block, false) && ok;
                }
            }
        }
    }
    return ok;
}

// ============================================================================
// WG-64: Tilted crystal spire / obelisk rasterizer
// ============================================================================

// Prisma/obelisk miring mengikuti dirVec, shell di luar, core bercahaya di dalam,
// dengan ujung runcing (tip taper) di akhir length.
inline bool placeCrystalSpireFast(MantlePostProcessContext* ctx, int32_t wx, int32_t wy, int32_t wz,
                                  Vec3 dirVec, int32_t radius, int32_t length,
                                  MantleBlockHandle shellBlock, MantleBlockHandle coreBlock, uint64_t seed) {
    if (!detail::ppCanWrite(ctx) || radius < 1 || length < 1 || shellBlock == 0) return false;
    double len = std::sqrt(dirVec.x * dirVec.x + dirVec.y * dirVec.y + dirVec.z * dirVec.z);
    if (len < 1e-9) { dirVec = Vec3{0, 1, 0}; len = 1.0; }
    dirVec.x /= len; dirVec.y /= len; dirVec.z /= len;
    Rng rng(seed);
    bool ok = true;
    const int32_t bound = radius + 2;
    for (int32_t s = 0; s <= length; ++s) {
        const double t = static_cast<double>(s) / length;
        const double cx = wx + dirVec.x * s;
        const double cy = wy + dirVec.y * s;
        const double cz = wz + dirVec.z * s;
        // Tip taper: radius shrinks over the final 20%
        double r = static_cast<double>(radius);
        if (t > 0.8) r *= (1.0 - (t - 0.8) / 0.2);
        const double rSq = r * r;
        for (int32_t dy = -bound; dy <= bound; ++dy) {
            for (int32_t dz = -bound; dz <= bound; ++dz) {
                for (int32_t dx = -bound; dx <= bound; ++dx) {
                    const double d2 = dx * dx + dy * dy + dz * dz;
                    if (d2 > rSq + 1.0) continue;
                    const int32_t bx = static_cast<int32_t>(cx) + dx;
                    const int32_t by = static_cast<int32_t>(cy) + dy;
                    const int32_t bz = static_cast<int32_t>(cz) + dz;
                    const bool core = coreBlock != 0 && d2 <= std::max(1.0, rSq * 0.25);
                    const bool shellEdge = d2 > rSq - 1.5; // hollow shell outer rim
                    MantleBlockHandle h = core ? coreBlock : shellBlock;
                    if (!core && !shellEdge && rng.nextDouble() < 0.12) continue; // hollow interior w/ specks
                    ok = detail::ppSetBlock(ctx, bx, by, bz, h, false) && ok;
                }
            }
        }
    }
    return ok;
}

// ============================================================================
// WG-65: Vertical strata palette (offset-noise lookup table)
// ============================================================================

class StrataPalette {
public:
    // layers: bottom-to-top Y boundaries; weights: per-layer noise offset amplitude
    struct Layer {
        int32_t maxY;             // inclusive upper Y of this layer
        MantleBlockHandle block;  // block handle filling this layer
        double weight = 1.0;      // 3D offset noise weight for banding distortion
    };

    bool registerPalette(const std::vector<Layer>& layers) {
        if (layers.empty()) return false;
        layers_ = layers;
        std::sort(layers_.begin(), layers_.end(),
                  [](const Layer& a, const Layer& b) { return a.maxY < b.maxY; });
        return true;
    }

    // Sample the block for (y, noiseOffset): noiseOffset shifts the effective Y
    // so cliffs show wavy rainbow/volcanic bands rather than flat layers.
    MantleBlockHandle sampleStrataBlock(int32_t y, double noiseOffset) const {
        const double effY = static_cast<double>(y) + noiseOffset;
        for (const Layer& l : layers_) {
            if (effY <= static_cast<double>(l.maxY)) return l.block;
        }
        return layers_.empty() ? 0 : layers_.back().block;
    }

    const std::vector<Layer>& layers() const { return layers_; }

private:
    std::vector<Layer> layers_;
};

// ============================================================================
// WG-67: Ruin fracture pass (organic edge erosion for placed structures)
// ============================================================================

// Erodes the top edges of structBox: dissolves blocks near the surface with
// strength-based probability, drops rubble below, and hangs vines on undersides.
inline bool applyRuinFracturePass(MantlePostProcessContext* ctx,
                                  int32_t minX, int32_t minY, int32_t minZ,
                                  int32_t maxX, int32_t maxY, int32_t maxZ,
                                  double erosionStrength, MantleBlockHandle rubbleBlock,
                                  MantleBlockHandle vineBlock, uint64_t seed) {
    if (!detail::ppCanWrite(ctx) || erosionStrength <= 0.0) return false;
    Rng rng(seed);
    const double strength = std::min(1.0, erosionStrength);
    bool ok = true;
    for (int32_t y = minY; y <= maxY; ++y) {
        // Deeper blocks are safer; top layers erode first.
        const double depth = static_cast<double>(maxY - y) /
                             std::max(1, maxY - minY + 1);
        for (int32_t z = minZ; z <= maxZ; ++z) {
            for (int32_t x = minX; x <= maxX; ++x) {
                const MantleBlockHandle h = ctx->getBlockWorld ? ctx->getBlockWorld(ctx, x, y, z) : 0;
                if (h == 0) continue;
                // Only erode blocks with sky-ish exposure above (simple heuristic).
                const MantleBlockHandle above =
                    (y < maxY && ctx->getBlockWorld) ? ctx->getBlockWorld(ctx, x, y + 1, z) : 0;
                if (above != 0) continue;
                const double p = strength * (1.0 - depth * 0.5);
                if (rng.nextDouble() < p) {
                    ok = detail::ppSetBlock(ctx, x, y, z, rubbleBlock, false) && ok;
                    // Rubble scatter below
                    if (rng.nextDouble() < 0.3) {
                        ok = detail::ppSetBlock(ctx, x, y - 1, z, rubbleBlock, false) && ok;
                    }
                    // Hanging vines under overhangs
                    if (vineBlock != 0 && rng.nextDouble() < 0.15) {
                        ok = detail::ppSetBlock(ctx, x, y - 1, z, vineBlock, true) && ok;
                    }
                }
            }
        }
    }
    return ok;
}

// ============================================================================
// WG-68: Deterministic cross-region graph network (Voronoi-edge / MST)
// ============================================================================

struct GraphNode2D {
    int32_t x = 0;
    int32_t z = 0;
    uint32_t regionId = 0;
};

struct GraphEdge2D {
    GraphNode2D a;
    GraphNode2D b;
};

// Generates a deterministic graph of region centers connected by MST edges
// (Voronoi-like adjacency) around (regionX, regionZ), covering neighbors in a
// configurable radius. Deterministic per (worldSeed, region, salt).
inline size_t generateGraphNetwork2D(int64_t worldSeed, int32_t regionX, int32_t regionZ,
                                     uint64_t salt, int32_t neighborRadius,
                                     GraphEdge2D* outEdges, size_t maxCount) {
    if (!outEdges || maxCount == 0 || neighborRadius < 0) return 0;
    constexpr int32_t kCell = 64;
    std::vector<GraphNode2D> nodes;
    const int32_t r = neighborRadius;
    for (int32_t dz = -r; dz <= r; ++dz) {
        for (int32_t dx = -r; dx <= r; ++dx) {
            Rng cellRng = Rng::fromChunk(worldSeed, regionX + dx, regionZ + dz, salt);
            GraphNode2D n;
            n.x = (regionX + dx) * kCell + cellRng.nextInt(8, kCell - 8);
            n.z = (regionZ + dz) * kCell + cellRng.nextInt(8, kCell - 8);
            n.regionId = static_cast<uint32_t>((dx + r) * (2 * r + 1) + (dz + r));
            nodes.push_back(n);
        }
    }
    // Prim's MST over the jittered lattice centers.
    const size_t n = nodes.size();
    std::vector<bool> inTree(n, false);
    std::vector<GraphEdge2D> edges;
    inTree[0] = true;
    while (edges.size() + 1 < n && edges.size() < maxCount) {
        long bestA = -1, bestB = -1;
        double bestD = std::numeric_limits<double>::max();
        for (size_t i = 0; i < n; ++i) {
            if (!inTree[i]) continue;
            for (size_t j = 0; j < n; ++j) {
                if (inTree[j]) continue;
                const double ddx = static_cast<double>(nodes[i].x - nodes[j].x);
                const double ddz = static_cast<double>(nodes[i].z - nodes[j].z);
                const double d = ddx * ddx + ddz * ddz;
                if (d < bestD) { bestD = d; bestA = static_cast<long>(i); bestB = static_cast<long>(j); }
            }
        }
        if (bestB < 0) break;
        inTree[static_cast<size_t>(bestB)] = true;
        edges.push_back(GraphEdge2D{nodes[static_cast<size_t>(bestA)], nodes[static_cast<size_t>(bestB)]});
    }
    const size_t count = std::min(edges.size(), maxCount);
    std::copy(edges.begin(), edges.begin() + static_cast<long>(count), outEdges);
    return count;
}

// ============================================================================
// WG-72: Deterministic BSP dungeon layout solver
// ============================================================================

struct DungeonRoom {
    int32_t minX = 0, minY = 0, minZ = 0;
    int32_t maxX = 0, maxY = 0, maxZ = 0;
    uint32_t roomId = 0;
    bool isBossRoom = false;
};

struct DungeonCorridor {
    int32_t x1 = 0, y1 = 0, z1 = 0;
    int32_t x2 = 0, y2 = 0, z2 = 0;
};

// BSP partition of `bounds` into leaf rooms (>= minRoomSize), connected with
// L-shaped corridors between sibling leaves. Deterministic per seed.
inline bool solveDungeonLayout(uint64_t seed, int32_t minX, int32_t minY, int32_t minZ,
                               int32_t maxX, int32_t maxY, int32_t maxZ,
                               int32_t minRoomSize, int32_t maxDepth,
                               std::vector<DungeonRoom>& outRooms,
                               std::vector<DungeonCorridor>& outCorridors) {
    outRooms.clear();
    outCorridors.clear();
    if (maxX - minX < minRoomSize * 2 || maxZ - minZ < minRoomSize * 2 || maxDepth < 1) return false;
    Rng rng(seed);
    uint32_t nextId = 0;

    struct Leaf {
        int32_t minX, minZ, maxX, maxZ;
        DungeonRoom room; // valid when hasRoom
        bool hasRoom = false;
        bool isBoss = false;
    };
    std::vector<Leaf> leaves;
    std::vector<std::pair<int32_t, int32_t>> siblings; // leaf index pairs to connect

    // Recursive BSP via explicit stack: (x0, z0, x1, z1, depth, siblingHint)
    struct Node {
        int32_t x0, z0, x1, z1, depth;
        int32_t left = -1, right = -1;
    };
    std::vector<Node> nodes;
    nodes.push_back(Node{minX, minZ, maxX, maxZ, 0});
    for (size_t ni = 0; ni < nodes.size(); ++ni) {
        Node& cur = nodes[ni];
        const int32_t w = cur.x1 - cur.x0, h = cur.z1 - cur.z0;
        if (cur.depth >= maxDepth ||
            (w < minRoomSize * 2 && h < minRoomSize * 2)) {
            Leaf leaf;
            leaf.minX = cur.x0; leaf.minZ = cur.z0; leaf.maxX = cur.x1; leaf.maxZ = cur.z1;
            leaf.isBoss = (cur.depth == maxDepth);
            leaves.push_back(leaf);
            continue;
        }
        const bool splitX = (w > h) || (w == h && rng.nextU32() % 2 == 0);
        if (splitX && w >= minRoomSize * 2) {
            const int32_t cut = cur.x0 + minRoomSize +
                                rng.nextInt(0, w - minRoomSize * 2);
            Node left{cur.x0, cur.z0, cut, cur.z1, cur.depth + 1};
            Node right{cut, cur.z0, cur.x1, cur.z1, cur.depth + 1};
            cur.left = static_cast<int32_t>(nodes.size());
            nodes.push_back(left);
            nodes.push_back(right);
        } else if (h >= minRoomSize * 2) {
            const int32_t cut = cur.z0 + minRoomSize +
                                rng.nextInt(0, h - minRoomSize * 2);
            Node left{cur.x0, cur.z0, cur.x1, cut, cur.depth + 1};
            Node right{cur.x0, cut, cur.x1, cur.z1, cur.depth + 1};
            cur.left = static_cast<int32_t>(nodes.size());
            nodes.push_back(left);
            nodes.push_back(right);
        } else {
            Leaf leaf;
            leaf.minX = cur.x0; leaf.minZ = cur.z0; leaf.maxX = cur.x1; leaf.maxZ = cur.z1;
            leaves.push_back(leaf);
        }
    }
    // Note: sibling pairing for corridors uses consecutive leaf ordering
    // (BSP in-order leaves are adjacent partitions, so chaining them yields a
    // connected corridor graph).
    for (size_t i = 0; i + 1 < leaves.size(); ++i) {
        siblings.emplace_back(static_cast<int32_t>(i), static_cast<int32_t>(i + 1));
    }

    // Carve rooms inside leaves with 1-block padding, random inset.
    const int32_t y0 = minY, y1 = maxY;
    for (auto& leaf : leaves) {
        const int32_t insetX = rng.nextInt(0, std::max(0, (leaf.maxX - leaf.minX) / 4));
        const int32_t insetZ = rng.nextInt(0, std::max(0, (leaf.maxZ - leaf.minZ) / 4));
        DungeonRoom room;
        room.minX = leaf.minX + insetX;
        room.minZ = leaf.minZ + insetZ;
        room.maxX = leaf.maxX - rng.nextInt(0, std::max(0, (leaf.maxX - leaf.minX) / 4));
        room.maxZ = leaf.maxZ - rng.nextInt(0, std::max(0, (leaf.maxZ - leaf.minZ) / 4));
        room.minY = y0;
        room.maxY = y1;
        room.roomId = nextId++;
        room.isBossRoom = leaf.isBoss;
        leaf.room = room;
        leaf.hasRoom = true;
        outRooms.push_back(room);
    }
    // L-shaped corridors between consecutive leaf rooms (room centers).
    for (const auto& [ia, ib] : siblings) {
        const DungeonRoom& a = leaves[static_cast<size_t>(ia)].room;
        const DungeonRoom& b = leaves[static_cast<size_t>(ib)].room;
        const int32_t ax = (a.minX + a.maxX) / 2, az = (a.minZ + a.maxZ) / 2, ay = (a.minY + a.maxY) / 2;
        const int32_t bx = (b.minX + b.maxX) / 2, bz = (b.minZ + b.maxZ) / 2, by = (b.minY + b.maxY) / 2;
        outCorridors.push_back(DungeonCorridor{ax, ay, az, bx, ay, az}); // horizontal run
        outCorridors.push_back(DungeonCorridor{bx, ay, az, bx, by, bz}); // vertical/depth link
    }
    return !outRooms.empty();
}

} // namespace mantle::procedural


