# Benchmarks: MantleBDS vs Vanilla BDS

Halaman ini menyajikan hasil pengujian performa nyata **MantleBDS** dibandingkan **Vanilla BDS 1.26.71** pada mesin VPS yang sama.

- **Host Pengujian:** Linux x86_64, 6 vCPU (AMD EPYC 7713), 15.62 GiB RAM
- **Metode Sampling:** `docker stats` per detik (CPU% multi-core, RSS MemUsage)

---

## 1. Uji Stres 50 Bot Live (NetherNet + RTP + Sprint Terus-Menerus)

50 klien bot real berbasis protokol NetherNet (`1.26.70+`) masuk bersamaan, disebar ke seluruh map dengan `spreadplayers 0 0 250 2000 @a`, lalu berlari ke 50 arah berbeda pada world fresh (`view-distance=10`, `tick-distance=4`, `compression-algorithm=snappy`, 0 plugin).

| Engine | Koneksi | Chunks Served | MSPT Rata-rata / P95 | TPS Min | CPU Rata-rata | CPU Puncak |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **MantleBDS v1.4.1** | **50/50** | **31,919** | **27.22 ms / 39.89 ms** | **20.00** | **302.57%** | **436.01%** |
| **Vanilla BDS 1.26.71** | 50/50 | 24,958 | — | — | 357.22% | 540.67% |

> [!NOTE]
> Pada world fresh dengan 50 bot RTP bersamaan, **MantleBDS v1.4.1 menyajikan +6,961 chunk (+27.9%) lebih banyak dari Vanilla BDS** dengan **CPU rata-rata `-15.3%` (`-54.7` poin) dan CPU Puncak `-19.4%` (`-104.7` poin) lebih rendah**, sambil mempertahankan **20.00 TPS solid** (MSPT rata-rata `27.22 ms`, P95 `39.89 ms`). Adaptive Dynamic View-Distance (`10 → 8 → 6 → 5` live) bersama jalur asli `Spawner::tickMobSpawning` (871.414 throttle) dan `mimalloc` menjaga tick tetap stabil tanpa crash.

---

## 2. Uji Gameplay Live 30 Menit (Join → RTP → Terbang Elytra)

Pengujian live pada world survival ber-add-on (`view-distance=32`, `tick-distance=4`, `max-threads=8`, `compression-algorithm=zlib`).

### Skenario A — Ringan (`client-side-chunk-generation=true`, `content-log=false`)

| Metrik (5 Menit) | Vanilla BDS 1.26.71 | MantleBDS v1.4.0 | Selisih MantleBDS |
| :--- | :---: | :---: | :---: |
| **CPU Rata-rata** | `156.94%` | `156.95%` | Identik (`+0.01%`) |
| **CPU P95** | **`270.13%`** | `288.65%` | `+18.52%` |
| **CPU Puncak** | `512.62%` | **`456.35%`** | **`-56.27%`** |
| **RAM Rata-rata** | `715.5 MiB` | **`674.3 MiB`** | **`-41.2 MiB`** |
| **RAM Puncak** | `792.6 MiB` | **`777.7 MiB`** | **`-14.9 MiB`** |
| **RAM Akhir (Menit 5)** | `791.8 MiB` | **`724.3 MiB`** | **`-67.5 MiB`** |

### Skenario B — Berat (`client-side-chunk-generation=false`, `content-log=true`)

| Metrik (5 Menit) | Vanilla BDS 1.26.71 | MantleBDS v1.4.0 | Selisih MantleBDS |
| :--- | :---: | :---: | :---: |
| **CPU Rata-rata** | `201.91%` | **`199.87%`** | **`-2.04%`** |
| **CPU P95** | `364.64%` | **`319.03%`** | **`-45.61%`** |
| **CPU Puncak** | `592.50%` | **`580.54%`** | **`-11.96%`** |
| **RAM Rata-rata** | **`722.1 MiB`** | `743.8 MiB` | `+21.7 MiB` |
| **RAM Puncak** | **`805.3 MiB`** | `827.6 MiB` | `+22.3 MiB` |
| **RAM Akhir (Menit 5)** | `805.3 MiB` | **`802.3 MiB`** | **`-3.0 MiB`** |

---

## Ringkasan Hasil

1. **Aliran Chunk Lebih Halus di Beban Berat:** Berkat `mimalloc v2.1.7` (*lock-free per-thread heap*), MantleBDS menghindari *lock contention* `glibc` antar worker thread saat banyak chunk di-generate bersamaan.
2. **CPU P95 & Puncak Lebih Adem:** Pada skenario berat maupun 50-bot RTP, lonjakan CPU MantleBDS konsisten lebih rendah dibanding Vanilla BDS.
3. **Pemulihan RAM Cepat:** Adaptive MemoryTrimmer bersama auto-purge `mimalloc` secara otomatis mengembalikan RAM heap ke OS setelah lonjakan pemain berakhir.
