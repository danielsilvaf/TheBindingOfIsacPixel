#pragma once
#include "config.h"
#include "raylib.h"
#include <vector>

#define MAX_ROOMS_X (20)
#define MAX_ROOMS_Y (20)
#define MAX_ROOMS (MAX_ROOMS_X * MAX_ROOMS_Y)
#define MAX_ROOMS_PER_FLOOR (50)
#define MAX_ENEMIES_PER_ROOM (16)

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

typedef enum SpriteID
{
    SPRITE_NONE,
    SPRITE_HERO,
    SPRITE_WALL_EXT_CORNER_NW,
    SPRITE_WALL_EXT_CORNER_NE,
    SPRITE_WALL_EXT_CORNER_SW,
    SPRITE_WALL_EXT_CORNER_SE,
    SPRITE_WALL_EXT_HORIZONTAL_N,
    SPRITE_WALL_EXT_HORIZONTAL_S,
    SPRITE_WALL_EXT_VERTICAL_W,
    SPRITE_WALL_EXT_VERTICAL_E,
    SPRITE_WALL_EXT_INNER_CORNER_NW,
    SPRITE_WALL_EXT_INNER_CORNER_NE,
    SPRITE_WALL_EXT_INNER_CORNER_SW,
    SPRITE_WALL_EXT_INNER_CORNER_SE,
    SPRITE_WALL_INT_PILLAR,
    SPRITE_WALL_INT_END_N,
    SPRITE_WALL_INT_END_S,
    SPRITE_WALL_INT_END_E,
    SPRITE_WALL_INT_END_W,
    SPRITE_WALL_INT_THIN_V,
    SPRITE_WALL_INT_THIN_H,
    SPRITE_WALL_INT_T_N,
    SPRITE_WALL_INT_T_S,
    SPRITE_WALL_INT_T_E,
    SPRITE_WALL_INT_T_W,
    SPRITE_WALL_INT_CROSS,
    SPRITE_WALL_INT_CORNER_NW,
    SPRITE_WALL_INT_CORNER_NE,
    SPRITE_WALL_INT_CORNER_SW,
    SPRITE_WALL_INT_CORNER_SE,

    SPRITE_FLOOR,

    SPRITE_DOOR_OPENED_N,
    SPRITE_DOOR_OPENED_S,
    SPRITE_DOOR_OPENED_W,
    SPRITE_DOOR_OPENED_E,

    SPRITE_DOOR_CLOSED_N,
    SPRITE_DOOR_CLOSED_S,
    SPRITE_DOOR_CLOSED_W,
    SPRITE_DOOR_CLOSED_E,

    SPRITE_WATER,

    SPRITE_WATER_N,
    SPRITE_WATER_S,
    SPRITE_WATER_E,
    SPRITE_WATER_W,

    SPRITE_WATER_CORNER_NW,
    SPRITE_WATER_CORNER_NE,
    SPRITE_WATER_CORNER_SW,
    SPRITE_WATER_CORNER_SE,

    SPRITE_WATER_INNER_NW,
    SPRITE_WATER_INNER_NE,
    SPRITE_WATER_INNER_SW,
    SPRITE_WATER_INNER_SE,

    SPRITE_ROCK,

    SPRITE_ORC_WALK,
    SPRITE_COUNT
} SpriteID;

typedef enum e_FloorLevel
{
    FLOOR_NONE = 0,
    FLOOR_L1,
    FLOOR_L2,
    FLOOR_COUNT
} e_FloorLevel;

typedef enum e_EnemyType
{
    ENEMY_NONE = 0,
    ENEMY_BASIC,
    ENEMY_FAST,
    ENEMY_COUNT
} e_EnemyType;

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

typedef enum e_EnemyState
{
    ENEMY_STATE_IDLE = 0,
    ENEMY_STATE_ATTACK,
    ENEMY_STATE_DEAD,
    ENEMY_STATE_HURT,
    ENEMY_STATE_WALK
} e_EnemyState;

typedef struct st_EnemyDef
{
    Vector2 size;
    float health;
    float velocity;
    float damage;
    float attackSpeed;
    float range;
    SpriteID idle;
    SpriteID attack;
    SpriteID death;
    SpriteID hurt;
    SpriteID walk;
} st_EnemyDef;

typedef struct st_FloorGenTunning
{
    int density;                   // Depth of the level.
    int maxAttempts;               // Maximum number of attempts to generate the level.
    int minGeneratedRooms;         // Minimum number of rooms that must be generated.
    int maxGeneratedRooms;         // Maximum number of rooms that can be generated.
    int maxDistanceFromStart;      // Maximum distance from the start room.
    float specialDoubleRoomChance; // Chance to place a special room.
    float blacksmithRoomChance;    // Chance to place a blacksmith room.
} st_FloorGenTunning;

typedef struct st_RunStatistics
{
    float timeElapsed; // Time elapsed during the run.
    int roomsVisited;
    int enemiesDefeated;
    int itemsCollected;
} st_RunStatistics;

typedef struct st_CollisionBox
{
    float x1;
    float y1;
    float x2;
    float y2;
} st_CollisionBox;

typedef struct st_Objects
{
    st_CollisionBox cb;
    e_ObjectType type;
} st_Objects;

typedef struct st_Hero
{
    Vector2 posInRoom;
    Vector2 posInFloor;
    float velocity;
    Vector2 size;
    Rectangle collisionBox;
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
    bool isPaused;
} st_Options;

typedef enum e_EnemyFlowDirection : int
{
    ENEMIES_FLOW_UNREACHABLE = 0,
    ENEMIES_FLOW_TARGET,
    ENEMIES_FLOW_NORTH,
    ENEMIES_FLOW_SOUTH,
    ENEMIES_FLOW_EAST,
    ENEMIES_FLOW_WEST,
    ENEMIES_FLOW_SOUTH_EAST,
    ENEMIES_FLOW_SOUTH_WEST,
    ENEMIES_FLOW_NORTH_EAST,
    ENEMIES_FLOW_NORTH_WEST,
    // Blocked tiles can also carry a direction for an enemy already inside one.
    ENEMIES_FLOW_BLOCKED = 16
} e_EnemyFlowDirection;

typedef struct st_GameRuntimeData
{
    RuntimeConfig config;
    float dt;
    e_EnemyFlowDirection enemiesFlowField[MAX_TILES];
} st_GameRuntimeData;

typedef struct st_Enemy
{
    Vector2 pos;
    st_EnemyDef def;
    Rectangle collisionBox;
    e_EnemyType type;
    e_EnemyState state;
    e_EnemyFlowDirection direction;
} st_Enemy;

typedef struct st_Enemies
{
    std::vector<st_Enemy> enemies;
} st_Enemies;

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
    e_FloorLevel level;
} st_FloorDefinition;

typedef struct st_GameState
{
    st_GameRuntimeData runtime;
    st_FloorDefinition floor;
    st_Hero hero;
    st_Inputs inputs;
    st_Options options;
    st_RunStatistics runStatistics;
} st_GameState;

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

typedef struct st_EnemyFloorDef
{
    e_EnemyType minEnemyLevel;
    e_EnemyType maxEnemyLevel;
    int minEnemyCountPerRoom;
    int maxEnemyCountPerRoom;
} st_EnemyFloorDef;
