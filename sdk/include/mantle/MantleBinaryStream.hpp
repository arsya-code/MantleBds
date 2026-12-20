#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string>
#include <vector>

namespace mantle::sdk {

struct BlockPos {
    int32_t x = 0;
    int32_t y = 0;
    int32_t z = 0;
};

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct Uuid {
    std::array<uint8_t, 16> bytes{};
};

// ============================================================================
// Base64 Codec (RFC 4648) — dipakai bersama MantleNbt.hpp & nbtBase64 APIs
// ============================================================================

namespace base64 {

inline std::string encode(const uint8_t* data, size_t len) {
    static constexpr char kTable[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    if (!data || len == 0) return {};

    std::string out;
    out.reserve(((len + 2) / 3) * 4);
    size_t i = 0;
    while (i + 3 <= len) {
        uint32_t v = (uint32_t(data[i]) << 16) | (uint32_t(data[i + 1]) << 8) | uint32_t(data[i + 2]);
        out.push_back(kTable[(v >> 18) & 0x3F]);
        out.push_back(kTable[(v >> 12) & 0x3F]);
        out.push_back(kTable[(v >> 6) & 0x3F]);
        out.push_back(kTable[v & 0x3F]);
        i += 3;
    }
    const size_t rem = len - i;
    if (rem == 1) {
        uint32_t v = uint32_t(data[i]) << 16;
        out.push_back(kTable[(v >> 18) & 0x3F]);
        out.push_back(kTable[(v >> 12) & 0x3F]);
        out.push_back('=');
        out.push_back('=');
    } else if (rem == 2) {
        uint32_t v = (uint32_t(data[i]) << 16) | (uint32_t(data[i + 1]) << 8);
        out.push_back(kTable[(v >> 18) & 0x3F]);
        out.push_back(kTable[(v >> 12) & 0x3F]);
        out.push_back(kTable[(v >> 6) & 0x3F]);
        out.push_back('=');
    }
    return out;
}

inline std::string encode(const std::vector<uint8_t>& data) {
    return encode(data.data(), data.size());
}

inline std::optional<std::vector<uint8_t>> decode(const std::string& input) {
    auto decodeChar = [](unsigned char c) -> int {
        if (c >= 'A' && c <= 'Z') return c - 'A';
        if (c >= 'a' && c <= 'z') return c - 'a' + 26;
        if (c >= '0' && c <= '9') return c - '0' + 52;
        if (c == '+') return 62;
        if (c == '/') return 63;
        return -1;
    };

    std::vector<uint8_t> out;
    out.reserve((input.size() / 4) * 3);

    uint32_t buf = 0;
    int bits = 0;
    bool sawPadding = false;

    for (unsigned char c : input) {
        if (c == ' ' || c == '\r' || c == '\n' || c == '\t') continue;
        if (c == '=') {
            sawPadding = true;
            continue;
        }
        if (sawPadding) return std::nullopt;
        int val = decodeChar(c);
        if (val < 0) return std::nullopt;
        buf = (buf << 6) | uint32_t(val);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back(static_cast<uint8_t>((buf >> bits) & 0xFF));
        }
    }
    return out;
}

} // namespace base64

// ============================================================================
// ZigZag Encoding Helpers (Bedrock Signed VarInt32 / VarInt64)
// ============================================================================

inline constexpr uint32_t zigzagEncode32(int32_t v) noexcept {
    return (static_cast<uint32_t>(v) << 1) ^ static_cast<uint32_t>(v >> 31);
}

inline constexpr int32_t zigzagDecode32(uint32_t v) noexcept {
    return static_cast<int32_t>((v >> 1) ^ (~(v & 1u) + 1u));
}

inline constexpr uint64_t zigzagEncode64(int64_t v) noexcept {
    return (static_cast<uint64_t>(v) << 1) ^ static_cast<uint64_t>(v >> 63);
}

inline constexpr int64_t zigzagDecode64(uint64_t v) noexcept {
    return static_cast<int64_t>((v >> 1) ^ (~(v & 1ull) + 1ull));
}

// ============================================================================
// Bounds-Checked Bedrock BinaryReader
// ============================================================================

class BinaryReader {
public:
    BinaryReader(const uint8_t* data, size_t size) noexcept
        : data_(data), size_(data ? size : 0), pos_(0), ok_(data != nullptr || size == 0) {}

