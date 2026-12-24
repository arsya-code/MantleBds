#pragma once

// ============================================================================
// MantleBDS Header-Only Deterministic Noise & Spline Library (C++17)
// Zero external dependencies, thread-safe, cross-platform deterministic.
// Ideal for WWOO/Terralith/Incendium/Nullscape-grade WorldGen plugins.
// ============================================================================

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>

namespace mantle::noise {

// Deterministic SplitMix64 PRNG (lock-free, per-chunk reproducible)
class Rng {
public:
    explicit Rng(uint64_t seed = 0x9E3779B97F4A7C15ULL) noexcept : state_(seed) {}

    static Rng fromChunk(int64_t worldSeed, int32_t cx, int32_t cz, uint64_t salt = 0) noexcept {
        uint64_t h = static_cast<uint64_t>(worldSeed) ^ (salt * 0xBF58476D1CE4E5B9ULL);
        h ^= static_cast<uint64_t>(static_cast<uint32_t>(cx)) * 0x9E3779B97F4A7C15ULL;
        h = (h ^ (h >> 30)) * 0xBF58476D1CE4E5B9ULL;
        h ^= static_cast<uint64_t>(static_cast<uint32_t>(cz)) * 0x94D049BB133111EBULL;
        h = (h ^ (h >> 27)) * 0x94D049BB133111EBULL;
        return Rng(h ^ (h >> 31));
    }

    uint64_t nextU64() noexcept {
        uint64_t z = (state_ += 0x9E3779B97F4A7C15ULL);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        return z ^ (z >> 31);
    }

    uint32_t nextU32() noexcept { return static_cast<uint32_t>(nextU64() >> 32); }

    // Uniform double in [0.0, 1.0)
    double nextDouble() noexcept {
        return static_cast<double>(nextU64() >> 11) * (1.0 / 9007199254740992.0);
    }

    float nextFloat() noexcept {
        return static_cast<float>(nextU32() >> 8) * (1.0f / 16777216.0f);
    }

    int32_t nextInt(int32_t minInclusive, int32_t maxInclusive) noexcept {
        if (maxInclusive <= minInclusive) return minInclusive;
        const uint64_t span = static_cast<uint64_t>(static_cast<int64_t>(maxInclusive) -
                                                    static_cast<int64_t>(minInclusive) + 1);
        return static_cast<int32_t>(static_cast<int64_t>(minInclusive) +
                                    static_cast<int64_t>(nextU64() % span));
    }

private:
    uint64_t state_;
};

namespace detail {

inline int32_t fastFloor(double x) noexcept {
    int32_t xi = static_cast<int32_t>(x);
    return x < static_cast<double>(xi) ? xi - 1 : xi;
}

inline double fade(double t) noexcept {
    return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
}

inline double lerp(double a, double b, double t) noexcept {
    return a + t * (b - a);
}

inline uint32_t hash2(int64_t seed, int32_t x, int32_t z) noexcept {
    uint64_t h = static_cast<uint64_t>(seed);
    h ^= static_cast<uint64_t>(static_cast<uint32_t>(x)) * 0x9E3779B97F4A7C15ULL;
    h ^= static_cast<uint64_t>(static_cast<uint32_t>(z)) * 0xBF58476D1CE4E5B9ULL;
    h = (h ^ (h >> 30)) * 0xBF58476D1CE4E5B9ULL;
    h = (h ^ (h >> 27)) * 0x94D049BB133111EBULL;
    return static_cast<uint32_t>(h ^ (h >> 31));
}

inline uint32_t hash3(int64_t seed, int32_t x, int32_t y, int32_t z) noexcept {
    uint64_t h = static_cast<uint64_t>(seed);
    h ^= static_cast<uint64_t>(static_cast<uint32_t>(x)) * 0x9E3779B97F4A7C15ULL;
    h ^= static_cast<uint64_t>(static_cast<uint32_t>(y)) * 0xBF58476D1CE4E5B9ULL;
    h ^= static_cast<uint64_t>(static_cast<uint32_t>(z)) * 0x94D049BB133111EBULL;
    h = (h ^ (h >> 30)) * 0xBF58476D1CE4E5B9ULL;
    h = (h ^ (h >> 27)) * 0x94D049BB133111EBULL;
    return static_cast<uint32_t>(h ^ (h >> 31));
}

inline double grad2(uint32_t h, double x, double z) noexcept {
    switch (h & 7u) {
        case 0: return  x + z;
        case 1: return -x + z;
        case 2: return  x - z;
        case 3: return -x - z;
        case 4: return  x;
        case 5: return -x;
        case 6: return  z;
        default: return -z;
    }
}

inline double grad3(uint32_t h, double x, double y, double z) noexcept {
    switch (h & 15u) {
        case 0:  return  x + y;
        case 1:  return -x + y;
        case 2:  return  x - y;
        case 3:  return -x - y;
        case 4:  return  x + z;
        case 5:  return -x + z;
        case 6:  return  x - z;
        case 7:  return -x - z;
        case 8:  return  y + z;
        case 9:  return -y + z;
        case 10: return  y - z;
        case 11: return -y - z;
        case 12: return  x + y;
        case 13: return -y + z;
        case 14: return -x + y;
        default: return -y - z;
    }
}

} // namespace detail

// Improved Perlin Noise 2D/3D + FBM + Ridged Multifractal + Domain Warp
class PerlinNoise {
public:
    explicit PerlinNoise(int64_t seed = 0) noexcept : seed_(seed) {}

