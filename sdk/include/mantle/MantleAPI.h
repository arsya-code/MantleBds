#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Baseline bersih MantleAPI v1 (Paper-Style Modular C ABI)
#define MANTLE_API_VERSION 1

// ============================================================================
// 1. Enums Dasar
// ============================================================================

typedef enum MantleZone {
    MANTLE_ZONE_GREEN  = 0,
    MANTLE_ZONE_YELLOW = 1,
    MANTLE_ZONE_RED    = 2
} MantleZone;

typedef enum MantleEventPriority {
    MANTLE_PRIORITY_LOWEST  = 0,
    MANTLE_PRIORITY_LOW     = 1,
    MANTLE_PRIORITY_NORMAL  = 2,
    MANTLE_PRIORITY_HIGH    = 3,
    MANTLE_PRIORITY_HIGHEST = 4,
    MANTLE_PRIORITY_MONITOR = 5
} MantleEventPriority;

typedef enum MantleServicePriority {
    MANTLE_SERVICE_LOWEST  = 0,
    MANTLE_SERVICE_LOW     = 1,
    MANTLE_SERVICE_NORMAL  = 2,
    MANTLE_SERVICE_HIGH    = 3,
    MANTLE_SERVICE_HIGHEST = 4
} MantleServicePriority;

typedef enum MantlePermDefault {
    MANTLE_PERM_DEFAULT_FALSE  = 0, // Ditolak secara default (bahkan OP harus diberi eksplisit)
    MANTLE_PERM_DEFAULT_TRUE   = 1, // Diizinkan untuk semua player secara default
    MANTLE_PERM_DEFAULT_OP     = 2, // Diizinkan hanya untuk Operator (permissions.json / op)
    MANTLE_PERM_DEFAULT_NOT_OP = 3  // Diizinkan hanya untuk non-Operator secara default
} MantlePermDefault;

typedef enum MantleTriState {
    MANTLE_TRISTATE_UNDEFINED = -1, // Tidak diatur -> fallback ke provider berikutnya / default node
    MANTLE_TRISTATE_FALSE     = 0,  // Ditolak secara eksplisit
    MANTLE_TRISTATE_TRUE      = 1   // Diizinkan secara eksplisit
} MantleTriState;

typedef enum MantleCmdParamType {
    MANTLE_CMD_PARAM_ENUM            = 0, // Fixed enum (subcommand literal / pilihan tetap)
    MANTLE_CMD_PARAM_SOFT_ENUM       = 1, // Dynamic enum (bisa di-update runtime, mis. daftar group)
    MANTLE_CMD_PARAM_PLAYER_SELECTOR = 2, // Target player online (@s, @p, @a, gamertag)
    MANTLE_CMD_PARAM_ENTITY_SELECTOR = 3, // Target entity
    MANTLE_CMD_PARAM_STRING          = 4, // Single token string / quoted string
    MANTLE_CMD_PARAM_INT             = 5, // Integer 32-bit
    MANTLE_CMD_PARAM_FLOAT           = 6, // Float 32-bit
    MANTLE_CMD_PARAM_BOOL            = 7, // true / false
    MANTLE_CMD_PARAM_BLOCK_POS       = 8, // x y z (~ ~ ~)
    MANTLE_CMD_PARAM_RAW_TEXT        = 9  // Sisa baris teks (message / greedy string)
} MantleCmdParamType;

typedef enum MantleCmdPermLevel {
    MANTLE_CMD_PERM_ANY            = 0, // Semua player bisa melihat & mengetik (auth dicek Permission API)
    MANTLE_CMD_PERM_GAME_DIRECTORS = 1, // Operator / GameDirector
    MANTLE_CMD_PERM_ADMIN          = 2,
    MANTLE_CMD_PERM_HOST           = 3,
    MANTLE_CMD_PERM_OWNER          = 4
} MantleCmdPermLevel;

typedef enum MantleGamemode {
    MANTLE_GAMEMODE_SURVIVAL  = 0,
    MANTLE_GAMEMODE_CREATIVE  = 1,
    MANTLE_GAMEMODE_ADVENTURE = 2,
    MANTLE_GAMEMODE_SPECTATOR = 3,
    MANTLE_GAMEMODE_UNKNOWN   = -1
} MantleGamemode;

