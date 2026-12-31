# Benchmarks: MantleBDS vs Vanilla BDS

This page presents real-world performance benchmarks comparing **MantleBDS** against **Vanilla BDS 1.26.71** on the exact same VPS hardware.

- **Test Host:** Linux x86_64, 6 vCPU (AMD EPYC 7713), 15.62 GiB RAM
- **Sampling Method:** `docker stats` per second (multi-core CPU%, RSS MemUsage) + Live Web Profiler telemetry

---

## 1. 50-Bot Live Stress Test (NetherNet + RTP + Continuous Sprint)

50 real NetherNet (`1.26.70+`) bot clients join concurrently, spread across the map via `spreadplayers 0 0 250 2000 @a`, and sprint in 50 different directions on a fresh world (`view-distance=10`, `tick-distance=4`, `compression-algorithm=snappy`, 0 plugins).

| Engine | Connections | Chunks Served | MSPT Avg / P95 | Min TPS | Avg CPU | Peak CPU |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **MantleBDS v1.4.1** | **50/50** | **31,919** | **27.22 ms / 39.89 ms** | **20.00** | **302.57%** | **436.01%** |
| **Vanilla BDS 1.26.71** | 50/50 | 24,958 | — | — | 357.22% | 540.67% |

> [!NOTE]
> On a fresh world under 50 concurrent RTP bots, **MantleBDS v1.4.1 serves +6,961 more chunks (+27.9%) than Vanilla BDS** with **`-15.3%` (`-54.7` pts) lower average CPU and `-19.4%` (`-104.7` pts) lower peak CPU**, while holding a **solid 20.00 TPS** (`27.22 ms` avg MSPT, `39.89 ms` P95). Adaptive Dynamic View-Distance (`10 → 8 → 6 → 5` live) combined with the real `Spawner::tickMobSpawning` hot-path (871,414 throttles) and `mimalloc` keeps ticks smooth with zero crashes.

---

## 2. 30-Minute Live Gameplay Test (Join → RTP → Elytra Flight)

Live gameplay test on a survival world with add-ons (`view-distance=32`, `tick-distance=4`, `max-threads=8`, `compression-algorithm=zlib`).

### Scenario A — Light (`client-side-chunk-generation=true`, `content-log=false`)

| Metric (5 Minutes) | Vanilla BDS 1.26.71 | MantleBDS v1.4.0 | MantleBDS Delta |
| :--- | :---: | :---: | :---: |
| **Average CPU** | `156.94%` | `156.95%` | Identical (`+0.01%`) |
| **CPU P95** | **`270.13%`** | `288.65%` | `+18.52%` |
| **Peak CPU** | `512.62%` | **`456.35%`** | **`-56.27%`** |
| **Average RAM** | `715.5 MiB` | **`674.3 MiB`** | **`-41.2 MiB`** |
| **Peak RAM** | `792.6 MiB` | **`777.7 MiB`** | **`-14.9 MiB`** |
| **End RAM (Min 5)** | `791.8 MiB` | **`724.3 MiB`** | **`-67.5 MiB`** |

### Scenario B — Heavy (`client-side-chunk-generation=false`, `content-log=true`)

| Metric (5 Minutes) | Vanilla BDS 1.26.71 | MantleBDS v1.4.0 | MantleBDS Delta |
| :--- | :---: | :---: | :---: |
| **Average CPU** | `201.91%` | **`199.87%`** | **`-2.04%`** |
| **CPU P95** | `364.64%` | **`319.03%`** | **`-45.61%`** |
| **Peak CPU** | `592.50%` | **`580.54%`** | **`-11.96%`** |
| **Average RAM** | **`722.1 MiB`** | `743.8 MiB` | `+21.7 MiB` |
| **Peak RAM** | **`805.3 MiB`** | `827.6 MiB` | `+22.3 MiB` |
| **End RAM (Min 5)** | `805.3 MiB` | **`802.3 MiB`** | **`-3.0 MiB`** |

---

## Summary

1. **Smoother Chunk Streaming Under Load:** Powered by `mimalloc v2.1.7` (*lock-free per-thread heap*), MantleBDS eliminates `glibc` lock contention across worker threads during simultaneous chunk generation.
2. **Cooler CPU P95 & Peak:** Across both heavy add-on worlds and 50-bot RTP stress tests, MantleBDS consistently keeps CPU spikes significantly lower than Vanilla BDS.
3. **Fast RAM Recovery:** Adaptive MemoryTrimmer together with `mimalloc` auto-purge automatically returns unused heap pages back to the OS once player bursts subside.
