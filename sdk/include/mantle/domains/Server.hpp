#pragma once

#include "Core.hpp"
#include "Logger.hpp"
#include "PermissionManager.hpp"
#include "CommandManager.hpp"
#include "EventManager.hpp"
#include "Scheduler.hpp"
#include "ServiceManager.hpp"
#include "PlayerManager.hpp"
#include "StorageManager.hpp"
#include "TextFormatter.hpp"
#include "PluginManager.hpp"
#include "DiagnosticsManager.hpp"
#include "UiManager.hpp"
#include "WorldManager.hpp"
#include "EntityManager.hpp"
#include "ScoreboardManager.hpp"
#include "MessengerManager.hpp"
#include "PacketManager.hpp"
#include "RecipeManager.hpp"
#include "HttpClient.hpp"
#include "DatabaseManager.hpp"
#include "WebSocketManager.hpp"
#include "HttpServerManager.hpp"
#include "PackManager.hpp"
#include "WorldGenManager.hpp"
#include "UnsafeManager.hpp"
#include "CryptoManager.hpp"
#include "NbtManager.hpp"

namespace mantle::sdk {

class Server {
public:
    explicit Server(const MantleServerContext* ctx = nullptr) : ctx_(ctx) {}

    bool valid() const {
        if (!ctx_ || ctx_->apiVersion < MANTLE_API_VERSION) return false;
        if (!ctx_->logger || !ctx_->events || !ctx_->commands || !ctx_->permissions ||
            !ctx_->services || !ctx_->scheduler || !ctx_->players || !ctx_->worlds ||
            !ctx_->entities || !ctx_->ui || !ctx_->scoreboard || !ctx_->messenger ||
            !ctx_->diagnostics || !ctx_->unsafe ||
            !ctx_->storage || !ctx_->packets || !ctx_->plugins || !ctx_->recipes || !ctx_->text ||
            !ctx_->http || !ctx_->database) return false;
        return true;
    }

    bool hasWebSocket() const {
        return detail::hasStructField(ctx_, offsetof(MantleServerContext, websocket), &MantleServerContext::websocket);
    }
    bool hasHttpServer() const {
        return detail::hasStructField(ctx_, offsetof(MantleServerContext, httpServer), &MantleServerContext::httpServer);
    }
    bool hasPacks() const {
        return detail::hasStructField(ctx_, offsetof(MantleServerContext, packs), &MantleServerContext::packs);
    }
    bool hasWorldGen() const {
        return detail::hasStructField(ctx_, offsetof(MantleServerContext, worldGen), &MantleServerContext::worldGen);
    }
    bool hasCrypto() const {
        return detail::hasStructField(ctx_, offsetof(MantleServerContext, crypto), &MantleServerContext::crypto);
    }
    bool hasNbt() const {
        return detail::hasStructField(ctx_, offsetof(MantleServerContext, nbt), &MantleServerContext::nbt);
    }

    uint32_t apiVersion() const { return ctx_ ? ctx_->apiVersion : 0; }
    const char* mantleVersion() const { return (ctx_ && ctx_->mantleVersion) ? ctx_->mantleVersion : ""; }

    bool hasCapability(MantleCapability cap) const {
        return ctx_ &&
               detail::hasFn(ctx_->diagnostics, offsetof(MantleDiagnosticsApi, hasCapability), &MantleDiagnosticsApi::hasCapability) &&
               ctx_->diagnostics->hasCapability(cap);
    }
    bool hasCapability(const std::string& capName) const {
        return ctx_ &&
               detail::hasFn(ctx_->diagnostics, offsetof(MantleDiagnosticsApi, hasCapabilityByName), &MantleDiagnosticsApi::hasCapabilityByName) &&
               ctx_->diagnostics->hasCapabilityByName(capName.c_str());
    }

    Logger logger() const { return Logger(ctx_ ? ctx_->logger : nullptr); }
    EventManager events() const { return EventManager(ctx_ ? ctx_->events : nullptr); }
    CommandManager commands() const { return CommandManager(ctx_ ? ctx_->commands : nullptr); }
    PermissionManager permissions() const { return PermissionManager(ctx_ ? ctx_->permissions : nullptr); }
    ServiceManager services() const { return ServiceManager(ctx_ ? ctx_->services : nullptr); }
    Scheduler scheduler() const { return Scheduler(ctx_ ? ctx_->scheduler : nullptr); }
    PlayerManager players() const { return PlayerManager(ctx_ ? ctx_->players : nullptr); }
    StorageManager storage() const { return StorageManager(ctx_ ? ctx_->storage : nullptr); }
    PluginManager plugins() const { return PluginManager(ctx_ ? ctx_->plugins : nullptr); }
    TextFormatter text() const { return TextFormatter(ctx_ ? ctx_->text : nullptr); }

    WorldManager worlds() const { return WorldManager(ctx_ ? ctx_->worlds : nullptr); }
    EntityManager entities() const { return EntityManager(ctx_ ? ctx_->entities : nullptr); }
    UiManager ui() const { return UiManager(ctx_ ? ctx_->ui : nullptr); }
    ScoreboardManager scoreboard() const { return ScoreboardManager(ctx_ ? ctx_->scoreboard : nullptr); }
    MessengerManager messenger() const { return MessengerManager(ctx_ ? ctx_->messenger : nullptr); }
    DiagnosticsManager diagnostics() const { return DiagnosticsManager(ctx_ ? ctx_->diagnostics : nullptr); }
    PacketManager packets() const { return PacketManager(ctx_ ? ctx_->packets : nullptr); }
    RecipeManager recipes() const { return RecipeManager(ctx_ ? ctx_->recipes : nullptr); }
    HttpClient http() const { return HttpClient(ctx_ ? ctx_->http : nullptr); }
    DatabaseManager database() const { return DatabaseManager(ctx_ ? ctx_->database : nullptr); }
    WebSocketManager websocket() const {
        return WebSocketManager(hasWebSocket() ? ctx_->websocket : nullptr);
    }
    HttpServerManager httpServer() const {
        return HttpServerManager(hasHttpServer() ? ctx_->httpServer : nullptr);
    }
    PackManager packs() const {
        return PackManager(hasPacks() ? ctx_->packs : nullptr);
    }
    WorldGenManager worldGen() const {
        return WorldGenManager(hasWorldGen() ? ctx_->worldGen : nullptr);
    }
    CryptoManager crypto() const {
        return CryptoManager(hasCrypto() ? ctx_->crypto : nullptr);
    }
    NbtManager nbt() const {
        return NbtManager(hasNbt() ? ctx_->nbt : nullptr);
    }
    UnsafeManager unsafe() const { return UnsafeManager(ctx_ ? ctx_->unsafe : nullptr); }

    const MantleServerContext* raw() const { return ctx_; }

private:
    const MantleServerContext* ctx_ = nullptr;
};

} // namespace mantle::sdk