typedef enum MantleDeviceOS {
    MANTLE_OS_UNKNOWN     = 0,
    MANTLE_OS_ANDROID     = 1,
    MANTLE_OS_IOS         = 2,
    MANTLE_OS_OSX         = 3,
    MANTLE_OS_FIREOS      = 4,
    MANTLE_OS_GEARVR      = 5,
    MANTLE_OS_HOLOLENS    = 6,
    MANTLE_OS_WIN10       = 7,
    MANTLE_OS_WIN32       = 8,
    MANTLE_OS_DEDICATED   = 9,
    MANTLE_OS_TVOS        = 10,
    MANTLE_OS_PLAYSTATION = 11,
    MANTLE_OS_NINTENDO    = 12,
    MANTLE_OS_XBOX        = 13,
    MANTLE_OS_WINPHONE    = 14
} MantleDeviceOS;

typedef enum MantleBossBarColor {
    MANTLE_BOSSBAR_PINK           = 0,
    MANTLE_BOSSBAR_BLUE           = 1,
    MANTLE_BOSSBAR_RED            = 2,
    MANTLE_BOSSBAR_GREEN          = 3,
    MANTLE_BOSSBAR_YELLOW         = 4,
    MANTLE_BOSSBAR_PURPLE         = 5,
    MANTLE_BOSSBAR_REBECCA_PURPLE = 6,
    MANTLE_BOSSBAR_WHITE          = 7
} MantleBossBarColor;

// ============================================================================
// 2. Metadata Plugin & Struct Data Umum
// ============================================================================

typedef struct MantlePluginInfo {
    const char*        name;
    const char*        version;
    const char*        author;
    const char*        description;
    const char* const* depend;          // Hard dependencies (wajib ada, dimuat lebih dulu)
    size_t             dependCount;
    const char* const* softDepend;      // Soft dependencies (jika ada, dimuat lebih dulu)
    size_t             softDependCount;
} MantlePluginInfo;

typedef struct MantleStatsSnapshot {
    double     currentMspt;
    double     averageMspt;
    double     tps;
    double     ramRssMb;
    uint64_t   totalTicks;
    uint64_t   aiCallsTotal;
    uint64_t   aiCallsSkipped;
    uint64_t   collisionsSkipped;
    MantleZone zone;
} MantleStatsSnapshot;

typedef struct MantleCmdParam {
    const char*        name;     // Label parameter di syntax bar (mis. "player", "node")
    MantleCmdParamType type;     // Tipe parameter untuk autocomplete client Bedrock
    const char*        enumName; // Wajib diisi jika ENUM / SOFT_ENUM; NULL untuk tipe lain
    bool               optional; // true = opsional ([param]), false = wajib (<param>)
} MantleCmdParam;

typedef struct MantleNativeCmdContext {
    const char*        senderName; // Gamertag player, atau "CONSOLE" jika DedicatedServer
    const char*        senderXuid; // XUID player (kosong "" jika console)
    bool               isConsole;  // true jika CommandOrigin == DedicatedServer
    const char*        rawCommand; // Baris perintah penuh tanpa '/' (mis. "mp user Steve info")
    const char* const* argv;       // Array token argumen (argv[0] = subcommand pertama)
    size_t             argc;       // Jumlah token pada argv
} MantleNativeCmdContext;

typedef struct MantlePermChild {
    const char* node;  // Nama permission child (case-insensitive)
    bool        value; // true = ikut izinkan, false = ikut tolak
} MantlePermChild;

typedef struct MantlePermissionDef {
    const char*            node;        // Nama node unik (mis. "essentials.fly")
    const char*            description; // Deskripsi singkat (opsional, boleh NULL)
    MantlePermDefault      defaultVal;  // Perilaku default jika tidak diatur eksplisit
    const MantlePermChild* children;    // Daftar child node opsional (inheritance)
    size_t                 childCount;
} MantlePermissionDef;

typedef struct MantlePermissionProvider {
    const char* providerName; // Nama plugin penyedia (mis. "MantlePerms")
    int32_t     priority;     // Prioritas lebih tinggi menang jika >1 provider (default 0)

    // Evaluasi permission untuk player. Kembalikan MANTLE_TRISTATE_UNDEFINED agar core
    // fallback ke provider berikutnya atau built-in engine (attachment + PermDefault + OP).
    MantleTriState (*checkPermission)(const char* nameOrXuid, const char* xuid,
                                      const char* permission, void* userData);

    // Opsional (boleh NULL): mengecek apakah player dianggap OP oleh provider.
    // Kembalikan MANTLE_TRISTATE_UNDEFINED untuk fallback ke runtime OP / permissions.json BDS.
    MantleTriState (*isOperator)(const char* nameOrXuid, const char* xuid, void* userData);

    // Opsional (boleh NULL): dipanggil setiap kali node baru didaftarkan via registerPermission().
    void (*onPermissionRegistered)(const MantlePermissionDef* def, void* userData);

    void* userData;
} MantlePermissionProvider;

