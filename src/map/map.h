#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <raylib.h>
#include "datatypes.h"

void Map_Init(st_GameState *state);
void Map_Update(st_GameState *state);
void Map_Render(st_GameState *state);
bool Map_CanMove(st_GameState *state, e_Direction direction);
inline Rectangle Map_GetDoor(e_Direction doorDirection)
{
    switch (doorDirection)
    {
    case DIR_UP:
        return (Rectangle){ROOM_SIZE_X / 2 - DOOR_SIZE / 2, DOOR_SIZE, DOOR_SIZE, DOOR_THICKNESS};
    case DIR_DOWN:
        return (Rectangle){ROOM_SIZE_X / 2 - DOOR_SIZE / 2, ROOM_SIZE_Y - DOOR_THICKNESS - DOOR_SIZE, DOOR_SIZE, DOOR_THICKNESS};
    case DIR_LEFT:
        return (Rectangle){DOOR_SIZE, ROOM_SIZE_Y / 2 - DOOR_SIZE / 2, DOOR_THICKNESS, DOOR_SIZE};
    case DIR_RIGHT:
        return (Rectangle){ROOM_SIZE_X - DOOR_THICKNESS - DOOR_SIZE, ROOM_SIZE_Y / 2 - DOOR_SIZE / 2, DOOR_THICKNESS, DOOR_SIZE};
    default:
        return (Rectangle){0, 0, 0, 0};
    }
}
