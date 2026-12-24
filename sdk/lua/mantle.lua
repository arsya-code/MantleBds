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
---@field worldGen { isNativeAvailable: fun(): boolean, resolveBlock: fun(blockId: string, statesJson?: string): integer, resolveBiome: fun(biomeId: string): integer, loadStructureFile: fun(name: string, filePath: string, format?: integer): integer, locateCustomStructure: fun(dim: string, typeId: string, ox: integer, oz: integer, maxRadius?: integer): integer|nil, integer|nil, integer|nil }
---@field crypto { sha256Hex: fun(data: string): string, hmacSha256Hex: fun(key: string, data: string): string, verifyHmacSha256: fun(data: string, secret: string, expectedHex: string): boolean, base64Encode: fun(data: string): string, base64Decode: fun(encoded: string): string, generateUuidV4: fun(): string }
---@field nbt { createCompound: fun(): integer, parseBinary: fun(data: string): integer, parseJson: fun(jsonStr: string): integer, serializeBinary: fun(handle: integer): string, toJson: fun(handle: integer): string, destroy: fun(handle: integer): boolean, hasKey: fun(handle: integer, key: string): boolean, removeKey: fun(handle: integer, key: string): boolean, getKeyCount: fun(handle: integer): integer, setInt: fun(handle: integer, key: string, value: integer): boolean, getInt: fun(handle: integer, key: string, defaultValue?: integer): integer, setDouble: fun(handle: integer, key: string, value: number): boolean, getDouble: fun(handle: integer, key: string, defaultValue?: number): number, setString: fun(handle: integer, key: string, value: string): boolean, getString: fun(handle: integer, key: string): string }
mantle = {}
