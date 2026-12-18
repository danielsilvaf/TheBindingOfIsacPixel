#pragma once

#include "floor/room_types.h"
#include "hero/hero_types.h"
#include "support/config.h"
#include <cstdint>
#include <vector>

typedef struct st_RunStatistics
{
    float timeElapsed = 0.0f;
    int roomsVisited = 0;
    int enemiesDefeated = 0;
    int itemsCollected = 0;
} st_RunStatistics;

typedef struct st_SaveData
{
    st_FloorDefinition floor;
    st_Hero hero;
    st_RunStatistics runStatistics;
    uint32_t runSeed = 0;
} st_SaveData;

typedef struct st_RuntimeData
{
    float dt = 0.0f;
    uint32_t atlasUpdateFrames = 0;
    st_Inputs inputs{};
    bool debugEnabled = false;
    bool isPaused = false;
    uint32_t frameCounter = 0;
    st_PathFinding pathFinding;
} st_RuntimeData;

typedef struct st_ProgressData
{
    std::vector<uint32_t> achievementIds;
    uint64_t runsCompleted = 0;
    uint64_t enemiesDefeated = 0;
    uint64_t itemsCollected = 0;
} st_ProgressData;

typedef struct st_GameState
{
    RuntimeConfig config{};
    st_SaveData saveData{};
    st_RuntimeData runtime{};
    st_ProgressData progress{};
} st_GameState;
