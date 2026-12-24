#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// @stability stable @backend hybrid (native packets + bridge fallback)
typedef struct MantleUiApi {
    uint32_t structSize;
    bool (*isNativeUiPacketsAvailable)(void);
    uint64_t (*showActionForm)(const char* playerName, const char* title, const char* body,
                               const MantleActionFormButton* buttons, size_t buttonCount,
                               MantleFormResponseCallback cb, void* userData,
                               MantleDestroyUserDataFn destroyUserData);
    uint64_t (*showMessageForm)(const char* playerName, const char* title, const char* body,
                                const char* button1, const char* button2,
                                MantleFormResponseCallback cb, void* userData,
                                MantleDestroyUserDataFn destroyUserData);
    uint64_t (*showModalForm)(const char* playerName, const char* title, const char* fieldsJson,
                              MantleFormResponseCallback cb, void* userData,
                              MantleDestroyUserDataFn destroyUserData);
    bool (*setBossBar)(const char* playerName, const char* barId, const char* title,
                       float percent, MantleBossBarColor color);
    bool (*removeBossBar)(const char* playerName, const char* barId);

    // Camera, Fog & Virtual Chest GUI (API-13)
    bool (*setCameraFade)(const char* playerName, float fadeInSec, float holdSec, float fadeOutSec,
                          uint8_t r, uint8_t g, uint8_t b);
    bool (*setCameraPreset)(const char* playerName, const char* presetId, const char* optionsJson);
    bool (*cameraShake)(const char* playerName, float intensity, float durationSec, const char* shakeType);
    bool (*pushFog)(const char* playerName, const char* fogId, const char* userProvidedId);
    bool (*popFog)(const char* playerName, const char* userProvidedId);
    uint64_t (*openVirtualChest)(const char* playerName, const char* title, int32_t size,
                                 const MantleItemStack* initialItems, size_t itemCount,
                                 MantleVirtualChestClickCallback onClick,
                                 MantleVirtualChestCloseCallback onClose, void* userData,
                                 MantleDestroyUserDataFn destroyUserData);
    bool (*updateVirtualChestSlot)(uint64_t chestId, int32_t slot, const MantleItemStack* item);
    bool (*closeVirtualChest)(uint64_t chestId);

    // Structured ModalForm Builder (API-U128)
    uint64_t (*showModalFormFields)(const char* playerName, const char* title,
                                    const MantleModalFormField* fields, size_t fieldCount,
                                    MantleFormResponseCallback cb, void* userData,
                                    MantleDestroyUserDataFn destroyUserData);

    // Bridge @minecraft/server P0 UI/Camera/HUD APIs (API-U88, API-U89)
    bool (*clearCamera)(const char* playerName);
    bool (*clearTitle)(const char* playerName);
    bool (*setHudVisibility)(const char* playerName, uint32_t hudElementMask, bool visible);

    // Global BossBar & DarkenSky (API-U90)
    bool (*setBossBarGlobal)(const char* barId, const char* title, float percent, MantleBossBarColor color);
    bool (*removeBossBarGlobal)(const char* barId);
    bool (*setBossBarDarkenSky)(const char* barId, bool darkenSky);

    // Virtual Containers, Villager Merchant & Editors (API-U92, U153, U167 — 100% UI P1 Done!)
    uint64_t (*openVirtualContainer)(const char* playerName, const char* containerType,
                                     const char* title, int32_t size,
                                     const MantleItemStack* initialItems, size_t itemCount,
                                     MantleVirtualChestClickCallback onClick,
                                     MantleVirtualChestCloseCallback onClose, void* userData,
                                     MantleDestroyUserDataFn destroyUserData);
    size_t (*getVillagerRecipes)(int64_t entityId, char* outBuf, size_t bufSize);
    bool (*setVillagerRecipes)(int64_t entityId, const char* recipesJson);
    bool (*openMerchant)(const char* playerName, int64_t entityId, const char* title);
    bool (*openVirtualWorkbench)(const char* playerName);
    bool (*openVirtualAnvil)(const char* playerName);
    bool (*openSignEditor)(const char* playerName, int32_t x, int32_t y, int32_t z, bool backSide);

    // P1 Final Batch (Hybrid U91 + Bridge U133, U299)
    bool (*openNpcDialogue)(const char* playerName, int64_t entityId, const char* scene,
                            const char* title, const char* body, const char* buttonsJson);
    bool (*setCameraEase)(const char* playerName, const char* easeType, float durationSec,
                          double posX, double posY, double posZ,
                          double faceX, double faceY, double faceZ);
    bool (*clearFog)(const char* playerName);
    bool (*resetAllBossBars)(const char* playerName);

    // Extended UI: Map Rendering, Subtitle Update, BossBar & Toast Helpers
    bool (*createMap)(int64_t mapId, int32_t width, int32_t height, const uint8_t* rgbaData, size_t dataSize);
    bool (*sendMapData)(const char* playerName, int64_t mapId, const uint8_t* rgbaData, size_t dataSize);
    bool (*updateTitleSubtitle)(const char* playerName, const char* subtitle);
    bool (*isFormPending)(const char* playerName);
    bool (*broadcastToast)(const char* title, const char* body);
    bool (*sendMiniActionBar)(const char* playerName, const char* miniText);
    bool (*updateBossBarPercent)(const char* barId, float percent);
    bool (*updateBossBarTitle)(const char* barId, const char* title);
    // Hot-Reload Per-Plugin Cleanup
    size_t (*clearPluginUi)(const char* pluginName);
} MantleUiApi;

#ifdef __cplusplus
}
#endif