typedef struct MantlePlayerState {
    char           name[64];
    char           xuid[32];
    char           dimension[32];
    double         x;
    double         y;
    double         z;
    float          yaw;
    float          pitch;
    float          health;
    float          maxHealth;
    MantleGamemode gamemode;
    char           heldItemId[64];
    bool           online;
} MantlePlayerState;

typedef struct MantlePlayerNetworkInfo {
    char    name[64];
    char    xuid[32];
    char    ipAddress[64];
    int32_t deviceOS;
    int32_t pingMs;    // -1 jika tidak tersedia
    int32_t avgPingMs; // -1 jika tidak tersedia
    bool    online;
} MantlePlayerNetworkInfo;

typedef struct MantlePlayerMovementFlags {
    bool onGround;
    bool sprinting;
    bool sneaking;
    bool gliding;
    bool swimming;
    bool flying;
    bool inWater;
    bool online;
} MantlePlayerMovementFlags;

typedef struct MantleItemEnchantment {
    const char* id;    // mis. "sharpness", "unbreaking"
    int32_t     level;
} MantleItemEnchantment;

typedef struct MantleItemStack {
    const char*                  itemId;           // mis. "minecraft:diamond_sword"
    int32_t                      count;            // >= 1
    int32_t                      data;             // aux/data value (0 untuk default)
    const char*                  nameTag;          // opsional (NULL = nama default)
    const char* const*           loreLines;        // opsional (NULL)
    size_t                       loreCount;
    const MantleItemEnchantment* enchants;         // opsional (NULL)
    size_t                       enchantCount;
    int32_t                      durabilityDamage; // 0 = durabilitas penuh
    bool                         keepOnDeath;      // true = item tidak hilang saat mati
    const char*                  lockMode;         // NULL | "slot" | "inventory"
} MantleItemStack;

typedef struct MantleActionFormButton {
    const char* text;
    const char* iconPath; // NULL atau "" = tanpa ikon (mis. "textures/items/diamond")
} MantleActionFormButton;

typedef struct MantleAntiXrayConfig {
    bool               enabled;
    int32_t            mode;             // 1 = hide buried ores, 2 = fake ore noise
    const char* const* hiddenBlockIds;   // NULL = default vanilla ores
    size_t             hiddenBlockCount;
} MantleAntiXrayConfig;

// ============================================================================
// 3. Struct Event Seragam (Paper-Style)
// ============================================================================

typedef struct MantleTickEvent {
    uint64_t tickCount;
    double   lastMspt;
} MantleTickEvent;

typedef struct MantlePlayerJoinEvent {
    const char* playerName;
    const char* xuid;
} MantlePlayerJoinEvent;

typedef struct MantlePlayerQuitEvent {
    const char* playerName;
    const char* xuid;
} MantlePlayerQuitEvent;

typedef struct MantlePlayerRespawnEvent {
    const char* playerName;
    const char* xuid;
} MantlePlayerRespawnEvent;

typedef struct MantlePlayerPreLoginEvent {
    const char* playerName;
    const char* xuid;
    const char* ipAddress;
    int32_t     deviceOS;
    const char* clientVersion;
    bool        cancelled;
    char        kickReason[256];
} MantlePlayerPreLoginEvent;

typedef struct MantleChatEvent {
    const char* senderName;
    const char* senderXuid;
    const char* message;
    char        modifiedMessage[512];
    bool        messageModified;
    bool        cancelled;
} MantleChatEvent;

typedef struct MantlePlayerDeathEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* cause;
    const char* killerName;
} MantlePlayerDeathEvent;

typedef struct MantlePlayerMoveEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      fromX;
    double      fromY;
    double      fromZ;
    double      toX;
    double      toY;
    double      toZ;
    bool        cancelled;
} MantlePlayerMoveEvent;

typedef struct MantleDimensionChangeEvent {
    const char* playerName;
    const char* xuid;
    const char* fromDimension;
    const char* toDimension;
    double      toX;
    double      toY;
    double      toZ;
    bool        cancelled;
} MantleDimensionChangeEvent;

