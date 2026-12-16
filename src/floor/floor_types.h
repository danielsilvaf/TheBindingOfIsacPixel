#pragma once

#include "support/game_constants.h"
#include <raylib.h>
#include <vector>

typedef enum e_FloorLevel
{
    FLOOR_NONE = 0,
    FLOOR_L1,
    FLOOR_L2,
    FLOOR_COUNT
} e_FloorLevel;

typedef enum e_RoomLayout
{
    ROOM_LAYOUT_EMPTY = 0,
    ROOM_LAYOUT_NSEW = 1,
    ROOM_LAYOUT_NSE = 2,
    ROOM_LAYOUT_NSW = 3,
    ROOM_LAYOUT_NEW = 4,
    ROOM_LAYOUT_SEW = 5,
    ROOM_LAYOUT_NS = 6,
    ROOM_LAYOUT_NE = 7,
    ROOM_LAYOUT_NW = 8,
    ROOM_LAYOUT_SE = 9,
    ROOM_LAYOUT_SW = 10,
    ROOM_LAYOUT_EW = 11,
    ROOM_LAYOUT_N = 12,
    ROOM_LAYOUT_S = 13,
    ROOM_LAYOUT_E = 14,
    ROOM_LAYOUT_W = 15,
    ROOM_LAYOUT_LIMIT = 16
} e_RoomLayout;

typedef enum e_RoomType
{
    ROOM_EMPTY = 0,
    ROOM_START = 1,
    ROOM_NORMAL = 2,
    ROOM_END = 3,
    ROOM_SPECIAL = 4,
    ROOM_BLACKSMITH = 5,
    ROOM_LIMIT = 6
} e_RoomType;

typedef enum e_Direction
{
    DIR_NONE = 0,
    DIR_UP = 1,
    DIR_DOWN = 2,
    DIR_LEFT = 3,
    DIR_RIGHT = 4
} e_Direction;

typedef enum e_TileType
{
    TILE_EMPTY = 0,
    TILE_WALL_EXT_CORNER_NW,
    TILE_WALL_EXT_CORNER_NE,
    TILE_WALL_EXT_CORNER_SW,
    TILE_WALL_EXT_CORNER_SE,
    TILE_WALL_EXT_VERTICAL_W,
    TILE_WALL_EXT_VERTICAL_E,
    TILE_WALL_EXT_HORIZONTAL_N,
    TILE_WALL_EXT_HORIZONTAL_S,
    TILE_WALL_EXT_INNER_CORNER_NW,
    TILE_WALL_EXT_INNER_CORNER_NE,
    TILE_WALL_EXT_INNER_CORNER_SW,
    TILE_WALL_EXT_INNER_CORNER_SE,
    TILE_WALL_INT_PILLAR,
    TILE_WALL_INT_END_N,
    TILE_WALL_INT_END_S,
    TILE_WALL_INT_END_E,
    TILE_WALL_INT_END_W,
    TILE_WALL_INT_VERTICAL,
    TILE_WALL_INT_HORIZONTAL,
    TILE_WALL_INT_T_N,
    TILE_WALL_INT_T_S,
    TILE_WALL_INT_T_E,
    TILE_WALL_INT_T_W,
    TILE_WALL_INT_CROSS,
    TILE_WALL_INT_CORNER_NW,
    TILE_WALL_INT_CORNER_NE,
    TILE_WALL_INT_CORNER_SW,
    TILE_WALL_INT_CORNER_SE,
    TILE_FLOOR,
    TILE_DOOR_N,
    TILE_DOOR_S,
    TILE_DOOR_W,
    TILE_DOOR_E,
    TILE_WATER,
    TILE_WATER_N,
    TILE_WATER_S,
    TILE_WATER_E,
    TILE_WATER_W,
    TILE_WATER_CORNER_NW,
    TILE_WATER_CORNER_NE,
    TILE_WATER_CORNER_SW,
    TILE_WATER_CORNER_SE,
    TILE_WATER_INNER_NW,
    TILE_WATER_INNER_NE,
    TILE_WATER_INNER_SW,
    TILE_WATER_INNER_SE,
    TILE_WATER_NARROW,
    TILE_ROCK,
    TILE_LIMIT
} e_TileType;

typedef enum e_ObjectType
{
    OBJECT_NONE = 0,
    OBJECT_WALL,
    OBJECT_ROCK,
    OBJECT_WATER,
    OBJECT_LIMIT
} e_ObjectType;

typedef struct st_FloorGenTuning
{
    int density;
    int maxAttempts;
    int minGeneratedRooms;
    int maxGeneratedRooms;
    int maxDistanceFromStart;
    float specialDoubleRoomChance;
    float blacksmithRoomChance;
} st_FloorGenTuning;

typedef struct st_Objects
{
    // Top-left tile index and size in tiles.
    Rectangle tileBounds;
    e_ObjectType type;
} st_Objects;
