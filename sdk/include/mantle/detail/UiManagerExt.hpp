// Auto-generated C++17 SDK parity extension for UiManager (MantleUiApi)
// Included directly inside class UiManager in MantleAPI.hpp

    bool clearTitle(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, clearTitle) + sizeof(api_->clearTitle) || !api_->clearTitle) return false;
        return api_->clearTitle(playerName.c_str());
    }

    bool setBossBarDarkenSky(const std::string& barId, bool darkenSky) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, setBossBarDarkenSky) + sizeof(api_->setBossBarDarkenSky) || !api_->setBossBarDarkenSky) return false;
        return api_->setBossBarDarkenSky(barId.c_str(), darkenSky);
    }

    std::string getVillagerRecipes(int64_t entityId) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, getVillagerRecipes) + sizeof(api_->getVillagerRecipes) || !api_->getVillagerRecipes) return {};
        char buf[4096] = {};
        const size_t n = api_->getVillagerRecipes(entityId, buf, sizeof(buf));
        return n > 0 ? std::string(buf, n < sizeof(buf) ? n : sizeof(buf) - 1) : std::string();
    }

    bool setVillagerRecipes(int64_t entityId, const std::string& recipesJson) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, setVillagerRecipes) + sizeof(api_->setVillagerRecipes) || !api_->setVillagerRecipes) return false;
        return api_->setVillagerRecipes(entityId, recipesJson.c_str());
    }

    bool openMerchant(const std::string& playerName, int64_t entityId, const std::string& title) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, openMerchant) + sizeof(api_->openMerchant) || !api_->openMerchant) return false;
        return api_->openMerchant(playerName.c_str(), entityId, title.c_str());
    }

    bool setCameraEase(const std::string& playerName, const std::string& easeType, float durationSec, double posX, double posY, double posZ, double faceX, double faceY, double faceZ) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, setCameraEase) + sizeof(api_->setCameraEase) || !api_->setCameraEase) return false;
        return api_->setCameraEase(playerName.c_str(), easeType.c_str(), durationSec, posX, posY, posZ, faceX, faceY, faceZ);
    }

    bool resetAllBossBars(const std::string& playerName) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, resetAllBossBars) + sizeof(api_->resetAllBossBars) || !api_->resetAllBossBars) return false;
        return api_->resetAllBossBars(playerName.c_str());
    }

    bool createMap(int64_t mapId, int32_t width, int32_t height, const uint8_t* rgbaData, size_t dataSize) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, createMap) + sizeof(api_->createMap) || !api_->createMap) return false;
        return api_->createMap(mapId, width, height, rgbaData, dataSize);
    }

    bool sendMapData(const std::string& playerName, int64_t mapId, const uint8_t* rgbaData, size_t dataSize) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, sendMapData) + sizeof(api_->sendMapData) || !api_->sendMapData) return false;
        return api_->sendMapData(playerName.c_str(), mapId, rgbaData, dataSize);
    }

    bool updateTitleSubtitle(const std::string& playerName, const std::string& subtitle) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, updateTitleSubtitle) + sizeof(api_->updateTitleSubtitle) || !api_->updateTitleSubtitle) return false;
        return api_->updateTitleSubtitle(playerName.c_str(), subtitle.c_str());
    }

    uint64_t showActionFormWithCloseReason(const std::string& playerName, const std::string& title, const std::string& body, const MantleActionFormButton* buttons, size_t buttonCount, MantleFormResponseCallback cb, void* userData) const {
        if (!api_ || api_->structSize < offsetof(MantleUiApi, showActionFormWithCloseReason) + sizeof(api_->showActionFormWithCloseReason) || !api_->showActionFormWithCloseReason) return 0;
        return api_->showActionFormWithCloseReason(playerName.c_str(), title.c_str(), body.c_str(), buttons, buttonCount, cb, userData);
    }
