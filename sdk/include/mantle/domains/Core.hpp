#pragma once

#include "../MantleAPI.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace mantle::sdk {

namespace detail {

template <typename ApiT, typename MemberT>
inline bool hasFn(const ApiT* api, size_t fieldOffset, MemberT ApiT::* member) noexcept {
    return api != nullptr &&
           api->structSize >= fieldOffset + sizeof(MemberT) &&
           (api->*member) != nullptr;
}

template <typename StructT, typename MemberT>
inline bool hasStructField(const StructT* s, size_t fieldOffset, MemberT StructT::* member) noexcept {
    return s != nullptr &&
           s->structSize >= fieldOffset + sizeof(MemberT) &&
           (s->*member) != nullptr;
}

template <typename Fn>
inline std::string readCStringFixed(size_t bufCap, Fn&& fn) {
    if (bufCap <= 1) return {};
    std::string buf(bufCap, '\0');
    const size_t n = fn(buf.data(), buf.size());
    if (n == 0) return {};
    const size_t safeLen = n < bufCap ? n : (bufCap - 1);
    buf.resize(safeLen);
    return buf;
}

template <typename Fn>
inline std::string readCStringTwoCall(Fn&& fn, std::string fallback = {}) {
    const size_t needed = fn(nullptr, 0);
    if (needed == 0) return fallback;
    std::string out(needed + 1, '\0');
    const size_t written = fn(out.data(), out.size());
    if (written == 0) return fallback;
    const size_t safeLen = written < needed ? written : needed;
    out.resize(safeLen);
    return out;
}

inline std::vector<const char*> toCStringPtrs(const std::vector<std::string>& items) {
    std::vector<const char*> ptrs;
    ptrs.reserve(items.size());
    for (const auto& s : items) ptrs.push_back(s.c_str());
    return ptrs;
}

template <typename T>
inline void destroyHeapCallback(void* ud) {
    delete static_cast<T*>(ud);
}

template <typename RegFn>
struct EventRegTraits;

template <>
struct EventRegTraits<uint64_t (*)(void (*)(void*), void*)> {
    static constexpr size_t argCount = 0;
    static constexpr bool hasPriority = false;
    static constexpr bool hasIgnoreCancelled = false;
};

template <typename EventT>
struct EventRegTraits<uint64_t (*)(void (*)(EventT, void*), void*)> {
    using EventArg = EventT;
    static constexpr size_t argCount = 1;
    static constexpr bool hasPriority = false;
    static constexpr bool hasIgnoreCancelled = false;
};

template <typename EventT>
struct EventRegTraits<uint64_t (*)(void (*)(EventT, void*), MantleEventPriority, void*)> {
    using EventArg = EventT;
    static constexpr size_t argCount = 1;
    static constexpr bool hasPriority = true;
    static constexpr bool hasIgnoreCancelled = false;
};

template <typename EventT>
struct EventRegTraits<uint64_t (*)(void (*)(EventT, void*), MantleEventPriority, bool, void*)> {
    using EventArg = EventT;
    static constexpr size_t argCount = 1;
    static constexpr bool hasPriority = true;
    static constexpr bool hasIgnoreCancelled = true;
};

}

class ItemStackBuilder {
public:
    explicit ItemStackBuilder(std::string itemId, int32_t count = 1)
        : itemId_(std::move(itemId)), count_(count) {}

    ItemStackBuilder& data(int32_t v) { data_ = v; return *this; }
    ItemStackBuilder& name(std::string v) { nameTag_ = std::move(v); hasName_ = true; return *this; }
    ItemStackBuilder& addLore(std::string line) { lore_.push_back(std::move(line)); return *this; }
    ItemStackBuilder& addEnchant(std::string id, int32_t level) {
        enchantIds_.push_back(std::move(id));
        enchantLevels_.push_back(level);
        return *this;
    }
    ItemStackBuilder& durabilityDamage(int32_t v) { durabilityDamage_ = v; return *this; }
    ItemStackBuilder& keepOnDeath(bool v = true) { keepOnDeath_ = v; return *this; }
    ItemStackBuilder& lockMode(std::string v) { lockMode_ = std::move(v); hasLock_ = true; return *this; }
    ItemStackBuilder& customTagJson(std::string v) { customTagJson_ = std::move(v); hasCustomTag_ = true; return *this; }
    ItemStackBuilder& nbtBase64(std::string v) { nbtBase64_ = std::move(v); hasNbt_ = true; return *this; }

