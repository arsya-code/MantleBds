-- Official Lua 5.4 plugin starter for MantleLua (MantleBDS)

mantle.logger.info("LuaStarterPlugin aktif di MantleBDS v" .. mantle.version .. " (via MantleLua 5.4)!")

mantle.commands.registerConsole("luahello", "Perintah contoh dari plugin Lua", function(args)
    local st = mantle.diagnostics.getStats()
    mantle.logger.info(string.format(
        "Halo dari Lua! Args='%s' | TPS=%.2f | MSPT=%.2f ms",
        args, st.tps, st.averageMspt
    ))
end)

mantle.commands.registerChat("luainfo", "Cek TPS server dari plugin Lua", function(player, _args)
    local st = mantle.diagnostics.getStats()
    mantle.players.sendMessage(
        player,
        string.format("§b[LuaStarter] §fTPS: §a%.1f §7| MSPT: §e%.2f ms", st.tps, st.averageMspt)
    )
end)

mantle.events.onPlayerJoin(function(ev)
    mantle.players.sendMessage(
        ev.playerName,
        "§b[LuaStarter] §fSelamat datang! Plugin ini berjalan dengan Lua 5.4 (MantleLua)."
    )
end)
