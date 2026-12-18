#include "pathFinding.h"
#include "floor/floor.h"
#include "floor/floor_types.h"
#include "logger.h"
#include "math.h"
#include "profiler.h"
#include "raylib.h"
#include "raymath.h"
#include "renderer.h"
#include "a_star.h"

#include <cstring>
#include <stdint.h>

static void EnemyPath_CalculateStaticGrid(st_GameState *state);
static void EnemyPath_CalculateDynamicGrid(st_GameState *state);

static const Vector2 directions[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

// static const Vector2 directions[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

#define NAV_CELL_SIZE (TILE_SIZE / 2.0f)

// ---------------------------------------------------------
// Helper functions
// ---------------------------------------------------------

static bool EnemyPath_IsInsideGrid(int x, int y) { return x >= 0 && x < NAV_GRID_X && y >= 0 && y < NAV_GRID_Y; }

static int EnemyPath_GetCellIndex(Vector2 position)
{
    if (position.x < 0 || position.y < 0 || position.x >= NAV_GRID_X * NAV_CELL_SIZE ||
        position.y >= NAV_GRID_Y * NAV_CELL_SIZE)
    {
        return -1;
    }

    const int x = (int)(position.x / NAV_CELL_SIZE);
    const int y = (int)(position.y / NAV_CELL_SIZE);

    return y * NAV_GRID_X + x;
}

static Vector2 EnemyPath_GetCellCenter(int index)
{
    const Vector2 position = {(index % NAV_GRID_X + 0.5f) * NAV_CELL_SIZE, (index / NAV_GRID_X + 0.5f) * NAV_CELL_SIZE};

    return position;
}

static bool EnemyPath_IsWalkable(const st_GameState *state, int index, uint32_t enemyMask)
{
    if (index < 0 || index >= NAV_GRID_SIZE)
    {
        return false;
    }

    return !state->runtime.pathFinding.staticNavigationGrid[index] &&
           !(state->runtime.pathFinding.dynamicNavigationGrid[index] & ~enemyMask);
}

// ---------------------------------------------------------
// Initialization
// ---------------------------------------------------------

void EnemyPath_Init(st_GameState *state)
{
    st_PathFinding &pathFinding =
        state->runtime.pathFinding;

    memset(
        pathFinding.staticNavigationGrid,
        0,
        sizeof(pathFinding.staticNavigationGrid)
    );

    memset(
        pathFinding.dynamicNavigationGrid,
        0,
        sizeof(pathFinding.dynamicNavigationGrid)
    );

    for (st_EnemyPath &path : pathFinding.enemyPaths)
    {
        path.pathPoints.clear();
        path.enemyID = 0;
    }

    pathFinding.numberOfPaths = 0;
    pathFinding.lastHeroIndex = -1;
}

// ---------------------------------------------------------
// Static navigation grid
// ---------------------------------------------------------

static void EnemyPath_CalculateStaticGrid(st_GameState *state)
{
    memset(state->runtime.pathFinding.staticNavigationGrid, 0, sizeof(state->runtime.pathFinding.staticNavigationGrid));

    const Vector2 currentRoom = state->saveData.hero.posInFloor;

    st_Room *room = Floor_GetRoom(&state->saveData.floor, currentRoom);

    if (!room || room->enemies.enemies.size() == 0)
    {
        return;
    }

    const st_EnemyDef enemyDef = room->enemies.enemies[0].def;

    const Vector2 halfEnemySize = {enemyDef.size.x / 2.0f, enemyDef.size.y / 2.0f};

    const uint32_t objectMask = (UINT32_C(1) << OBJECT_WALL) | (UINT32_C(1) << OBJECT_ROCK) | (UINT32_C(1) << OBJECT_WATER);

    for (const st_Objects &object : room->objects)
    {
        if (!(objectMask & (UINT32_C(1) << object.type)))
        {
            continue;
        }

        const Rectangle bounds = object.tileBounds;

        const float left = bounds.x * TILE_SIZE - halfEnemySize.x;

        const float right = (bounds.x + bounds.width) * TILE_SIZE + halfEnemySize.x;

        const float top = bounds.y * TILE_SIZE - halfEnemySize.y;

        const float bottom = (bounds.y + bounds.height) * TILE_SIZE + halfEnemySize.y;

        const int minX = (int)floorf(left / NAV_CELL_SIZE);
        const int maxX = (int)ceilf(right / NAV_CELL_SIZE);

        const int minY = (int)floorf(top / NAV_CELL_SIZE);
        const int maxY = (int)ceilf(bottom / NAV_CELL_SIZE);

        for (int y = minY; y < maxY; ++y)
        {
            for (int x = minX; x < maxX; ++x)
            {
                if (!EnemyPath_IsInsideGrid(x, y))
                {
                    continue;
                }

                const int index = y * NAV_GRID_X + x;

                state->runtime.pathFinding.staticNavigationGrid[index] = true;
            }
        }
    }
}

// ---------------------------------------------------------
// Dynamic navigation grid
// ---------------------------------------------------------

static void EnemyPath_CalculateDynamicGrid(st_GameState *state)
{
    _ScopeTimer frameTimer = _profiler_start("Calculate dynamic obstacle grid!");

    // Remove all previous enemy positions.
    memset(state->runtime.pathFinding.dynamicNavigationGrid, 0, sizeof(state->runtime.pathFinding.dynamicNavigationGrid));

    const Vector2 currentRoom = state->saveData.hero.posInFloor;

    st_Room *room = Floor_GetRoom(&state->saveData.floor, currentRoom);

    if (!room)
    {
        _profiler_stop(&frameTimer);
        return;
    }

    int enemyIndex = 0;

    for (const st_Enemy &enemy : room->enemies.enemies)
    {
        if (enemyIndex >= 32)
        {
            SM_WARNING("Dynamic grid supports only 32 enemies");
            break;
        }

        const Rectangle enemyBB = enemy.boundingBox;

        const Vector2 halfEnemySize = {enemyBB.width / 2.0f, enemyBB.height / 2.0f};

        const int minX = (int)floorf((enemyBB.x - halfEnemySize.x) / NAV_CELL_SIZE);

        const int maxX = (int)ceilf((enemyBB.x + enemyBB.width + halfEnemySize.x) / NAV_CELL_SIZE);

        const int minY = (int)floorf((enemyBB.y - halfEnemySize.y) / NAV_CELL_SIZE);

        const int maxY = (int)ceilf((enemyBB.y + enemyBB.height + halfEnemySize.y) / NAV_CELL_SIZE);

        const uint32_t enemyMask = UINT32_C(1) << enemyIndex;

        for (int y = minY; y < maxY; ++y)
        {
            for (int x = minX; x < maxX; ++x)
            {
                if (!EnemyPath_IsInsideGrid(x, y))
                {
                    continue;
                }

                const int index = y * NAV_GRID_X + x;

                state->runtime.pathFinding.dynamicNavigationGrid[index] |= enemyMask;
            }
        }

        ++enemyIndex;
    }

    _profiler_stop(&frameTimer);
}

// ---------------------------------------------------------
// Prepare navigation for a new room
// ---------------------------------------------------------

void EnemyPath_Prepare(st_GameState *state)
{
    EnemyPath_Init(state);

    _ScopeTimer frameTimer = _profiler_start("Calculate static obstacle grid!");

    EnemyPath_CalculateStaticGrid(state);

    _profiler_stop(&frameTimer);

    EnemyPath_CalculateDynamicGrid(state);

    state->runtime.pathFinding.lastHeroIndex = EnemyPath_GetCellIndex(state->saveData.hero.centerPosInRoom);
}

// ---------------------------------------------------------
// Navigation update
// ---------------------------------------------------------

void EnemyPath_Compute(
    st_GameState *state,
    const st_Enemy &enemy,
    const int index)
{
    _ScopeTimer frameTimer = _profiler_start("Compute a* per enemy");
    if (index < 0 || index >= MAX_ENEMIES_PER_ROOM)
    {
        return;
    }

    st_PathFinding &pathFinding = state->runtime.pathFinding;
    st_EnemyPath &enemyPath = pathFinding.enemyPaths[index];

    // Clear previous path
    enemyPath.pathPoints.clear();
    enemyPath.enemyID = enemy.id;

    // Update number of occupied path slots
    pathFinding.numberOfPaths = std::max(
        pathFinding.numberOfPaths,
        index + 1
    );

    const int heroIndex = EnemyPath_GetCellIndex(
        state->saveData.hero.centerPosInRoom
    );

    const int enemyIndex = EnemyPath_GetCellIndex(
        enemy.centerPos
    );

    if (heroIndex < 0 || enemyIndex < 0)
    {
        return;
    }

    const st_V2 gridSize =
    {
        NAV_GRID_X,
        NAV_GRID_Y
    };

    const st_V2 src =
    {
        enemyIndex % NAV_GRID_X,
        enemyIndex / NAV_GRID_X
    };

    const st_V2 dst =
    {
        heroIndex % NAV_GRID_X,
        heroIndex / NAV_GRID_X
    };

    const uint32_t enemyMask = UINT32_C(1) << index;
    bool combineGrid[NAV_GRID_SIZE];
    for (int i = 0; i < NAV_GRID_SIZE; i++)
    {
        combineGrid[i] = pathFinding.staticNavigationGrid[i] || (pathFinding.dynamicNavigationGrid[i] & ~enemyMask);
    }
    // Calculate path
    const std::vector<st_V2> path = ComputeAStar(
        combineGrid,
        gridSize,
        src,
        dst
    );

    // Reserve memory for waypoints
    enemyPath.pathPoints.reserve(path.size());

    // Convert grid coordinates to world coordinates
    for (const st_V2 &point : path)
    {
        const int cellIndex =
            point.y * NAV_GRID_X + point.x;

        enemyPath.pathPoints.push_back(
            EnemyPath_GetCellCenter(cellIndex)
        );
    }
    _profiler_stop(&frameTimer);

}

// ---------------------------------------------------------
// Debug rendering
// ---------------------------------------------------------

void EnemyPath_Render(st_GameState *state)
{
    const st_PathFinding &pathFinding =
        state->runtime.pathFinding;

    // Render enemy paths
    if (pathFinding.numberOfPaths > 0)
    {
        for (int i = 0; i < pathFinding.numberOfPaths; ++i)
        {
            const st_EnemyPath &path = pathFinding.enemyPaths[i];

            for (size_t j = 1; j < path.pathPoints.size(); ++j)
            {
                rdAddLine(
                    LAYER_DEBUG,
                    path.pathPoints[j],
                    path.pathPoints[j - 1],
                    {.color = BLACK}
                );
            }
        }
    }

    // Render navigation grids
    for (int y = 0; y < NAV_GRID_Y; ++y)
    {
        for (int x = 0; x < NAV_GRID_X; ++x)
        {
            const int index = y * NAV_GRID_X + x;

            const Rectangle cell =
            {
                x * NAV_CELL_SIZE,
                y * NAV_CELL_SIZE,
                NAV_CELL_SIZE,
                NAV_CELL_SIZE
            };

            if (pathFinding.staticNavigationGrid[index])
            {
                rdAddRect(LAYER_DEBUG, cell, {.color = BLUE});
            }

            if (pathFinding.dynamicNavigationGrid[index])
            {
                rdAddRect(LAYER_DEBUG, cell, {.color = GREEN});
            }
        }
    }
}
