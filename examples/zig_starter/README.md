# MantleBDS Zig Plugin Starter (`ZigStarterPlugin`)

Template plugin **100% native Zig** untuk MantleBDS (`MantleAPI v1`) — 0% overhead, ukuran `.so` sangat kecil, dan otomatis cross-compile ke universal Linux x64 GLIBC 2.31+.

## Build & Kemas ke `.mpl` (Zig 0.14+)

```bash
cd examples/zig_starter
zig build -Doptimize=ReleaseFast
python3 ../../scripts/mantle_sdk_check.py \
  --pack zig-out/lib/libmantle_zig_starter.so \
  --manifest mantle-plugin.json \
  -o zig-out/ZigStarterPlugin.mpl
python3 ../../scripts/mantle_sdk_check.py zig-out/ZigStarterPlugin.mpl
```

Salin `zig-out/ZigStarterPlugin.mpl` ke folder `mantle/plugins/` di server BDS kamu!
