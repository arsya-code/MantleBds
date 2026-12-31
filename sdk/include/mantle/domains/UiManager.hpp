#pragma once

#include "Core.hpp"

namespace mantle::sdk {

// Fluent C++17 ModalForm Builder
class ModalFormBuilder {
public:
    explicit ModalFormBuilder(std::string title) : title_(std::move(title)) {}

    ModalFormBuilder& addInput(std::string label, std::string placeholder = "", std::string defaultText = "") {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_INPUT;
        fs.label = std::move(label);
        fs.placeholder = std::move(placeholder);
        fs.defaultText = std::move(defaultText);
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addToggle(std::string label, bool defaultVal = false) {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_TOGGLE;
        fs.label = std::move(label);
        fs.defaultBool = defaultVal;
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addSlider(std::string label, float minVal, float maxVal, float step = 1.0f, float defaultVal = 0.0f) {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_SLIDER;
        fs.label = std::move(label);
        fs.minVal = minVal;
        fs.maxVal = maxVal;
        fs.stepVal = step;
        fs.defaultFloat = defaultVal;
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addDropdown(std::string label, std::vector<std::string> options, int32_t defaultIdx = 0) {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_DROPDOWN;
        fs.label = std::move(label);
        fs.options = std::move(options);
        fs.defaultIndex = defaultIdx;
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addHeader(std::string text) {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_HEADER;
        fs.label = std::move(text);
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addLabel(std::string text) {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_LABEL;
        fs.label = std::move(text);
        fields_.push_back(std::move(fs));
        return *this;
    }

    ModalFormBuilder& addDivider() {
        FieldStorage fs{};
        fs.type = MANTLE_MODAL_DIVIDER;
        fields_.push_back(std::move(fs));
        return *this;
    }

    uint64_t show(const MantleUiApi* ui, const std::string& playerName,
                  MantleFormResponseCallback cb, void* userData = nullptr,
                  MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(ui, offsetof(MantleUiApi, showModalFormFields), &MantleUiApi::showModalFormFields)) return 0;
        std::vector<std::vector<const char*>> optPtrStorage;
        optPtrStorage.resize(fields_.size());
        std::vector<MantleModalFormField> cFields;
        cFields.reserve(fields_.size());
        for (size_t i = 0; i < fields_.size(); ++i) {
            const auto& f = fields_[i];
            MantleModalFormField cf{};
            cf.type = f.type;
            cf.label = f.label.c_str();
            cf.placeholder = f.placeholder.empty() ? nullptr : f.placeholder.c_str();
            cf.defaultText = f.defaultText.empty() ? nullptr : f.defaultText.c_str();
            cf.defaultBool = f.defaultBool;
            cf.minVal = f.minVal;
            cf.maxVal = f.maxVal;
            cf.stepVal = f.stepVal;
            cf.defaultFloat = f.defaultFloat;
            if (!f.options.empty()) {
                optPtrStorage[i].reserve(f.options.size());
                for (const auto& o : f.options) optPtrStorage[i].push_back(o.c_str());
                cf.options = optPtrStorage[i].data();
                cf.optionCount = optPtrStorage[i].size();
            }
            cf.defaultIndex = f.defaultIndex;
            cFields.push_back(cf);
        }
        return ui->showModalFormFields(playerName.c_str(), title_.c_str(),
                                       cFields.empty() ? nullptr : cFields.data(), cFields.size(),
                                       cb, userData, destroyUserData);
    }

    const std::string& title() const { return title_; }

private:
    struct FieldStorage {
        MantleModalFieldType type = MANTLE_MODAL_INPUT;
        std::string label;
        std::string placeholder;
        std::string defaultText;
        bool defaultBool = false;
        float minVal = 0.0f;
        float maxVal = 100.0f;
        float stepVal = 1.0f;
        float defaultFloat = 0.0f;
        std::vector<std::string> options;
        int32_t defaultIndex = 0;
    };
    std::string title_;
    std::vector<FieldStorage> fields_;
};

// RAII Handle untuk Virtual Chest / Virtual Container GUI
class ScopedVirtualChest {
public:
    using ClickCallback = std::function<void(MantleVirtualChestClickEvent&)>;
    using CloseCallback = std::function<void(uint64_t chestId, const std::string& playerName)>;

    struct CallbackState {
        ClickCallback onClick;
        CloseCallback onClose;
    };

    ScopedVirtualChest() = default;
    ScopedVirtualChest(const MantleUiApi* api, uint64_t chestId,
                       std::unique_ptr<CallbackState> state = nullptr)
        : api_(api), chestId_(chestId), state_(std::move(state)) {}
    ~ScopedVirtualChest() { close(); }

    ScopedVirtualChest(const ScopedVirtualChest&) = delete;
    ScopedVirtualChest& operator=(const ScopedVirtualChest&) = delete;

    ScopedVirtualChest(ScopedVirtualChest&& other) noexcept
        : api_(other.api_), chestId_(other.chestId_), state_(std::move(other.state_)) {
        other.api_ = nullptr;
        other.chestId_ = 0;
    }

    ScopedVirtualChest& operator=(ScopedVirtualChest&& other) noexcept {
        if (this != &other) {
            close();
            api_ = other.api_;
            chestId_ = other.chestId_;
            state_ = std::move(other.state_);
            other.api_ = nullptr;
            other.chestId_ = 0;
        }
        return *this;
    }

    bool updateSlot(int32_t slot, const MantleItemStack* item) const {
        if (chestId_ == 0 ||
            !detail::hasFn(api_, offsetof(MantleUiApi, updateVirtualChestSlot), &MantleUiApi::updateVirtualChestSlot)) return false;
        return api_->updateVirtualChestSlot(chestId_, slot, item);
    }

    bool updateSlot(int32_t slot, const ItemStackBuilder& builder) const {
        return builder.withRaw([this, slot](const MantleItemStack& st) {
            return updateSlot(slot, &st);
        });
    }

    bool clearSlot(int32_t slot) const {
        return updateSlot(slot, static_cast<const MantleItemStack*>(nullptr));
    }

    void close() {
        if (chestId_ != 0 &&
            detail::hasFn(api_, offsetof(MantleUiApi, closeVirtualChest), &MantleUiApi::closeVirtualChest)) {
            api_->closeVirtualChest(chestId_);
        }
        state_.reset();
        api_ = nullptr;
        chestId_ = 0;
    }

    uint64_t id() const { return chestId_; }
    explicit operator bool() const { return chestId_ != 0; }

private:
    const MantleUiApi* api_ = nullptr;
    uint64_t chestId_ = 0;
    std::unique_ptr<CallbackState> state_;
};

// Fluent C++17 ActionForm Builder
class ActionFormBuilder {
public:
    explicit ActionFormBuilder(std::string title, std::string body = "")
        : title_(std::move(title)), body_(std::move(body)) {}

    ActionFormBuilder& title(std::string v) { title_ = std::move(v); return *this; }
    ActionFormBuilder& body(std::string v) { body_ = std::move(v); return *this; }
    ActionFormBuilder& addButton(std::string text, std::string iconPath = "") {
        buttons_.push_back({std::move(text), std::move(iconPath)});
        return *this;
    }

    uint64_t show(const MantleUiApi* ui, const std::string& playerName,
                  MantleFormResponseCallback cb, void* userData = nullptr,
                  MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!ui || !ui->showActionForm) return 0;
        std::vector<MantleActionFormButton> cBtns;
        cBtns.reserve(buttons_.size());
        for (const auto& b : buttons_) {
            cBtns.push_back({b.text.c_str(), b.iconPath.empty() ? nullptr : b.iconPath.c_str()});
        }
        return ui->showActionForm(playerName.c_str(), title_.c_str(), body_.c_str(),
                                  cBtns.empty() ? nullptr : cBtns.data(), cBtns.size(),
                                  cb, userData, destroyUserData);
    }

    uint64_t show(const MantleUiApi* ui, const std::string& playerName,
                  std::function<void(const FormResponse&)> cb) const {
        if (!ui || !ui->showActionForm) return 0;
        if (!cb) return show(ui, playerName, static_cast<MantleFormResponseCallback>(nullptr), nullptr);
        auto* heapFn = new detail::FormCallbackFn(std::move(cb));
        uint64_t id = show(ui, playerName, &detail::formResponseTrampoline, heapFn,
                           &detail::destroyHeapCallback<detail::FormCallbackFn>);
        if (id == 0) delete heapFn;
        return id;
    }

private:
    struct ButtonStorage {
        std::string text;
        std::string iconPath;
    };
    std::string title_;
    std::string body_;
    std::vector<ButtonStorage> buttons_;
};

class UiManager {
public:
    explicit UiManager(const MantleUiApi* api = nullptr) : api_(api) {}

    bool isNativeUiPacketsAvailable() const {
        return api_ && api_->isNativeUiPacketsAvailable && api_->isNativeUiPacketsAvailable();
    }

    uint64_t showActionForm(const std::string& playerName, const ActionFormBuilder& builder,
                            std::function<void(const FormResponse&)> cb) const {
        return builder.show(api_, playerName, std::move(cb));
    }

    uint64_t showActionForm(const std::string& playerName, const ActionFormBuilder& builder,
                            MantleFormResponseCallback cb, void* userData = nullptr) const {
        return builder.show(api_, playerName, cb, userData);
    }

    uint64_t showMessageForm(const std::string& playerName, const std::string& title, const std::string& body,
                             const std::string& button1, const std::string& button2,
                             std::function<void(const FormResponse&)> cb) const {
        if (!api_ || !api_->showMessageForm) return 0;
        if (!cb) {
            return api_->showMessageForm(playerName.c_str(), title.c_str(), body.c_str(),
                                         button1.c_str(), button2.c_str(), nullptr, nullptr, nullptr);
        }
        auto* heapFn = new detail::FormCallbackFn(std::move(cb));
        uint64_t id = api_->showMessageForm(playerName.c_str(), title.c_str(), body.c_str(),
                                            button1.c_str(), button2.c_str(),
                                            &detail::formResponseTrampoline, heapFn,
                                            &detail::destroyHeapCallback<detail::FormCallbackFn>);
        if (id == 0) delete heapFn;
        return id;
    }

    uint64_t showModalForm(const std::string& playerName, const ModalFormBuilder& builder,
                           std::function<void(const FormResponse&)> cb) const {
        if (!api_) return 0;
        if (!cb) return builder.show(api_, playerName, nullptr, nullptr);
        auto* heapFn = new detail::FormCallbackFn(std::move(cb));
        uint64_t id = builder.show(api_, playerName, &detail::formResponseTrampoline, heapFn,
                                   &detail::destroyHeapCallback<detail::FormCallbackFn>);
        if (id == 0) delete heapFn;
        return id;
    }

    uint64_t showModalForm(const std::string& playerName, const std::string& title, const std::string& fieldsJson,
                           std::function<void(const FormResponse&)> cb) const {
        if (!api_ || !api_->showModalForm) return 0;
        if (!cb) {
            return api_->showModalForm(playerName.c_str(), title.c_str(), fieldsJson.c_str(), nullptr, nullptr, nullptr);
        }
        auto* heapFn = new detail::FormCallbackFn(std::move(cb));
        uint64_t id = api_->showModalForm(playerName.c_str(), title.c_str(), fieldsJson.c_str(),
                                          &detail::formResponseTrampoline, heapFn,
                                          &detail::destroyHeapCallback<detail::FormCallbackFn>);
        if (id == 0) delete heapFn;
        return id;
    }

    bool isFormPending(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, isFormPending), &MantleUiApi::isFormPending)) return false;
        return api_->isFormPending(playerName.c_str());
    }

