# MantleBDS Rust Plugin Starter (`RustStarterPlugin`)

Template plugin **100% native Rust** untuk MantleBDS (`MantleAPI v1`) — 0% overhead, tanpa runtime tambahan, dan 0 crate eksternal.

## Build & Kemas ke `.mpl`

```bash
cd examples/rust_starter
cargo build --release
python3 ../../scripts/mantle_sdk_check.py \
  --pack target/release/libmantle_rust_starter.so \
  --manifest mantle-plugin.json \
  -o target/RustStarterPlugin.mpl
python3 ../../scripts/mantle_sdk_check.py target/RustStarterPlugin.mpl
```

Salin `target/RustStarterPlugin.mpl` ke folder `mantle/plugins/` di server BDS kamu!
