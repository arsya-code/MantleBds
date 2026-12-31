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
            setVanillaCommandPermission(cmdName: string, permission: string, denyMessage?: string): boolean;
            unregisterVanillaCommand(cmdName: string): boolean;
        };
        readonly players: {
            sendMessage(playerName: string, message: string): boolean;
            sendActionBar(playerName: string, message: string): boolean;
            kick(playerName: string, reason: string): boolean;
            getOnlinePlayers(): PlayerState[];
            canSeePlayer(viewerPlayer: string, targetPlayer: string): boolean;
            canSeeEntity(viewerPlayer: string, entityUniqueId: number): boolean;
            isPlayerListed(targetPlayer: string, viewerPlayer: string): boolean;
            getKnownPlayers(): string[];
            setNameTagFor(targetPlayer: string, viewerPlayer: string, nameTag: string): boolean;
            clearNameTagFor(targetPlayer: string, viewerPlayer: string): boolean;
            getNameTagFor(targetPlayer: string, viewerPlayer: string): string;
            setInventoryHidden(playerName: string, hidden: boolean): boolean;
            isInventoryHidden(playerName: string): boolean;
            clearEnderChest(playerName: string): boolean;
            hasPendingOfflineInventory(nameOrXuid: string): boolean;
            getUuidByName(playerName: string): string;
            getNameByUuid(uuid: string): string;
            getXuidByUuid(uuid: string): string;
            unbanIp(ipAddress: string): boolean;
            getItemMaxDurability(itemId: string): number;
            isOnline(nameOrXuid: string): boolean;
            getOnlinePlayerCount(): number;
            getViewDistance(playerName: string): number;
            getScale(playerName: string): number;
            isImmobile(playerName: string): boolean;
            isInvisible(playerName: string): boolean;
            isSleepingIgnored(playerName: string): boolean;
            isPlayerVisualFire(playerName: string): boolean;
            addTag(playerName: string, tag: string): boolean;
            removeTag(playerName: string, tag: string): boolean;
            hasTag(playerName: string, tag: string): boolean;
            setVelocity(playerName: string, vx: number, vy: number, vz: number): boolean;
            setRotation(playerName: string, yaw: number, pitch: number): boolean;
            damage(playerName: string, amount: number, cause?: string, attackerName?: string): boolean;
            kill(playerName: string): boolean;
            setOnFire(playerName: string, seconds: number, useEffects?: boolean): boolean;
            extinguishFire(playerName: string): boolean;
            kickAll(reason?: string): number;
            transferAll(host: string, port: number): number;
        };
        readonly permissions: {
            hasPermissionInContext(nameOrXuid: string, permission: string, dimension?: string, gamemode?: number, contextJson?: string): boolean;
        };
        readonly scoreboard: {
            setScore(objective: string, target: string, score: number): boolean;
            setTeamPrefix(teamName: string, prefix: string): boolean;
            setTeamSuffix(teamName: string, suffix: string): boolean;
            setTeamFriendlyFire(teamName: string, friendlyFire: boolean): boolean;
            updateSidebarTitle(playerName: string, newTitle: string): boolean;
            setBelowNameFor(viewerPlayer: string, objective: string, displayName: string): boolean;
            clearBelowNameFor(viewerPlayer: string): boolean;
            setListScoreFor(viewerPlayer: string, objective: string, displayName: string, ascending?: boolean): boolean;
            clearListScoreFor(viewerPlayer: string): boolean;
        };
        readonly ui: {
            getOpenVirtualChestId(playerName: string): number;
            isVirtualChestOpen(playerName: string): boolean;
            hasBossBar(playerName: string, barId: string): boolean;
            setBossBarOverlay(playerName: string, barId: string, overlay: number): boolean;
            openPlayerArmorView(viewerPlayer: string, targetPlayer: string, readOnly?: boolean): number;
        };
        readonly services: {
            getServiceLeaseCount(serviceName?: string): number;
        };
        readonly entities: {
            setFloatingTextScale(holoId: number, scale: number): boolean;
            setFloatingTextClickable(holoId: number, hitboxWidth: number, hitboxHeight: number): boolean;
        };
        readonly diagnostics: {
            getStats(): StatsSnapshot;
        };
        readonly events: {
            onPlayerJoin(handler: (ev: PlayerJoinEvent) => void): number;
            onPlayerChat(handler: (ev: PlayerChatEvent) => void): number;
            deferPreLogin(playerName: string, timeoutMs?: number): number;
            completePreLogin(token: number, allow: boolean, kickReason?: string): boolean;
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
            base64UrlEncode(data: string | Uint8Array): string;
            base64UrlDecode(encoded: string): Uint8Array;
            hexEncode(data: string | Uint8Array): string;
            hexDecode(hex: string): Uint8Array;
            pbkdf2Sha256(password: string | Uint8Array, salt: string | Uint8Array, iterations: number, keyLen: number): Uint8Array;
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
            listKeys(handle: number): string[];
            getTagType(handle: number, key: string): number;
            setBool(handle: number, key: string, value: boolean): boolean;
            getBool(handle: number, key: string, defaultValue?: boolean): boolean;
            setByteArray(handle: number, key: string, data: Uint8Array): boolean;
            getByteArray(handle: number, key: string): Uint8Array;
            setCompound(handle: number, key: string, childHandle: number): boolean;
            getCompound(handle: number, key: string): number;
        };
    }
}

declare const mantle: Mantle.MantleGlobal;
