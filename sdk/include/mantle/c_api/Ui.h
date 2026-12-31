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

    // Structured ModalForm Builder
    uint64_t (*showModalFormFields)(const char* playerName, const char* title,
                                    const MantleModalFormField* fields, size_t fieldCount,
                                    MantleFormResponseCallback cb, void* userData,
                                    MantleDestroyUserDataFn destroyUserData);

    // Bridge @minecraft/server UI/Camera/HUD APIs
    bool (*clearCamera)(const char* playerName);
    bool (*clearTitle)(const char* playerName);
    bool (*setHudVisibility)(const char* playerName, uint32_t hudElementMask, bool visible);

    // Global BossBar & DarkenSky
    bool (*setBossBarGlobal)(const char* barId, const char* title, float percent, MantleBossBarColor color);
    bool (*removeBossBarGlobal)(const char* barId);
    bool (*setBossBarDarkenSky)(const char* barId, bool darkenSky);

    // Virtual Containers, Villager Merchant & Editors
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

    // Hybrid & Bridge UI APIs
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

    // Virtual chest batch/title/slot helpers, silent container & live cross-player views
    bool (*updateVirtualChestSlots)(uint64_t chestId, const int32_t* slots,
                                    const MantleItemStack* items, size_t count);
    bool (*updateVirtualChestTitle)(uint64_t chestId, const char* newTitle);
    bool (*getVirtualChestSlot)(uint64_t chestId, int32_t slot, MantleSlotItem* outItem);
    uint64_t (*openContainerSilently)(const char* playerName, const char* dimension,
                                      int32_t x, int32_t y, int32_t z, bool readOnly);
    uint64_t (*openPlayerInventory)(const char* viewerPlayer, const char* targetPlayer, bool readOnly);
    uint64_t (*openPlayerEnderChest)(const char* viewerPlayer, const char* targetPlayer, bool readOnly);

    // Virtual chest & BossBar inspection/overlay symmetry
    uint64_t (*getOpenVirtualChestId)(const char* playerName);
    bool (*isVirtualChestOpen)(const char* playerName);
    bool (*hasBossBar)(const char* playerName, const char* barId);
    size_t (*getPlayerBossBars)(const char* playerName, MantleStringVisitorCallback cb, void* userData);
    bool (*setBossBarOverlay)(const char* playerName, const char* barId, int32_t overlay);

    // Virtual Anvil text-input GUI
    uint64_t (*openAnvilInput)(const char* playerName, const char* title, const char* defaultText,
                               MantleAnvilInputCallback onSubmit, void* userData,
                               MantleDestroyUserDataFn destroyUserData);

    // Live cross-player armor & offhand inspection GUI
    uint64_t (*openPlayerArmorView)(const char* viewerPlayer, const char* targetPlayer, bool readOnly);
} MantleUiApi;

#ifdef __cplusplus
}
#endif
