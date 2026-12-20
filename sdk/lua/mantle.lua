---@meta
--- Official LuaLS type annotations for MantleLua (MantleAPI v1)

---@class MantleStatsSnapshot
---@field tps number
---@field currentMspt number
---@field averageMspt number
---@field ramRssMb number
---@field totalTicks integer

---@class MantlePlayerJoinEvent
---@field playerName string
---@field xuid string

---@class MantleGlobal
---@field version string
---@field logger { info: fun(msg: string), warn: fun(msg: string), error: fun(msg: string) }
---@field commands { dispatch: fun(cmd: string, silent?: boolean): boolean, registerConsole: fun(name: string, desc: string, fn: fun(args: string)): boolean, registerChat: fun(name: string, desc: string, fn: fun(player: string, args: string)): boolean }
---@field players { sendMessage: fun(player: string, msg: string): boolean, sendActionBar: fun(player: string, msg: string): boolean, kick: fun(player: string, reason: string): boolean }
---@field scoreboard { setScore: fun(objective: string, target: string, score: integer): boolean }
---@field diagnostics { getStats: fun(): MantleStatsSnapshot }
---@field events { onPlayerJoin: fun(fn: fun(ev: MantlePlayerJoinEvent)): integer }
---@field storage { setWorld: fun(key: string, val: string): boolean, getWorld: fun(key: string): string|nil }
mantle = {}