    double sample2D(double x, double z) const noexcept {
        const int32_t xi = detail::fastFloor(x);
        const int32_t zi = detail::fastFloor(z);
        const double xf = x - static_cast<double>(xi);
        const double zf = z - static_cast<double>(zi);
        const double u = detail::fade(xf);
        const double v = detail::fade(zf);

        const double n00 = detail::grad2(detail::hash2(seed_, xi,     zi),     xf,       zf);
        const double n10 = detail::grad2(detail::hash2(seed_, xi + 1, zi),     xf - 1.0, zf);
        const double n01 = detail::grad2(detail::hash2(seed_, xi,     zi + 1), xf,       zf - 1.0);
        const double n11 = detail::grad2(detail::hash2(seed_, xi + 1, zi + 1), xf - 1.0, zf - 1.0);

        return detail::lerp(detail::lerp(n00, n10, u), detail::lerp(n01, n11, u), v);
    }

    double sample3D(double x, double y, double z) const noexcept {
        const int32_t xi = detail::fastFloor(x);
        const int32_t yi = detail::fastFloor(y);
        const int32_t zi = detail::fastFloor(z);
        const double xf = x - static_cast<double>(xi);
        const double yf = y - static_cast<double>(yi);
        const double zf = z - static_cast<double>(zi);
        const double u = detail::fade(xf);
        const double v = detail::fade(yf);
        const double w = detail::fade(zf);

        const double n000 = detail::grad3(detail::hash3(seed_, xi,     yi,     zi),     xf,       yf,       zf);
        const double n100 = detail::grad3(detail::hash3(seed_, xi + 1, yi,     zi),     xf - 1.0, yf,       zf);
        const double n010 = detail::grad3(detail::hash3(seed_, xi,     yi + 1, zi),     xf,       yf - 1.0, zf);
        const double n110 = detail::grad3(detail::hash3(seed_, xi + 1, yi + 1, zi),     xf - 1.0, yf - 1.0, zf);
        const double n001 = detail::grad3(detail::hash3(seed_, xi,     yi,     zi + 1), xf,       yf,       zf - 1.0);
        const double n101 = detail::grad3(detail::hash3(seed_, xi + 1, yi,     zi + 1), xf - 1.0, yf,       zf - 1.0);
        const double n011 = detail::grad3(detail::hash3(seed_, xi,     yi + 1, zi + 1), xf,       yf - 1.0, zf - 1.0);
        const double n111 = detail::grad3(detail::hash3(seed_, xi + 1, yi + 1, zi + 1), xf - 1.0, yf - 1.0, zf - 1.0);

        const double nx00 = detail::lerp(n000, n100, u);
        const double nx10 = detail::lerp(n010, n110, u);
        const double nx01 = detail::lerp(n001, n101, u);
        const double nx11 = detail::lerp(n011, n111, u);
        return detail::lerp(detail::lerp(nx00, nx10, v), detail::lerp(nx01, nx11, v), w);
    }

    double fbm2D(double x, double z, int octaves = 4, double lacunarity = 2.0, double gain = 0.5) const noexcept {
        double sum = 0.0;
        double amp = 1.0;
        double freq = 1.0;
        double norm = 0.0;
        for (int i = 0; i < octaves; ++i) {
            sum += amp * sample2D(x * freq, z * freq);
            norm += amp;
            amp *= gain;
            freq *= lacunarity;
        }
        return norm > 0.0 ? (sum / norm) : 0.0;
    }