    template <typename Fn>
    auto withRaw(Fn&& fn) const -> decltype(fn(std::declval<const MantleItemStack&>())) {
        std::vector<const char*> lorePtrs;
        lorePtrs.reserve(lore_.size());
        for (const auto& l : lore_) lorePtrs.push_back(l.c_str());

        std::vector<MantleItemEnchantment> enchants;
        enchants.reserve(enchantIds_.size());
        for (size_t i = 0; i < enchantIds_.size(); ++i) {
            enchants.push_back({enchantIds_[i].c_str(), enchantLevels_[i]});
        }

        MantleItemStack st{};
        st.itemId = itemId_.c_str();
        st.count = count_;
        st.data = data_;
        st.nameTag = hasName_ ? nameTag_.c_str() : nullptr;
        st.loreLines = lorePtrs.empty() ? nullptr : lorePtrs.data();
        st.loreCount = lorePtrs.size();
        st.enchants = enchants.empty() ? nullptr : enchants.data();
        st.enchantCount = enchants.size();
        st.durabilityDamage = durabilityDamage_;
        st.keepOnDeath = keepOnDeath_;
        st.lockMode = hasLock_ ? lockMode_.c_str() : nullptr;
        st.customTagJson = hasCustomTag_ ? customTagJson_.c_str() : nullptr;
        st.nbtBase64 = hasNbt_ ? nbtBase64_.c_str() : nullptr;
        return fn(st);
    }

    template <typename Fn>
    static auto withRawArray(const std::vector<ItemStackBuilder>& builders, Fn&& fn)
        -> decltype(fn(static_cast<const MantleItemStack*>(nullptr), static_cast<size_t>(0))) {
        std::vector<std::vector<const char*>> allLore(builders.size());
        std::vector<std::vector<MantleItemEnchantment>> allEnchants(builders.size());
        std::vector<MantleItemStack> cItems;
        cItems.reserve(builders.size());
        for (size_t idx = 0; idx < builders.size(); ++idx) {
            const auto& b = builders[idx];
            allLore[idx].reserve(b.lore_.size());
            for (const auto& l : b.lore_) allLore[idx].push_back(l.c_str());
            allEnchants[idx].reserve(b.enchantIds_.size());
            for (size_t i = 0; i < b.enchantIds_.size(); ++i) {
                allEnchants[idx].push_back({b.enchantIds_[i].c_str(), b.enchantLevels_[i]});
            }
            MantleItemStack st{};
            st.itemId = b.itemId_.c_str();
            st.count = b.count_;
            st.data = b.data_;
            st.nameTag = b.hasName_ ? b.nameTag_.c_str() : nullptr;
            st.loreLines = allLore[idx].empty() ? nullptr : allLore[idx].data();
            st.loreCount = allLore[idx].size();
            st.enchants = allEnchants[idx].empty() ? nullptr : allEnchants[idx].data();
            st.enchantCount = allEnchants[idx].size();
            st.durabilityDamage = b.durabilityDamage_;
            st.keepOnDeath = b.keepOnDeath_;
            st.lockMode = b.hasLock_ ? b.lockMode_.c_str() : nullptr;
            st.customTagJson = b.hasCustomTag_ ? b.customTagJson_.c_str() : nullptr;
            st.nbtBase64 = b.hasNbt_ ? b.nbtBase64_.c_str() : nullptr;
            cItems.push_back(st);
        }
        return fn(cItems.empty() ? nullptr : cItems.data(), cItems.size());
    }

private:
    std::string itemId_;
    int32_t count_ = 1;
    int32_t data_ = 0;
    std::string nameTag_;
    bool hasName_ = false;
    std::vector<std::string> lore_;
    std::vector<std::string> enchantIds_;
    std::vector<int32_t> enchantLevels_;
    int32_t durabilityDamage_ = 0;
    bool keepOnDeath_ = false;
    std::string lockMode_;
    bool hasLock_ = false;
    std::string customTagJson_;
    bool hasCustomTag_ = false;
    std::string nbtBase64_;
    bool hasNbt_ = false;
};

// ============================================================================
// Owned Value Structs & RAII Handles untuk 10 Domain Wrapper C++17
// ============================================================================

struct FormResponse {
    std::string playerName;
    bool cancelled = true;
    MantleFormCloseReason closeReason = MANTLE_FORM_CLOSE_NONE;
    int32_t selection = -1;
    std::string responseJson;
};

struct HttpResponse {
    uint64_t requestId = 0;
    int32_t statusCode = 0;
    std::string headersJson;
    std::string body;
    std::string error;
    bool ok = false;
};

struct DbExecResult {
    bool ok = false;
    int64_t rowsAffected = 0;
    int64_t lastInsertId = 0;
    std::string error;
};

struct DbQueryResult {
    bool ok = false;
    std::string rowsJson;
    size_t rowCount = 0;
    std::string error;
};

struct ScoreEntry {
    std::string target;
    int32_t score = 0;
};

struct TeamInfo {
    std::string prefix;
    std::string suffix;
    bool friendlyFire = true;
};

struct BlockStateResult {
    std::string blockId;
    std::string statesJson;
};

struct WorldTimeInfo {
    int64_t absTick = 0;
    int32_t dayTick = 0;
};

struct LightLevelInfo {
    uint8_t skyLight = 0;
    uint8_t blockLight = 0;
};