    explicit BinaryReader(const std::vector<uint8_t>& buf) noexcept
        : BinaryReader(buf.data(), buf.size()) {}

    bool ok() const noexcept { return ok_; }
    size_t offset() const noexcept { return pos_; }
    size_t size() const noexcept { return size_; }
    size_t remaining() const noexcept { return pos_ <= size_ ? (size_ - pos_) : 0; }
    bool eof() const noexcept { return pos_ >= size_; }

    bool skip(size_t n) noexcept {
        if (!ok_ || n > remaining()) {
            ok_ = false;
            return false;
        }
        pos_ += n;
        return true;
    }

    uint8_t readUInt8() noexcept {
        if (!ok_ || remaining() < 1) {
            ok_ = false;
            return 0;
        }
        return data_[pos_++];
    }

    int8_t readInt8() noexcept { return static_cast<int8_t>(readUInt8()); }
    bool readBool() noexcept { return readUInt8() != 0; }

    uint16_t readUInt16LE() noexcept {
        if (!ok_ || remaining() < 2) {
            ok_ = false;
            return 0;
        }
        uint16_t v = static_cast<uint16_t>(data_[pos_]) |
                     (static_cast<uint16_t>(data_[pos_ + 1]) << 8);
        pos_ += 2;
        return v;
    }

    int16_t readInt16LE() noexcept { return static_cast<int16_t>(readUInt16LE()); }

    uint16_t readUInt16BE() noexcept {
        if (!ok_ || remaining() < 2) {
            ok_ = false;
            return 0;
        }
        uint16_t v = (static_cast<uint16_t>(data_[pos_]) << 8) |
                     static_cast<uint16_t>(data_[pos_ + 1]);
        pos_ += 2;
        return v;
    }

    uint32_t readUInt32LE() noexcept {
        if (!ok_ || remaining() < 4) {
            ok_ = false;
            return 0;
        }
        uint32_t v = static_cast<uint32_t>(data_[pos_]) |
                     (static_cast<uint32_t>(data_[pos_ + 1]) << 8) |
                     (static_cast<uint32_t>(data_[pos_ + 2]) << 16) |
                     (static_cast<uint32_t>(data_[pos_ + 3]) << 24);
        pos_ += 4;
        return v;
    }

    int32_t readInt32LE() noexcept { return static_cast<int32_t>(readUInt32LE()); }

    uint32_t readUInt32BE() noexcept {
        if (!ok_ || remaining() < 4) {
            ok_ = false;
            return 0;
        }
        uint32_t v = (static_cast<uint32_t>(data_[pos_]) << 24) |
                     (static_cast<uint32_t>(data_[pos_ + 1]) << 16) |
                     (static_cast<uint32_t>(data_[pos_ + 2]) << 8) |
                     static_cast<uint32_t>(data_[pos_ + 3]);
        pos_ += 4;
        return v;
    }

    uint64_t readUInt64LE() noexcept {
        if (!ok_ || remaining() < 8) {
            ok_ = false;
            return 0;
        }
        uint64_t v = 0;
        for (int i = 0; i < 8; ++i) {
            v |= static_cast<uint64_t>(data_[pos_ + i]) << (i * 8);
        }
        pos_ += 8;
        return v;
    }

    int64_t readInt64LE() noexcept { return static_cast<int64_t>(readUInt64LE()); }

    float readFloatLE() noexcept {
        uint32_t bits = readUInt32LE();
        float f = 0.0f;
        std::memcpy(&f, &bits, sizeof(float));
        return f;
    }

    double readDoubleLE() noexcept {
        uint64_t bits = readUInt64LE();
        double d = 0.0;
        std::memcpy(&d, &bits, sizeof(double));
        return d;
    }

    // Unsigned LEB128 VarUInt32 (maks 5 byte)
    uint32_t readVarUInt32() noexcept {
        if (!ok_) return 0;
        uint32_t out = 0;
        for (int shift = 0; shift < 35; shift += 7) {
            if (pos_ >= size_) {
                ok_ = false;
                return 0;
            }
            uint8_t b = data_[pos_++];
            out |= static_cast<uint32_t>(b & 0x7Fu) << shift;
            if ((b & 0x80u) == 0) return out;
        }
        ok_ = false;
        return 0;
    }

