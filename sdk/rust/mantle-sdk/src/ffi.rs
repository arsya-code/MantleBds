//! Raw `#[repr(C)]` FFI bindings for `sdk/include/mantle/MantleAPI.h` (MantleAPI v1).
//!
//! Field order and types mirror `MantleAPI.h` exactly so plugins can invoke
//! `mantle.so` directly with zero overhead and full ABI safety.

#![allow(non_camel_case_types, non_snake_case, dead_code)]

use std::ffi::{c_char, c_double, c_float, c_int, c_void};

pub const MANTLE_API_VERSION: u32 = 1;

pub type MantleEventPriority = i32;
pub const MANTLE_PRIORITY_LOWEST: MantleEventPriority = 0;
pub const MANTLE_PRIORITY_LOW: MantleEventPriority = 1;
pub const MANTLE_PRIORITY_NORMAL: MantleEventPriority = 2;
pub const MANTLE_PRIORITY_HIGH: MantleEventPriority = 3;
pub const MANTLE_PRIORITY_HIGHEST: MantleEventPriority = 4;
pub const MANTLE_PRIORITY_MONITOR: MantleEventPriority = 5;

pub type MantleGamemode = i32;
pub const MANTLE_GAMEMODE_SURVIVAL: MantleGamemode = 0;
pub const MANTLE_GAMEMODE_CREATIVE: MantleGamemode = 1;
pub const MANTLE_GAMEMODE_ADVENTURE: MantleGamemode = 2;
pub const MANTLE_GAMEMODE_SPECTATOR: MantleGamemode = 6;

pub type MantleStorageScope = i32;
pub const MANTLE_STORAGE_WORLD: MantleStorageScope = 0;
pub const MANTLE_STORAGE_PLAYER: MantleStorageScope = 1;
pub const MANTLE_STORAGE_ENTITY: MantleStorageScope = 2;

pub type MantleTriState = i32;
pub type MantleZone = i32;
pub type MantlePluginPackStatus = i32;

#[repr(C)]
pub struct MantlePluginInfo {
    pub name: *const c_char,
    pub version: *const c_char,
    pub author: *const c_char,
    pub description: *const c_char,
    pub depend: *const *const c_char,
    pub dependCount: usize,
    pub softDepend: *const *const c_char,
    pub softDependCount: usize,
    // SE-01 (Append-Only)
    pub apiVersion: u32,
    pub minMantleVersion: *const c_char,
    pub loadBefore: *const *const c_char,
    pub loadBeforeCount: usize,
    pub provides: *const *const c_char,
    pub providesCount: usize,
    pub license: *const c_char,
    pub website: *const c_char,
    pub reloadable: bool,
}

