#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// API-34: Rich Text Formatter (MiniMessage-style -> Bedrock section-sign)
// @stability stable @backend pure
typedef struct MantleTextApi {
    uint32_t structSize;
    size_t (*formatMiniText)(const char* miniText, char* outBuf, size_t bufSize);
    size_t (*stripFormatting)(const char* text, char* outBuf, size_t bufSize);

    // RawText JSON & Escape Helpers (API-U94)
    size_t (*toRawTextJson)(const char* miniText, char* outBuf, size_t bufSize);
    size_t (*escapeMiniText)(const char* plainText, char* outBuf, size_t bufSize);
    bool (*sendRawTextJson)(const char* playerName, const char* rawJson);

    // Ampersand Codes & Batch Placeholders (API-U395, API-U449)
    size_t (*ampersandToSection)(const char* text, char* outBuf, size_t bufSize);
    size_t (*replacePlaceholders)(const char* text, const char* const* keys,
                                  const char* const* vals, size_t count,
                                  char* outBuf, size_t bufSize);

    // Formatting Width, Duration/Compact Number, Wrapping & Raw Translation Helpers
    size_t (*truncateFormatted)(const char* text, size_t maxVisibleChars, char* outBuf, size_t bufSize);
    size_t (*padCenterFormatted)(const char* text, size_t width, char* outBuf, size_t bufSize);
    size_t (*formatDurationMs)(int64_t durationMs, char* outBuf, size_t bufSize);
    size_t (*formatNumberCompact)(double value, char* outBuf, size_t bufSize);
    size_t (*parseMiniColor)(const char* text, char* outBuf, size_t bufSize);
    size_t (*formatBedrockRawTranslation)(const char* transKey, const char* const* args, size_t argCount,
                                          char* outBuf, size_t bufSize);
    size_t (*splitMiniTextLines)(const char* miniText, size_t maxLineWidth,
                                 MantleStringVisitorCallback cb, void* userData);
    size_t (*centerChatLine)(const char* text, int32_t lineWidthPx, char* outBuf, size_t bufSize);
    size_t (*stripAmpersand)(const char* text, char* outBuf, size_t bufSize);
} MantleTextApi;

#ifdef __cplusplus
}
#endif