    double fbm3D(double x, double y, double z, int octaves = 3, double lacunarity = 2.0, double gain = 0.5) const noexcept {
        double sum = 0.0;
        double amp = 1.0;
        double freq = 1.0;
        double norm = 0.0;
        for (int i = 0; i < octaves; ++i) {
            sum += amp * sample3D(x * freq, y * freq, z * freq);
            norm += amp;
            amp *= gain;
            freq *= lacunarity;
        }
        return norm > 0.0 ? (sum / norm) : 0.0;
    }

    // Ridged noise for sharp alpine mountains & river valleys (peaks & valleys)
    double ridged2D(double x, double z, int octaves = 4, double lacunarity = 2.0, double gain = 0.5) const noexcept {
        double sum = 0.0;
        double amp = 1.0;
        double freq = 1.0;
        double norm = 0.0;
        for (int i = 0; i < octaves; ++i) {
            double v = 1.0 - std::abs(sample2D(x * freq, z * freq));
            sum += amp * v * v;
            norm += amp;
            amp *= gain;
            freq *= lacunarity;
        }
        return norm > 0.0 ? (sum / norm) : 0.0;
    }

    void domainWarp2D(double& x, double& z, double strength = 24.0, double freq = 0.005) const noexcept {
        const double wx = sample2D(x * freq + 17.3, z * freq + 31.7);
        const double wz = sample2D(x * freq - 43.1, z * freq + 11.9);
        x += wx * strength;
        z += wz * strength;
    }

private:
    int64_t seed_;
};

// Cellular / Voronoi 2D Noise (great for biome borders, river canyons, basalt columns)
struct CellularSample {
    double f1 = 0.0;       // Distance to nearest cell center
    double f2 = 0.0;       // Distance to second-nearest cell center
    double edgeDist = 0.0; // f2 - f1 (close to 0 along cell borders)
    uint32_t cellHash = 0;
};

class CellularNoise {
public:
    explicit CellularNoise(int64_t seed = 0) noexcept : seed_(seed) {}

    CellularSample sample2D(double x, double z, double jitter = 0.85) const noexcept {
        const int32_t xi = detail::fastFloor(x);
        const int32_t zi = detail::fastFloor(z);
        double f1 = 1e9, f2 = 1e9;
        uint32_t bestHash = 0;

        for (int32_t dz = -1; dz <= 1; ++dz) {
            for (int32_t dx = -1; dx <= 1; ++dx) {
                const int32_t cx = xi + dx;
                const int32_t cz = zi + dz;
                const uint32_t h = detail::hash2(seed_, cx, cz);
                const double ox = (static_cast<double>(h & 0xFFFFu) / 65535.0 - 0.5) * jitter;
                const double oz = (static_cast<double>((h >> 16) & 0xFFFFu) / 65535.0 - 0.5) * jitter;
                const double px = static_cast<double>(cx) + 0.5 + ox;
                const double pz = static_cast<double>(cz) + 0.5 + oz;
                const double d = std::hypot(px - x, pz - z);
                if (d < f1) {
                    f2 = f1;
                    f1 = d;
                    bestHash = h;
                } else if (d < f2) {
                    f2 = d;
                }
            }
        }
        return CellularSample{f1, f2, f2 - f1, bestHash};
    }

private:
    int64_t seed_;
};

// Piecewise Hermite / Smoothstep Spline (for Continentalness, Erosion, Peaks & Valleys curves)
class Spline {
public:
    struct Point {
        double x;
        double y;
    };

    Spline() = default;
    explicit Spline(std::vector<Point> pts) : points_(std::move(pts)) {
        std::sort(points_.begin(), points_.end(),
                  [](const Point& a, const Point& b) { return a.x < b.x; });
    }

