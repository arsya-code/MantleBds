// Official TypeScript definitions for MantleJS (MantleAPI v1)

declare namespace Mantle {
    export interface PlayerState {
        name: string;
        xuid: string;
        dimension: string;
        x: number;
        y: number;
        z: number;
        health: number;
    }

    export interface StatsSnapshot {
        tps: number;
        currentMspt: number;
        averageMspt: number;
        ramRssMb: number;
        totalTicks: number;
    }

    export interface PlayerJoinEvent {
        playerName: string;
        xuid: string;
    }

    export interface PlayerChatEvent {
        senderName: string;
        message: string;
        cancelled: boolean;
    }

    export interface MantleGlobal {
        readonly version: string;
        readonly logger: {
            info(message: string): void;
            warn(message: string): void;
            error(message: string): void;
            debug(message: string): void;
        };
        readonly commands: {
            dispatch(command: string, silent?: boolean): boolean;
            registerConsole(name: string, description: string, handler: (rawArgs: string) => void): boolean;
            registerChat(name: string, description: string, handler: (playerName: string, args: string) => void): boolean;
        };
        readonly players: {
            sendMessage(playerName: string, message: string): boolean;
            sendActionBar(playerName: string, message: string): boolean;
            kick(playerName: string, reason: string): boolean;
            getOnlinePlayers(): PlayerState[];
        };
        readonly scoreboard: {
            setScore(objective: string, target: string, score: number): boolean;
        };
        readonly diagnostics: {
            getStats(): StatsSnapshot;
        };
        readonly events: {
            onPlayerJoin(handler: (ev: PlayerJoinEvent) => void): number;
            onPlayerChat(handler: (ev: PlayerChatEvent) => void): number;
        };
        readonly storage: {
            setWorld(key: string, value: string): boolean;
            getWorld(key: string): string | null;
        };
        readonly worldGen: {
            isNativeAvailable(): boolean;
            resolveBlock(blockId: string, statesJson?: string): number;
            resolveBiome(biomeId: string): number;
            loadStructureFile(name: string, filePath: string, format?: number): number;
            planStructurePlacement(dimension: string, structureTypeId: string, templateId: number, x: number, y: number, z: number, rotationDeg?: number): number;
            locateCustomStructure(dimension: string, structureTypeId: string, originX: number, originZ: number, maxRadius?: number): { x: number; y: number; z: number } | null;
        };
        readonly crypto: {
            sha256Hex(data: string | Uint8Array): string;
            hmacSha256Hex(key: string | Uint8Array, data: string | Uint8Array): string;
            verifyHmacSha256(data: string | Uint8Array, secret: string, expectedHex: string): boolean;
            base64Encode(data: string | Uint8Array): string;
            base64Decode(encoded: string): Uint8Array;
            generateUuidV4(): string;
        };
        readonly nbt: {
            createCompound(): number;
            parseBinary(data: Uint8Array): number;
            parseJson(jsonStr: string): number;
            serializeBinary(handle: number): Uint8Array;
            toJson(handle: number): string;
            destroy(handle: number): boolean;
            hasKey(handle: number, key: string): boolean;
            removeKey(handle: number, key: string): boolean;
            getKeyCount(handle: number): number;
            setInt(handle: number, key: string, value: number): boolean;
            getInt(handle: number, key: string, defaultValue?: number): number;
            setDouble(handle: number, key: string, value: number): boolean;
            getDouble(handle: number, key: string, defaultValue?: number): number;
            setString(handle: number, key: string, value: string): boolean;
            getString(handle: number, key: string): string;
        };
    }
}

declare const mantle: Mantle.MantleGlobal;