struct Vec3d {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

struct Vec3f {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct TpsHistory {
    double tps10s = 0.0;
    double tps1m = 0.0;
    double tps5m = 0.0;
};

struct MemoryBreakdown {
    double privateMb = 0.0;
    double rssMb = 0.0;
    double peakMb = 0.0;
    double systemTotalMb = 0.0;
};

struct PacketStats {
    uint64_t inbound = 0;
    uint64_t outbound = 0;
};

namespace detail {

inline void collectStringVisitor(const char* val, void* ud) {
    if (val && ud) {
        static_cast<std::vector<std::string>*>(ud)->emplace_back(val);
    }
}

inline void collectScoreEntryVisitor(const char* target, int32_t score, void* ud) {
    if (target && ud) {
        static_cast<std::vector<ScoreEntry>*>(ud)->push_back({target, score});
    }
}

using FormCallbackFn = std::function<void(const FormResponse&)>;
inline void formResponseTrampoline(const char* playerName, bool cancelled,
                                   MantleFormCloseReason closeReason, int32_t selection,
                                   const char* responseJson, void* ud) {
    auto* fn = static_cast<FormCallbackFn*>(ud);
    if (!fn || !(*fn)) return;
    FormResponse resp{};
    resp.playerName = playerName ? playerName : "";
    resp.cancelled = cancelled;
    resp.closeReason = closeReason;
    resp.selection = selection;
    resp.responseJson = responseJson ? responseJson : "";
    (*fn)(resp);
}

using HttpCallbackFn = std::function<void(const HttpResponse&)>;
inline void httpResponseTrampoline(const MantleHttpResponse* raw, void* ud) {
    auto* fn = static_cast<HttpCallbackFn*>(ud);
    if (!fn || !(*fn)) return;
    HttpResponse resp{};
    if (raw) {
        resp.requestId = raw->requestId;
        resp.statusCode = raw->statusCode;
        resp.headersJson = raw->headersJson ? raw->headersJson : "";
        if (raw->body && raw->bodySize > 0) {
            resp.body.assign(raw->body, raw->bodySize);
        } else if (raw->body) {
            resp.body = raw->body;
        }
        resp.error = raw->error ? raw->error : "";
        resp.ok = raw->ok;
    }
    (*fn)(resp);
}

using DbExecCallbackFn = std::function<void(const DbExecResult&)>;
inline void dbExecTrampoline(const MantleDbExecResult* raw, void* ud) {
    auto* fn = static_cast<DbExecCallbackFn*>(ud);
    if (!fn || !(*fn)) return;
    DbExecResult res{};
    if (raw) {
        res.ok = raw->ok;
        res.rowsAffected = raw->rowsAffected;
        res.lastInsertId = raw->lastInsertId;
        res.error = raw->error ? raw->error : "";
    }
    (*fn)(res);
}

using DbQueryCallbackFn = std::function<void(const DbQueryResult&)>;
inline void dbQueryTrampoline(const MantleDbQueryResult* raw, void* ud) {
    auto* fn = static_cast<DbQueryCallbackFn*>(ud);
    if (!fn || !(*fn)) return;
    DbQueryResult res{};
    if (raw) {
        res.ok = raw->ok;
        res.rowsJson = raw->rowsJson ? raw->rowsJson : "";
        res.rowCount = raw->rowCount;
        res.error = raw->error ? raw->error : "";
    }
    (*fn)(res);
}

using BlockQueryCallbackFn = std::function<void(const std::string&, int32_t, int32_t, int32_t, const std::string&)>;
inline void blockQueryTrampoline(const char* dim, int32_t x, int32_t y, int32_t z,
                                 const char* blockId, void* ud) {
    auto* fn = static_cast<BlockQueryCallbackFn*>(ud);
    if (!fn || !(*fn)) return;
    (*fn)(dim ? dim : "", x, y, z, blockId ? blockId : "");
}

using EntitiesQueryCallbackFn = std::function<void(const std::string&)>;
inline void entitiesQueryTrampoline(const char* entitiesJson, void* ud) {
    auto* fn = static_cast<EntitiesQueryCallbackFn*>(ud);
    if (!fn || !(*fn)) return;
    (*fn)(entitiesJson ? entitiesJson : "[]");
}

using ScoreQueryCallbackFn = std::function<void(const std::string&, const std::string&, bool, int32_t)>;
inline void scoreQueryTrampoline(const char* objective, const char* target,
                                 bool found, int32_t score, void* ud) {
    auto* fn = static_cast<ScoreQueryCallbackFn*>(ud);
    if (!fn || !(*fn)) return;
    (*fn)(objective ? objective : "", target ? target : "", found, score);
}

using InventoryQueryCallbackFn = std::function<void(const std::string&, const std::string&)>;
inline void inventoryQueryTrampoline(const char* playerName, const char* itemsJson, void* ud) {
    auto* fn = static_cast<InventoryQueryCallbackFn*>(ud);
    if (!fn || !(*fn)) return;
    (*fn)(playerName ? playerName : "", itemsJson ? itemsJson : "[]");
}

}

} // namespace mantle::sdk
