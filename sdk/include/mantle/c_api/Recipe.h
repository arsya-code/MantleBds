#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// API-29: Custom Recipe Registry
// @stability stable @backend hybrid
typedef struct MantleRecipeApi {
    uint32_t structSize;
    bool (*addShapedRecipe)(const MantleShapedRecipe* recipe);
    bool (*addShapelessRecipe)(const MantleShapelessRecipe* recipe);
    bool (*addFurnaceRecipe)(const MantleFurnaceRecipe* recipe);
    bool (*removeRecipe)(const char* recipeId);
    bool (*syncRecipesToPlayer)(const char* playerName);

    // Recipe Inspection & Clear (API-U187)
    size_t (*getRecipesForItem)(const char* itemId, MantleStringVisitorCallback cb, void* userData);
    size_t (*getAllRecipes)(MantleStringVisitorCallback cb, void* userData);
    size_t (*clearCustomRecipes)(void);

    // Smithing/Stonecutter/Brewing & Vanilla Toggle (API-U186, U416 — 100% Recipe P1 Done!)
    bool (*addSmithingRecipe)(const char* recipeId, const char* baseItem, const char* additionItem,
                              const char* templateItem, const char* resultItem);
    bool (*addStonecutterRecipe)(const char* recipeId, const char* inputItem, const char* resultItem, int32_t resultCount);
    bool (*addBrewingRecipe)(const char* recipeId, const char* inputItem, const char* reagentItem, const char* outputItem);
    bool (*disableVanillaRecipe)(const char* recipeId);
    bool (*restoreVanillaRecipe)(const char* recipeId);

    // Recipe Book Discovery & Query Helpers
    bool (*discoverRecipe)(const char* playerName, const char* recipeId);
    bool (*undiscoverRecipe)(const char* playerName, const char* recipeId);
    bool (*hasRecipe)(const char* recipeId);
    size_t (*getCustomRecipeCount)(void);
    // Hot-Reload Per-Plugin Cleanup
    size_t (*clearPluginRecipes)(const char* pluginName);
} MantleRecipeApi;

#ifdef __cplusplus
}
#endif
