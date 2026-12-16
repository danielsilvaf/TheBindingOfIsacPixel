#pragma once

#include "sprite_ids.h"
#include "raylib.h"

typedef struct rdSpriteDef
{
    Rectangle rect;
    int baseSprite;
    int frameCount;
    float animationDuration;
    Vector2 offset;
    Rectangle collisionRectTiles;
    float rotation;
} rdSpriteDef;