    double eval(double x) const noexcept {
        if (points_.empty()) return 0.0;
        if (x <= points_.front().x) return points_.front().y;
        if (x >= points_.back().x) return points_.back().y;
        for (size_t i = 0; i + 1 < points_.size(); ++i) {
            if (x >= points_[i].x && x <= points_[i + 1].x) {
                const double span = points_[i + 1].x - points_[i].x;
                if (span <= 1e-12) return points_[i].y;
                const double t = (x - points_[i].x) / span;
                const double s = t * t * (3.0 - 2.0 * t); // smoothstep
                return detail::lerp(points_[i].y, points_[i + 1].y, s);
            }
        }
        return points_.back().y;
    }

private:
    std::vector<Point> points_;
};

// ============================================================================
// WWOO-Style 6-Parameter Multi-Noise Climate & Terrain Shaper
// (Continentalness, Erosion, Weirdness / Peaks & Valleys, Temperature,
//  Humidity, River Carving, and 3D Cave/Overhang Density)
// ============================================================================

struct WwooClimateSample {
    double continentalness = 0.0; // [-1..1] deep ocean -> coast -> inland -> high plateau
    double erosion         = 0.0; // [-1..1] -1 craggy mountains, +1 flat plains/valleys
    double weirdness       = 0.0; // [-1..1] raw ridge/river phase
    double peaksAndValleys = 0.0; // [-1..1] 1 - |3*|w| - 1|
    double riverFactor     = 0.0; // [0..1]  1.0 at river centerline, 0.0 outside valley
    double temperature     = 0.0; // [-1..1] frozen -> cold -> temperate -> warm -> hot
    double humidity        = 0.0; // [-1..1] arid -> dry -> neutral -> wet -> humid
    double ridgeDetail     = 0.0; // [0..1]  alpine cliff & fjord micro-detail
};

struct WwooNoiseConfig {
    double continentalScale = 0.00085; // Broad continents (~1200 blocks)
    double erosionScale     = 0.0014;  // Wide rolling regions vs alpine ranges
    double weirdnessScale   = 0.0018;  // Sweeping river valleys & mountain ridges
    double temperatureScale = 0.00065; // Realistic climate bands
    double humidityScale    = 0.00080;
    double warpStrength     = 36.0;    // Organic domain-warped river meanders & coastlines
    double warpFreq         = 0.0022;
    double mountainScale    = 1.0;     // Multiplier for mountain height amplitude
    double riverWidth       = 0.065;   // Half-width in weirdness space
    double riverDepth       = 10.0;    // Max carving depth below sea level
};

class WwooClimateNoise {
public:
    explicit WwooClimateNoise(int64_t worldSeed, WwooNoiseConfig cfg = {})
        : cfg_(cfg),
          warpNoise_(worldSeed ^ 0x57574F4F0001ULL),
          contNoise_(worldSeed ^ 0x57574F4F0002ULL),
          erosionNoise_(worldSeed ^ 0x57574F4F0003ULL),
          weirdNoise_(worldSeed ^ 0x57574F4F0004ULL),
          tempNoise_(worldSeed ^ 0x57574F4F0005ULL),
          humidNoise_(worldSeed ^ 0x57574F4F0006ULL),
          detailNoise_(worldSeed ^ 0x57574F4F0007ULL),
          caveCheeseNoise_(worldSeed ^ 0x57574F4F0008ULL),
          caveSpaghettiA_(worldSeed ^ 0x57574F4F0009ULL),
          caveSpaghettiB_(worldSeed ^ 0x57574F4F000AULL),
          contSpline_({
              {-1.00, 28.0},  // Deep ocean floor
              {-0.45, 42.0},  // Ocean
              {-0.18, 56.0},  // Shallow coast
              {-0.06, 64.0},  // Beach / coastal lip
              { 0.08, 70.0},  // Lowlands
              { 0.35, 86.0},  // Inland hills / plateaus
              { 0.65, 112.0}, // Far inland highlands
              { 1.00, 134.0}  // Alpine massif base
          }),
          erosionAmpSpline_({
              {-1.00, 74.0},  // Very low erosion -> dramatic alpine peaks
              {-0.40, 44.0},  // Rugged highlands
              { 0.00, 22.0},  // Rolling hills
              { 0.45, 8.0},   // Broad WWOO meadows & valleys
              { 1.00, 3.5}    // Flat plains / swamps / badlands floor
          }),
          pvSpline_({
              {-1.00, -0.35}, // Deep valley
              {-0.50, -0.10}, // Valley slope
              { 0.00,  0.15}, // Mid-slope
              { 0.55,  0.65}, // Mountain ridge
              { 1.00,  1.05}  // Sharp peak
          }) {}

