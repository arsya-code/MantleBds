#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class RecipeManager {
public:
    explicit RecipeManager(const MantleRecipeApi* api = nullptr) : api_(api) {}

    bool addShaped(const MantleShapedRecipe& recipe) const {
        return api_ && api_->addShapedRecipe && api_->addShapedRecipe(&recipe);
    }

    bool addShapeless(const MantleShapelessRecipe& recipe) const {
        return api_ && api_->addShapelessRecipe && api_->addShapelessRecipe(&recipe);
    }

    bool addFurnace(const MantleFurnaceRecipe& recipe) const {
        return api_ && api_->addFurnaceRecipe && api_->addFurnaceRecipe(&recipe);
    }

    bool addSmithing(const std::string& recipeId, const std::string& baseItem,
                     const std::string& additionItem, const std::string& templateItem,
                     const std::string& resultItem) const {
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, addSmithingRecipe), &MantleRecipeApi::addSmithingRecipe)) return false;
        return api_->addSmithingRecipe(recipeId.c_str(), baseItem.c_str(), additionItem.c_str(),
                                       templateItem.c_str(), resultItem.c_str());
    }

    bool addStonecutter(const std::string& recipeId, const std::string& inputItem,
                        const std::string& resultItem, int32_t resultCount = 1) const {
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, addStonecutterRecipe), &MantleRecipeApi::addStonecutterRecipe)) return false;
        return api_->addStonecutterRecipe(recipeId.c_str(), inputItem.c_str(), resultItem.c_str(), resultCount);
    }

    bool addBrewing(const std::string& recipeId, const std::string& inputItem,
                    const std::string& reagentItem, const std::string& outputItem) const {
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, addBrewingRecipe), &MantleRecipeApi::addBrewingRecipe)) return false;
        return api_->addBrewingRecipe(recipeId.c_str(), inputItem.c_str(), reagentItem.c_str(), outputItem.c_str());
    }

    bool remove(const std::string& recipeId) const {
        return api_ && api_->removeRecipe && api_->removeRecipe(recipeId.c_str());
    }

    bool syncToPlayer(const std::string& playerName) const {
        return api_ && api_->syncRecipesToPlayer && api_->syncRecipesToPlayer(playerName.c_str());
    }

    std::vector<std::string> getRecipesForItem(const std::string& itemId) const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, getRecipesForItem), &MantleRecipeApi::getRecipesForItem)) return out;
        api_->getRecipesForItem(itemId.c_str(), &detail::collectStringVisitor, &out);
        return out;
    }

    std::vector<std::string> getAllRecipes() const {
        std::vector<std::string> out;
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, getAllRecipes), &MantleRecipeApi::getAllRecipes)) return out;
        api_->getAllRecipes(&detail::collectStringVisitor, &out);
        return out;
    }

    size_t clearCustomRecipes() const {
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, clearCustomRecipes), &MantleRecipeApi::clearCustomRecipes)) return 0;
        return api_->clearCustomRecipes();
    }

    bool disableVanilla(const std::string& recipeId) const {
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, disableVanillaRecipe), &MantleRecipeApi::disableVanillaRecipe)) return false;
        return api_->disableVanillaRecipe(recipeId.c_str());
    }

    bool restoreVanilla(const std::string& recipeId) const {
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, restoreVanillaRecipe), &MantleRecipeApi::restoreVanillaRecipe)) return false;
        return api_->restoreVanillaRecipe(recipeId.c_str());
    }

    bool discover(const std::string& playerName, const std::string& recipeId) const {
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, discoverRecipe), &MantleRecipeApi::discoverRecipe)) return false;
        return api_->discoverRecipe(playerName.c_str(), recipeId.c_str());
    }

    bool undiscover(const std::string& playerName, const std::string& recipeId) const {
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, undiscoverRecipe), &MantleRecipeApi::undiscoverRecipe)) return false;
        return api_->undiscoverRecipe(playerName.c_str(), recipeId.c_str());
    }

    bool hasRecipe(const std::string& recipeId) const {
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, hasRecipe), &MantleRecipeApi::hasRecipe)) return false;
        return api_->hasRecipe(recipeId.c_str());
    }

    size_t customRecipeCount() const {
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, getCustomRecipeCount), &MantleRecipeApi::getCustomRecipeCount)) return 0;
        return api_->getCustomRecipeCount();
    }

    size_t clearPluginRecipes(const std::string& pluginName) const {
        if (!detail::hasFn(api_, offsetof(MantleRecipeApi, clearPluginRecipes), &MantleRecipeApi::clearPluginRecipes)) return 0;
        return api_->clearPluginRecipes(pluginName.c_str());
    }
    const MantleRecipeApi* raw() const { return api_; }
    const MantleRecipeApi* operator->() const { return api_; }
    explicit operator bool() const { return api_ != nullptr; }

private:
    const MantleRecipeApi* api_ = nullptr;
};

} // namespace mantle::sdk
