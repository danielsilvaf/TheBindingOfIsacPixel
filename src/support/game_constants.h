#pragma once
#include <cstdint>

#define MAX_ROOMS_X (20)
#define MAX_ROOMS_Y (20)
#define MAX_ROOMS (MAX_ROOMS_X * MAX_ROOMS_Y)
#define MAX_ROOMS_PER_FLOOR (50)
#define MAX_ENEMIES_PER_ROOM (32)

#define MAX_TILES_X (19)
#define MAX_TILES_Y (15)
#define MAX_TILES (MAX_TILES_X * MAX_TILES_Y)
#define TILE_SIZE (64)
#define ROOM_SIZE_X (TILE_SIZE * MAX_TILES_X)
#define ROOM_SIZE_Y (TILE_SIZE * MAX_TILES_Y)
#define DOOR_SIZE (TILE_SIZE * 1)
#define DOOR_THICKNESS (5)
#define SPAWN_TILES_FROM_EDGE (3)
#define MAX_OBJECTS_PER_ROOM (16)

#define MIN_DISTANCE_TO_HERO (100.0f)

constexpr int NAV_GRID_X = MAX_TILES_X * 2;
constexpr int NAV_GRID_Y = MAX_TILES_Y * 2;
constexpr int NAV_GRID_SIZE = NAV_GRID_X * NAV_GRID_Y;

constexpr uint16_t FLOW_UNREACHABLE = 255;
constexpr uint16_t FLOW_BLOCKED = 255 - 1;
constexpr uint16_t FLOW_TARGET = 0;
