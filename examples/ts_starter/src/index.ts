/// <reference path="../../sdk/typescript/mantle-api.d.ts" />

mantle.logger.info(`TSStarterPlugin aktif di MantleBDS v${mantle.version} (via MantleJS QuickJS-NG)!`);

mantle.commands.registerConsole("tshello", "Perintah contoh dari plugin TypeScript", (rawArgs: string) => {
    const st = mantle.diagnostics.getStats();
    mantle.logger.info(
        `Halo dari TypeScript! Args='${rawArgs}' | TPS=${st.tps.toFixed(2)} | MSPT=${st.averageMspt.toFixed(2)} ms`
    );
});

mantle.commands.registerChat("tsinfo", "Cek TPS server dari plugin TypeScript", (playerName: string) => {
    const st = mantle.diagnostics.getStats();
    mantle.players.sendMessage(
        playerName,
        `§e[TSStarter] §fTPS: §a${st.tps.toFixed(1)} §7| MSPT: §b${st.averageMspt.toFixed(2)} ms`
    );
});

mantle.events.onPlayerJoin((ev) => {
    mantle.players.sendMessage(
        ev.playerName,
        "§e[TSStarter] §fSelamat datang! Plugin ini berjalan lewat TypeScript (MantleJS, 0 Beta APIs)."
    );
});