    // Signed ZigZag VarInt32
    int32_t readVarInt32() noexcept {
        return zigzagDecode32(readVarUInt32());
    }

    // Unsigned LEB128 VarUInt64 (maks 10 byte)
    uint64_t readVarUInt64() noexcept {
        if (!ok_) return 0;
        uint64_t out = 0;
        for (int shift = 0; shift < 70; shift += 7) {
            if (pos_ >= size_) {
                ok_ = false;
                return 0;
            }
            uint8_t b = data_[pos_++];
            out |= static_cast<uint64_t>(b & 0x7Fu) << shift;
            if ((b & 0x80u) == 0) return out;
        }
        ok_ = false;
        return 0;
    }

    // Signed ZigZag VarInt64
    int64_t readVarInt64() noexcept {
        return zigzagDecode64(readVarUInt64());
    }

    std::vector<uint8_t> readBytes(size_t len, size_t maxLen = 8 * 1024 * 1024) {
        if (!ok_ || len > maxLen || len > remaining()) {
            ok_ = false;
            return {};
        }
        std::vector<uint8_t> out(data_ + pos_, data_ + pos_ + len);
        pos_ += len;
        return out;
    }

    // Bedrock String: VarUInt32 length + UTF-8 bytes
    std::string readString(size_t maxLen = 1024 * 1024) {
        uint32_t len = readVarUInt32();
        if (!ok_ || len > maxLen || len > remaining()) {
            ok_ = false;
            return {};
        }
        std::string out(reinterpret_cast<const char*>(data_ + pos_), len);
        pos_ += len;
        return out;
    }

    Vec2 readVec2() noexcept {
        Vec2 v{};
        v.x = readFloatLE();
        v.y = readFloatLE();
        return v;
    }

    Vec3 readVec3() noexcept {
        Vec3 v{};
        v.x = readFloatLE();
        v.y = readFloatLE();
        v.z = readFloatLE();
        return v;
    }

    // BDS 1.26+ NetworkBlockPosition: ZigZag X, ZigZag Y, ZigZag Z (lihat BUG-019)
    BlockPos readNetworkBlockPos() noexcept {
        BlockPos p{};
        p.x = readVarInt32();
        p.y = readVarInt32();
        p.z = readVarInt32();
        return p;
    }

    // Varian NetworkBlockPos dengan Y VarUInt32 (dipakai beberapa paket legacy/spesifik)
    BlockPos readUnsignedYBlockPos() noexcept {
        BlockPos p{};
        p.x = readVarInt32();
        p.y = static_cast<int32_t>(readVarUInt32());
        p.z = readVarInt32();
        return p;
    }

    Uuid readUuid() noexcept {
        Uuid u{};
        if (!ok_ || remaining() < 16) {
            ok_ = false;
            return u;
        }
        std::memcpy(u.bytes.data(), data_ + pos_, 16);
        pos_ += 16;
        return u;
    }

private:
    const uint8_t* data_ = nullptr;
    size_t size_ = 0;
    size_t pos_ = 0;
    bool ok_ = false;
};

// ============================================================================
// Bedrock BinaryWriter
// ============================================================================

class BinaryWriter {
public:
    BinaryWriter() = default;
    explicit BinaryWriter(size_t initialCapacity) { buf_.reserve(initialCapacity); }

    void reserve(size_t n) { buf_.reserve(n); }
    void clear() noexcept { buf_.clear(); }
    size_t size() const noexcept { return buf_.size(); }
    const uint8_t* data() const noexcept { return buf_.data(); }
    const std::vector<uint8_t>& bytes() const noexcept { return buf_; }
    std::vector<uint8_t> takeBytes() noexcept { return std::move(buf_); }

    void writeUInt8(uint8_t v) { buf_.push_back(v); }
    void writeInt8(int8_t v) { writeUInt8(static_cast<uint8_t>(v)); }
    void writeBool(bool v) { writeUInt8(v ? 1u : 0u); }