typedef struct MantleCommandPreprocessEvent {
    const char* playerName; // Gamertag player (kosong jika console)
    const char* xuid;       // XUID player (kosong jika console)
    bool        isConsole;  // true jika DedicatedServer
    const char* rawCommand; // Command penuh tanpa leading '/'
    bool        cancelled;
} MantleCommandPreprocessEvent;

typedef struct MantleBlockEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* blockId;
    const char* itemId;
    bool        cancelled;
} MantleBlockEvent;

typedef struct MantlePistonMoveEvent {
    const char* dimension;
    int32_t     pistonX;
    int32_t     pistonY;
    int32_t     pistonZ;
    int32_t     attachedBlockCount;
    bool        isExpanding;
    bool        cancelled;
} MantlePistonMoveEvent;

typedef struct MantleExplosionEvent {
    const char* sourceTypeId;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    int32_t     impactedBlockCount;
    bool        cancelled;
} MantleExplosionEvent;

typedef struct MantleEntityInteractEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* targetTypeId;
    const char* targetName;
    const char* itemId;
    bool        cancelled;
} MantleEntityInteractEvent;

typedef struct MantleEntityDamageEvent {
    const char* victimTypeId;
    const char* victimName;
    const char* victimXuid;
    const char* attackerTypeId;
    const char* attackerName;
    const char* attackerXuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    float       damage;
    const char* cause;
    bool        cancelled;
} MantleEntityDamageEvent;

typedef struct MantleMobSpawnEvent {
    const char* entityTypeId;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    bool        isNatural;
    bool        cancelled;
} MantleMobSpawnEvent;

typedef struct MantleItemUseEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* itemId;
    bool        cancelled;
} MantleItemUseEvent;

typedef struct MantleItemStackRequestEvent {
    const char* playerName;
    const char* xuid;
    int32_t     actionType;
    const char* itemId;
    int32_t     count;
    int32_t     srcContainerId;
    int32_t     srcSlot;
    int32_t     dstContainerId;
    int32_t     dstSlot;
    bool        cancelled;
} MantleItemStackRequestEvent;

typedef struct MantleItemTransferEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* itemId;
    int32_t     count;
    bool        cancelled;
} MantleItemTransferEvent;

typedef struct MantleContainerOpenEvent {
    const char* playerName;
    const char* xuid;
    const char* dimension;
    int32_t     x;
    int32_t     y;
    int32_t     z;
    const char* containerType;
    const char* targetId;
    bool        isEntityContainer;
    bool        cancelled;
} MantleContainerOpenEvent;

typedef struct MantleProjectileHitEvent {
    const char* projectileTypeId;
    const char* shooterName;
    const char* shooterXuid;
    const char* dimension;
    double      x;
    double      y;
    double      z;
    const char* hitBlockId;
    const char* hitEntityTypeId;
    const char* hitEntityName;
} MantleProjectileHitEvent;

// ============================================================================
// 4. Typedef Callback
// ============================================================================

typedef void (*MantleTickCallback)(const MantleTickEvent* ev, void* userData);
typedef void (*MantleLifecycleCallback)(void* userData);
typedef void (*MantleMsptWarnCallback)(double mspt, MantleZone zone, void* userData);
typedef void (*MantleTaskCallback)(void* userData);

typedef void (*MantleConsoleCommandHandler)(const char* args, void* userData);
typedef void (*MantleChatCommandHandler)(const char* playerName, const char* args, void* userData);
typedef void (*MantleNativeCommandHandler)(const MantleNativeCmdContext* cmdCtx, void* userData);

