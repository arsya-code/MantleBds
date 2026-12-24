#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class TextFormatter {
public:
    explicit TextFormatter(const MantleTextApi* api = nullptr) : api_(api) {}
    std::string format(const std::string& miniText) const {
        if (!api_ || !api_->formatMiniText) return miniText;
        const size_t needed = api_->formatMiniText(miniText.c_str(), nullptr, 0);
        if (needed == 0) return "";
        std::string out(needed + 1, '\0');
        const size_t n = api_->formatMiniText(miniText.c_str(), out.data(), out.size());
        out.resize(n < needed ? n : needed);
        return out;
    }
    std::string strip(const std::string& text) const {
        if (!api_ || !api_->stripFormatting) return text;
        const size_t needed = api_->stripFormatting(text.c_str(), nullptr, 0);
        if (needed == 0) return "";
        std::string out(needed + 1, '\0');
        const size_t n = api_->stripFormatting(text.c_str(), out.data(), out.size());
        out.resize(n < needed ? n : needed);
        return out;
    }
    std::string escape(const std::string& plainText) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, escapeMiniText), &MantleTextApi::escapeMiniText)) return plainText;
        const size_t needed = api_->escapeMiniText(plainText.c_str(), nullptr, 0);
        if (needed == 0) return "";
        std::string out(needed + 1, '\0');
        const size_t n = api_->escapeMiniText(plainText.c_str(), out.data(), out.size());
        out.resize(n < needed ? n : needed);
        return out;
    }
    std::string toRawTextJson(const std::string& miniText) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, toRawTextJson), &MantleTextApi::toRawTextJson)) return {};
        const size_t needed = api_->toRawTextJson(miniText.c_str(), nullptr, 0);
        if (needed == 0) return {};
        std::string out(needed + 1, '\0');
        const size_t n = api_->toRawTextJson(miniText.c_str(), out.data(), out.size());
        out.resize(n < needed ? n : needed);
        return out;
    }
    bool sendRawTextJson(const std::string& playerName, const std::string& rawJson) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, sendRawTextJson), &MantleTextApi::sendRawTextJson)) return false;
        return api_->sendRawTextJson(playerName.empty() ? nullptr : playerName.c_str(), rawJson.c_str());
    }
    std::string ampersandToSection(const std::string& text) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, ampersandToSection), &MantleTextApi::ampersandToSection)) {
            return text;
        }
        return detail::readCStringTwoCall([this, &text](char* buf, size_t cap) {
            return api_->ampersandToSection(text.c_str(), buf, cap);
        }, text);
    }
    std::string replacePlaceholders(const std::string& text,
                                    const std::vector<std::string>& keys,
                                    const std::vector<std::string>& vals) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, replacePlaceholders), &MantleTextApi::replacePlaceholders)) {
            return text;
        }
        const size_t count = keys.size() < vals.size() ? keys.size() : vals.size();
        auto keyPtrs = detail::toCStringPtrs(keys);
        auto valPtrs = detail::toCStringPtrs(vals);
        return detail::readCStringTwoCall([this, &text, &keyPtrs, &valPtrs, count](char* buf, size_t cap) {
            return api_->replacePlaceholders(text.c_str(),
                                             count ? keyPtrs.data() : nullptr,
                                             count ? valPtrs.data() : nullptr,
                                             count, buf, cap);
        }, text);
    }
    
    std::string truncateFormatted(const std::string& text, size_t maxVisibleChars) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, truncateFormatted), &MantleTextApi::truncateFormatted)) return {};
        return detail::readCStringTwoCall([this, &text, maxVisibleChars](char* buf, size_t cap) { return api_->truncateFormatted(text.c_str(), maxVisibleChars, buf, cap); });
    }

    std::string padCenterFormatted(const std::string& text, size_t width) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, padCenterFormatted), &MantleTextApi::padCenterFormatted)) return {};
        return detail::readCStringTwoCall([this, &text, width](char* buf, size_t cap) { return api_->padCenterFormatted(text.c_str(), width, buf, cap); });
    }

    std::string formatDurationMs(int64_t durationMs) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, formatDurationMs), &MantleTextApi::formatDurationMs)) return {};
        return detail::readCStringTwoCall([this, durationMs](char* buf, size_t cap) { return api_->formatDurationMs(durationMs, buf, cap); });
    }

    std::string formatNumberCompact(double value) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, formatNumberCompact), &MantleTextApi::formatNumberCompact)) return {};
        return detail::readCStringTwoCall([this, value](char* buf, size_t cap) { return api_->formatNumberCompact(value, buf, cap); });
    }

    std::string parseMiniColor(const std::string& text) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, parseMiniColor), &MantleTextApi::parseMiniColor)) return {};
        return detail::readCStringTwoCall([this, &text](char* buf, size_t cap) { return api_->parseMiniColor(text.c_str(), buf, cap); });
    }

    std::string formatBedrockRawTranslation(const std::string& transKey, const char* const* args, size_t argCount) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, formatBedrockRawTranslation), &MantleTextApi::formatBedrockRawTranslation)) return {};
        return detail::readCStringTwoCall([this, &transKey, args, argCount](char* buf, size_t cap) { return api_->formatBedrockRawTranslation(transKey.c_str(), args, argCount, buf, cap); });
    }

    std::vector<std::string> splitMiniTextLines(const std::string& miniText, size_t maxLineWidth) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleTextApi, splitMiniTextLines), &MantleTextApi::splitMiniTextLines)) return out;
        api_->splitMiniTextLines(miniText.c_str(), maxLineWidth, [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::string centerChatLine(const std::string& text, int32_t lineWidthPx) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, centerChatLine), &MantleTextApi::centerChatLine)) return {};
        return detail::readCStringTwoCall([this, &text, lineWidthPx](char* buf, size_t cap) { return api_->centerChatLine(text.c_str(), lineWidthPx, buf, cap); });
    }

    std::string stripAmpersand(const std::string& text) const {
        if (!detail::hasFn(api_, offsetof(MantleTextApi, stripAmpersand), &MantleTextApi::stripAmpersand)) return {};
        return detail::readCStringTwoCall([this, &text](char* buf, size_t cap) { return api_->stripAmpersand(text.c_str(), buf, cap); });
    }

    const MantleTextApi* raw() const { return api_; }
private:
    const MantleTextApi* api_ = nullptr;
};

} // namespace mantle::sdk
