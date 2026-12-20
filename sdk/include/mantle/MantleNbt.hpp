#pragma once

#include "MantleBinaryStream.hpp"

#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace mantle::sdk {

enum class NbtTagType : uint8_t {
    End       = 0,
    Byte      = 1,
    Short     = 2,
    Int       = 3,
    Long      = 4,
    Float     = 5,
    Double    = 6,
    ByteArray = 7,
    String    = 8,
    List      = 9,
    Compound  = 10,
    IntArray  = 11,
    LongArray = 12
};

enum class NbtFormat : uint8_t {
    DiskLE        = 0, // Bedrock LevelDB / Item / Entity Disk Little-Endian NBT
    NetworkVarInt = 1  // Bedrock Network NBT (VarUInt32 string len, ZigZag Int/Long/List len)
};

struct NbtList;
class NbtCompound;

class NbtTag {
public:
    using Storage = std::variant<
        std::monostate,                // End
        int8_t,                        // Byte
        int16_t,                       // Short
        int32_t,                       // Int
        int64_t,                       // Long
        float,                         // Float
        double,                        // Double
        std::vector<int8_t>,           // ByteArray
        std::string,                   // String
        std::shared_ptr<NbtList>,      // List
        std::shared_ptr<NbtCompound>,  // Compound
        std::vector<int32_t>,          // IntArray
        std::vector<int64_t>           // LongArray
    >;

    NbtTag() = default;
    NbtTag(NbtTagType t, Storage v) : type_(t), value_(std::move(v)) {}

    static NbtTag makeByte(int8_t v) { return NbtTag(NbtTagType::Byte, v); }
    static NbtTag makeShort(int16_t v) { return NbtTag(NbtTagType::Short, v); }
    static NbtTag makeInt(int32_t v) { return NbtTag(NbtTagType::Int, v); }
    static NbtTag makeLong(int64_t v) { return NbtTag(NbtTagType::Long, v); }
    static NbtTag makeFloat(float v) { return NbtTag(NbtTagType::Float, v); }
    static NbtTag makeDouble(double v) { return NbtTag(NbtTagType::Double, v); }
    static NbtTag makeByteArray(std::vector<int8_t> v) { return NbtTag(NbtTagType::ByteArray, std::move(v)); }
    static NbtTag makeString(std::string v) { return NbtTag(NbtTagType::String, std::move(v)); }
    static NbtTag makeList(NbtList v);
    static NbtTag makeCompound(NbtCompound v);
    static NbtTag makeIntArray(std::vector<int32_t> v) { return NbtTag(NbtTagType::IntArray, std::move(v)); }
    static NbtTag makeLongArray(std::vector<int64_t> v) { return NbtTag(NbtTagType::LongArray, std::move(v)); }

    NbtTagType type() const noexcept { return type_; }
    const Storage& value() const noexcept { return value_; }
    Storage& value() noexcept { return value_; }

    const NbtList* asList() const noexcept {
        if (type_ != NbtTagType::List) return nullptr;
        return std::get<std::shared_ptr<NbtList>>(value_).get();
    }

    NbtList* asList() noexcept {
        if (type_ != NbtTagType::List) return nullptr;
        return std::get<std::shared_ptr<NbtList>>(value_).get();
    }

    const NbtCompound* asCompound() const noexcept {
        if (type_ != NbtTagType::Compound) return nullptr;
        return std::get<std::shared_ptr<NbtCompound>>(value_).get();
    }

    NbtCompound* asCompound() noexcept {
        if (type_ != NbtTagType::Compound) return nullptr;
        return std::get<std::shared_ptr<NbtCompound>>(value_).get();
    }

private:
    NbtTagType type_ = NbtTagType::End;
    Storage value_{};
};

struct NbtList {
    NbtTagType elementType = NbtTagType::End;
    std::vector<NbtTag> items;
};

class NbtCompound {
public:
    static constexpr size_t kMaxDepth = 64;
    static constexpr size_t kMaxCollectionLen = 65536;

    NbtCompound() = default;

    bool has(const std::string& key) const { return entries_.find(key) != entries_.end(); }
    bool remove(const std::string& key) { return entries_.erase(key) > 0; }
    size_t size() const noexcept { return entries_.size(); }
    bool empty() const noexcept { return entries_.empty(); }
    void clear() noexcept { entries_.clear(); }

    std::vector<std::string> keys() const {
        std::vector<std::string> out;
        out.reserve(entries_.size());
        for (const auto& kv : entries_) out.push_back(kv.first);
        return out;
    }