    bool setBossBar(const std::string& playerName, const std::string& barId, const std::string& title,
                    float percent, MantleBossBarColor color = MANTLE_BOSSBAR_PURPLE) const {
        return api_ && api_->setBossBar &&
               api_->setBossBar(playerName.c_str(), barId.c_str(), title.c_str(), percent, color);
    }

    bool removeBossBar(const std::string& playerName, const std::string& barId) const {
        return api_ && api_->removeBossBar && api_->removeBossBar(playerName.c_str(), barId.c_str());
    }

    bool setBossBarGlobal(const std::string& barId, const std::string& title,
                          float percent, MantleBossBarColor color = MANTLE_BOSSBAR_PURPLE) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, setBossBarGlobal), &MantleUiApi::setBossBarGlobal)) return false;
        return api_->setBossBarGlobal(barId.c_str(), title.c_str(), percent, color);
    }

    bool removeBossBarGlobal(const std::string& barId) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, removeBossBarGlobal), &MantleUiApi::removeBossBarGlobal)) return false;
        return api_->removeBossBarGlobal(barId.c_str());
    }

    bool updateBossBarPercent(const std::string& barId, float percent) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, updateBossBarPercent), &MantleUiApi::updateBossBarPercent)) return false;
        return api_->updateBossBarPercent(barId.c_str(), percent);
    }

    bool updateBossBarTitle(const std::string& barId, const std::string& title) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, updateBossBarTitle), &MantleUiApi::updateBossBarTitle)) return false;
        return api_->updateBossBarTitle(barId.c_str(), title.c_str());
    }

    bool setCameraFade(const std::string& playerName, float fadeInSec, float holdSec, float fadeOutSec,
                       uint8_t r, uint8_t g, uint8_t b) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, setCameraFade), &MantleUiApi::setCameraFade)) return false;
        return api_->setCameraFade(playerName.c_str(), fadeInSec, holdSec, fadeOutSec, r, g, b);
    }

    bool setCameraPreset(const std::string& playerName, const std::string& presetId,
                         const std::string& optionsJson = "") const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, setCameraPreset), &MantleUiApi::setCameraPreset)) return false;
        return api_->setCameraPreset(playerName.c_str(), presetId.c_str(),
                                     optionsJson.empty() ? nullptr : optionsJson.c_str());
    }

    bool cameraShake(const std::string& playerName, float intensity, float durationSec,
                     const std::string& shakeType = "positional") const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, cameraShake), &MantleUiApi::cameraShake)) return false;
        return api_->cameraShake(playerName.c_str(), intensity, durationSec, shakeType.c_str());
    }

    bool clearCamera(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, clearCamera), &MantleUiApi::clearCamera)) return false;
        return api_->clearCamera(playerName.c_str());
    }

    bool pushFog(const std::string& playerName, const std::string& fogId, const std::string& userProvidedId) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, pushFog), &MantleUiApi::pushFog)) return false;
        return api_->pushFog(playerName.c_str(), fogId.c_str(), userProvidedId.c_str());
    }

    bool popFog(const std::string& playerName, const std::string& userProvidedId) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, popFog), &MantleUiApi::popFog)) return false;
        return api_->popFog(playerName.c_str(), userProvidedId.c_str());
    }

    bool clearFog(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, clearFog), &MantleUiApi::clearFog)) return false;
        return api_->clearFog(playerName.c_str());
    }

    bool setHudVisibility(const std::string& playerName, uint32_t hudElementMask, bool visible) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, setHudVisibility), &MantleUiApi::setHudVisibility)) return false;
        return api_->setHudVisibility(playerName.c_str(), hudElementMask, visible);
    }

    bool broadcastToast(const std::string& title, const std::string& body) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, broadcastToast), &MantleUiApi::broadcastToast)) return false;
        return api_->broadcastToast(title.c_str(), body.c_str());
    }

    bool sendMiniActionBar(const std::string& playerName, const std::string& miniText) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, sendMiniActionBar), &MantleUiApi::sendMiniActionBar)) return false;
        return api_->sendMiniActionBar(playerName.c_str(), miniText.c_str());
    }

    ScopedVirtualChest openVirtualChest(const std::string& playerName, const std::string& title, int32_t size,
                                        const std::vector<ItemStackBuilder>& initialItems,
                                        ScopedVirtualChest::ClickCallback onClick,
                                        ScopedVirtualChest::CloseCallback onClose = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openVirtualChest), &MantleUiApi::openVirtualChest)) {
            return ScopedVirtualChest();
        }
        auto state = std::make_unique<ScopedVirtualChest::CallbackState>();
        state->onClick = std::move(onClick);
        state->onClose = std::move(onClose);

        uint64_t id = ItemStackBuilder::withRawArray(initialItems, [&](const MantleItemStack* cItems, size_t count) {
            return api_->openVirtualChest(
                playerName.c_str(), title.c_str(), size,
                cItems, count,
                state->onClick ? &virtualChestClickTrampoline : nullptr,
                state->onClose ? &virtualChestCloseTrampoline : nullptr,
                state.get(),
                state->onClick || state->onClose ? &virtualChestUserDataNoop : nullptr);
        });
        if (id == 0) return ScopedVirtualChest();
        return ScopedVirtualChest(api_, id, std::move(state));
    }

    static void virtualChestUserDataNoop(void* ud) {
        // No delete here; C backend owns and destroys userData via destroyUserData
        (void)ud;
    }

    ScopedVirtualChest openVirtualContainer(const std::string& playerName, const std::string& containerType,
                                            const std::string& title, int32_t size,
                                            const std::vector<ItemStackBuilder>& initialItems,
                                            ScopedVirtualChest::ClickCallback onClick,
                                            ScopedVirtualChest::CloseCallback onClose = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openVirtualContainer), &MantleUiApi::openVirtualContainer)) {
            return ScopedVirtualChest();
        }
        auto state = std::make_unique<ScopedVirtualChest::CallbackState>();
        state->onClick = std::move(onClick);
        state->onClose = std::move(onClose);

        uint64_t id = ItemStackBuilder::withRawArray(initialItems, [&](const MantleItemStack* cItems, size_t count) {
            return api_->openVirtualContainer(
                playerName.c_str(), containerType.c_str(), title.c_str(), size,
                cItems, count,
                state->onClick ? &virtualChestClickTrampoline : nullptr,
                state->onClose ? &virtualChestCloseTrampoline : nullptr,
                state.get(),
                state->onClick || state->onClose ? &virtualChestUserDataNoop : nullptr);
        });
        if (id == 0) return ScopedVirtualChest();
        return ScopedVirtualChest(api_, id, std::move(state));
    }

    bool openVirtualWorkbench(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openVirtualWorkbench), &MantleUiApi::openVirtualWorkbench)) return false;
        return api_->openVirtualWorkbench(playerName.c_str());
    }

    bool openVirtualAnvil(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openVirtualAnvil), &MantleUiApi::openVirtualAnvil)) return false;
        return api_->openVirtualAnvil(playerName.c_str());
    }

    bool openSignEditor(const std::string& playerName, int32_t x, int32_t y, int32_t z, bool backSide = false) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openSignEditor), &MantleUiApi::openSignEditor)) return false;
        return api_->openSignEditor(playerName.c_str(), x, y, z, backSide);
    }

    bool openNpcDialogue(const std::string& playerName, int64_t entityId, const std::string& scene,
                         const std::string& title, const std::string& body,
                         const std::string& buttonsJson = "[]") const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openNpcDialogue), &MantleUiApi::openNpcDialogue)) return false;
        return api_->openNpcDialogue(playerName.c_str(), entityId, scene.c_str(),
                                     title.c_str(), body.c_str(), buttonsJson.c_str());
    }

    
    bool clearTitle(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, clearTitle), &MantleUiApi::clearTitle)) return false;
        return api_->clearTitle(playerName.c_str());
    }

    bool setBossBarDarkenSky(const std::string& barId, bool darkenSky) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, setBossBarDarkenSky), &MantleUiApi::setBossBarDarkenSky)) return false;
        return api_->setBossBarDarkenSky(barId.c_str(), darkenSky);
    }

    std::string getVillagerRecipes(int64_t entityId) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, getVillagerRecipes), &MantleUiApi::getVillagerRecipes)) return {};
        return detail::readCStringTwoCall([this, entityId](char* buf, size_t cap) { return api_->getVillagerRecipes(entityId, buf, cap); });
    }

    bool setVillagerRecipes(int64_t entityId, const std::string& recipesJson) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, setVillagerRecipes), &MantleUiApi::setVillagerRecipes)) return false;
        return api_->setVillagerRecipes(entityId, recipesJson.c_str());
    }

    bool openMerchant(const std::string& playerName, int64_t entityId, const std::string& title) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openMerchant), &MantleUiApi::openMerchant)) return false;
        return api_->openMerchant(playerName.c_str(), entityId, title.c_str());
    }

    bool setCameraEase(const std::string& playerName, const std::string& easeType, float durationSec, double posX, double posY, double posZ, double faceX, double faceY, double faceZ) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, setCameraEase), &MantleUiApi::setCameraEase)) return false;
        return api_->setCameraEase(playerName.c_str(), easeType.c_str(), durationSec, posX, posY, posZ, faceX, faceY, faceZ);
    }

    bool resetAllBossBars(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, resetAllBossBars), &MantleUiApi::resetAllBossBars)) return false;
        return api_->resetAllBossBars(playerName.c_str());
    }

    bool createMap(int64_t mapId, int32_t width, int32_t height, const uint8_t* rgbaData, size_t dataSize) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, createMap), &MantleUiApi::createMap)) return false;
        return api_->createMap(mapId, width, height, rgbaData, dataSize);
    }

    bool sendMapData(const std::string& playerName, int64_t mapId, const uint8_t* rgbaData, size_t dataSize) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, sendMapData), &MantleUiApi::sendMapData)) return false;
        return api_->sendMapData(playerName.c_str(), mapId, rgbaData, dataSize);
    }

    bool updateTitleSubtitle(const std::string& playerName, const std::string& subtitle) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, updateTitleSubtitle), &MantleUiApi::updateTitleSubtitle)) return false;
        return api_->updateTitleSubtitle(playerName.c_str(), subtitle.c_str());
    }

    size_t clearPluginUi(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, clearPluginUi), &MantleUiApi::clearPluginUi)) return 0;
        return api_->clearPluginUi(pluginName.c_str());
    }

    bool updateVirtualChestSlots(uint64_t chestId, const std::vector<int32_t>& slots,
                                 const std::vector<MantleItemStack>& items) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, updateVirtualChestSlots), &MantleUiApi::updateVirtualChestSlots)) return false;
        size_t n = std::min(slots.size(), items.size());
        if (n == 0) return false;
        return api_->updateVirtualChestSlots(chestId, slots.data(), items.data(), n);
    }

    bool updateVirtualChestTitle(uint64_t chestId, const std::string& newTitle) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, updateVirtualChestTitle), &MantleUiApi::updateVirtualChestTitle)) return false;
        return api_->updateVirtualChestTitle(chestId, newTitle.c_str());
    }

    std::optional<MantleSlotItem> getVirtualChestSlot(uint64_t chestId, int32_t slot) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, getVirtualChestSlot), &MantleUiApi::getVirtualChestSlot)) return std::nullopt;
        MantleSlotItem out{};
        if (!api_->getVirtualChestSlot(chestId, slot, &out)) return std::nullopt;
        return out;
    }

    uint64_t openContainerSilently(const std::string& playerName, const std::string& dimension,
                                   int32_t x, int32_t y, int32_t z, bool readOnly = true) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openContainerSilently), &MantleUiApi::openContainerSilently)) return 0;
        return api_->openContainerSilently(playerName.c_str(), dimension.c_str(), x, y, z, readOnly);
    }

    uint64_t openPlayerInventory(const std::string& viewerPlayer, const std::string& targetPlayer, bool readOnly = false) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openPlayerInventory), &MantleUiApi::openPlayerInventory)) return 0;
        return api_->openPlayerInventory(viewerPlayer.c_str(), targetPlayer.c_str(), readOnly);
    }

    uint64_t openPlayerEnderChest(const std::string& viewerPlayer, const std::string& targetPlayer, bool readOnly = false) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openPlayerEnderChest), &MantleUiApi::openPlayerEnderChest)) return 0;
        return api_->openPlayerEnderChest(viewerPlayer.c_str(), targetPlayer.c_str(), readOnly);
    }

    uint64_t getOpenVirtualChestId(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, getOpenVirtualChestId), &MantleUiApi::getOpenVirtualChestId)) return 0;
        return api_->getOpenVirtualChestId(playerName.c_str());
    }

    bool isVirtualChestOpen(const std::string& playerName) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, isVirtualChestOpen), &MantleUiApi::isVirtualChestOpen)) return false;
        return api_->isVirtualChestOpen(playerName.c_str());
    }

    bool hasBossBar(const std::string& playerName, const std::string& barId) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, hasBossBar), &MantleUiApi::hasBossBar)) return false;
        return api_->hasBossBar(playerName.c_str(), barId.c_str());
    }

    std::vector<std::string> getPlayerBossBars(const std::string& playerName) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleUiApi, getPlayerBossBars), &MantleUiApi::getPlayerBossBars)) return out;
        api_->getPlayerBossBars(playerName.c_str(), [](const char* s, void* ud) {
            if (s && ud) static_cast<std::vector<std::string>*>(ud)->emplace_back(s);
        }, &out);
        return out;
    }

    bool setBossBarOverlay(const std::string& playerName, const std::string& barId, int32_t overlay) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, setBossBarOverlay), &MantleUiApi::setBossBarOverlay)) return false;
        return api_->setBossBarOverlay(playerName.c_str(), barId.c_str(), overlay);
    }

    uint64_t openAnvilInput(const std::string& playerName, const std::string& title,
                            const std::string& defaultText,
                            MantleAnvilInputCallback onSubmit, void* userData = nullptr,
                            MantleDestroyUserDataFn destroyUserData = nullptr) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openAnvilInput), &MantleUiApi::openAnvilInput)) return 0;
        return api_->openAnvilInput(playerName.c_str(), title.c_str(), defaultText.c_str(),
                                    onSubmit, userData, destroyUserData);
    }

    uint64_t openPlayerArmorView(const std::string& viewerPlayer, const std::string& targetPlayer,
                                 bool readOnly = false) const {
        if (!detail::hasFn(api_, offsetof(MantleUiApi, openPlayerArmorView), &MantleUiApi::openPlayerArmorView)) return 0;
        return api_->openPlayerArmorView(viewerPlayer.c_str(), targetPlayer.c_str(), readOnly);
    }

    const MantleUiApi* raw() const { return api_; }
    const MantleUiApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    static void virtualChestClickTrampoline(MantleVirtualChestClickEvent* ev, void* ud) {
        if (!ev || !ud) return;
        auto* st = static_cast<ScopedVirtualChest::CallbackState*>(ud);
        if (st->onClick) st->onClick(*ev);
    }

    static void virtualChestCloseTrampoline(uint64_t chestId, const char* playerName, void* ud) {
        if (!ud) return;
        auto* st = static_cast<ScopedVirtualChest::CallbackState*>(ud);
        if (st->onClose) st->onClose(chestId, playerName ? playerName : "");
    }

    const MantleUiApi* api_ = nullptr;
};

} // namespace mantle::sdk
