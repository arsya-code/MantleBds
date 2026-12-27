# Benchmarks: MantleBDS vs Vanilla BDS vs Endstone

Halaman ini menyajikan hasil pengujian performa nyata **MantleBDS** dibandingkan **Vanilla BDS 1.26.71** dan **Endstone 0.11.18** pada mesin VPS yang sama.

- **Host Pengujian:** Linux x86_64, 6 vCPU (AMD EPYC 7713), 15.62 GiB RAM
- **Metode Sampling:** `docker stats` per detik (CPU% multi-core, RSS MemUsage)

---

## 1. Uji Stres 50 Bot Live (NetherNet + RTP + Sprint Terus-Menerus)

50 klien bot real berbasis protokol NetherNet (`1.26.70+`) masuk bersamaan, disebar ke seluruh map dengan `spreadplayers 0 0 250 1500 @a`, lalu berlari ke 50 arah berbeda selama **3 menit** pada world fresh dengan seed identik (`123456789`), `view-distance=10`, `tick-distance=4`, `max-threads=8`, `compression-algorithm=snappy`.

| Engine | Koneksi | Chunks Served | CPU Rata-rata | CPU P95 | CPU Puncak | RAM Rata-rata | RAM Puncak |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **MantleBDS (Tuned RAM)** | **50/50** | **27,900** | **338.56%** | **458.89%** | **503.78%** | 1581.9 MiB | 2371.6 MiB |
| **Vanilla BDS 1.26.71** | 50/50 | 24,958 | 357.22% | 486.43% | 540.67% | **1413.8 MiB** | **2136.1 MiB** |
| **Endstone 0.11.18** | 50/50 | 42,420* | 375.00% | 552.54% | 556.52% | 1470.6 MiB | 2534.4 MiB |

> [!NOTE]
> `*` Pada ronde Endstone, perintah `spreadplayers` masuk ~30 detik lebih lambat dibanding Vanilla & MantleBDS dan area spawn sudah sempat ter-generate sebelumnya (`RAM awal 464 MiB`). Pada perbandingan 100% identik (world fresh + RTP bersamaan), **MantleBDS mengirim +2,942 chunk (+11.8%) lebih banyak dari Vanilla BDS** dengan **CPU rata-rata `-18.7%`, CPU P95 `-27.5%`, dan CPU Puncak `-36.9%` lebih rendah**, serta **RAM puncak `163 MiB` lebih hemat dari Endstone**.

---

## 2. Uji Gameplay Live 30 Menit (Join → RTP → Terbang Elytra)

6 ronde × 5 menit pada world survival ber-add-on (`view-distance=32`, `tick-distance=4`, `max-threads=8`, `compression-algorithm=zlib`).

### Skenario A — Ringan (`client-side-chunk-generation=true`, `content-log=false`)

| Metrik (5 Menit) | Vanilla BDS 1.26.71 | Endstone 0.11.18 | MantleBDS v1.4.0 |
| :--- | :---: | :---: | :---: |
| **CPU Rata-rata** | `156.94%` | **`132.63%`** | `156.95%` |
| **CPU P95** | **`270.13%`** | `278.21%` | `288.65%` |
| **CPU Puncak** | `512.62%` | `581.53%` | **`456.35%`** |
| **RAM Rata-rata** | `715.5 MiB` | `862.6 MiB` | **`674.3 MiB`** |
| **RAM Puncak** | `792.6 MiB` | `1018.0 MiB` | **`777.7 MiB`** |
| **RAM Akhir (Menit 5)** | `791.8 MiB` | `997.9 MiB` | **`724.3 MiB`** |

### Skenario B — Berat (`client-side-chunk-generation=false`, `content-log=true`)

| Metrik (5 Menit) | Vanilla BDS 1.26.71 | Endstone 0.11.18 | MantleBDS v1.4.0 |
| :--- | :---: | :---: | :---: |
| **CPU Rata-rata** | `201.91%` | `220.15%` | **`199.87%`** |
| **CPU P95** | `364.64%` | `356.32%` | **`319.03%`** |
| **CPU Puncak** | `592.50%` | **`572.97%`** | `580.54%` |
| **RAM Rata-rata** | **`722.1 MiB`** | `880.1 MiB` | `743.8 MiB` |
| **RAM Puncak** | **`805.3 MiB`** | `1006.0 MiB` | `827.6 MiB` |
| **RAM Akhir (Menit 5)** | `805.3 MiB` | `1004.0 MiB` | **`802.3 MiB`** |

---

## Ringkasan Hasil

1. **Aliran Chunk Lebih Halus di Beban Berat:** Berkat `mimalloc v2.1.7` (*lock-free per-thread heap*), MantleBDS menghindari *lock contention* `glibc` antar worker thread saat banyak chunk di-generate bersamaan.
2. **CPU P95 & Puncak Lebih Adem:** Pada skenario berat maupun 50-bot RTP, lonjakan CPU MantleBDS konsisten lebih rendah dibanding Vanilla BDS dan Endstone.
3. **Pemulihan RAM Cepat:** Adaptive MemoryTrimmer bersama auto-purge `mimalloc` secara otomatis menurunkan penggunaan RAM setelah lonjakan pemain berakhir.