    void writeUInt16LE(uint16_t v) {
        buf_.push_back(static_cast<uint8_t>(v & 0xFFu));
        buf_.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
    }

    void writeInt16LE(int16_t v) { writeUInt16LE(static_cast<uint16_t>(v)); }

    void writeUInt16BE(uint16_t v) {
        buf_.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
        buf_.push_back(static_cast<uint8_t>(v & 0xFFu));
    }

    void writeUInt32LE(uint32_t v) {
        buf_.push_back(static_cast<uint8_t>(v & 0xFFu));
        buf_.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
        buf_.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
        buf_.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
    }

    void writeInt32LE(int32_t v) { writeUInt32LE(static_cast<uint32_t>(v)); }

    void writeUInt32BE(uint32_t v) {
        buf_.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
        buf_.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
        buf_.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
        buf_.push_back(static_cast<uint8_t>(v & 0xFFu));
    }

    void writeUInt64LE(uint64_t v) {
        for (int i = 0; i < 8; ++i) {
            buf_.push_back(static_cast<uint8_t>((v >> (i * 8)) & 0xFFu));
        }
    }

    void writeInt64LE(int64_t v) { writeUInt64LE(static_cast<uint64_t>(v)); }

    void writeFloatLE(float f) {
        uint32_t bits = 0;
        std::memcpy(&bits, &f, sizeof(float));
        writeUInt32LE(bits);
    }

    void writeDoubleLE(double d) {
        uint64_t bits = 0;
        std::memcpy(&bits, &d, sizeof(double));
        writeUInt64LE(bits);
    }

    void writeVarUInt32(uint32_t v) {
        while (v >= 0x80u) {
            buf_.push_back(static_cast<uint8_t>((v & 0x7Fu) | 0x80u));
            v >>= 7;
        }
        buf_.push_back(static_cast<uint8_t>(v));
    }

    void writeVarInt32(int32_t v) { writeVarUInt32(zigzagEncode32(v)); }

    void writeVarUInt64(uint64_t v) {
        while (v >= 0x80ull) {
            buf_.push_back(static_cast<uint8_t>((v & 0x7Full) | 0x80ull));
            v >>= 7;
        }
        buf_.push_back(static_cast<uint8_t>(v));
    }

    void writeVarInt64(int64_t v) { writeVarUInt64(zigzagEncode64(v)); }

    void writeBytes(const uint8_t* data, size_t len) {
        if (data && len > 0) {
            buf_.insert(buf_.end(), data, data + len);
        }
    }

    void writeBytes(const std::vector<uint8_t>& data) {
        writeBytes(data.data(), data.size());
    }

    void writeString(const std::string& s) {
        writeVarUInt32(static_cast<uint32_t>(s.size()));
        if (!s.empty()) {
            const auto* p = reinterpret_cast<const uint8_t*>(s.data());
            buf_.insert(buf_.end(), p, p + s.size());
        }
    }

    void writeVec2(float x, float y) {
        writeFloatLE(x);
        writeFloatLE(y);
    }

    void writeVec2(const Vec2& v) { writeVec2(v.x, v.y); }

    void writeVec3(float x, float y, float z) {
        writeFloatLE(x);
        writeFloatLE(y);
        writeFloatLE(z);
    }

    void writeVec3(const Vec3& v) { writeVec3(v.x, v.y, v.z); }

    // BDS 1.26+ NetworkBlockPosition: ZigZag X, ZigZag Y, ZigZag Z
    void writeNetworkBlockPos(int32_t x, int32_t y, int32_t z) {
        writeVarInt32(x);
        writeVarInt32(y);
        writeVarInt32(z);
    }

    void writeNetworkBlockPos(const BlockPos& p) { writeNetworkBlockPos(p.x, p.y, p.z); }

    void writeUnsignedYBlockPos(int32_t x, int32_t y, int32_t z) {
        writeVarInt32(x);
        writeVarUInt32(static_cast<uint32_t>(y));
        writeVarInt32(z);
    }

    void writeUuid(const Uuid& u) {
        buf_.insert(buf_.end(), u.bytes.begin(), u.bytes.end());
    }

private:
    std::vector<uint8_t> buf_;
};

} // namespace mantle::sdk
