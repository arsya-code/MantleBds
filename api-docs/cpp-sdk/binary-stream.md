# C++17 SDK: Binary Stream & Base64 (`MantleBinaryStream.hpp`)

`sdk/include/mantle/MantleBinaryStream.hpp` menyediakan `BinaryReader` dan `BinaryWriter` kompatibel protokol jaringan Minecraft Bedrock (VarInt, VarLong, ZigZag signed, Little-Endian primitives, String, Vec2/Vec3, BlockPos, UUID) serta utilitas `mantle::sdk::base64::encode` / `decode`.

## Contoh Penggunaan
```cpp
#include "mantle/MantleBinaryStream.hpp"

mantle::sdk::BinaryWriter writer;
writer.writeVarUint32(42);
writer.writeString("MantleBDS");
std::string encoded = mantle::sdk::base64::encode(writer.bytes());

mantle::sdk::BinaryReader reader(writer.data(), writer.size());
uint32_t id = reader.readVarUint32();
std::string label = reader.readString();
```

---

## Referensi Kelas & Struct (`MantleBinaryStream.hpp`)

### `class mantle::sdk::BinaryReader`

**Public Methods (32):**
```cpp
BinaryReader(const uint8_t* data, size_t size) noexcept : data_(data), size_(data ? size : 0), pos_(0), ok_(data != nullptr || size == 0);
explicit BinaryReader(const std::vector<uint8_t>& buf) noexcept : BinaryReader(buf.data(), buf.size());
bool ok() const noexcept;
size_t offset() const noexcept;
size_t size() const noexcept;
size_t remaining() const noexcept;
bool eof() const noexcept;
bool skip(size_t n) noexcept;
uint8_t readUInt8() noexcept;
int8_t readInt8() noexcept;
bool readBool() noexcept;
uint16_t readUInt16LE() noexcept;
int16_t readInt16LE() noexcept;
uint16_t readUInt16BE() noexcept;
uint32_t readUInt32LE() noexcept;
int32_t readInt32LE() noexcept;
uint32_t readUInt32BE() noexcept;
uint64_t readUInt64LE() noexcept;
int64_t readInt64LE() noexcept;
float readFloatLE() noexcept;
double readDoubleLE() noexcept;
uint32_t readVarUInt32() noexcept;
int32_t readVarInt32() noexcept;
uint64_t readVarUInt64() noexcept;
int64_t readVarInt64() noexcept;
std::vector<uint8_t> readBytes(size_t len, size_t maxLen = 8 * 1024 * 1024);
std::string readString(size_t maxLen = 1024 * 1024);
Vec2 readVec2() noexcept;
Vec3 readVec3() noexcept;
BlockPos readNetworkBlockPos() noexcept;
BlockPos readUnsignedYBlockPos() noexcept;
Uuid readUuid() noexcept;
```

### `class mantle::sdk::BinaryWriter`

**Public Methods (36):**
```cpp
BinaryWriter() = default;
explicit BinaryWriter(size_t initialCapacity);
void reserve(size_t n);
void clear() noexcept;
size_t size() const noexcept;
const uint8_t* data() const noexcept;
const std::vector<uint8_t>& bytes() const noexcept;
std::vector<uint8_t> takeBytes() noexcept;
void writeUInt8(uint8_t v);
void writeInt8(int8_t v);
void writeBool(bool v);
void writeUInt16LE(uint16_t v);
void writeInt16LE(int16_t v);
void writeUInt16BE(uint16_t v);
void writeUInt32LE(uint32_t v);
void writeInt32LE(int32_t v);
void writeUInt32BE(uint32_t v);
void writeUInt64LE(uint64_t v);
void writeInt64LE(int64_t v);
void writeFloatLE(float f);
void writeDoubleLE(double d);
void writeVarUInt32(uint32_t v);
void writeVarInt32(int32_t v);
void writeVarUInt64(uint64_t v);
void writeVarInt64(int64_t v);
void writeBytes(const uint8_t* data, size_t len);
void writeBytes(const std::vector<uint8_t>& data);
void writeString(const std::string& s);
void writeVec2(float x, float y);
void writeVec2(const Vec2& v);
void writeVec3(float x, float y, float z);
void writeVec3(const Vec3& v);
void writeNetworkBlockPos(int32_t x, int32_t y, int32_t z);
void writeNetworkBlockPos(const BlockPos& p);
void writeUnsignedYBlockPos(int32_t x, int32_t y, int32_t z);
void writeUuid(const Uuid& u);
```

### `struct mantle::sdk::BlockPos`

**Public Fields:**
```cpp
int32_t x = 0;
int32_t y = 0;
int32_t z = 0;
```

### `struct mantle::sdk::Vec2`

**Public Fields:**
```cpp
float x = 0.0f;
float y = 0.0f;
```

### `struct mantle::sdk::Vec3`

**Public Fields:**
```cpp
float x = 0.0f;
float y = 0.0f;
float z = 0.0f;
```

### `struct mantle::sdk::Uuid`

**Public Fields:**
```cpp
std::array<uint8_t, 16> bytes{};
```

---
[← Kembali ke Indeks](../README.md)