    const NbtTag* getTag(const std::string& key) const {
        auto it = entries_.find(key);
        return it != entries_.end() ? &it->second : nullptr;
    }

    NbtTag* getTag(const std::string& key) {
        auto it = entries_.find(key);
        return it != entries_.end() ? &it->second : nullptr;
    }

    void setTag(const std::string& key, NbtTag tag) {
        entries_[key] = std::move(tag);
    }

    std::optional<int8_t> getByte(const std::string& key) const {
        const NbtTag* t = getTag(key);
        if (!t || t->type() != NbtTagType::Byte) return std::nullopt;
        return std::get<int8_t>(t->value());
    }

    std::optional<bool> getBool(const std::string& key) const {
        auto b = getByte(key);
        if (!b) return std::nullopt;
        return *b != 0;
    }

    std::optional<int16_t> getShort(const std::string& key) const {
        const NbtTag* t = getTag(key);
        if (!t || t->type() != NbtTagType::Short) return std::nullopt;
        return std::get<int16_t>(t->value());
    }

    std::optional<int32_t> getInt(const std::string& key) const {
        const NbtTag* t = getTag(key);
        if (!t || t->type() != NbtTagType::Int) return std::nullopt;
        return std::get<int32_t>(t->value());
    }

    std::optional<int64_t> getLong(const std::string& key) const {
        const NbtTag* t = getTag(key);
        if (!t || t->type() != NbtTagType::Long) return std::nullopt;
        return std::get<int64_t>(t->value());
    }

    std::optional<float> getFloat(const std::string& key) const {
        const NbtTag* t = getTag(key);
        if (!t || t->type() != NbtTagType::Float) return std::nullopt;
        return std::get<float>(t->value());
    }

    std::optional<double> getDouble(const std::string& key) const {
        const NbtTag* t = getTag(key);
        if (!t || t->type() != NbtTagType::Double) return std::nullopt;
        return std::get<double>(t->value());
    }

    std::optional<std::string> getString(const std::string& key) const {
        const NbtTag* t = getTag(key);
        if (!t || t->type() != NbtTagType::String) return std::nullopt;
        return std::get<std::string>(t->value());
    }

    const std::vector<int8_t>* getByteArray(const std::string& key) const {
        const NbtTag* t = getTag(key);
        if (!t || t->type() != NbtTagType::ByteArray) return nullptr;
        return &std::get<std::vector<int8_t>>(t->value());
    }

    const std::vector<int32_t>* getIntArray(const std::string& key) const {
        const NbtTag* t = getTag(key);
        if (!t || t->type() != NbtTagType::IntArray) return nullptr;
        return &std::get<std::vector<int32_t>>(t->value());
    }

    const std::vector<int64_t>* getLongArray(const std::string& key) const {
        const NbtTag* t = getTag(key);
        if (!t || t->type() != NbtTagType::LongArray) return nullptr;
        return &std::get<std::vector<int64_t>>(t->value());
    }

    const NbtList* getList(const std::string& key) const {
        const NbtTag* t = getTag(key);
        return t ? t->asList() : nullptr;
    }

    const NbtCompound* getCompound(const std::string& key) const {
        const NbtTag* t = getTag(key);
        return t ? t->asCompound() : nullptr;
    }

    NbtCompound* getCompound(const std::string& key) {
        NbtTag* t = getTag(key);
        return t ? t->asCompound() : nullptr;
    }

    NbtCompound& setByte(const std::string& key, int8_t v) { setTag(key, NbtTag::makeByte(v)); return *this; }
    NbtCompound& setBool(const std::string& key, bool v) { return setByte(key, v ? 1 : 0); }
    NbtCompound& setShort(const std::string& key, int16_t v) { setTag(key, NbtTag::makeShort(v)); return *this; }
    NbtCompound& setInt(const std::string& key, int32_t v) { setTag(key, NbtTag::makeInt(v)); return *this; }
    NbtCompound& setLong(const std::string& key, int64_t v) { setTag(key, NbtTag::makeLong(v)); return *this; }
    NbtCompound& setFloat(const std::string& key, float v) { setTag(key, NbtTag::makeFloat(v)); return *this; }
    NbtCompound& setDouble(const std::string& key, double v) { setTag(key, NbtTag::makeDouble(v)); return *this; }
    NbtCompound& setString(const std::string& key, std::string v) { setTag(key, NbtTag::makeString(std::move(v))); return *this; }
    NbtCompound& setByteArray(const std::string& key, std::vector<int8_t> v) { setTag(key, NbtTag::makeByteArray(std::move(v))); return *this; }
    NbtCompound& setIntArray(const std::string& key, std::vector<int32_t> v) { setTag(key, NbtTag::makeIntArray(std::move(v))); return *this; }
    NbtCompound& setLongArray(const std::string& key, std::vector<int64_t> v) { setTag(key, NbtTag::makeLongArray(std::move(v))); return *this; }
    NbtCompound& setList(const std::string& key, NbtList v) { setTag(key, NbtTag::makeList(std::move(v))); return *this; }
    NbtCompound& setCompound(const std::string& key, NbtCompound v) { setTag(key, NbtTag::makeCompound(std::move(v))); return *this; }

