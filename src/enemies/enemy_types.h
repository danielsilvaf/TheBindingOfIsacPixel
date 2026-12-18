#pragma once

#include "floor/floor_types.h"
#include "sprite_ids.h"
#include <cstdint>
#include <vector>

#define NAV_GRID_X    (MAX_TILES_X * 2 + 1)
#define NAV_GRID_Y    (MAX_TILES_Y * 2 + 1)
#define NAV_GRID_SIZE (NAV_GRID_X * NAV_GRID_Y)
#define NAV_CELL_SIZE (TILE_SIZE / 2.0f)

typedef enum e_EnemyType
{
    ENEMY_NONE = 0,
    ENEMY_BASIC,
    ENEMY_FAST,
    ENEMY_COUNT
} e_EnemyType;

typedef enum e_EnemyState
{
    ENEMY_STATE_IDLE = 0,
    ENEMY_STATE_ATTACK,
    ENEMY_STATE_DEAD,
    ENEMY_STATE_HURT,
    ENEMY_STATE_WALK
} e_EnemyState;

typedef struct st_EnemyDef
{
    Vector2 size;
    float health;
    float velocity;
    float damage;
    float attackSpeed;
    float attackRange; // Minimum range at which the enemy can attack the hero
    float minRange;    // Minimum range between enemy and hero. Bellow this range enemy will move back
    SpriteID idle;
    SpriteID attack;
    SpriteID death;
    SpriteID hurt;
    SpriteID walk;
} st_EnemyDef;

typedef struct st_EnemyPath
{
    std::vector<Vector2> pathPoints;
    unsigned long long enemyID; // ID of the enemy that owns this path (if applicable)
} st_EnemyPath;

typedef struct st_PathFinding
{
    st_EnemyPath enemyPaths[MAX_ENEMIES_PER_ROOM];
    int numberOfPaths;
    // Navigation grid is the grid used for pathfinding navigation considereing enemy size
    bool staticNavigationGrid[NAV_GRID_SIZE];
    uint32_t dynamicNavigationGrid[NAV_GRID_SIZE];
    int lastHeroIndex;

} st_PathFinding;

typedef struct st_EnemyFloorDef
{
    e_EnemyType minEnemyLevel;
    e_EnemyType maxEnemyLevel;
    int minEnemyCountPerRoom;
    int maxEnemyCountPerRoom;
} st_EnemyFloorDef;

typedef struct st_Enemy
{
    Vector2 centerPos;
    st_EnemyDef def;
    Rectangle boundingBox;
    e_EnemyType type;
    e_EnemyState state;
    unsigned long long id; // Unique ID for the enemy
} st_Enemy;

typedef struct st_Enemies
{
    std::vector<st_Enemy> enemies;
} st_Enemies;
