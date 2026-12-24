#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class CryptoManager {
public:
    explicit CryptoManager(const MantleCryptoApi* api = nullptr) : api_(api) {}

    bool sha256(const uint8_t* data, size_t len, uint8_t outDigest32[32]) const {
        return detail::hasFn(api_, offsetof(MantleCryptoApi, sha256), &MantleCryptoApi::sha256) &&
               api_->sha256(data, len, outDigest32);
    }

    std::string sha256Hex(const uint8_t* data, size_t len) const {
        if (!api_ || !api_->sha256Hex) return {};
        const size_t needed = api_->sha256Hex(data, len, nullptr, 0);
        if (needed == 0) return {};
        std::string out(needed + 1, '\0');
        const size_t n = api_->sha256Hex(data, len, out.data(), out.size());
        out.resize(n < needed ? n : needed);
        return out;
    }

    std::string sha256Hex(const std::string& text) const {
        return sha256Hex(reinterpret_cast<const uint8_t*>(text.data()), text.size());
    }

    bool hmacSha256(const uint8_t* key, size_t keyLen,
                    const uint8_t* data, size_t dataLen, uint8_t outDigest32[32]) const {
        return api_ && api_->hmacSha256 && api_->hmacSha256(key, keyLen, data, dataLen, outDigest32);
    }

    std::string hmacSha256Hex(const std::string& key, const std::string& data) const {
        if (!api_ || !api_->hmacSha256Hex) return {};
        const size_t needed = api_->hmacSha256Hex(
            reinterpret_cast<const uint8_t*>(key.data()), key.size(),
            reinterpret_cast<const uint8_t*>(data.data()), data.size(),
            nullptr, 0);
        if (needed == 0) return {};
        std::string out(needed + 1, '\0');
        const size_t n = api_->hmacSha256Hex(
            reinterpret_cast<const uint8_t*>(key.data()), key.size(),
            reinterpret_cast<const uint8_t*>(data.data()), data.size(),
            out.data(), out.size());
        out.resize(n < needed ? n : needed);
        return out;
    }

    bool verifyHmacSha256(const uint8_t* data, size_t dataLen,
                          const std::string& secret, const std::string& expectedHexSignature) const {
        return api_ && api_->verifyHmacSha256 &&
               api_->verifyHmacSha256(data, dataLen, secret.c_str(), expectedHexSignature.c_str());
    }

    bool constantTimeEquals(const uint8_t* a, size_t aLen, const uint8_t* b, size_t bLen) const {
        return api_ && api_->constantTimeEquals && api_->constantTimeEquals(a, aLen, b, bLen);
    }

    std::string base64Encode(const uint8_t* data, size_t len) const {
        if (!api_ || !api_->base64Encode) return {};
        const size_t needed = api_->base64Encode(data, len, nullptr, 0);
        if (needed == 0) return {};
        std::string out(needed + 1, '\0');
        const size_t n = api_->base64Encode(data, len, out.data(), out.size());
        out.resize(n < needed ? n : needed);
        return out;
    }

    std::vector<uint8_t> base64Decode(const std::string& encoded) const {
        std::vector<uint8_t> out;
        if (!api_ || !api_->base64Decode || encoded.empty()) return out;
        const size_t needed = api_->base64Decode(encoded.data(), encoded.size(), nullptr, 0);
        if (needed == 0) return out;
        out.resize(needed);
        const size_t n = api_->base64Decode(encoded.data(), encoded.size(), out.data(), out.size());
        out.resize(n < out.size() ? n : out.size());
        return out;
    }

    bool randomBytes(uint8_t* outBuf, size_t len) const {
        return api_ && api_->randomBytes && api_->randomBytes(outBuf, len);
    }

    std::string generateUuidV4() const {
        if (!api_ || !api_->generateUuidV4) return {};
        std::string buf(37, '\0');
        if (!api_->generateUuidV4(buf.data())) return {};
        buf.resize(std::strlen(buf.c_str()));
        return buf;
    }

    const MantleCryptoApi* raw() const { return api_; }
    const MantleCryptoApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleCryptoApi* api_ = nullptr;
};

} // namespace mantle::sdk