    const std::map<std::string, NbtTag>& entries() const noexcept { return entries_; }

    // Serialization / Deserialization
    std::vector<uint8_t> toBytes(NbtFormat format = NbtFormat::DiskLE,
                                 const std::string& rootName = "") const;
    std::string toBase64(NbtFormat format = NbtFormat::DiskLE,
                         const std::string& rootName = "") const {
        return base64::encode(toBytes(format, rootName));
    }

    static std::optional<NbtCompound> fromBytes(const uint8_t* data, size_t size,
                                                NbtFormat format = NbtFormat::DiskLE);
    static std::optional<NbtCompound> fromBytes(const std::vector<uint8_t>& data,
                                                NbtFormat format = NbtFormat::DiskLE) {
        return fromBytes(data.data(), data.size(), format);
    }
    static std::optional<NbtCompound> fromBase64(const std::string& b64,
                                                 NbtFormat format = NbtFormat::DiskLE) {
        auto raw = base64::decode(b64);
        if (!raw) return std::nullopt;
        return fromBytes(*raw, format);
    }

private:
    std::map<std::string, NbtTag> entries_;
};

inline NbtTag NbtTag::makeList(NbtList v) {
    return NbtTag(NbtTagType::List, std::make_shared<NbtList>(std::move(v)));
}

inline NbtTag NbtTag::makeCompound(NbtCompound v) {
    return NbtTag(NbtTagType::Compound, std::make_shared<NbtCompound>(std::move(v)));
}

// ============================================================================
// Internal NBT Wire Codec (DiskLE & NetworkVarInt)
// ============================================================================