    WwooClimateSample sampleClimate(double wx, double wz) const noexcept {
        double x = wx;
        double z = wz;
        warpNoise_.domainWarp2D(x, z, cfg_.warpStrength, cfg_.warpFreq);

        WwooClimateSample s{};
        s.continentalness = std::clamp(contNoise_.fbm2D(x * cfg_.continentalScale, z * cfg_.continentalScale, 4) * 1.45, -1.0, 1.0);
        s.erosion         = std::clamp(erosionNoise_.fbm2D(x * cfg_.erosionScale, z * cfg_.erosionScale, 4) * 1.40, -1.0, 1.0);
        s.weirdness       = std::clamp(weirdNoise_.fbm2D(x * cfg_.weirdnessScale, z * cfg_.weirdnessScale, 4) * 1.45, -1.0, 1.0);
        s.peaksAndValleys = std::clamp(1.0 - std::abs(3.0 * std::abs(s.weirdness) - 1.0), -1.0, 1.0);
        s.temperature     = std::clamp(tempNoise_.fbm2D(wx * cfg_.temperatureScale, wz * cfg_.temperatureScale, 3) * 1.45, -1.0, 1.0);
        s.humidity        = std::clamp(humidNoise_.fbm2D(wx * cfg_.humidityScale, wz * cfg_.humidityScale, 3) * 1.45, -1.0, 1.0);
        s.ridgeDetail     = detailNoise_.ridged2D(x * 0.0065, z * 0.0065, 3);

        // Broad smooth WWOO river valley along |weirdness| ~= 0 when inland
        if (s.continentalness > -0.10) {
            const double wAbs = std::abs(s.weirdness);
            if (wAbs < cfg_.riverWidth) {
                const double t = 1.0 - (wAbs / cfg_.riverWidth);
                const double landMask = std::clamp((s.continentalness + 0.10) / 0.18, 0.0, 1.0);
                s.riverFactor = (t * t * (3.0 - 2.0 * t)) * landMask;
            }
        }
        return s;
    }

    int32_t computeTerrainHeight(const WwooClimateSample& c, int32_t minY = -60, int32_t maxY = 285, int32_t seaLevel = 63) const noexcept {
        const double baseH = contSpline_.eval(c.continentalness);
        const double amp   = erosionAmpSpline_.eval(c.erosion) * cfg_.mountainScale;
        const double pv    = pvSpline_.eval(c.peaksAndValleys);

        // Land-weighted ridge detail (keeps ocean floor smooth)
        const double landMask = std::clamp((c.continentalness + 0.12) / 0.25, 0.0, 1.0);
        double h = baseH + (amp * pv * landMask) + (c.ridgeDetail * amp * 0.28 * landMask);

        // Carve smooth WWOO river channel down below sea level
        if (c.riverFactor > 0.001) {
            const double riverBedY = static_cast<double>(seaLevel) - cfg_.riverDepth * c.riverFactor;
            h = detail::lerp(h, riverBedY, c.riverFactor * 0.88);
        }

        return std::clamp(static_cast<int32_t>(std::round(h)), minY, maxY);
    }

    // 3D Cheese + Spaghetti Cave density (returns true if carved to air)
    bool isCaveCarved3D(double wx, double wy, double wz, int32_t surfaceY, int32_t minY = -64) const noexcept {
        if (wy <= static_cast<double>(minY + 4) || wy >= static_cast<double>(surfaceY - 3)) return false;
        // Cheese caverns
        const double cheese = caveCheeseNoise_.fbm3D(wx * 0.018, wy * 0.026, wz * 0.018, 3);
        if (cheese > 0.36) return true;
        // Spaghetti tunnels (intersection of 2 orthogonal 3D noise sheets near 0)
        const double sA = std::abs(caveSpaghettiA_.fbm3D(wx * 0.024, wy * 0.032, wz * 0.024, 2));
        const double sB = std::abs(caveSpaghettiB_.fbm3D(wx * 0.024 + 91.3, wy * 0.032, wz * 0.024 - 47.1, 2));
        return (sA < 0.065 && sB < 0.065);
    }