typedef void (*MantlePlayerJoinCallback)(const MantlePlayerJoinEvent* ev, void* userData);
typedef void (*MantlePlayerQuitCallback)(const MantlePlayerQuitEvent* ev, void* userData);
typedef void (*MantlePlayerRespawnCallback)(const MantlePlayerRespawnEvent* ev, void* userData);
typedef void (*MantlePlayerPreLoginCallback)(MantlePlayerPreLoginEvent* ev, void* userData);
typedef void (*MantleChatCallback)(MantleChatEvent* ev, void* userData);
typedef void (*MantlePlayerDeathCallback)(const MantlePlayerDeathEvent* ev, void* userData);
typedef void (*MantlePlayerMoveCallback)(MantlePlayerMoveEvent* ev, void* userData);
typedef void (*MantleDimensionChangeCallback)(MantleDimensionChangeEvent* ev, void* userData);
typedef void (*MantleCommandPreprocessCallback)(MantleCommandPreprocessEvent* ev, void* userData);
typedef void (*MantleBlockEventCallback)(MantleBlockEvent* ev, void* userData);
typedef void (*MantlePistonMoveCallback)(MantlePistonMoveEvent* ev, void* userData);
typedef void (*MantleExplosionCallback)(MantleExplosionEvent* ev, void* userData);
typedef void (*MantleEntityInteractCallback)(MantleEntityInteractEvent* ev, void* userData);
typedef void (*MantleEntityDamageCallback)(MantleEntityDamageEvent* ev, void* userData);
typedef void (*MantleMobSpawnCallback)(MantleMobSpawnEvent* ev, void* userData);
typedef void (*MantleItemUseCallback)(MantleItemUseEvent* ev, void* userData);
typedef void (*MantleItemStackRequestCallback)(MantleItemStackRequestEvent* ev, void* userData);
typedef void (*MantleItemTransferCallback)(MantleItemTransferEvent* ev, void* userData);
typedef void (*MantleContainerOpenCallback)(MantleContainerOpenEvent* ev, void* userData);
typedef void (*MantleProjectileHitCallback)(const MantleProjectileHitEvent* ev, void* userData);

typedef void (*MantleBlockQueryCallback)(const char* dimension, int32_t x, int32_t y, int32_t z,
                                         const char* blockId, void* userData);
typedef void (*MantleFormResponseCallback)(const char* playerName, bool cancelled, int32_t selection,
                                           const char* responseJson, void* userData);
typedef void (*MantleInventoryQueryCallback)(const char* playerName, const char* itemsJson, void* userData);
typedef void (*MantleEntitiesQueryCallback)(const char* entitiesJson, void* userData);
typedef void (*MantleScoreQueryCallback)(const char* objective, const char* target,
                                         bool found, int32_t score, void* userData);
typedef void (*MantlePluginMessageCallback)(const char* channel, const char* payload, void* userData);

// ============================================================================
// 5. 14 Modular Domain Sub-Interfaces (Paper-Style)
// ============================================================================

typedef struct MantleLoggerApi {
    uint32_t structSize;
    void (*info)(const char* pluginName, const char* message);
    void (*warn)(const char* pluginName, const char* message);
    void (*error)(const char* pluginName, const char* message);
} MantleLoggerApi;

typedef struct MantleEventApi {
    uint32_t structSize;

    // Melepas listener berdasarkan listenerId yang dikembalikan oleh fungsi on*()
    bool (*unregister)(uint64_t listenerId);

    // Server Lifecycle
    uint64_t (*onTick)(MantleTickCallback cb, void* userData);
    uint64_t (*onConfigReload)(MantleLifecycleCallback cb, void* userData);
    uint64_t (*onServerStopping)(MantleLifecycleCallback cb, void* userData);

    // Player Events
    uint64_t (*onPlayerPreLogin)(MantlePlayerPreLoginCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerJoin)(MantlePlayerJoinCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerQuit)(MantlePlayerQuitCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerRespawn)(MantlePlayerRespawnCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerDeath)(MantlePlayerDeathCallback cb, MantleEventPriority priority, void* userData);
    uint64_t (*onPlayerChat)(MantleChatCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerMove)(MantlePlayerMoveCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerDimensionChange)(MantleDimensionChangeCallback cb, MantleEventPriority priority,
                                        bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerCommandPreprocess)(MantleCommandPreprocessCallback cb, MantleEventPriority priority,
                                          bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemUse)(MantleItemUseCallback cb, MantleEventPriority priority,
                                bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemDrop)(MantleItemTransferCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemPickup)(MantleItemTransferCallback cb, MantleEventPriority priority,
                                   bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerContainerOpen)(MantleContainerOpenCallback cb, MantleEventPriority priority,
                                      bool ignoreCancelled, void* userData);
    uint64_t (*onPlayerItemStackRequest)(MantleItemStackRequestCallback cb, MantleEventPriority priority,
                                         bool ignoreCancelled, void* userData);

    // Block & World Events
    uint64_t (*onBlockBreak)(MantleBlockEventCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onBlockPlace)(MantleBlockEventCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onBlockInteract)(MantleBlockEventCallback cb, MantleEventPriority priority,
                                bool ignoreCancelled, void* userData);
    uint64_t (*onPistonMove)(MantlePistonMoveCallback cb, MantleEventPriority priority,
                             bool ignoreCancelled, void* userData);
    uint64_t (*onExplosion)(MantleExplosionCallback cb, MantleEventPriority priority,
                            bool ignoreCancelled, void* userData);

    // Entity Events
    uint64_t (*onEntityInteract)(MantleEntityInteractCallback cb, MantleEventPriority priority,
                                 bool ignoreCancelled, void* userData);
    uint64_t (*onEntityDamage)(MantleEntityDamageCallback cb, MantleEventPriority priority,
                               bool ignoreCancelled, void* userData);
    uint64_t (*onMobSpawn)(MantleMobSpawnCallback cb, MantleEventPriority priority,
                           bool ignoreCancelled, void* userData);
    uint64_t (*onProjectileHit)(MantleProjectileHitCallback cb, MantleEventPriority priority, void* userData);
} MantleEventApi;

