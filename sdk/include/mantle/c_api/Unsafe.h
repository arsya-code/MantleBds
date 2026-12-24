#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct MantleUnsafeApi {
    uint32_t structSize;
    // Diblokir secara default oleh Safe API (allow_privileged_hooks: false)
    void* (*scanSignature)(const char* aobPattern);
    bool (*installHook)(void* target, void* detour, void** originalOut);
} MantleUnsafeApi;

#ifdef __cplusplus
}
#endif
