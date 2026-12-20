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
    }
}

declare const mantle: Mantle.MantleGlobal;
