#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// DemoPlaceholderAPI v1 — Contoh Kontrak C ABI Publik Ala PlaceholderAPI
//
// Plugin konsumen cukup menyalin header ini (seperti compileOnly di Paper/Gradle)
// tanpa perlu me-link ke DemoPlaceholderProvider.so!
// ============================================================================

#define DEMO_PLACEHOLDER_SERVICE_NAME "demo.placeholders"
#define DEMO_PLACEHOLDER_API_VERSION  1u
#define DEMO_PLACEHOLDER_EVENT_PARSE  "demo.placeholders:parse"

// Callback yang didaftarkan oleh plugin ekspansi (mis. Economy, Clans, Ranks)
// Contoh: identifier="economy", params="balance" -> tulis "1500" ke outBuf
typedef bool (*DemoPlaceholderResolveFn)(const char* playerName,
                                         const char* params,
                                         char* outBuf,
                                         size_t bufSize,
                                         void* userData);

// Payload Custom Event (opsional) jika plugin ingin memonitor/memodifikasi parse
typedef struct DemoPlaceholderParseEvent {
    uint32_t    structSize;
    const char* playerName;
    const char* inputText;
    char        resultText[512];
} DemoPlaceholderParseEvent;

// Vtable C ABI publik milik plugin DemoPlaceholderProvider
typedef struct DemoPlaceholderApiV1 {
    uint32_t structSize; // sizeof(DemoPlaceholderApiV1)

    // Daftarkan ekspansi placeholder (mis. identifier="rank" -> %rank_<params>%)
    bool (*registerExpansion)(const char* identifier,
                              const char* authorPlugin,
                              DemoPlaceholderResolveFn resolver,
                              void* userData);

    // Lepas ekspansi saat plugin ekspansi di-unload
    bool (*unregisterExpansion)(const char* identifier);

    // Parse teks berisi placeholder %<identifier>_<params>% ke outBuf
    size_t (*parse)(const char* playerName,
                    const char* text,
                    char* outBuf,
                    size_t bufSize);
} DemoPlaceholderApiV1;

#ifdef __cplusplus
}
#endif
