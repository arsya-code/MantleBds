#pragma once

#include "Base.h"

#ifdef __cplusplus
extern "C" {
#endif

// @stability stable @backend hybrid (native packets + bridge fallback)
typedef struct MantleScoreboardApi {
    uint32_t structSize;
    bool (*setSidebar)(const char* playerName, const char* title,
                       const char* const* lines, size_t lineCount);
    bool (*clearSidebar)(const char* playerName);
    bool (*queryScore)(const char* objective, const char* target,
                       MantleScoreQueryCallback cb, void* userData,
                       MantleDestroyUserDataFn destroyUserData);
    bool (*setScore)(const char* objective, const char* target, int32_t score);

    // BelowName & List Display (API-14)
    bool (*setBelowName)(const char* objective, const char* displayName);
    bool (*clearBelowName)(void);
    bool (*setListScore)(const char* objective, const char* displayName, bool ascending);

    // Bridge @minecraft/server P0 Scoreboard APIs (API-U85)
    bool (*createObjective)(const char* objective, const char* displayName);
    bool (*removeObjective)(const char* objective);
    bool (*addScore)(const char* objective, const char* target, int32_t delta);
    bool (*resetScore)(const char* objective, const char* target);
    size_t (*getObjectiveScores)(const char* objective, MantleScoreEntryVisitorCallback cb, void* userData);

    // Sync Scoreboard Read & Display Slot (API-U226)
    bool (*getScoreSync)(const char* objective, const char* target, int32_t* outScore);
    size_t (*getObjectiveList)(MantleStringVisitorCallback cb, void* userData);
    bool (*setDisplaySlot)(const char* slotName, const char* objective, bool ascending);

    // Flicker-Free Sidebar Line Diff Update (API-U86)
    bool (*updateSidebarLine)(const char* playerName, int32_t lineIndex, const char* text);

    // Full Team Primitives Lifecycle (API-U87, API-U372)
    bool (*createTeam)(const char* teamName, const char* prefix, const char* suffix, bool friendlyFire);
    bool (*addTeamEntry)(const char* teamName, const char* entry);
    bool (*removeTeam)(const char* teamName);
    bool (*removeTeamEntry)(const char* teamName, const char* entry);
    size_t (*getTeamEntries)(const char* teamName, MantleStringVisitorCallback cb, void* userData);
    bool (*getTeamInfo)(const char* teamName, char* outPrefix, size_t prefixSize,
                        char* outSuffix, size_t suffixSize, bool* outFriendlyFire);

    // Native Scoreboard/Sidebar Packet Diagnostics
    bool (*isNativeScoreboardPacketsAvailable)(void);
} MantleScoreboardApi;

#ifdef __cplusplus
}
#endif
