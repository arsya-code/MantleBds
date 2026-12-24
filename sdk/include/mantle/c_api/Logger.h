#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct MantleLoggerApi {
    uint32_t structSize;
    void (*info)(const char* pluginName, const char* message);
    void (*warn)(const char* pluginName, const char* message);
    void (*error)(const char* pluginName, const char* message);
    void (*debug)(const char* pluginName, const char* message);
    //
    bool (*isDebugEnabled)(void);
    void (*trace)(const char* pluginName, const char* message);
} MantleLoggerApi;

#ifdef __cplusplus
}
#endif
