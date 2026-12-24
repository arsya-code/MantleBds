#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// 5.26 Cryptography, Hashing, Base64, CSPRNG & UUID v4 Domain (Domain #26, ABI v1)
// ============================================================================
// @stability stable @backend pure
typedef struct MantleCryptoApi {
    uint32_t structSize;
    // SHA-256 (raw 32-byte digest and two-pass lowercase hex string)
    bool (*sha256)(const uint8_t* data, size_t len, uint8_t outDigest32[32]);
    size_t (*sha256Hex)(const uint8_t* data, size_t len, char* outBuf, size_t bufSize);
    // HMAC-SHA256 (raw 32-byte digest, hex string, and constant-time verification)
    bool (*hmacSha256)(const uint8_t* key, size_t keyLen,
                       const uint8_t* data, size_t dataLen, uint8_t outDigest32[32]);
    size_t (*hmacSha256Hex)(const uint8_t* key, size_t keyLen,
                            const uint8_t* data, size_t dataLen, char* outBuf, size_t bufSize);
    bool (*verifyHmacSha256)(const uint8_t* data, size_t dataLen,
                             const char* secret, const char* expectedHexSignature);
    // Constant-time byte comparison (mitigates timing attacks)
    bool (*constantTimeEquals)(const uint8_t* a, size_t aLen, const uint8_t* b, size_t bLen);
    // Two-pass Base64 encode/decode
    size_t (*base64Encode)(const uint8_t* data, size_t len, char* outBuf, size_t bufSize);
    size_t (*base64Decode)(const char* encoded, size_t encodedLen, uint8_t* outBuf, size_t bufSize);
    // CSPRNG & RFC 4122 UUID v4
    bool (*randomBytes)(uint8_t* outBuf, size_t len);
    bool (*generateUuidV4)(char outUuid37[37]);
} MantleCryptoApi;

#ifdef __cplusplus
}
#endif
