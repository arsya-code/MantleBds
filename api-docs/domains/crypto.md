# `ctx->crypto` (`MantleCryptoApi` / `CryptoManager`)

Domain ke-26 `MantleAPI v1` untuk primitif kriptografi, hashing, encoding Base64, CSPRNG, dan UUID v4 murni C++17 (zero-dependency, tanpa memerlukan OpenSSL).

| Fungsi | Signature Ringkas | Deskripsi |
|---|---|---|
| `sha256` | `bool sha256(const uint8_t* data, size_t len, uint8_t outDigest32[32])` | Menghitung digest SHA-256 biner 32 byte. |
| `sha256Hex` | `size_t sha256Hex(const uint8_t* data, size_t len, char* outBuf, size_t bufSize)` | Two-pass SHA-256 lowercase hex (64 karakter). |
| `hmacSha256` | `bool hmacSha256(const uint8_t* key, size_t keyLen, const uint8_t* data, size_t dataLen, uint8_t outDigest32[32])` | Menghitung digest HMAC-SHA256 biner 32 byte. |
| `hmacSha256Hex` | `size_t hmacSha256Hex(const uint8_t* key, size_t keyLen, const uint8_t* data, size_t dataLen, char* outBuf, size_t bufSize)` | Two-pass HMAC-SHA256 lowercase hex (64 karakter). |
| `verifyHmacSha256` | `bool verifyHmacSha256(const uint8_t* data, size_t dataLen, const char* secret, const char* expectedHexSignature)` | Verifikasi HMAC-SHA256 *constant-time* (mendukung prefix `sha256=`). |
| `constantTimeEquals` | `bool constantTimeEquals(const uint8_t* a, size_t aLen, const uint8_t* b, size_t bLen)` | Perbandingan byte *constant-time* anti-timing attack. |
| `base64Encode` | `size_t base64Encode(const uint8_t* data, size_t len, char* outBuf, size_t bufSize)` | Two-pass Base64 encode. |
| `base64Decode` | `size_t base64Decode(const char* encoded, size_t encodedLen, uint8_t* outBuf, size_t bufSize)` | Two-pass Base64 decode. |
| `randomBytes` | `bool randomBytes(uint8_t* outBuf, size_t len)` | CSPRNG byte acak (`/dev/urandom` + fallback `std::random_device`). |
| `generateUuidV4` | `bool generateUuidV4(char outUuid37[37])` | Menghasilkan UUID v4 standar RFC 4122. |
| `base64UrlEncode` | `size_t base64UrlEncode(const uint8_t* data, size_t len, char* outBuf, size_t bufSize)` | Two-pass URL-safe Base64 encode tanpa padding (RFC 4648 §5, untuk JWT/OAuth). |
| `base64UrlDecode` | `size_t base64UrlDecode(const char* encoded, size_t encodedLen, uint8_t* outBuf, size_t bufSize)` | Two-pass URL-safe Base64 decode. |
| `hexEncode` | `size_t hexEncode(const uint8_t* data, size_t len, char* outBuf, size_t bufSize)` | Two-pass lowercase hex encode (`2 * len` karakter). |
| `hexDecode` | `size_t hexDecode(const char* hex, size_t hexLen, uint8_t* outBuf, size_t bufSize)` | Two-pass hex decode (menolak panjang ganjil / karakter non-hex). |
| `pbkdf2Sha256` | `bool pbkdf2Sha256(const uint8_t* password, size_t passwordLen, const uint8_t* salt, size_t saltLen, uint32_t iterations, uint8_t* outKey, size_t keyLen)` | Derivasi kunci PBKDF2-HMAC-SHA256 standar RFC 2898. |
