#pragma once

#include "enemies/enemy_types.h"
#include "floor/floor_types.h"
#include <vector>

typedef enum e_RoomCollisionCheckType
{
    ROOM_COLLISION_CHECK_WALLS = 0,
    ROOM_COLLISION_CHECK_ENEMIES,
    ROOM_COLLISION_CHECK_ROCKS,
    ROOM_COLLISION_CHECK_WATER,
    ROOM_COLLISION_CHECK_OPEN_DOOR,
    ROOM_COLLISION_CHECK_BLOCKED_DOOR,
    ROOM_COLLISION_CHECK_SOLID_OBJECTS
} e_RoomCollisionCheckType;

typedef enum e_DoorLocked
{
    DOOR_NOT_AVAILABLE = 0,      // Door does not exist
    DOOR_TEMPORARILY_LOCKED = 1, // Door is locked until room is cleared
    DOOR_PERMANENTLY_LOCKED = 2, // Door is permanently locked until some condition is met
    DOOR_OPEN = 3                // Door is open
} e_DoorLocked;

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
    e_DoorLocked doorsBlocked[4]{}; // Indexed by direction minus DIR_UP.
} st_Room;

typedef struct st_FloorDefinition
{
    Vector2 floorSize{};
    std::vector<st_Room> rooms;
    e_FloorLevel level = FLOOR_NONE;
} st_FloorDefinition;
