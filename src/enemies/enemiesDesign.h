#pragma once
#include "enemies/enemy_types.h"
#include "raylib.h"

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
            .maxEnemyCountPerRoom = 30,
        },
    [FLOOR_L2] =
        {
            .minEnemyLevel = ENEMY_BASIC,
            .maxEnemyLevel = ENEMY_FAST,
            .minEnemyCountPerRoom = 2,
            .maxEnemyCountPerRoom = 20,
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
            .attackRange = 0.0f,
            .minRange = 0.0f,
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
            .attackRange = 230.0f,
            .minRange = 200.0f,
            .idle = SPRITE_NONE,
            .attack = SPRITE_NONE,
            .death = SPRITE_NONE,
            .hurt = SPRITE_NONE,
            .walk = SPRITE_ORC_WALK,
        },
    [ENEMY_FAST] =
        {
            .size = {45.0f, 62.0f},
            .health = 75.0f,
            .velocity = 50.0f,
            .damage = 8.0f,
            .attackSpeed = 1.5f,
            .attackRange = 40.0f,
            .minRange = 20.0f,
            .idle = SPRITE_NONE,
            .attack = SPRITE_NONE,
            .death = SPRITE_NONE,
            .hurt = SPRITE_NONE,
            .walk = SPRITE_NONE,
        }

};
