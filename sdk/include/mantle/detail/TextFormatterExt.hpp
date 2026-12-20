// Auto-generated C++17 SDK parity extension for TextFormatter (MantleTextApi)
// Included directly inside class TextFormatter in MantleAPI.hpp

    std::string truncateFormatted(const std::string& text, size_t maxVisibleChars) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, truncateFormatted) + sizeof(api_->truncateFormatted) || !api_->truncateFormatted) return {};
        char buf[4096] = {};
        const size_t n = api_->truncateFormatted(text.c_str(), maxVisibleChars, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    std::string padCenterFormatted(const std::string& text, size_t width) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, padCenterFormatted) + sizeof(api_->padCenterFormatted) || !api_->padCenterFormatted) return {};
        char buf[4096] = {};
        const size_t n = api_->padCenterFormatted(text.c_str(), width, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    std::string formatDurationMs(int64_t durationMs) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, formatDurationMs) + sizeof(api_->formatDurationMs) || !api_->formatDurationMs) return {};
        char buf[4096] = {};
        const size_t n = api_->formatDurationMs(durationMs, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    std::string formatNumberCompact(double value) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, formatNumberCompact) + sizeof(api_->formatNumberCompact) || !api_->formatNumberCompact) return {};
        char buf[4096] = {};
        const size_t n = api_->formatNumberCompact(value, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    std::string parseMiniColor(const std::string& text) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, parseMiniColor) + sizeof(api_->parseMiniColor) || !api_->parseMiniColor) return {};
        char buf[4096] = {};
        const size_t n = api_->parseMiniColor(text.c_str(), buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    std::string formatBedrockRawTranslation(const std::string& transKey, const char* const* args, size_t argCount) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, formatBedrockRawTranslation) + sizeof(api_->formatBedrockRawTranslation) || !api_->formatBedrockRawTranslation) return {};
        char buf[4096] = {};
        const size_t n = api_->formatBedrockRawTranslation(transKey.c_str(), args, argCount, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    std::vector<std::string> splitMiniTextLines(const std::string& miniText, size_t maxLineWidth) const {
        std::vector<std::string> out;
        if (!api_ || api_->structSize < offsetof(MantleTextApi, splitMiniTextLines) + sizeof(api_->splitMiniTextLines) || !api_->splitMiniTextLines) return out;
        api_->splitMiniTextLines(miniText.c_str(), maxLineWidth, [](const char* s, void* ud) { if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s); }, &out);
        return out;
    }

    std::string centerChatLine(const std::string& text, int32_t lineWidthPx) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, centerChatLine) + sizeof(api_->centerChatLine) || !api_->centerChatLine) return {};
        char buf[4096] = {};
        const size_t n = api_->centerChatLine(text.c_str(), lineWidthPx, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    std::string stripLegacyAmpersand(const std::string& text) const {
        if (!api_ || api_->structSize < offsetof(MantleTextApi, stripLegacyAmpersand) + sizeof(api_->stripLegacyAmpersand) || !api_->stripLegacyAmpersand) return {};
        char buf[4096] = {};
        const size_t n = api_->stripLegacyAmpersand(text.c_str(), buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }
