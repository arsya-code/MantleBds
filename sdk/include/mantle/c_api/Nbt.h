#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// Domain #27: Bedrock Little-Endian NBT & JSON Compound Engine (NB-01)
typedef struct MantleNbtApi {
    uint32_t structSize;
    uint64_t (*createCompound)(void);
    uint64_t (*parseBinary)(const uint8_t* data, size_t len);
    uint64_t (*parseJson)(const char* jsonStr);
    size_t (*serializeBinary)(uint64_t handle, uint8_t* outBuf, size_t bufSize);
    size_t (*toJson)(uint64_t handle, char* outBuf, size_t bufSize);
    bool (*destroy)(uint64_t handle);
    bool (*hasKey)(uint64_t handle, const char* key);
    bool (*removeKey)(uint64_t handle, const char* key);
    size_t (*getKeyCount)(uint64_t handle);
    bool (*setInt)(uint64_t handle, const char* key, int64_t value);
    int64_t (*getInt)(uint64_t handle, const char* key, int64_t defaultValue);
    bool (*setDouble)(uint64_t handle, const char* key, double value);
    double (*getDouble)(uint64_t handle, const char* key, double defaultValue);
    bool (*setString)(uint64_t handle, const char* key, const char* value);
    size_t (*getString)(uint64_t handle, const char* key, char* outBuf, size_t bufSize);
    size_t (*clearPluginTags)(const char* pluginName);
    // Compound inspection, boolean, byte array, and nested compound accessors
    size_t (*listKeys)(uint64_t handle, MantleStringVisitorCallback cb, void* userData);
    int32_t (*getTagType)(uint64_t handle, const char* key);
    bool (*setBool)(uint64_t handle, const char* key, bool value);
    bool (*getBool)(uint64_t handle, const char* key, bool defaultValue);
    bool (*setByteArray)(uint64_t handle, const char* key, const uint8_t* data, size_t len);
    size_t (*getByteArray)(uint64_t handle, const char* key, uint8_t* outBuf, size_t bufSize);
    bool (*setCompound)(uint64_t handle, const char* key, uint64_t childHandle);
    uint64_t (*getCompound)(uint64_t handle, const char* key);
} MantleNbtApi;

#ifdef __cplusplus
}
#endif
