#pragma once

#include "enemies/enemy_types.h"
#include "floor/floor_types.h"
#include <vector>

typedef struct st_Room
{
    Vector2 gridPosition = {-1, -1};
    e_RoomLayout layout = ROOM_LAYOUT_EMPTY;
    e_RoomType type = ROOM_EMPTY;
    bool visited = false;
    bool blocked = false;
    e_TileType tileType[MAX_TILES]{};
    std::vector<st_Objects> objects;
    st_Enemies enemies;
} st_Room;

typedef struct st_FloorDefinition
{
    Vector2 floorSize{};
    std::vector<st_Room> rooms;
    e_FloorLevel level = FLOOR_NONE;
} st_FloorDefinition;
