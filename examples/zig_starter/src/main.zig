const std = @import("std");
const mantle = @import("mantle");
const c = mantle.c;

const PLUGIN_NAME = "ZigStarterPlugin";

var g_info = mantle.makePluginInfo(
    PLUGIN_NAME,
    "1.0.0",
    "CommunityDev",
    "Official Zig native plugin starter for MantleBDS (MantleAPI v1)",
);

var g_server: ?mantle.Server = null;
var g_join_listener_id: u64 = 0;

fn onZigHelloCmd(raw_args: [*c]const u8, _: ?*anyopaque) callconv(.c) void {
    const srv = g_server orelse return;
    const args: []const u8 = if (raw_args != null) std.mem.span(raw_args) else "";
    var buf: [256]u8 = undefined;
    if (srv.getStats()) |st| {
        const msg = std.fmt.bufPrintZ(
            &buf,
            "Halo dari Zig! Args='{s}' | TPS={d:.2} | MSPT={d:.2} ms",
            .{ args, st.tps, st.averageMspt },
        ) catch return;
        srv.logInfo(PLUGIN_NAME, msg);
    } else {
        srv.logInfo(PLUGIN_NAME, "Halo dari Zig!");
    }
}

fn onPlayerJoin(ev: [*c]const c.MantlePlayerJoinEvent, _: ?*anyopaque) callconv(.c) void {
    const srv = g_server orelse return;
    if (ev == null or ev.*.playerName == null) return;
    const name: [:0]const u8 = std.mem.span(ev.*.playerName);
    _ = srv.sendMessage(name, "§b[ZigStarter] §fSelamat datang! Plugin ini berjalan 100% native dengan Zig.");
}

export fn Mantle_GetInfo() *const c.MantlePluginInfo {
    return &g_info;
}

export fn Mantle_OnLoad(ctx: ?*const c.MantleServerContext) bool {
    const srv = mantle.Server.fromRaw(ctx) orelse return false;
    g_server = srv;

    srv.logInfo(PLUGIN_NAME, "ZigStarterPlugin aktif (100% native Zig via @cImport MantleAPI.h)!");
    _ = srv.registerConsoleCommand("zighello", "Perintah contoh dari plugin Zig", onZigHelloCmd, null);

    if (srv.ctx.events) |ev| {
        if (ev.*.onPlayerJoin) |reg| {
            g_join_listener_id = reg(onPlayerJoin, c.MANTLE_PRIORITY_NORMAL, null);
        }
    }
    return true;
}

export fn Mantle_OnUnload(_ctx: ?*const c.MantleServerContext) void {
    if (g_server) |srv| {
        _ = srv.unregisterListener(g_join_listener_id);
        g_join_listener_id = 0;
        srv.logInfo(PLUGIN_NAME, "ZigStarterPlugin dimatikan dengan bersih.");
    }
    g_server = null;
}
