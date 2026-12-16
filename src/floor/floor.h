#pragma once
#include "game/game_state.h"
#include "floor/room_types.h"
#include <stdbool.h>
#include <stdint.h>

void Floor_Init(st_GameState *state);
void Floor_Update(st_GameState *state);
void Floor_Render(st_GameState *state);
bool Floor_CanMove(st_GameState *state, e_Direction direction);

int Floor_GetCurrentRoomIndex(st_GameState *state);

st_Room *Floor_GetRoom(st_FloorDefinition *floor, Vector2 position);
st_Room *Floor_GetRoom(st_FloorDefinition *floor, int index);
void Floor_AddRoom(st_FloorDefinition *floor, st_Room room);
void Floor_ReserveRooms(st_FloorDefinition *floor, size_t count);
size_t Floor_GetAllocatedSize(const st_FloorDefinition *floor);

inline e_RoomType Floor_GetRoomType(st_GameState *state) { return Floor_GetRoom(&state->saveData.floor, state->saveData.hero.posInFloor)->type; }
inline Rectangle Floor_GetDoor(e_Direction doorDirection)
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
