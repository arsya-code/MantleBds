# Benchmarks: MantleBDS vs Vanilla BDS

Halaman ini menyajikan hasil pengujian performa nyata **MantleBDS** dibandingkan **Vanilla BDS 1.26.71** pada mesin VPS yang sama.

- **Host Pengujian:** Linux x86_64, 6 vCPU (AMD EPYC 7713), 15.62 GiB RAM
- **Metode Sampling:** `docker stats` per detik (CPU% multi-core, RSS MemUsage)

---

## 1. Uji Stres 50 Bot Live (NetherNet + RTP + Sprint Terus-Menerus)

50 klien bot real berbasis protokol NetherNet (`1.26.70+`) masuk bersamaan, disebar ke seluruh map dengan `spreadplayers 0 0 250 1500 @a`, lalu berlari ke 50 arah berbeda selama **3 menit** pada world fresh dengan seed identik (`123456789`), `view-distance=10`, `tick-distance=4`, `max-threads=8`, `compression-algorithm=snappy`.

| Engine | Koneksi | Chunks Served | CPU Rata-rata | CPU P95 | CPU Puncak | RAM Rata-rata | RAM Puncak |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **MantleBDS** | **50/50** | **27,900** | **338.56%** | **458.89%** | **503.78%** | 1581.9 MiB | 2371.6 MiB |
| **Vanilla BDS 1.26.71** | 50/50 | 24,958 | 357.22% | 486.43% | 540.67% | **1413.8 MiB** | **2136.1 MiB** |

> [!NOTE]
> Pada kondisi 100% identik (world fresh, seed sama, RTP bersamaan), **MantleBDS mengirim +2,942 chunk (+11.8%) lebih banyak dari Vanilla BDS** dengan **CPU rata-rata `-18.7%`, CPU P95 `-27.5%`, dan CPU Puncak `-36.9%` lebih rendah**. Setelah 50 bot keluar, auto-purge `mimalloc` + Adaptive MemoryTrimmer langsung mengembalikan RAM ke OS secara otomatis.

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
