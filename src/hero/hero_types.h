#pragma once

#include <raylib.h>

typedef struct st_Hero
{
    Vector2 centerPosInRoom{};
    // Grid coordinates of the current room, not a pixel position.
    Vector2 posInFloor{};
    float velocity = 0.0f;
    Vector2 size{};
    Rectangle boundingBox{};
    float health = 0.0f;
} st_Hero;

typedef struct st_Inputs
{
    bool up = false;
    bool down = false;
    bool left = false;
    bool right = false;
} st_Inputs;
