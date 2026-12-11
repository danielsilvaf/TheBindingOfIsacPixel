#pragma once

#include "raylib.h"

typedef struct rdSpriteDef
{
    Rectangle rect;
    int frameCount;
    float animationDuration;
    Vector2 offset;
    Rectangle collisionRectTiles;
} rdSpriteDef;

typedef enum SpriteID
{
    SPRITE_MAP_1,
    SPRITE_HERO,
    SPRITE_NONE,
    SPRITE_COUNT
} SpriteID;

static const rdSpriteDef SPRITE_LIST[SPRITE_COUNT] = {
    [SPRITE_MAP_1] = {.rect = {384.0f, 896.0f, 1024.0f, 1024.0f}, .frameCount = 1},
    [SPRITE_HERO] = {.rect = {3888.0f, 16.0f, 32.0f, 96.0f}, .frameCount = 1},
};