unsafe impl Sync for MantlePluginInfo {}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleStatsSnapshot {
    pub currentMspt: c_double,
    pub averageMspt: c_double,
    pub tps: c_double,
    pub ramRssMb: c_double,
    pub totalTicks: u64,
    pub aiCallsTotal: u64,
    pub aiCallsSkipped: u64,
    pub collisionsSkipped: u64,
    pub currentZone: MantleZone,
    // SE-14 (Append-Only)
    pub packetsPerSec: c_double,
    pub bytesPerSec: c_double,
    pub activeEntities: u32,
    pub loadedChunks: u32,
    pub onlinePlayers: u32,
    pub cpuUsagePercent: c_double,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantlePlayerState {
    pub name: [c_char; 64],
    pub xuid: [c_char; 32],
    pub dimension: [c_char; 32],
    pub x: c_double,
    pub y: c_double,
    pub z: c_double,
    pub yaw: c_float,
    pub pitch: c_float,
    pub health: c_float,
    pub maxHealth: c_float,
    pub gamemode: MantleGamemode,
    pub heldItemId: [c_char; 64],
    pub online: bool,
    pub uniqueId: i64,
    pub runtimeId: u64,
    // SE-05 (Append-Only)
    pub uuid: [c_char; 40],
    pub displayName: [c_char; 128],
    pub isOp: bool,
    pub selectedSlot: i32,
    pub food: c_float,
    pub saturation: c_float,
    pub xpLevel: i32,
    pub xpProgress: c_float,
    pub pingMs: i32,
    pub heldItemData: i32,
    pub heldItemCount: i32,
}

#[repr(C)]
pub struct MantlePlayerJoinEvent {
    pub structSize: u32,
    pub playerName: *const c_char,
    pub xuid: *const c_char,
    pub uniqueId: i64,
    pub runtimeId: u64,
    // EV-03 (Append-Only)
    pub ipAddress: *const c_char,
    pub deviceOS: i32,
    pub firstJoin: bool,
    pub dimension: *const c_char,
    pub x: c_double,
    pub y: c_double,
    pub z: c_double,
    pub modifiedJoinMessage: *const c_char,
    pub joinMessageModified: bool,
}

#[repr(C)]
pub struct MantlePlayerQuitEvent {
    pub structSize: u32,
    pub playerName: *const c_char,
    pub xuid: *const c_char,
    pub uniqueId: i64,
    // EV-04 (Append-Only)
    pub quitReason: *const c_char,
    pub dimension: *const c_char,
    pub x: c_double,
    pub y: c_double,
    pub z: c_double,
    pub runtimeId: u64,
    pub modifiedQuitMessage: *const c_char,
    pub quitMessageModified: bool,
}

#[repr(C)]
pub struct MantleChatEvent {
    pub structSize: u32,
    pub senderName: *const c_char,
    pub senderXuid: *const c_char,
    pub message: *const c_char,
    pub modifiedMessage: *const c_char,
    pub messageModified: bool,
    pub cancelled: bool,
    pub recipients: *const *const c_char,
    pub recipientCount: usize,
    pub recipientsModified: bool,
    pub _internal: *mut c_void,
    pub setMessage: Option<extern "C" fn(ev: *mut MantleChatEvent, newMessage: *const c_char) -> bool>,
    pub setRecipients: Option<
        extern "C" fn(ev: *mut MantleChatEvent, names: *const *const c_char, count: usize) -> bool,
    >,
    pub clearRecipients: Option<extern "C" fn(ev: *mut MantleChatEvent) -> bool>,
}

// Callback signatures
pub type MantleTickCallback = extern "C" fn(tick: u64, mspt: c_double, userData: *mut c_void);
pub type MantleLifecycleCallback = extern "C" fn(userData: *mut c_void);
pub type MantleTaskCallback = extern "C" fn(userData: *mut c_void);
pub type MantleConsoleCommandHandler = extern "C" fn(rawArgs: *const c_char, userData: *mut c_void);
pub type MantleChatCommandHandler =
    extern "C" fn(playerName: *const c_char, args: *const c_char, userData: *mut c_void);
pub type MantlePlayerJoinCallback =
    extern "C" fn(ev: *const MantlePlayerJoinEvent, userData: *mut c_void);
pub type MantlePlayerQuitCallback =
    extern "C" fn(ev: *const MantlePlayerQuitEvent, userData: *mut c_void);
pub type MantleChatCallback = extern "C" fn(ev: *mut MantleChatEvent, userData: *mut c_void);

// Domain Sub-Interfaces (24 Modular Domains, structSize at offset 0)

#[repr(C)]
pub struct MantleLoggerApi {
    pub structSize: u32,
    pub info: Option<extern "C" fn(pluginName: *const c_char, message: *const c_char)>,
    pub warn: Option<extern "C" fn(pluginName: *const c_char, message: *const c_char)>,
    pub error: Option<extern "C" fn(pluginName: *const c_char, message: *const c_char)>,
    pub debug: Option<extern "C" fn(pluginName: *const c_char, message: *const c_char)>,
}

#[repr(C)]
pub struct MantleEventApi {
    pub structSize: u32,
    pub unregister: Option<extern "C" fn(listenerId: u64) -> bool>,
    pub onTick: Option<extern "C" fn(cb: MantleTickCallback, userData: *mut c_void) -> u64>,
    pub onConfigReload:
        Option<extern "C" fn(cb: MantleLifecycleCallback, userData: *mut c_void) -> u64>,
    pub onServerStopping:
        Option<extern "C" fn(cb: MantleLifecycleCallback, userData: *mut c_void) -> u64>,
    pub onPlayerPreLogin: *const c_void,
    pub onPlayerJoin: Option<
        extern "C" fn(
            cb: MantlePlayerJoinCallback,
            priority: MantleEventPriority,
            userData: *mut c_void,
        ) -> u64,
    >,
    pub onPlayerQuit: Option<
        extern "C" fn(
            cb: MantlePlayerQuitCallback,
            priority: MantleEventPriority,
            userData: *mut c_void,
        ) -> u64,
    >,
    pub onPlayerChat: Option<
        extern "C" fn(
            cb: MantleChatCallback,
            priority: MantleEventPriority,
            ignoreCancelled: bool,
            userData: *mut c_void,
        ) -> u64,
    >,
}

#[repr(C)]
pub struct MantleCommandApi {
    pub structSize: u32,
    pub isNativeBridgeAvailable: Option<extern "C" fn() -> bool>,
    pub registerNative: *const c_void,
    pub registerEnum: *const c_void,
    pub updateSoftEnum: *const c_void,
    pub registerOverload: *const c_void,
    pub setNativePermission: *const c_void,
    pub registerConsole: Option<
        extern "C" fn(
            cmdName: *const c_char,
            description: *const c_char,
            handler: MantleConsoleCommandHandler,
            userData: *mut c_void,
        ) -> bool,
    >,
    pub registerChatCommand: Option<
        extern "C" fn(
            cmdName: *const c_char,
            description: *const c_char,
            handler: MantleChatCommandHandler,
            userData: *mut c_void,
        ) -> bool,
    >,
    pub setChatCommandPermission: Option<
        extern "C" fn(
            cmdName: *const c_char,
            permission: *const c_char,
            denyMessage: *const c_char,
        ) -> bool,
    >,
    pub dispatchCommand: Option<extern "C" fn(command: *const c_char, silent: bool) -> bool>,
    pub unregisterNative: Option<extern "C" fn(cmdName: *const c_char) -> bool>,
    pub unregisterChatCommand: Option<extern "C" fn(cmdName: *const c_char) -> bool>,
    pub syncCommandsToPlayer: Option<extern "C" fn(playerName: *const c_char) -> bool>,
}

#[repr(C)]
pub struct MantlePermissionApi {
    pub structSize: u32,
    pub registerPermission: *const c_void,
    pub unregisterPermission: Option<extern "C" fn(node: *const c_char) -> bool>,
    pub hasPermission:
        Option<extern "C" fn(nameOrXuid: *const c_char, permission: *const c_char) -> bool>,
    pub getPermissionValue:
        Option<extern "C" fn(nameOrXuid: *const c_char, permission: *const c_char) -> MantleTriState>,
    pub isOp: Option<extern "C" fn(nameOrXuid: *const c_char) -> bool>,
    pub setOp: Option<extern "C" fn(nameOrXuid: *const c_char, isOp: bool) -> bool>,
}

#[repr(C)]
pub struct MantleSchedulerApi {
    pub structSize: u32,
    pub runTask: Option<extern "C" fn(cb: MantleTaskCallback, userData: *mut c_void) -> bool>,
    pub runTaskLater:
        Option<extern "C" fn(delayTicks: u64, cb: MantleTaskCallback, userData: *mut c_void) -> u64>,
    pub runTaskTimer: Option<
        extern "C" fn(
            delayTicks: u64,
            intervalTicks: u64,
            cb: MantleTaskCallback,
            userData: *mut c_void,
        ) -> u64,
    >,
    pub cancelTask: Option<extern "C" fn(taskId: u64) -> bool>,
    pub runTaskAsync: Option<extern "C" fn(cb: MantleTaskCallback, userData: *mut c_void) -> u64>,
    pub isPrimaryThread: Option<extern "C" fn() -> bool>,
}

#[repr(C)]
pub struct MantlePlayerApi {
    pub structSize: u32,
    pub getState:
        Option<extern "C" fn(nameOrXuid: *const c_char, outState: *mut MantlePlayerState) -> bool>,
    pub getNetworkInfo: *const c_void,
    pub getMovementFlags: *const c_void,
    pub getOnlinePlayers:
        Option<extern "C" fn(outArray: *mut MantlePlayerState, maxCount: usize) -> usize>,
    pub sendMessage:
        Option<extern "C" fn(playerName: *const c_char, message: *const c_char) -> bool>,
    pub sendActionBar:
        Option<extern "C" fn(playerName: *const c_char, message: *const c_char) -> bool>,
    pub sendTitle: Option<
        extern "C" fn(
            playerName: *const c_char,
            title: *const c_char,
            subtitle: *const c_char,
            fadeInTicks: c_int,
            stayTicks: c_int,
            fadeOutTicks: c_int,
        ) -> bool,
    >,
    pub sendToast: Option<
        extern "C" fn(
            playerName: *const c_char,
            title: *const c_char,
            body: *const c_char,
        ) -> bool,
    >,
    pub teleport: Option<
        extern "C" fn(
            playerName: *const c_char,
            dimension: *const c_char,
            x: c_double,
            y: c_double,
            z: c_double,
            yaw: c_float,
            pitch: c_float,
        ) -> bool,
    >,
    pub kick: Option<extern "C" fn(playerName: *const c_char, reason: *const c_char) -> bool>,
    pub transfer: Option<
        extern "C" fn(playerName: *const c_char, host: *const c_char, port: u16) -> bool,
    >,
    pub setGamemode:
        Option<extern "C" fn(playerName: *const c_char, gamemode: MantleGamemode) -> bool>,
    pub setHealth: Option<extern "C" fn(playerName: *const c_char, health: c_float) -> bool>,
    pub setFlight: Option<
        extern "C" fn(playerName: *const c_char, allowFlight: bool, isFlying: bool) -> bool,
    >,
}

#[repr(C)]
pub struct MantleWorldApi {
    pub structSize: u32,
    pub isNativeBlockAccessAvailable: Option<extern "C" fn() -> bool>,
    pub getBlockSync: Option<
        extern "C" fn(
            dimension: *const c_char,
            x: i32,
            y: i32,
            z: i32,
            outBlockId: *mut c_char,
            outBufSize: usize,
        ) -> bool,
    >,
    pub setBlockSync: Option<
        extern "C" fn(
            dimension: *const c_char,
            x: i32,
            y: i32,
            z: i32,
            blockId: *const c_char,
        ) -> bool,
    >,
    pub fillBlocksSync: *const c_void,
    pub queryBlockAsync: *const c_void,
    pub isNativeChunkQueryAvailable: Option<extern "C" fn() -> bool>,
    pub isChunkLoaded:
        Option<extern "C" fn(dimension: *const c_char, chunkX: i32, chunkZ: i32) -> bool>,
    pub areChunksLoaded: *const c_void,
    pub setTime: Option<extern "C" fn(timeTicks: i32) -> bool>,
}

#[repr(C)]
pub struct MantleScoreboardApi {
    pub structSize: u32,
    pub setSidebar: Option<
        extern "C" fn(
            playerName: *const c_char,
            title: *const c_char,
            lines: *const *const c_char,
            lineCount: usize,
        ) -> bool,
    >,
    pub clearSidebar: Option<extern "C" fn(playerName: *const c_char) -> bool>,
    pub queryScore: *const c_void,
    pub setScore: Option<
        extern "C" fn(objective: *const c_char, target: *const c_char, score: i32) -> bool,
    >,
    pub setBelowName:
        Option<extern "C" fn(objective: *const c_char, displayName: *const c_char) -> bool>,
    pub clearBelowName: Option<extern "C" fn() -> bool>,
    pub setListScore: Option<
        extern "C" fn(
            objective: *const c_char,
            displayName: *const c_char,
            ascending: bool,
        ) -> bool,
    >,
    pub createObjective:
        Option<extern "C" fn(objective: *const c_char, displayName: *const c_char) -> bool>,
    pub removeObjective: Option<extern "C" fn(objective: *const c_char) -> bool>,
}

#[repr(C)]
pub struct MantleDiagnosticsApi {
    pub structSize: u32,
    pub getStats: Option<extern "C" fn(outStats: *mut MantleStatsSnapshot)>,
    pub triggerMemoryTrim: Option<extern "C" fn() -> bool>,
    pub onMsptWarn: *const c_void,
    pub getLatestWorldJson: Option<extern "C" fn(outBuf: *mut c_char, bufSize: usize) -> usize>,
    pub setServerMotd:
        Option<extern "C" fn(motd: *const c_char, subMotd: *const c_char) -> bool>,
    pub setMaxPlayers: Option<extern "C" fn(maxPlayers: i32) -> bool>,
    pub getPluginDataDir: Option<
        extern "C" fn(
            pluginName: *const c_char,
            outBuf: *mut c_char,
            bufSize: usize,
        ) -> *const c_char,
    >,
    pub isNativePreDamageAvailable: Option<extern "C" fn() -> bool>,
    pub isNativePreLoginAvailable: Option<extern "C" fn() -> bool>,
    pub isNativeAntiDupeAvailable: Option<extern "C" fn() -> bool>,
    pub isApiDebugEnabled: Option<extern "C" fn() -> bool>,
}

#[repr(C)]
pub struct MantleStorageApi {
    pub structSize: u32,
    pub setProperty: Option<
        extern "C" fn(
            scope: MantleStorageScope,
            targetId: *const c_char,
            key: *const c_char,
            value: *const c_char,
        ) -> bool,
    >,
    pub getProperty: Option<
        extern "C" fn(
            scope: MantleStorageScope,
            targetId: *const c_char,
            key: *const c_char,
            outBuf: *mut c_char,
            bufSize: usize,
        ) -> bool,
    >,
    pub removeProperty: Option<
        extern "C" fn(
            scope: MantleStorageScope,
            targetId: *const c_char,
            key: *const c_char,
        ) -> bool,
    >,
    pub hasProperty: Option<
        extern "C" fn(
            scope: MantleStorageScope,
            targetId: *const c_char,
            key: *const c_char,
        ) -> bool,
    >,
}

#[repr(C)]
pub struct MantlePackApi {
    pub structSize: u32,
    pub getInstalledPacks: *const c_void,
    pub isPackActive: Option<extern "C" fn(uuid: *const c_char) -> bool>,
    pub isTexturePackRequired: Option<extern "C" fn() -> bool>,
    pub getPluginPackStatus:
        Option<extern "C" fn(pluginName: *const c_char) -> MantlePluginPackStatus>,
    pub getPluginPackUuids: Option<
        extern "C" fn(
            pluginName: *const c_char,
            outRpUuid: *mut c_char,
            rpCap: usize,
            outBpUuid: *mut c_char,
            bpCap: usize,
        ) -> bool,
    >,
}

/// Domain #25: Native World Generation & Mega-Structure API (`ctx->worldGen`)
#[repr(C)]
pub struct MantleWorldGenApi {
    pub structSize: u32,
    pub isNativeWorldGenAvailable: Option<extern "C" fn() -> bool>,
    pub getStats: Option<extern "C" fn(outStats: *mut c_void) -> bool>,
    pub resolveBlockHandle: Option<extern "C" fn(blockId: *const c_char, statesJson: *const c_char) -> u32>,
    pub getBlockIdFromHandle: Option<extern "C" fn(handle: u32, outBuf: *mut c_char, bufSize: usize) -> usize>,
    pub resolveBiomeHandle: Option<extern "C" fn(biomeId: *const c_char) -> u16>,
    pub getBiomeIdFromHandle: Option<extern "C" fn(handle: u16, outBuf: *mut c_char, bufSize: usize) -> usize>,
    pub getBuiltinBlocks: Option<extern "C" fn(outBlocks: *mut c_void) -> bool>,
    pub registerGenerator: Option<extern "C" fn(desc: *const c_void) -> u64>,
    pub unregisterGenerator: Option<extern "C" fn(generatorId: u64) -> bool>,
    pub getRegisteredGeneratorCount: Option<extern "C" fn(optionalDimension: *const c_char) -> usize>,
    pub loadStructureTemplateFromFile: Option<extern "C" fn(name: *const c_char, filePath: *const c_char, format: i32) -> u64>,
    pub loadStructureTemplateFromBytes: Option<extern "C" fn(name: *const c_char, data: *const u8, len: usize, format: i32) -> u64>,
    pub createStructureTemplate: Option<extern "C" fn(name: *const c_char, sx: i32, sy: i32, sz: i32) -> u64>,
    pub setStructureTemplateBlock: Option<extern "C" fn(templateId: u64, x: i32, y: i32, z: i32, block: u32) -> bool>,
    pub setStructureTemplateBlockEntity: Option<extern "C" fn(templateId: u64, x: i32, y: i32, z: i32, nbtBase64: *const c_char) -> bool>,
    pub unregisterStructureTemplate: Option<extern "C" fn(templateId: u64) -> bool>,
    pub getStructureTemplateSize: Option<extern "C" fn(templateId: u64, outX: *mut i32, outY: *mut i32, outZ: *mut i32) -> bool>,
    pub planStructurePlacement: Option<extern "C" fn(dimension: *const c_char, structureTypeId: *const c_char, templateId: u64, opts: *const c_void) -> u64>,
    pub cancelStructurePlacement: Option<extern "C" fn(placementId: u64) -> bool>,
    pub computeStructureGrid: Option<extern "C" fn(worldSeed: i64, salt: u32, spacing: i32, separation: i32, cx: i32, cz: i32, outCx: *mut i32, outCz: *mut i32) -> bool>,
    pub registerCustomStructureType: Option<extern "C" fn(structureTypeId: *const c_char, displayName: *const c_char) -> bool>,
    pub locateCustomStructure: Option<extern "C" fn(dimension: *const c_char, structureTypeId: *const c_char, ox: i32, oz: i32, maxRadius: i32, outX: *mut i32, outY: *mut i32, outZ: *mut i32) -> bool>,
}

/// Domain #26: Pure C++17 Cryptography, Hashing, Base64, CSPRNG & UUID v4 (`ctx->crypto`)
#[repr(C)]
pub struct MantleCryptoApi {
    pub structSize: u32,
    pub sha256: Option<extern "C" fn(data: *const u8, len: usize, outDigest32: *mut u8) -> bool>,
    pub sha256Hex: Option<extern "C" fn(data: *const u8, len: usize, outBuf: *mut c_char, bufSize: usize) -> usize>,
    pub hmacSha256: Option<extern "C" fn(key: *const u8, keyLen: usize, data: *const u8, dataLen: usize, outDigest32: *mut u8) -> bool>,
    pub hmacSha256Hex: Option<extern "C" fn(key: *const u8, keyLen: usize, data: *const u8, dataLen: usize, outBuf: *mut c_char, bufSize: usize) -> usize>,
    pub verifyHmacSha256: Option<extern "C" fn(data: *const u8, dataLen: usize, secret: *const c_char, expectedHexSignature: *const c_char) -> bool>,
    pub constantTimeEquals: Option<extern "C" fn(a: *const u8, aLen: usize, b: *const u8, bLen: usize) -> bool>,
    pub base64Encode: Option<extern "C" fn(data: *const u8, len: usize, outBuf: *mut c_char, bufSize: usize) -> usize>,
    pub base64Decode: Option<extern "C" fn(encoded: *const c_char, encodedLen: usize, outBuf: *mut u8, bufSize: usize) -> usize>,
    pub randomBytes: Option<extern "C" fn(outBuf: *mut u8, len: usize) -> bool>,
    pub generateUuidV4: Option<extern "C" fn(outUuid37: *mut c_char) -> bool>,
    pub base64UrlEncode: Option<extern "C" fn(data: *const u8, len: usize, outBuf: *mut c_char, bufSize: usize) -> usize>,
    pub base64UrlDecode: Option<extern "C" fn(encoded: *const c_char, encodedLen: usize, outBuf: *mut u8, bufSize: usize) -> usize>,
    pub hexEncode: Option<extern "C" fn(data: *const u8, len: usize, outBuf: *mut c_char, bufSize: usize) -> usize>,
    pub hexDecode: Option<extern "C" fn(hex: *const c_char, hexLen: usize, outBuf: *mut u8, bufSize: usize) -> usize>,
    pub pbkdf2Sha256: Option<extern "C" fn(password: *const u8, passwordLen: usize, salt: *const u8, saltLen: usize, iterations: u32, outKey: *mut u8, keyLen: usize) -> bool>,
}

/// Domain #27: Pure C++17 Bedrock Little-Endian NBT & JSON Compound Engine (`ctx->nbt`)
#[repr(C)]
pub struct MantleNbtApi {
    pub structSize: u32,
    pub createCompound: Option<extern "C" fn() -> u64>,
    pub parseBinary: Option<extern "C" fn(data: *const u8, len: usize) -> u64>,
    pub parseJson: Option<extern "C" fn(jsonStr: *const c_char) -> u64>,
    pub serializeBinary: Option<extern "C" fn(handle: u64, outBuf: *mut u8, bufSize: usize) -> usize>,
    pub toJson: Option<extern "C" fn(handle: u64, outBuf: *mut c_char, bufSize: usize) -> usize>,
    pub destroy: Option<extern "C" fn(handle: u64) -> bool>,
    pub hasKey: Option<extern "C" fn(handle: u64, key: *const c_char) -> bool>,
    pub removeKey: Option<extern "C" fn(handle: u64, key: *const c_char) -> bool>,
    pub getKeyCount: Option<extern "C" fn(handle: u64) -> usize>,
    pub setInt: Option<extern "C" fn(handle: u64, key: *const c_char, value: i64) -> bool>,
    pub getInt: Option<extern "C" fn(handle: u64, key: *const c_char, defaultValue: i64) -> i64>,
    pub setDouble: Option<extern "C" fn(handle: u64, key: *const c_char, value: f64) -> bool>,
    pub getDouble: Option<extern "C" fn(handle: u64, key: *const c_char, defaultValue: f64) -> f64>,
    pub setString: Option<extern "C" fn(handle: u64, key: *const c_char, value: *const c_char) -> bool>,
    pub getString: Option<extern "C" fn(handle: u64, key: *const c_char, outBuf: *mut c_char, bufSize: usize) -> usize>,
    pub clearPluginTags: Option<extern "C" fn(pluginName: *const c_char) -> usize>,
    pub listKeys: Option<extern "C" fn(handle: u64, cb: Option<extern "C" fn(*const c_char, *mut c_void)>, userData: *mut c_void) -> usize>,
    pub getTagType: Option<extern "C" fn(handle: u64, key: *const c_char) -> i32>,
    pub setBool: Option<extern "C" fn(handle: u64, key: *const c_char, value: bool) -> bool>,
    pub getBool: Option<extern "C" fn(handle: u64, key: *const c_char, defaultValue: bool) -> bool>,
    pub setByteArray: Option<extern "C" fn(handle: u64, key: *const c_char, data: *const u8, len: usize) -> bool>,
    pub getByteArray: Option<extern "C" fn(handle: u64, key: *const c_char, outBuf: *mut u8, bufSize: usize) -> usize>,
    pub setCompound: Option<extern "C" fn(handle: u64, key: *const c_char, childHandle: u64) -> bool>,
    pub getCompound: Option<extern "C" fn(handle: u64, key: *const c_char) -> u64>,
}

/// Root `MantleServerContext` (all 27 modular domains, MantleAPI v1).
#[repr(C)]
pub struct MantleServerContext {
    pub apiVersion: u32,
    pub structSize: u32,
    pub mantleVersion: *const c_char,
    pub logger: *const MantleLoggerApi,
    pub events: *const MantleEventApi,
    pub commands: *const MantleCommandApi,
    pub permissions: *const MantlePermissionApi,
    pub services: *const c_void,
    pub scheduler: *const MantleSchedulerApi,
    pub players: *const MantlePlayerApi,
    pub worlds: *const MantleWorldApi,
    pub entities: *const c_void,
    pub ui: *const c_void,
    pub scoreboard: *const MantleScoreboardApi,
    pub messenger: *const c_void,
    pub diagnostics: *const MantleDiagnosticsApi,
    pub unsafe_api: *const c_void,
    pub storage: *const MantleStorageApi,
    pub packets: *const c_void,
    pub plugins: *const c_void,
    pub recipes: *const c_void,
    pub text: *const c_void,
    pub http: *const c_void,
    pub database: *const c_void,
    pub websocket: *const c_void,
    pub httpServer: *const c_void,
    pub packs: *const MantlePackApi,
    pub worldGen: *const MantleWorldGenApi,
    pub crypto: *const MantleCryptoApi,
    pub nbt: *const MantleNbtApi,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleBlockPos {
    pub x: i32,
    pub y: i32,
    pub z: i32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleBlockSample {
    pub structSize: u32,
    pub x: i32,
    pub y: i32,
    pub z: i32,
    pub blockId: [c_char; 64],
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleBanInfo {
    pub structSize: u32,
    pub target: [c_char; 64],
    pub reason: [c_char; 256],
    pub source: [c_char; 64],
    pub createdAtEpochSec: i64,
    pub expiresAtEpochSec: i64,
    pub isIpBan: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantlePermissionContext {
    pub structSize: u32,
    pub dimension: *const c_char,
    pub gamemode: i32,
    pub contextJson: *const c_char,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantlePermissionChangeEvent {
    pub structSize: u32,
    pub playerName: *const c_char,
    pub xuid: *const c_char,
    pub permission: *const c_char,
    pub oldValue: i32,
    pub newValue: i32,
    pub source: *const c_char,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantlePlayerOpChangeEvent {
    pub structSize: u32,
    pub playerName: *const c_char,
    pub xuid: *const c_char,
    pub wasOp: bool,
    pub isOp: bool,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleTeamOptions {
    pub structSize: u32,
    pub color: i32,
    pub nametagVisibility: i32,
    pub collisionRule: i32,
    pub seeFriendlyInvisibles: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleSidebarEntry {
    pub structSize: u32,
    pub text: *const c_char,
    pub score: i32,
}

pub type MantleClickType = i32;
pub const MANTLE_CLICK_LEFT: MantleClickType = 0;
pub const MANTLE_CLICK_RIGHT: MantleClickType = 1;
pub const MANTLE_CLICK_SHIFT_LEFT: MantleClickType = 2;
pub const MANTLE_CLICK_SHIFT_RIGHT: MantleClickType = 3;
pub const MANTLE_CLICK_MIDDLE: MantleClickType = 4;
pub const MANTLE_CLICK_DROP: MantleClickType = 5;
pub const MANTLE_CLICK_DOUBLE: MantleClickType = 6;
pub const MANTLE_CLICK_UNKNOWN: MantleClickType = 99;

pub type MantleFakeEntityAction = i32;
pub const MANTLE_FAKE_INTERACT: MantleFakeEntityAction = 0;
pub const MANTLE_FAKE_ATTACK: MantleFakeEntityAction = 1;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleFakeEntityInteractEvent {
    pub structSize: u32,
    pub playerName: *const c_char,
    pub xuid: *const c_char,
    pub fakeEntityId: i64,
    pub actionType: i32,
    pub cancelled: bool,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleFakePlayerConfig {
    pub structSize: u32,
    pub nameTag: *const c_char,
    pub skinId: *const c_char,
    pub skinDataBase64: *const c_char,
    pub capeDataBase64: *const c_char,
    pub geometryName: *const c_char,
    pub geometryJson: *const c_char,
    pub scale: c_float,
}

pub type MantleBlockUpdateFlags = i32;
pub const MANTLE_BLOCK_UPDATE_NONE: MantleBlockUpdateFlags = 0;
pub const MANTLE_BLOCK_UPDATE_NEIGHBORS: MantleBlockUpdateFlags = 1;
pub const MANTLE_BLOCK_UPDATE_CLIENTS: MantleBlockUpdateFlags = 2;
pub const MANTLE_BLOCK_UPDATE_ALL: MantleBlockUpdateFlags = 3;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleBlockExplodeEvent {
    pub structSize: u32,
    pub dimension: *const c_char,
    pub x: i32,
    pub y: i32,
    pub z: i32,
    pub blockId: *const c_char,
    pub yield_val: c_float,
    pub cancelled: bool,
}

pub type MantleFakeEntityFlags = u32;
pub const MANTLE_FAKE_FLAG_NONE: MantleFakeEntityFlags = 0;
pub const MANTLE_FAKE_FLAG_ON_FIRE: MantleFakeEntityFlags = 1 << 0;
pub const MANTLE_FAKE_FLAG_SNEAKING: MantleFakeEntityFlags = 1 << 1;
pub const MANTLE_FAKE_FLAG_INVISIBLE: MantleFakeEntityFlags = 1 << 2;
pub const MANTLE_FAKE_FLAG_BABY: MantleFakeEntityFlags = 1 << 3;
pub const MANTLE_FAKE_FLAG_GLOWING: MantleFakeEntityFlags = 1 << 4;

pub type MantleBossBarOverlay = i32;
pub const MANTLE_BOSSBAR_OVERLAY_PROGRESS: MantleBossBarOverlay = 0;
pub const MANTLE_BOSSBAR_OVERLAY_NOTCHED_6: MantleBossBarOverlay = 1;
pub const MANTLE_BOSSBAR_OVERLAY_NOTCHED_10: MantleBossBarOverlay = 2;
pub const MANTLE_BOSSBAR_OVERLAY_NOTCHED_12: MantleBossBarOverlay = 3;
pub const MANTLE_BOSSBAR_OVERLAY_NOTCHED_20: MantleBossBarOverlay = 4;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleOfflinePlayerState {
    pub structSize: u32,
    pub gameMode: i32,
    pub xpLevel: i32,
    pub xpProgress: c_float,
    pub respawnDimension: [c_char; 64],
    pub respawnX: c_double,
    pub respawnY: c_double,
    pub respawnZ: c_double,
    pub hasRespawnPos: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleBlockStateSample {
    pub structSize: u32,
    pub x: i32,
    pub y: i32,
    pub z: i32,
    pub blockId: [c_char; 64],
    pub statesJson: [c_char; 256],
    pub extraBlockId: [c_char; 64],
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleFloatingTextInfo {
    pub structSize: u32,
    pub holoId: i64,
    pub dimension: [c_char; 64],
    pub x: c_double,
    pub y: c_double,
    pub z: c_double,
    pub text: [c_char; 512],
    pub ownerPlugin: [c_char; 64],
    pub visible: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleContextualPermissionProvider {
    pub structSize: u32,
    pub providerName: *const c_char,
    pub priority: i32,
    pub checkPermissionInContext: Option<
        unsafe extern "C" fn(
            nameOrXuid: *const c_char,
            xuid: *const c_char,
            permission: *const c_char,
            ctx: *const c_void,
            userData: *mut c_void,
        ) -> MantleTriState,
    >,
    pub isOperator: Option<
        unsafe extern "C" fn(
            nameOrXuid: *const c_char,
            xuid: *const c_char,
            userData: *mut c_void,
        ) -> MantleTriState,
    >,
    pub onPermissionRegistered:
        Option<unsafe extern "C" fn(def: *const c_void, userData: *mut c_void)>,
    pub userData: *mut c_void,
}

pub type MantleAnvilInputCallback = Option<
    unsafe extern "C" fn(
        sessionId: u64,
        playerName: *const c_char,
        submittedText: *const c_char,
        cancelled: bool,
        userData: *mut c_void,
    ),
>;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MantleFakeEntityInfo {
    pub structSize: u32,
    pub fakeEntityId: i64,
    pub viewerPlayer: [c_char; 64],
    pub entityTypeId: [c_char; 64],
    pub nameTag: [c_char; 256],
    pub ownerPlugin: [c_char; 64],
    pub x: c_double,
    pub y: c_double,
    pub z: c_double,
    pub yaw: c_float,
    pub pitch: c_float,
    pub headYaw: c_float,
    pub scale: c_float,
    pub poseId: i32,
    pub flagsMask: u32,
    pub passengerFakeId: i64,
    pub isFakePlayer: u8,
    pub viewerCount: u32,
}
