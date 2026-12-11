#pragma once
#include "config.h"
#include "raylib.h"

#define MAX_ROOMS_X (20)
#define MAX_ROOMS_Y (20)
#define MAX_ROOMS (MAX_ROOMS_X * MAX_ROOMS_Y)

#define MAX_TILES_X (32)
#define MAX_TILES_Y (32)
#define MAX_TILES (MAX_TILES_X * MAX_TILES_Y)
#define TILE_SIZE (32)
#define ROOM_SIZE (TILE_SIZE * MAX_TILES_X)
#define DOOR_SIZE (TILE_SIZE * 4)
#define DOOR_THICKNESS (5)
#define SPAWN_TILES_FROM_EDGE (3)
#define MAX_COLLISIONSBOX_PER_ROOM (16)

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

typedef struct st_MapGenTunning
{
    int density;                   // Depth of the level.
    int maxAttempts;               // Maximum number of attempts to generate the level.
    int minGeneratedRooms;         // Minimum number of rooms that must be generated.
    int maxGeneratedRooms;         // Maximum number of rooms that can be generated.
    int maxDistanceFromStart;      // Maximum distance from the start room.
    float specialDoubleRoomChance; // Chance to place a special room.
    float blacksmithRoomChance;    // Chance to place a blacksmith room.
} st_MapGenTunning;

typedef struct st_RunStatistics
{
    float timeElapsed; // Time elapsed during the run.
    int roomsVisited;
    int enemiesDefeated;
    int itemsCollected;
} st_RunStatistics;

typedef struct st_CollisionBox
{
    Vector2 p1;
    Vector2 p2;
} st_CollisionBox;

typedef struct st_Hero
{
    Vector2 posInRoom;
    Vector2 indexInLevel;
    float velocity;
    Vector2 size;
    float health;
} st_Hero;

typedef struct st_Inputs
{
    bool up;
    bool down;
    bool left;
    bool right;
} st_Inputs;

typedef struct st_Options
{
    bool debugEnabled;
    bool hotReload;
} st_Options;

typedef struct st_GameRuntimeData
{
    RuntimeConfig config;
    float dt;
} st_GameRuntimeData;

typedef struct st_MapDefinition
{
    int width;
    int height;
    int map[MAX_ROOMS];
    bool visited[MAX_ROOMS];
    bool blocked[MAX_ROOMS];
} st_MapDefinition;

typedef struct st_LevelData
{
    int width;
    int height;
    st_MapDefinition mapDefinition;
    e_RoomLayout roomLayouts[MAX_ROOMS];
    st_CollisionBox roomCollisionBoxes[MAX_COLLISIONSBOX_PER_ROOM];
} st_LevelData;

typedef struct st_GameState
{
    st_GameRuntimeData runtime;
    st_LevelData level;
    st_Hero hero;
    st_Inputs inputs;
    st_Options options;
    st_RunStatistics runStatistics;
} st_GameState;