    // WWOO-inspired biome selection from 6-parameter climate + elevation + slope
    static const char* selectOverworldBiome(const WwooClimateSample& c, int32_t surfaceY, int32_t slope, int32_t seaLevel = 63) noexcept {
        if (c.riverFactor > 0.42 && surfaceY <= seaLevel + 3) {
            return (c.temperature < -0.45) ? "minecraft:frozen_river" : "minecraft:river";
        }
        if (c.continentalness < -0.42) {
            if (c.temperature < -0.45) return "minecraft:deep_frozen_ocean";
            if (c.temperature > 0.40)  return "minecraft:deep_lukewarm_ocean";
            return "minecraft:deep_ocean";
        }
        if (c.continentalness < -0.14) {
            if (c.temperature < -0.45) return "minecraft:frozen_ocean";
            if (c.temperature > 0.45)  return "minecraft:warm_ocean";
            return "minecraft:ocean";
        }
        if (surfaceY <= seaLevel + 2 && c.continentalness < 0.02) {
            if (slope >= 3) return "minecraft:stony_shore";
            if (c.temperature < -0.40) return "minecraft:snowy_beach";
            return "minecraft:beach";
        }
        // Alpine & Peaks
        if (surfaceY >= 140) {
            if (c.temperature < 0.05) return "minecraft:jagged_peaks";
            return "minecraft:stony_peaks";
        }
        if (surfaceY >= 112) {
            if (c.temperature < -0.25) return "minecraft:grove";
            if (slope >= 3) return "minecraft:stony_peaks";
            return "minecraft:meadow";
        }
        // Inland climate matrix (Temperature x Humidity)
        if (c.temperature < -0.42) {
            return (c.humidity > 0.15) ? "minecraft:snowy_taiga" : "minecraft:snowy_plains";
        }
        if (c.temperature < -0.05) {
            return (c.humidity > 0.25) ? "minecraft:old_growth_pine_taiga" : "minecraft:taiga";
        }
        if (c.temperature < 0.35) {
            if (c.humidity > 0.45 && c.erosion > 0.35 && surfaceY <= seaLevel + 6) return "minecraft:swamp";
            if (c.humidity > 0.35) return "minecraft:dark_forest";
            if (c.humidity > 0.08) return "minecraft:forest";
            if (c.humidity > -0.18) return "minecraft:birch_forest";
            return "minecraft:plains";
        }
        // Warm / Hot
        if (c.humidity > 0.40) {
            return (surfaceY <= seaLevel + 5 && c.erosion > 0.30) ? "minecraft:mangrove_swamp" : "minecraft:jungle";
        }
        if (c.humidity > 0.05) {
            return (surfaceY >= 92) ? "minecraft:savanna_plateau" : "minecraft:savanna";
        }
        if (c.erosion < -0.10 || surfaceY >= 88) {
            return "minecraft:badlands";
        }
        return "minecraft:desert";
    }

private:
    WwooNoiseConfig cfg_;
    PerlinNoise warpNoise_;
    PerlinNoise contNoise_;
    PerlinNoise erosionNoise_;
    PerlinNoise weirdNoise_;
    PerlinNoise tempNoise_;
    PerlinNoise humidNoise_;
    PerlinNoise detailNoise_;
    PerlinNoise caveCheeseNoise_;
    PerlinNoise caveSpaghettiA_;
    PerlinNoise caveSpaghettiB_;
    Spline contSpline_;
    Spline erosionAmpSpline_;
    Spline pvSpline_;
};

// ============================================================================
// WG-33: Batch grid samplers (cross-language noise ABI friendly)
// ============================================================================
//
// Grid sampler untuk ABI lintas bahasa (Rust/Zig/Go): output buffer float
// kontinu, row-major, sehingga bisa diisi langsung dari core C++ via pointer.

// Batch-sample Perlin 2D ke out[sizeX*sizeZ], row-major (z outer, x inner).
// `scale` mengalikan koordinat dunia sebelum sampling.
inline void sampleNoise2DGrid(const PerlinNoise& noise, double startX, double startZ,
                              int32_t sizeX, int32_t sizeZ, double scale,
                              float* out) noexcept {
    if (!out || sizeX <= 0 || sizeZ <= 0) return;
    for (int32_t z = 0; z < sizeZ; ++z) {
        for (int32_t x = 0; x < sizeX; ++x) {
            out[static_cast<size_t>(z) * sizeX + x] =
                static_cast<float>(noise.sample2D((startX + x) * scale, (startZ + z) * scale));
        }
    }
}

// Batch-sample Perlin 3D ke out[sizeX*sizeY*sizeZ], row-major
// (y outer, z mid, x inner) — urutan konsisten dengan density grid.
inline void sampleNoise3DGrid(const PerlinNoise& noise, double startX, double startY, double startZ,
                              int32_t sizeX, int32_t sizeY, int32_t sizeZ, double scale,
                              float* out) noexcept {
    if (!out || sizeX <= 0 || sizeY <= 0 || sizeZ <= 0) return;
    for (int32_t y = 0; y < sizeY; ++y) {
        for (int32_t z = 0; z < sizeZ; ++z) {
            for (int32_t x = 0; x < sizeX; ++x) {
                const size_t idx = (static_cast<size_t>(y) * sizeZ + z) * sizeX + x;
                out[idx] = static_cast<float>(
                    noise.sample3D((startX + x) * scale, (startY + y) * scale, (startZ + z) * scale));
            }
        }
    }
}

// Batch FBM 3D (untuk lengkungan gua/tebing di plugin non-C++).
inline void sampleFbm3DGrid(const PerlinNoise& noise, double startX, double startY, double startZ,
                            int32_t sizeX, int32_t sizeY, int32_t sizeZ, double scale,
                            int octaves, float* out) noexcept {
    if (!out || sizeX <= 0 || sizeY <= 0 || sizeZ <= 0) return;
    for (int32_t y = 0; y < sizeY; ++y) {
        for (int32_t z = 0; z < sizeZ; ++z) {
            for (int32_t x = 0; x < sizeX; ++x) {
                const size_t idx = (static_cast<size_t>(y) * sizeZ + z) * sizeX + x;
                out[idx] = static_cast<float>(
                    noise.fbm3D((startX + x) * scale, (startY + y) * scale, (startZ + z) * scale, octaves));
            }
        }
    }
}

// ============================================================================
// WG-62: Domain warp 3D + trilinear grid resample
// ============================================================================

// Domain warp 3D: menggeser (x,y,z) dengan gradien noise agar gua/pulau
// melayang tampak melilit & tak beraturan. Tulis balik ke x,y,z.
inline void evalDomainWarp3D(const PerlinNoise& warpNoise, double& x, double& y, double& z,
                             double strength = 16.0, double freq = 0.01) noexcept {
    const double wx = warpNoise.sample3D(x * freq, (y + 31.7) * freq, z * freq);
    const double wy = warpNoise.sample3D((x + 17.3) * freq, y * freq, (z - 53.1) * freq);
    const double wz = warpNoise.sample3D((x - 71.9) * freq, (y + 5.2) * freq, z * freq);
    x += wx * strength;
    y += wy * strength;
    z += wz * strength;
}

// Trilinear resample grid coarse (sx*sy*sz float, row-major sama dengan
// sampleNoise3DGrid) ke posisi kontinu — dipakai plugin untuk interpolasi
// grid SIMD hasil core sebelum dikonsumsi per-blok.
inline float trilinearSampleGrid(const float* grid, int32_t sx, int32_t sy, int32_t sz,
                                 double fx, double fy, double fz) noexcept {
    if (!grid || sx <= 0 || sy <= 0 || sz <= 0) return 0.0f;
    fx = std::max(0.0, std::min(static_cast<double>(sx - 1) - 1e-6, fx));
    fy = std::max(0.0, std::min(static_cast<double>(sy - 1) - 1e-6, fy));
    fz = std::max(0.0, std::min(static_cast<double>(sz - 1) - 1e-6, fz));
    const int32_t x0 = static_cast<int32_t>(fx), y0 = static_cast<int32_t>(fy), z0 = static_cast<int32_t>(fz);
    const int32_t x1 = std::min(x0 + 1, sx - 1), y1 = std::min(y0 + 1, sy - 1), z1 = std::min(z0 + 1, sz - 1);
    const double tx = fx - x0, ty = fy - y0, tz = fz - z0;
    auto at = [&](int32_t X, int32_t Y, int32_t Z) -> float {
        return grid[(static_cast<size_t>(Y) * sz + Z) * sx + X];
    };
    const double c00 = at(x0, y0, z0) + (at(x1, y0, z0) - at(x0, y0, z0)) * tx;
    const double c10 = at(x0, y1, z0) + (at(x1, y1, z0) - at(x0, y1, z0)) * tx;
    const double c01 = at(x0, y0, z1) + (at(x1, y0, z1) - at(x0, y0, z1)) * tx;
    const double c11 = at(x0, y1, z1) + (at(x1, y1, z1) - at(x0, y1, z1)) * tx;
    const double c0 = c00 + (c10 - c00) * ty;
    const double c1 = c01 + (c11 - c01) * ty;
    return static_cast<float>(c0 + (c1 - c0) * tz);
}

} // namespace mantle::noise