typedef struct MantleCommandApi {
    uint32_t structSize;

    // Native BDS Slash Command Bridge (autocomplete + console + player)
    bool (*isNativeBridgeAvailable)(void);
    bool (*registerNative)(const char* name, const char* description,
                           MantleCmdPermLevel permLevel, const char* alias);
    bool (*registerEnum)(const char* enumName, const char* const* values, size_t count);
    bool (*updateSoftEnum)(const char* enumName, const char* const* values, size_t count);
    bool (*registerOverload)(const char* cmdName, const MantleCmdParam* params, size_t paramCount,
                             MantleNativeCommandHandler handler, void* userData);
    bool (*setNativePermission)(const char* cmdName, const char* permission, const char* denyMessage);

    // Console-only & Legacy '!' Chat Command
    bool (*registerConsole)(const char* cmdName, const char* description,
                            MantleConsoleCommandHandler handler, void* userData);
    bool (*registerChatCommand)(const char* cmdName, const char* description,
                                MantleChatCommandHandler handler, void* userData);
    bool (*setChatCommandPermission)(const char* cmdName, const char* permission, const char* denyMessage);

    // Eksekusi perintah BDS (silent = true menekan CommandOutput di console)
    bool (*dispatchCommand)(const char* command, bool silent);
} MantleCommandApi;

typedef struct MantlePermissionApi {
    uint32_t structSize;

    // Registrasi node permission (seperti PluginManager.addPermission di Paper)
    bool (*registerPermission)(const MantlePermissionDef* def);
    bool (*unregisterPermission)(const char* node);

    // Evaluasi permission (CONSOLE selalu true; melewati Provider Chain -> Attachments -> PermDefault/OP)
    bool (*hasPermission)(const char* nameOrXuid, const char* permission);
    MantleTriState (*getPermissionValue)(const char* nameOrXuid, const char* permission);
    bool (*isOp)(const char* nameOrXuid);
    bool (*setOp)(const char* nameOrXuid, bool isOp);

    // Runtime PermissionAttachment (seperti Permissible.addAttachment di Paper)
    uint64_t (*addAttachment)(const char* nameOrXuid, const char* pluginName);
    bool (*setAttachmentPermission)(uint64_t attachmentId, const char* permission, bool value);
    bool (*unsetAttachmentPermission)(uint64_t attachmentId, const char* permission);
    bool (*removeAttachment)(uint64_t attachmentId);

    // External Provider Hook (cara LuckPerms / MantlePerms plug-in ke core secara transparan)
    bool (*registerProvider)(const MantlePermissionProvider* provider);
    bool (*unregisterProvider)(const char* providerName);
} MantlePermissionApi;

typedef struct MantleServiceApi {
    uint32_t structSize;
    bool (*registerService)(const char* serviceName, uint32_t serviceVersion,
                            const void* apiTable, MantleServicePriority priority);
    bool (*unregisterService)(const char* serviceName, const void* apiTable);
    const void* (*getService)(const char* serviceName, uint32_t* outVersion);
} MantleServiceApi;

typedef struct MantleSchedulerApi {
    uint32_t structSize;
    bool (*runTask)(MantleTaskCallback cb, void* userData);
    uint64_t (*runTaskLater)(uint64_t delayTicks, MantleTaskCallback cb, void* userData);
    uint64_t (*runTaskTimer)(uint64_t delayTicks, uint64_t intervalTicks,
                             MantleTaskCallback cb, void* userData);
    bool (*cancelTask)(uint64_t taskId);
} MantleSchedulerApi;

