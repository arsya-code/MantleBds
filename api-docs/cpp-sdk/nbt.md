# C++17 SDK: NBT Parser & Serializer (`MantleNbt.hpp`)

`sdk/include/mantle/MantleNbt.hpp` menyediakan tipe & utilitas lengkap untuk membaca, membuat, memodifikasi, dan menserialisasi **Named Binary Tag (NBT)** format Bedrock Little-Endian, Network VarInt, maupun SNBT (Stringified NBT).

## Enum Tipe & Format NBT
- **`NbtTagType : uint8_t`**: `End(0)`, `Byte(1)`, `Short(2)`, `Int(3)`, `Long(4)`, `Float(5)`, `Double(6)`, `ByteArray(7)`, `String(8)`, `List(9)`, `Compound(10)`, `IntArray(11)`, `LongArray(12)`.
- **`NbtFormat : uint8_t`**: `LittleEndian`, `Network`, `BigEndian`.

## Contoh Penggunaan
```cpp
#include "mantle/MantleNbt.hpp"

mantle::sdk::NbtCompound tag;
tag.setString("custom_id", "excalibur");
tag.setInt("level", 10);
std::string bytes = tag.toBinary(mantle::sdk::NbtFormat::LittleEndian);
std::string snbt  = tag.toSnbt();
```

---

## Referensi Kelas (`MantleNbt.hpp`)

### `class mantle::sdk::NbtTag`

**Public Methods (21):**
```cpp
NbtTag() = default;
NbtTag(NbtTagType t, Storage v) : type_(t), value_(std::move(v));
static NbtTag makeByte(int8_t v);
static NbtTag makeShort(int16_t v);
static NbtTag makeInt(int32_t v);
static NbtTag makeLong(int64_t v);
static NbtTag makeFloat(float v);
static NbtTag makeDouble(double v);
static NbtTag makeByteArray(std::vector<int8_t> v);
static NbtTag makeString(std::string v);
static NbtTag makeList(NbtList v);
static NbtTag makeCompound(NbtCompound v);
static NbtTag makeIntArray(std::vector<int32_t> v);
static NbtTag makeLongArray(std::vector<int64_t> v);
NbtTagType type() const noexcept;
const Storage& value() const noexcept;
Storage& value() noexcept;
const NbtList* asList() const noexcept;
NbtList* asList() noexcept;
const NbtCompound* asCompound() const noexcept;
NbtCompound* asCompound() noexcept;
```

### `struct mantle::sdk::NbtList`

**Public Fields:**
```cpp
NbtTagType elementType = NbtTagType::End;
std::vector<NbtTag> items;
```

### `class mantle::sdk::NbtCompound`

**Public Fields:**
```cpp
static constexpr size_t kMaxDepth = 64;
static constexpr size_t kMaxCollectionLen = 65536;
const std::string& rootName = "") const;
NbtFormat format = NbtFormat::DiskLE);
```

**Public Methods (43):**
```cpp
NbtCompound() = default;
bool has(const std::string& key) const;
bool remove(const std::string& key);
size_t size() const noexcept;
bool empty() const noexcept;
void clear() noexcept;
std::vector<std::string> keys() const;
const NbtTag* getTag(const std::string& key) const;
NbtTag* getTag(const std::string& key);
void setTag(const std::string& key, NbtTag tag);
std::optional<int8_t> getByte(const std::string& key) const;
std::optional<bool> getBool(const std::string& key) const;
std::optional<int16_t> getShort(const std::string& key) const;
std::optional<int32_t> getInt(const std::string& key) const;
std::optional<int64_t> getLong(const std::string& key) const;
std::optional<float> getFloat(const std::string& key) const;
std::optional<double> getDouble(const std::string& key) const;
std::optional<std::string> getString(const std::string& key) const;
const std::vector<int8_t>* getByteArray(const std::string& key) const;
const std::vector<int32_t>* getIntArray(const std::string& key) const;
const std::vector<int64_t>* getLongArray(const std::string& key) const;
const NbtList* getList(const std::string& key) const;
const NbtCompound* getCompound(const std::string& key) const;
NbtCompound* getCompound(const std::string& key);
NbtCompound& setByte(const std::string& key, int8_t v);
NbtCompound& setBool(const std::string& key, bool v);
NbtCompound& setShort(const std::string& key, int16_t v);
NbtCompound& setInt(const std::string& key, int32_t v);
NbtCompound& setLong(const std::string& key, int64_t v);
NbtCompound& setFloat(const std::string& key, float v);
NbtCompound& setDouble(const std::string& key, double v);
NbtCompound& setString(const std::string& key, std::string v);
NbtCompound& setByteArray(const std::string& key, std::vector<int8_t> v);
NbtCompound& setIntArray(const std::string& key, std::vector<int32_t> v);
NbtCompound& setLongArray(const std::string& key, std::vector<int64_t> v);
NbtCompound& setList(const std::string& key, NbtList v);
NbtCompound& setCompound(const std::string& key, NbtCompound v);
const std::map<std::string, NbtTag>& entries() const noexcept;
std::vector<uint8_t> toBytes(NbtFormat format = NbtFormat::DiskLE, const std::string& rootName = "") const;
std::string toBase64(NbtFormat format = NbtFormat::DiskLE, const std::string& rootName = "") const;
static std::optional<NbtCompound> fromBytes(const uint8_t* data, size_t size, NbtFormat format = NbtFormat::DiskLE);
static std::optional<NbtCompound> fromBytes(const std::vector<uint8_t>& data, NbtFormat format = NbtFormat::DiskLE);
static std::optional<NbtCompound> fromBase64(const std::string& b64, NbtFormat format = NbtFormat::DiskLE);
```

---
[← Kembali ke Indeks](../README.md)