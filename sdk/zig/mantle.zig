//! Official Zig SDK for MantleBDS (MantleAPI v1).
//! Imports `sdk/include/mantle/MantleAPI.h` directly via `@cImport`, so all 24
//! modular C ABI domains stay 100% synced with zero external code generators.

pub const c = @cImport({
    @cInclude("mantle/MantleAPI.h");
});

pub const API_VERSION: u32 = c.MANTLE_API_VERSION;

pub fn makePluginInfo(
    comptime name: [:0]const u8,
    comptime version: [:0]const u8,
    comptime author: [:0]const u8,
    comptime description: [:0]const u8,
) c.MantlePluginInfo {
    return .{
        .name = name.ptr,
        .version = version.ptr,
        .author = author.ptr,
        .description = description.ptr,
        .depend = null,
        .dependCount = 0,
        .softDepend = null,
        .softDependCount = 0,
    };
}

pub const Server = struct {
    ctx: *const c.MantleServerContext,

    pub fn fromRaw(raw: ?*const c.MantleServerContext) ?Server {
        const ptr = raw orelse return null;
        if (ptr.apiVersion != API_VERSION) return null;
        return .{ .ctx = ptr };
    }

    pub fn logInfo(self: Server, plugin: [:0]const u8, msg: [:0]const u8) void {
        const logger = self.ctx.logger orelse return;
        if (logger.*.info) |f| f(plugin.ptr, msg.ptr);
    }

    pub fn logWarn(self: Server, plugin: [:0]const u8, msg: [:0]const u8) void {
        const logger = self.ctx.logger orelse return;
        if (logger.*.warn) |f| f(plugin.ptr, msg.ptr);
    }

    pub fn logError(self: Server, plugin: [:0]const u8, msg: [:0]const u8) void {
        const logger = self.ctx.logger orelse return;
        if (logger.*.error) |f| f(plugin.ptr, msg.ptr);
    }

    pub fn dispatchCommand(self: Server, cmd: [:0]const u8, silent: bool) bool {
        const cmds = self.ctx.commands orelse return false;
        if (cmds.*.dispatchCommand) |f| return f(cmd.ptr, silent);
        return false;
    }

    pub fn registerConsoleCommand(
        self: Server,
        name: [:0]const u8,
        desc: [:0]const u8,
        handler: c.MantleConsoleCommandHandler,
        user_data: ?*anyopaque,
    ) bool {
        const cmds = self.ctx.commands orelse return false;
        if (cmds.*.registerConsole) |f| return f(name.ptr, desc.ptr, handler, user_data);
        return false;
    }

    pub fn sendMessage(self: Server, player: [:0]const u8, msg: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.sendMessage) |f| return f(player.ptr, msg.ptr);
        return false;
    }

    pub fn setScore(self: Server, objective: [:0]const u8, target: [:0]const u8, score: i32) bool {
        const sb = self.ctx.scoreboard orelse return false;
        if (sb.*.setScore) |f| return f(objective.ptr, target.ptr, score);
        return false;
    }

    pub fn getStats(self: Server) ?c.MantleStatsSnapshot {
        const diag = self.ctx.diagnostics orelse return null;
        if (diag.*.getStats) |f| {
            var snap: c.MantleStatsSnapshot = undefined;
            f(&snap);
            return snap;
        }
        return null;
    }

    pub fn unregisterListener(self: Server, id: u64) bool {
        if (id == 0) return false;
        const ev = self.ctx.events orelse return false;
        if (ev.*.unregister) |f| return f(id);
        return false;
    }

    pub fn worldGen(self: Server) ?*const c.MantleWorldGenApi {
        if (self.ctx.structSize < @offsetOf(c.MantleServerContext, "worldGen") + @sizeOf(?*const c.MantleWorldGenApi)) {
            return null;
        }
        return self.ctx.worldGen;
    }

    pub fn crypto(self: Server) ?*const c.MantleCryptoApi {
        if (self.ctx.structSize < @offsetOf(c.MantleServerContext, "crypto") + @sizeOf(?*const c.MantleCryptoApi)) {
            return null;
        }
        return self.ctx.crypto;
    }

    pub fn nbt(self: Server) ?*const c.MantleNbtApi {
        if (self.ctx.structSize < @offsetOf(c.MantleServerContext, "nbt") + @sizeOf(?*const c.MantleNbtApi)) {
            return null;
        }
        return self.ctx.nbt;
    }
};