typedef struct MantlePlayerApi {
    uint32_t structSize;

    // Inspection
    bool (*getState)(const char* nameOrXuid, MantlePlayerState* outState);
    bool (*getNetworkInfo)(const char* nameOrXuid, MantlePlayerNetworkInfo* outInfo);
    bool (*getMovementFlags)(const char* nameOrXuid, MantlePlayerMovementFlags* outFlags);
    size_t (*getOnlinePlayers)(MantlePlayerState* outArray, size_t maxCount);

    // Messaging
    bool (*sendMessage)(const char* playerName, const char* message);
    bool (*sendActionBar)(const char* playerName, const char* message);
    bool (*sendTitle)(const char* playerName, const char* title, const char* subtitle,
                      int fadeInTicks, int stayTicks, int fadeOutTicks);
    bool (*sendToast)(const char* playerName, const char* title, const char* body);

    // Actions & State Control
    bool (*teleport)(const char* playerName, const char* dimension,
                     double x, double y, double z, float yaw, float pitch);
    bool (*kick)(const char* playerName, const char* reason);
    bool (*transfer)(const char* playerName, const char* host, uint16_t port);
    bool (*setGamemode)(const char* playerName, MantleGamemode gamemode);
    bool (*setHealth)(const char* playerName, float health);
    bool (*setHunger)(const char* playerName, int32_t food, float saturation);
    bool (*setFlight)(const char* playerName, bool allowFlight, bool isFlying);
    bool (*setNameTag)(const char* playerName, const char* nameTag);
    bool (*addEffect)(const char* playerName, const char* effectId, int32_t durationSec,
                      int32_t amplifier, bool showParticles);
    bool (*clearEffects)(const char* playerName);
    bool (*addXp)(const char* playerName, int32_t amount, bool isLevels);
    bool (*applyKnockback)(const char* playerName, float dirX, float dirZ,
                           float horizontalStrength, float verticalStrength);
    bool (*playSound)(const char* playerName, const char* soundId, float volume, float pitch);

    // Inventory & Unified ItemStack
    bool (*queryInventory)(const char* playerName, MantleInventoryQueryCallback cb, void* userData);
    bool (*giveItem)(const char* playerName, const MantleItemStack* item);
    bool (*clearItem)(const char* playerName, const char* itemId, int32_t maxCount);
} MantlePlayerApi;

typedef struct MantleWorldApi {
    uint32_t structSize;

    // Block Access (Native Sync + Async Fallback)
    bool (*isNativeBlockAccessAvailable)(void);
    bool (*getBlockSync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                         char* outBlockId, size_t outBufSize);
    bool (*setBlockSync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                         const char* blockId);
    int32_t (*fillBlocksSync)(const char* dimension,
                              int32_t minX, int32_t minY, int32_t minZ,
                              int32_t maxX, int32_t maxY, int32_t maxZ,
                              const char* blockId);
    bool (*queryBlockAsync)(const char* dimension, int32_t x, int32_t y, int32_t z,
                            MantleBlockQueryCallback cb, void* userData);

    // Chunk State Inspection
    bool (*isNativeChunkQueryAvailable)(void);
    bool (*isChunkLoaded)(const char* dimension, int32_t chunkX, int32_t chunkZ);
    bool (*areChunksLoaded)(const char* dimension,
                            int32_t minChunkX, int32_t minChunkZ,
                            int32_t maxChunkX, int32_t maxChunkZ);

    // Environment & Visuals
    bool (*setTime)(int32_t timeTicks);
    bool (*setWeather)(const char* weather, int32_t durationSec);
    bool (*spawnParticle)(const char* dimension, const char* particleId, double x, double y, double z);

    // World Packet Features (Fake Seed & Anti-Xray)
    bool (*isFakeSeedAvailable)(void);
    bool (*setFakeSeed)(bool enabled, int64_t fakeSeed);
    bool (*getFakeSeed)(bool* outEnabled, int64_t* outFakeSeed);
    bool (*isAntiXrayAvailable)(void);
    bool (*setAntiXrayConfig)(const MantleAntiXrayConfig* config);
} MantleWorldApi;

typedef struct MantleEntityApi {
    uint32_t structSize;
    bool (*spawn)(const char* dimension, const char* entityId,
                  double x, double y, double z, const char* nameTag);
    bool (*remove)(const char* entityId);
    bool (*setNameTag)(const char* entityId, const char* nameTag);
    bool (*teleport)(const char* entityId, const char* dimension, double x, double y, double z);
    bool (*queryInRadius)(const char* dimension, double x, double y, double z,
                          double radius, MantleEntitiesQueryCallback cb, void* userData);
} MantleEntityApi;

