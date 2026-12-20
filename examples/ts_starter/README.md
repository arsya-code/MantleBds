# MantleBDS TypeScript Plugin Starter (`TSStarterPlugin`)

Template plugin **TypeScript / JavaScript** untuk **MantleJS** (`MantleJS.mpl` berbasis QuickJS-NG — ringan ~2–5 MB RAM, 0 GC spike, 0 Beta APIs).

## Cara Pakai
1. Pastikan `MantleJS.mpl` sudah dipasang di `mantle/plugins/`.
2. Compile TypeScript ke JavaScript:
   ```bash
   cd examples/ts_starter
   npm install
   npm run build
   ```
3. Salin `dist/index.js` ke `mantle/plugins-js/ts_starter/index.js` di server BDS kamu.
4. Ketik `mantlejs reload` di console (hot-reload tanpa restart server!).