namespace detail {

inline std::string readNbtString(BinaryReader& r, NbtFormat fmt) {
    if (fmt == NbtFormat::NetworkVarInt) {
        return r.readString(NbtCompound::kMaxCollectionLen);
    }
    uint16_t len = r.readUInt16LE();
    if (!r.ok()) return {};
    auto bytes = r.readBytes(len, NbtCompound::kMaxCollectionLen);
    if (!r.ok()) return {};
    return std::string(reinterpret_cast<const char*>(bytes.data()), bytes.size());
}

inline void writeNbtString(BinaryWriter& w, const std::string& s, NbtFormat fmt) {
    if (fmt == NbtFormat::NetworkVarInt) {
        w.writeString(s);
        return;
    }
    const size_t len = s.size() > 65535 ? 65535 : s.size();
    w.writeUInt16LE(static_cast<uint16_t>(len));
    if (len > 0) {
        w.writeBytes(reinterpret_cast<const uint8_t*>(s.data()), len);
    }
}

inline int32_t readNbtInt(BinaryReader& r, NbtFormat fmt) {
    return (fmt == NbtFormat::NetworkVarInt) ? r.readVarInt32() : r.readInt32LE();
}

inline void writeNbtInt(BinaryWriter& w, int32_t v, NbtFormat fmt) {
    if (fmt == NbtFormat::NetworkVarInt) w.writeVarInt32(v);
    else w.writeInt32LE(v);
}

inline int64_t readNbtLong(BinaryReader& r, NbtFormat fmt) {
    return (fmt == NbtFormat::NetworkVarInt) ? r.readVarInt64() : r.readInt64LE();
}

inline void writeNbtLong(BinaryWriter& w, int64_t v, NbtFormat fmt) {
    if (fmt == NbtFormat::NetworkVarInt) w.writeVarInt64(v);
    else w.writeInt64LE(v);
}

inline bool readNbtPayload(BinaryReader& r, NbtTagType type, NbtFormat fmt, size_t depth, NbtTag& out) {
    if (!r.ok() || depth > NbtCompound::kMaxDepth) return false;

    switch (type) {
        case NbtTagType::End:
            out = NbtTag();
            return true;
        case NbtTagType::Byte: {
            int8_t v = r.readInt8();
            if (!r.ok()) return false;
            out = NbtTag::makeByte(v);
            return true;
        }
        case NbtTagType::Short: {
            int16_t v = r.readInt16LE();
            if (!r.ok()) return false;
            out = NbtTag::makeShort(v);
            return true;
        }
        case NbtTagType::Int: {
            int32_t v = readNbtInt(r, fmt);
            if (!r.ok()) return false;
            out = NbtTag::makeInt(v);
            return true;
        }
        case NbtTagType::Long: {
            int64_t v = readNbtLong(r, fmt);
            if (!r.ok()) return false;
            out = NbtTag::makeLong(v);
            return true;
        }
        case NbtTagType::Float: {
            float v = r.readFloatLE();
            if (!r.ok()) return false;
            out = NbtTag::makeFloat(v);
            return true;
        }
        case NbtTagType::Double: {
            double v = r.readDoubleLE();
            if (!r.ok()) return false;
            out = NbtTag::makeDouble(v);
            return true;
        }
        case NbtTagType::ByteArray: {
            int32_t count = readNbtInt(r, fmt);
            if (!r.ok() || count < 0 || static_cast<size_t>(count) > NbtCompound::kMaxCollectionLen) return false;
            std::vector<int8_t> arr;
            arr.reserve(static_cast<size_t>(count));
            for (int32_t i = 0; i < count; ++i) {
                arr.push_back(r.readInt8());
                if (!r.ok()) return false;
            }
            out = NbtTag::makeByteArray(std::move(arr));
            return true;
        }
        case NbtTagType::String: {
            std::string s = readNbtString(r, fmt);
            if (!r.ok()) return false;
            out = NbtTag::makeString(std::move(s));
            return true;
        }
        case NbtTagType::List: {
            uint8_t rawElemType = r.readUInt8();
            int32_t count = readNbtInt(r, fmt);
            if (!r.ok() || rawElemType > static_cast<uint8_t>(NbtTagType::LongArray) ||
                count < 0 || static_cast<size_t>(count) > NbtCompound::kMaxCollectionLen) {
                return false;
            }
            NbtList list{};
            list.elementType = static_cast<NbtTagType>(rawElemType);
            list.items.reserve(static_cast<size_t>(count));
            for (int32_t i = 0; i < count; ++i) {
                NbtTag elem;
                if (!readNbtPayload(r, list.elementType, fmt, depth + 1, elem)) return false;
                list.items.push_back(std::move(elem));
            }
            out = NbtTag::makeList(std::move(list));
            return true;
        }
        case NbtTagType::Compound: {
            NbtCompound comp;
            size_t count = 0;
            while (r.ok()) {
                uint8_t rawType = r.readUInt8();
                if (!r.ok()) return false;
                if (rawType == static_cast<uint8_t>(NbtTagType::End)) break;
                if (rawType > static_cast<uint8_t>(NbtTagType::LongArray) ||
                    ++count > NbtCompound::kMaxCollectionLen) {
                    return false;
                }
                std::string name = readNbtString(r, fmt);
                if (!r.ok()) return false;
                NbtTag child;
                if (!readNbtPayload(r, static_cast<NbtTagType>(rawType), fmt, depth + 1, child)) return false;
                comp.setTag(name, std::move(child));
            }
            out = NbtTag::makeCompound(std::move(comp));
            return true;
        }
        case NbtTagType::IntArray: {
            int32_t count = readNbtInt(r, fmt);
            if (!r.ok() || count < 0 || static_cast<size_t>(count) > NbtCompound::kMaxCollectionLen) return false;
            std::vector<int32_t> arr;
            arr.reserve(static_cast<size_t>(count));
            for (int32_t i = 0; i < count; ++i) {
                arr.push_back(readNbtInt(r, fmt));
                if (!r.ok()) return false;
            }
            out = NbtTag::makeIntArray(std::move(arr));
            return true;
        }
        case NbtTagType::LongArray: {
            int32_t count = readNbtInt(r, fmt);
            if (!r.ok() || count < 0 || static_cast<size_t>(count) > NbtCompound::kMaxCollectionLen) return false;
            std::vector<int64_t> arr;
            arr.reserve(static_cast<size_t>(count));
            for (int32_t i = 0; i < count; ++i) {
                arr.push_back(readNbtLong(r, fmt));
                if (!r.ok()) return false;
            }
            out = NbtTag::makeLongArray(std::move(arr));
            return true;
        }
    }
    return false;
}

inline void writeNbtPayload(BinaryWriter& w, const NbtTag& tag, NbtFormat fmt) {
    switch (tag.type()) {
        case NbtTagType::End:
            break;
        case NbtTagType::Byte:
            w.writeInt8(std::get<int8_t>(tag.value()));
            break;
        case NbtTagType::Short:
            w.writeInt16LE(std::get<int16_t>(tag.value()));
            break;
        case NbtTagType::Int:
            writeNbtInt(w, std::get<int32_t>(tag.value()), fmt);
            break;
        case NbtTagType::Long:
            writeNbtLong(w, std::get<int64_t>(tag.value()), fmt);
            break;
        case NbtTagType::Float:
            w.writeFloatLE(std::get<float>(tag.value()));
            break;
        case NbtTagType::Double:
            w.writeDoubleLE(std::get<double>(tag.value()));
            break;
        case NbtTagType::ByteArray: {
            const auto& arr = std::get<std::vector<int8_t>>(tag.value());
            writeNbtInt(w, static_cast<int32_t>(arr.size()), fmt);
            for (int8_t v : arr) w.writeInt8(v);
            break;
        }
        case NbtTagType::String:
            writeNbtString(w, std::get<std::string>(tag.value()), fmt);
            break;
        case NbtTagType::List: {
            const auto* list = tag.asList();
            if (!list) {
                w.writeUInt8(static_cast<uint8_t>(NbtTagType::End));
                writeNbtInt(w, 0, fmt);
                break;
            }
            w.writeUInt8(static_cast<uint8_t>(list->elementType));
            writeNbtInt(w, static_cast<int32_t>(list->items.size()), fmt);
            for (const auto& elem : list->items) {
                writeNbtPayload(w, elem, fmt);
            }
            break;
        }
        case NbtTagType::Compound: {
            const auto* comp = tag.asCompound();
            if (comp) {
                for (const auto& kv : comp->entries()) {
                    w.writeUInt8(static_cast<uint8_t>(kv.second.type()));
                    writeNbtString(w, kv.first, fmt);
                    writeNbtPayload(w, kv.second, fmt);
                }
            }
            w.writeUInt8(static_cast<uint8_t>(NbtTagType::End));
            break;
        }
        case NbtTagType::IntArray: {
            const auto& arr = std::get<std::vector<int32_t>>(tag.value());
            writeNbtInt(w, static_cast<int32_t>(arr.size()), fmt);
            for (int32_t v : arr) writeNbtInt(w, v, fmt);
            break;
        }
        case NbtTagType::LongArray: {
            const auto& arr = std::get<std::vector<int64_t>>(tag.value());
            writeNbtInt(w, static_cast<int32_t>(arr.size()), fmt);
            for (int64_t v : arr) writeNbtLong(w, v, fmt);
            break;
        }
    }
}

} // namespace detail

