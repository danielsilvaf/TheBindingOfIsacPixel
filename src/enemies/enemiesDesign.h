#pragma once
#include "raylib.h"
#include "sprites.h"

typedef enum e_FloorLevel
{
    FLOOR_NONE = 0,
    FLOOR_L1,
    FLOOR_L2,
    FLOOR_COUNT
} e_FloorLevel;

typedef enum e_EnemyType
{
    ENEMY_NONE = 0,
    ENEMY_BASIC,
    ENEMY_FAST,
    ENEMY_COUNT
} e_EnemyType;

typedef struct st_EnemyFloorDef
{
    e_EnemyType minEnemyLevel;
    e_EnemyType maxEnemyLevel;
    int minEnemyCountPerRoom;
    int maxEnemyCountPerRoom;
} st_EnemyFloorDef;

typedef struct st_EnemyDef
{
    Vector2 size;
    float health;
    float velocity;
    float damage;
    float attackSpeed;
    float range;
    SpriteID idle;
    SpriteID attack;
    SpriteID death;
    SpriteID hurt;
    SpriteID walk;
} st_EnemyDef;

static const st_EnemyFloorDef ENEMY_FLOOR_DEF_LIST[FLOOR_COUNT] = {
    [FLOOR_NONE] =
        {
            .minEnemyLevel = ENEMY_NONE,
            .maxEnemyLevel = ENEMY_NONE,
            .minEnemyCountPerRoom = 0,
            .maxEnemyCountPerRoom = 0,

        },
    [FLOOR_L1] =
        {
            .minEnemyLevel = ENEMY_BASIC,
            .maxEnemyLevel = ENEMY_BASIC,
            .minEnemyCountPerRoom = 1,
            .maxEnemyCountPerRoom = 3,
        },
    [FLOOR_L2] =
        {
            .minEnemyLevel = ENEMY_BASIC,
            .maxEnemyLevel = ENEMY_FAST,
            .minEnemyCountPerRoom = 2,
            .maxEnemyCountPerRoom = 4,
        }

};

static const st_EnemyDef ENEMY_DEF_LIST[ENEMY_COUNT] = {
    [ENEMY_NONE] =
        {
            .size = {0.0f, 0.0f},
            .health = 0.0f,
            .velocity = 0.0f,
            .damage = 0.0f,
            .attackSpeed = 0.0f,
            .range = 0.0f,
            .idle = SPRITE_NONE,
            .attack = SPRITE_NONE,
            .death = SPRITE_NONE,
            .hurt = SPRITE_NONE,
            .walk = SPRITE_NONE,
        },
    [ENEMY_BASIC] =
        {
            .size = {32.0f, 32.0f},
            .health = 100.0f,
            .velocity = 100.0f,
            .damage = 10.0f,
            .attackSpeed = 1.0f,
            .range = 50.0f,
            .idle = SPRITE_NONE,
            .attack = SPRITE_NONE,
            .death = SPRITE_NONE,
            .hurt = SPRITE_NONE,
            .walk = SPRITE_ORC_WALK,
        },
    [ENEMY_FAST] =
        {
            .size = {15.0f, 15.0f},
            .health = 75.0f,
            .velocity = 50.0f,
            .damage = 8.0f,
            .attackSpeed = 1.5f,
            .range = 40.0f,
            .idle = SPRITE_NONE,
            .attack = SPRITE_NONE,
            .death = SPRITE_NONE,
            .hurt = SPRITE_NONE,
            .walk = SPRITE_NONE,
        }

};
