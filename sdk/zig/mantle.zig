//! Official Zig SDK for MantleBDS (MantleAPI v1).
//! Imports `sdk/include/mantle/MantleAPI.h` directly via `@cImport`, so all 27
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

    pub fn canSeePlayer(self: Server, viewer: [:0]const u8, target: [:0]const u8) bool {
        const players = self.ctx.players orelse return true;
        if (players.*.canSeePlayer) |f| return f(viewer.ptr, target.ptr);
        return true;
    }

    pub fn canSeeEntity(self: Server, viewer: [:0]const u8, entity_id: i64) bool {
        const players = self.ctx.players orelse return true;
        if (players.*.canSeeEntity) |f| return f(viewer.ptr, entity_id);
        return true;
    }

    pub fn isPlayerListed(self: Server, target: [:0]const u8, viewer: [:0]const u8) bool {
        const players = self.ctx.players orelse return true;
        if (players.*.isPlayerListed) |f| return f(target.ptr, viewer.ptr);
        return true;
    }

    pub fn hasPermissionInContext(
        self: Server,
        name_or_xuid: [:0]const u8,
        permission: [:0]const u8,
        ctx_ptr: ?*const c.MantlePermissionContext,
    ) bool {
        const perms = self.ctx.permissions orelse return false;
        if (perms.*.hasPermissionInContext) |f| return f(name_or_xuid.ptr, permission.ptr, ctx_ptr);
        return false;
    }

    pub fn setInventoryHidden(self: Server, player: [:0]const u8, hidden: bool) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.setInventoryHidden) |f| return f(player.ptr, hidden);
        return false;
    }

    pub fn isInventoryHidden(self: Server, player: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.isInventoryHidden) |f| return f(player.ptr);
        return false;
    }

    pub fn setNameTagFor(self: Server, target: [:0]const u8, viewer: [:0]const u8, name_tag: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.setNameTagFor) |f| return f(target.ptr, viewer.ptr, name_tag.ptr);
        return false;
    }

    pub fn clearEnderChest(self: Server, player: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.clearEnderChest) |f| return f(player.ptr);
        return false;
    }

    pub fn hasPendingOfflineInventory(self: Server, name_or_xuid: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.hasPendingOfflineInventory) |f| return f(name_or_xuid.ptr);
        return false;
    }

    pub fn flushChunkToViewers(self: Server, dimension: [:0]const u8, chunk_x: i32, chunk_z: i32) bool {
        const worlds = self.ctx.worlds orelse return false;
        if (worlds.*.flushChunkToViewers) |f| return f(dimension.ptr, chunk_x, chunk_z);
        return false;
    }

    pub fn unbanIp(self: Server, ip_address: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.unbanIp) |f| return f(ip_address.ptr);
        return false;
    }

    pub fn getItemMaxDurability(self: Server, item_id: [:0]const u8) i32 {
        const players = self.ctx.players orelse return 0;
        if (players.*.getItemMaxDurability) |f| return f(item_id.ptr);
        return 0;
    }

    pub fn updateSidebarTitle(self: Server, player: [:0]const u8, new_title: [:0]const u8) bool {
        const sb = self.ctx.scoreboard orelse return false;
        if (sb.*.updateSidebarTitle) |f| return f(player.ptr, new_title.ptr);
        return false;
    }

    pub fn setBelowNameFor(self: Server, viewer: [:0]const u8, objective: [:0]const u8, display_name: [:0]const u8) bool {
        const sb = self.ctx.scoreboard orelse return false;
        if (sb.*.setBelowNameFor) |f| return f(viewer.ptr, objective.ptr, display_name.ptr);
        return false;
    }

    pub fn clearBelowNameFor(self: Server, viewer: [:0]const u8) bool {
        const sb = self.ctx.scoreboard orelse return false;
        if (sb.*.clearBelowNameFor) |f| return f(viewer.ptr);
        return false;
    }

    pub fn setListScoreFor(self: Server, viewer: [:0]const u8, objective: [:0]const u8, display_name: [:0]const u8, ascending: bool) bool {
        const sb = self.ctx.scoreboard orelse return false;
        if (sb.*.setListScoreFor) |f| return f(viewer.ptr, objective.ptr, display_name.ptr, ascending);
        return false;
    }

    pub fn clearListScoreFor(self: Server, viewer: [:0]const u8) bool {
        const sb = self.ctx.scoreboard orelse return false;
        if (sb.*.clearListScoreFor) |f| return f(viewer.ptr);
        return false;
    }

    pub fn getOpenVirtualChestId(self: Server, player: [:0]const u8) u64 {
        const ui = self.ctx.ui orelse return 0;
        if (ui.*.getOpenVirtualChestId) |f| return f(player.ptr);
        return 0;
    }

    pub fn isVirtualChestOpen(self: Server, player: [:0]const u8) bool {
        const ui = self.ctx.ui orelse return false;
        if (ui.*.isVirtualChestOpen) |f| return f(player.ptr);
        return false;
    }

    pub fn hasBossBar(self: Server, player: [:0]const u8, bar_id: [:0]const u8) bool {
        const ui = self.ctx.ui orelse return false;
        if (ui.*.hasBossBar) |f| return f(player.ptr, bar_id.ptr);
        return false;
    }

    pub fn setBossBarOverlay(self: Server, player: [:0]const u8, bar_id: [:0]const u8, overlay: i32) bool {
        const ui = self.ctx.ui orelse return false;
        if (ui.*.setBossBarOverlay) |f| return f(player.ptr, bar_id.ptr, overlay);
        return false;
    }

    pub fn clearFakeEntities(self: Server, player: [:0]const u8) usize {
        const worlds = self.ctx.worlds orelse return 0;
        if (worlds.*.clearFakeEntities) |f| return f(player.ptr);
        return 0;
    }

    pub fn clearPluginFakeEntities(self: Server, plugin_name: [:0]const u8) usize {
        const worlds = self.ctx.worlds orelse return 0;
        if (worlds.*.clearPluginFakeEntities) |f| return f(plugin_name.ptr);
        return 0;
    }

    pub fn clearPluginFloatingTexts(self: Server, plugin_name: [:0]const u8) usize {
        const entities = self.ctx.entities orelse return 0;
        if (entities.*.clearPluginFloatingTexts) |f| return f(plugin_name.ptr);
        return 0;
    }

    pub fn registerContextualProvider(self: Server, provider: *const c.MantleContextualPermissionProvider) bool {
        const perms = self.ctx.permissions orelse return false;
        if (perms.*.registerContextualProvider) |f| return f(provider);
        return false;
    }

    pub fn setVanillaCommandPermission(self: Server, cmd: [:0]const u8, perm: [:0]const u8, deny_msg: ?[:0]const u8) bool {
        const cmds = self.ctx.commands orelse return false;
        if (cmds.*.setVanillaCommandPermission) |f| return f(cmd.ptr, perm.ptr, if (deny_msg) |d| d.ptr else null);
        return false;
    }

    pub fn unregisterVanillaCommand(self: Server, cmd: [:0]const u8) bool {
        const cmds = self.ctx.commands orelse return false;
        if (cmds.*.unregisterVanillaCommand) |f| return f(cmd.ptr);
        return false;
    }

    pub fn deferPreLogin(self: Server, player: [:0]const u8, timeout_ms: u32) u64 {
        const ev = self.ctx.events orelse return 0;
        if (ev.*.deferPreLogin) |f| return f(player.ptr, timeout_ms);
        return 0;
    }

    pub fn completePreLogin(self: Server, token: u64, allow: bool, kick_reason: ?[:0]const u8) bool {
        const ev = self.ctx.events orelse return false;
        if (ev.*.completePreLogin) |f| return f(token, allow, if (kick_reason) |r| r.ptr else null);
        return false;
    }

    pub fn broadcastToastExcept(self: Server, title: [:0]const u8, body: [:0]const u8, excluded: ?[*]const [*:0]const u8, count: usize) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.broadcastToastExcept) |f| return f(title.ptr, body.ptr, excluded, count);
        return false;
    }

    pub fn getOfflinePlayerArmor(self: Server, name_or_xuid: [:0]const u8, out: []c.MantleSlotItem) usize {
        const players = self.ctx.players orelse return 0;
        if (players.*.getOfflinePlayerArmor) |f| return f(name_or_xuid.ptr, out.ptr, out.len);
        return 0;
    }

    pub fn setOfflinePlayerArmor(self: Server, name_or_xuid: [:0]const u8, items: []const c.MantleItemStack) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.setOfflinePlayerArmor) |f| return f(name_or_xuid.ptr, items.ptr, items.len);
        return false;
    }

    pub fn getOfflinePlayerOffhand(self: Server, name_or_xuid: [:0]const u8, out_item: *c.MantleSlotItem) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.getOfflinePlayerOffhand) |f| return f(name_or_xuid.ptr, out_item);
        return false;
    }

    pub fn setOfflinePlayerOffhand(self: Server, name_or_xuid: [:0]const u8, item: ?*const c.MantleItemStack) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.setOfflinePlayerOffhand) |f| return f(name_or_xuid.ptr, item);
        return false;
    }

    pub fn isOnline(self: Server, name_or_xuid: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.isOnline) |f| return f(name_or_xuid.ptr);
        return false;
    }

    pub fn getOnlinePlayerCount(self: Server) usize {
        const players = self.ctx.players orelse return 0;
        if (players.*.getOnlinePlayerCount) |f| return f();
        return 0;
    }

    pub fn getViewDistance(self: Server, player: [:0]const u8) i32 {
        const players = self.ctx.players orelse return 10;
        if (players.*.getViewDistance) |f| return f(player.ptr);
        return 10;
    }

    pub fn getScale(self: Server, player: [:0]const u8) f32 {
        const players = self.ctx.players orelse return 1.0;
        if (players.*.getScale) |f| return f(player.ptr);
        return 1.0;
    }

    pub fn isImmobile(self: Server, player: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.isImmobile) |f| return f(player.ptr);
        return false;
    }

    pub fn isInvisible(self: Server, player: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.isInvisible) |f| return f(player.ptr);
        return false;
    }

    pub fn addTag(self: Server, player: [:0]const u8, tag: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.addTag) |f| return f(player.ptr, tag.ptr);
        return false;
    }

    pub fn removeTag(self: Server, player: [:0]const u8, tag: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.removeTag) |f| return f(player.ptr, tag.ptr);
        return false;
    }

    pub fn hasTag(self: Server, player: [:0]const u8, tag: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.hasTag) |f| return f(player.ptr, tag.ptr);
        return false;
    }

    pub fn setVelocity(self: Server, player: [:0]const u8, vx: f32, vy: f32, vz: f32) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.setVelocity) |f| return f(player.ptr, vx, vy, vz);
        return false;
    }

    pub fn setRotation(self: Server, player: [:0]const u8, yaw: f32, pitch: f32) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.setRotation) |f| return f(player.ptr, yaw, pitch);
        return false;
    }

    pub fn damagePlayer(self: Server, player: [:0]const u8, amount: f32, cause: ?[:0]const u8, attacker: ?[:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.damage) |f| return f(player.ptr, amount, if (cause) |cstr| cstr.ptr else null, if (attacker) |astr| astr.ptr else null);
        return false;
    }

    pub fn killPlayer(self: Server, player: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.kill) |f| return f(player.ptr);
        return false;
    }

    pub fn setOnFire(self: Server, player: [:0]const u8, seconds: i32, use_effects: bool) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.setOnFire) |f| return f(player.ptr, seconds, use_effects);
        return false;
    }

    pub fn extinguishFire(self: Server, player: [:0]const u8) bool {
        const players = self.ctx.players orelse return false;
        if (players.*.extinguishFire) |f| return f(player.ptr);
        return false;
    }

    pub fn kickAll(self: Server, reason: ?[:0]const u8) usize {
        const players = self.ctx.players orelse return 0;
        if (players.*.kickAll) |f| return f(if (reason) |r| r.ptr else null);
        return 0;
    }

    pub fn transferAll(self: Server, host: [:0]const u8, port: u16) usize {
        const players = self.ctx.players orelse return 0;
        if (players.*.transferAll) |f| return f(host.ptr, port);
        return 0;
    }

    pub fn setContainerItems(self: Server, dim: [:0]const u8, x: i32, y: i32, z: i32, items: []const c.MantleItemStack) bool {
        const worlds = self.ctx.worlds orelse return false;
        if (worlds.*.setContainerItems) |f| return f(dim.ptr, x, y, z, items.ptr, items.len);
        return false;
    }

    pub fn spawnParticleExcept(self: Server, dim: [:0]const u8, particle_id: [:0]const u8, x: f64, y: f64, z: f64, molang_json: ?[:0]const u8, excluded: ?[*]const [*:0]const u8, count: usize) bool {
        const worlds = self.ctx.worlds orelse return false;
        if (worlds.*.spawnParticleExcept) |f| return f(dim.ptr, particle_id.ptr, x, y, z, if (molang_json) |m| m.ptr else null, excluded, count);
        return false;
    }

    pub fn getFakeEntityInfo(self: Server, fake_id: i64, out_info: *c.MantleFakeEntityInfo) bool {
        const worlds = self.ctx.worlds orelse return false;
        if (worlds.*.getFakeEntityInfo) |f| return f(fake_id, out_info);
        return false;
    }

    pub fn setFakeEntityNameTag(self: Server, player: ?[:0]const u8, fake_id: i64, name_tag: [:0]const u8) bool {
        const worlds = self.ctx.worlds orelse return false;
        if (worlds.*.setFakeEntityNameTag) |f| return f(if (player) |p| p.ptr else null, fake_id, name_tag.ptr);
        return false;
    }

    pub fn setFakePlayerCape(self: Server, player: ?[:0]const u8, fake_id: i64, cape_id: [:0]const u8, cape_b64: [:0]const u8) bool {
        const worlds = self.ctx.worlds orelse return false;
        if (worlds.*.setFakePlayerCape) |f| return f(if (player) |p| p.ptr else null, fake_id, cape_id.ptr, cape_b64.ptr);
        return false;
    }

    pub fn setFakeEntityVelocity(self: Server, player: ?[:0]const u8, fake_id: i64, vx: f32, vy: f32, vz: f32) bool {
        const worlds = self.ctx.worlds orelse return false;
        if (worlds.*.setFakeEntityVelocity) |f| return f(if (player) |p| p.ptr else null, fake_id, vx, vy, vz);
        return false;
    }

    pub fn playFakeEntityHurt(self: Server, player: ?[:0]const u8, fake_id: i64) bool {
        const worlds = self.ctx.worlds orelse return false;
        if (worlds.*.playFakeEntityHurt) |f| return f(if (player) |p| p.ptr else null, fake_id);
        return false;
    }

    pub fn showFakeEntityTo(self: Server, fake_id: i64, viewer: [:0]const u8) bool {
        const worlds = self.ctx.worlds orelse return false;
        if (worlds.*.showFakeEntityTo) |f| return f(fake_id, viewer.ptr);
        return false;
    }

    pub fn hideFakeEntityFrom(self: Server, fake_id: i64, viewer: [:0]const u8) bool {
        const worlds = self.ctx.worlds orelse return false;
        if (worlds.*.hideFakeEntityFrom) |f| return f(fake_id, viewer.ptr);
        return false;
    }

    pub fn updateFakeItemEntity(self: Server, player: ?[:0]const u8, fake_id: i64, item: *const c.MantleItemStack) bool {
        const worlds = self.ctx.worlds orelse return false;
        if (worlds.*.updateFakeItemEntity) |f| return f(if (player) |p| p.ptr else null, fake_id, item);
        return false;
    }

    pub fn setFloatingTextScale(self: Server, holo_id: i64, scale: f32) bool {
        const entities = self.ctx.entities orelse return false;
        if (entities.*.setFloatingTextScale) |f| return f(holo_id, scale);
        return false;
    }

    pub fn setFloatingTextClickable(self: Server, holo_id: i64, width: f32, height: f32) bool {
        const entities = self.ctx.entities orelse return false;
        if (entities.*.setFloatingTextClickable) |f| return f(holo_id, width, height);
        return false;
    }

    pub fn openPlayerArmorView(self: Server, viewer: [:0]const u8, target: [:0]const u8, read_only: bool) u64 {
        const ui = self.ctx.ui orelse return 0;
        if (ui.*.openPlayerArmorView) |f| return f(viewer.ptr, target.ptr, read_only);
        return 0;
    }

    pub fn getServiceLeaseCount(self: Server, service_name: ?[:0]const u8) usize {
        const services = self.ctx.services orelse return 0;
        if (services.*.getServiceLeaseCount) |f| return f(if (service_name) |s| s.ptr else null);
        return 0;
    }
};