typedef struct MantleUiApi {
    uint32_t structSize;
    bool (*isNativeUiPacketsAvailable)(void);
    uint64_t (*showActionForm)(const char* playerName, const char* title, const char* body,
                               const MantleActionFormButton* buttons, size_t buttonCount,
                               MantleFormResponseCallback cb, void* userData);
    uint64_t (*showMessageForm)(const char* playerName, const char* title, const char* body,
                                const char* button1, const char* button2,
                                MantleFormResponseCallback cb, void* userData);
    uint64_t (*showModalForm)(const char* playerName, const char* title, const char* fieldsJson,
                              MantleFormResponseCallback cb, void* userData);
    bool (*setBossBar)(const char* playerName, const char* barId, const char* title,
                       float percent, MantleBossBarColor color);
    bool (*removeBossBar)(const char* playerName, const char* barId);
} MantleUiApi;

typedef struct MantleScoreboardApi {
    uint32_t structSize;
    bool (*setSidebar)(const char* playerName, const char* title,
                       const char* const* lines, size_t lineCount);
    bool (*clearSidebar)(const char* playerName);
    bool (*queryScore)(const char* objective, const char* target,
                       MantleScoreQueryCallback cb, void* userData);
    bool (*setScore)(const char* objective, const char* target, int32_t score);
} MantleScoreboardApi;

typedef struct MantleMessengerApi {
    uint32_t structSize;
    bool (*sendScriptEvent)(const char* eventId, const char* message);
    uint64_t (*registerIncomingChannel)(const char* channel, MantlePluginMessageCallback cb, void* userData);
    bool (*unregisterIncomingChannel)(uint64_t registrationId);
} MantleMessengerApi;

typedef struct MantleDiagnosticsApi {
    uint32_t structSize;
    void (*getStats)(MantleStatsSnapshot* outStats);
    bool (*triggerMemoryTrim)(void);
    uint64_t (*onMsptWarn)(MantleMsptWarnCallback cb, void* userData);
    size_t (*getLatestWorldJson)(char* outBuf, size_t bufSize);
    bool (*setServerMotd)(const char* motd, const char* subMotd);
    bool (*setMaxPlayers)(int32_t maxPlayers);
    const char* (*getPluginDataDir)(const char* pluginName, char* outBuf, size_t bufSize);
    bool (*isNativePreDamageAvailable)(void);
    bool (*isNativePreLoginAvailable)(void);
    bool (*isNativeAntiDupeAvailable)(void);
} MantleDiagnosticsApi;

typedef struct MantleUnsafeApi {
    uint32_t structSize;
    // Diblokir secara default oleh Safe API (allow_privileged_hooks: false)
    void* (*scanSignature)(const char* aobPattern);
    bool (*installHook)(void* target, void* detour, void** originalOut);
} MantleUnsafeApi;

// ============================================================================
// 6. Root Server Context
// ============================================================================

typedef struct MantleServerContext {
    uint32_t                    apiVersion;
    uint32_t                    structSize;
    const char*                 mantleVersion;
    const MantleLoggerApi*      logger;
    const MantleEventApi*       events;
    const MantleCommandApi*     commands;
    const MantlePermissionApi*  permissions;
    const MantleServiceApi*     services;
    const MantleSchedulerApi*   scheduler;
    const MantlePlayerApi*      players;
    const MantleWorldApi*       worlds;
    const MantleEntityApi*      entities;
    const MantleUiApi*          ui;
    const MantleScoreboardApi*  scoreboard;
    const MantleMessengerApi*   messenger;
    const MantleDiagnosticsApi* diagnostics;
    const MantleUnsafeApi*      unsafe;
} MantleServerContext;

// Setiap plugin eksternal (.so di mantle/plugins/) mengekspor simbol berikut:
//   const MantlePluginInfo* Mantle_GetInfo(void);                   // Direkomendasikan
//   bool                    Mantle_OnLoad(const MantleServerContext* ctx);     // Wajib
//   void                    Mantle_OnPostLoad(const MantleServerContext* ctx); // Opsional
//   void                    Mantle_OnUnload(void);                  // Direkomendasikan

#ifdef __cplusplus
}
#endif