inline std::vector<uint8_t> NbtCompound::toBytes(NbtFormat format, const std::string& rootName) const {
    BinaryWriter w;
    w.writeUInt8(static_cast<uint8_t>(NbtTagType::Compound));
    detail::writeNbtString(w, rootName, format);
    for (const auto& kv : entries_) {
        w.writeUInt8(static_cast<uint8_t>(kv.second.type()));
        detail::writeNbtString(w, kv.first, format);
        detail::writeNbtPayload(w, kv.second, format);
    }
    w.writeUInt8(static_cast<uint8_t>(NbtTagType::End));
    return w.takeBytes();
}

inline std::optional<NbtCompound> NbtCompound::fromBytes(const uint8_t* data, size_t size, NbtFormat format) {
    if (!data || size == 0) return std::nullopt;
    BinaryReader r(data, size);
    uint8_t rootType = r.readUInt8();
    if (!r.ok() || rootType != static_cast<uint8_t>(NbtTagType::Compound)) return std::nullopt;
    (void)detail::readNbtString(r, format); // root name (biasanya "")
    if (!r.ok()) return std::nullopt;

    NbtTag rootTag;
    if (!detail::readNbtPayload(r, NbtTagType::Compound, format, 0, rootTag)) return std::nullopt;
    const NbtCompound* comp = rootTag.asCompound();
    if (!comp) return std::nullopt;
    return *comp;
}

} // namespace mantle::sdk
