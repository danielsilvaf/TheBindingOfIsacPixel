#pragma once

#include "floor/floor_types.h"
#include "sprite_ids.h"
#include <vector>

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

typedef enum e_EnemyFlowDirection : int
{
    ENEMIES_FLOW_UNREACHABLE = 0,
    ENEMIES_FLOW_TARGET,
    ENEMIES_FLOW_NORTH,
    ENEMIES_FLOW_SOUTH,
    ENEMIES_FLOW_EAST,
    ENEMIES_FLOW_WEST,
    ENEMIES_FLOW_SOUTH_EAST,
    ENEMIES_FLOW_SOUTH_WEST,
    ENEMIES_FLOW_NORTH_EAST,
    ENEMIES_FLOW_NORTH_WEST,
    ENEMIES_FLOW_BLOCKED = 16
} e_EnemyFlowDirection;

typedef struct st_EnemyDef
{
    Vector2 size;
    float health;
    float velocity;
    float damage;
    float attackSpeed;
    float attackRange; // Minimum range at which the enemy can attack the hero
    float minRange; // Minimum range between enemy and hero. Bellow this range enemy will move back
    SpriteID idle;
    SpriteID attack;
    SpriteID death;
    SpriteID hurt;
    SpriteID walk;
} st_EnemyDef;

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
} st_Enemy;

typedef struct st_Enemies
{
    std::vector<st_Enemy> enemies;
} st_Enemies;
