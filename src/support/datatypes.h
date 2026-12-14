#pragma once
#include "config.h"
#include "logger.h"
#include "raylib.h"
#include <utility>
#include <vector>

#define MAX_ROOMS_X (20)
#define MAX_ROOMS_Y (20)
#define MAX_ROOMS (MAX_ROOMS_X * MAX_ROOMS_Y)
#define MAX_ROOMS_PER_FLOOR (50)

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
    TILE_FLOOR_CORNER_NW,
    TILE_FLOOR_CORNER_NE,
    TILE_FLOOR_CORNER_SW,
    TILE_FLOOR_CORNER_SE,
    TILE_FLOOR_VERTICAL_W,
    TILE_FLOOR_VERTICAL_E,
    TILE_FLOOR_HORIZONTAL_N,
    TILE_FLOOR_HORIZONTAL_S,
    TILE_FLOOR_INNER_NW,
    TILE_FLOOR_INNER_NE,
    TILE_FLOOR_INNER_SW,
    TILE_FLOOR_INNER_SE,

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
} st_Options;

typedef struct st_GameRuntimeData
{
    RuntimeConfig config;
    float dt;
} st_GameRuntimeData;

typedef struct st_Room
{
public:
    Vector2 getGridPosition() const { return gridPosition; }
    void setGridPosition(Vector2 position) { gridPosition = position; }

    e_RoomLayout getLayout() const { return layout; }
    void setLayout(e_RoomLayout value) { layout = value; }

    e_RoomType getType() const { return type; }
    void setType(e_RoomType value) { type = value; }

    bool getVisited() const { return visited; }
    void setVisited(bool value) { visited = value; }

    bool getBlocked() const { return blocked; }
    void setBlocked(bool value) { blocked = value; }

    e_TileType getTileType(size_t index) const
    {
        SM_ASSERT(index >= MAX_TILES, "Invalid tile index");
        return tileType[index];
    }

    void setTileType(size_t index, e_TileType value)
    {
        SM_ASSERT(index >= MAX_TILES, "Invalid tile index");
        tileType[index] = value;
    }

    const std::vector<st_Objects>& getObjects() const { return objects; }

    void setObjects(std::vector<st_Objects> value)
    {
        SM_ASSERT(value.size() > MAX_OBJECTS_PER_ROOM, "Too many room objects");
        objects = std::move(value);
    }

    const st_Objects& getObject(size_t index) const
    {
        SM_ASSERT(index >= objects.size(), "Invalid object index");
        return objects[index];
    }

    void setObject(size_t index, const st_Objects& value)
    {
        SM_ASSERT(index >= objects.size(), "Invalid object index");
        objects[index] = value;
    }

private:
    Vector2 gridPosition = {-1, -1};
    e_RoomLayout layout = ROOM_LAYOUT_EMPTY;
    e_RoomType type = ROOM_EMPTY;
    bool visited = false;
    bool blocked = false;
    e_TileType tileType[MAX_TILES]{};
    std::vector<st_Objects> objects;
} st_Room;

typedef struct st_FloorDefinition
{
public:
    Vector2 getRoomSize() const
    {
        return floorSize;
    }

    void setRoomSize(Vector2 size)
    {
        floorSize = size;
    }

    void addRoom(st_Room room)
    {
        SM_ASSERT(rooms.size() >= MAX_ROOMS_PER_FLOOR, "Failed to add room to floor");
        Vector2 position = room.getGridPosition();
        SM_ASSERT(position.x < 0 || position.y < 0 || position.x >= floorSize.x || position.y >= floorSize.y ||
                      getRoom(position) != nullptr,
                  "Invalid room position");
        rooms.push_back(std::move(room));
    }

    st_Room* getRoom(Vector2 position)
    {
        if (position.x < 0 || position.y < 0 ||
            position.x >= floorSize.x || position.y >= floorSize.y)
        {
            return nullptr;
        }
        for (st_Room& room : rooms)
        {
            Vector2 roomPosition = room.getGridPosition();
            if (roomPosition.x == position.x && roomPosition.y == position.y)
            {
                return &room;
            }
        }
        return nullptr;
    }

    size_t getRoomCount() const
    {
        return rooms.size();
    }

    size_t getAllocatedSize() const
    {
        size_t bytes = sizeof(*this) + rooms.capacity() * sizeof(st_Room);
        for (const st_Room& room : rooms)
        {
            bytes += room.getObjects().capacity() * sizeof(st_Objects);
        }
        return bytes;
    }

    bool isFull() const
    {
        return rooms.size() >= MAX_ROOMS_PER_FLOOR;
    }

    void clearRooms()
    {
        rooms.clear();
    }

    void reserveRooms(size_t count)
    {
        SM_ASSERT(count > MAX_ROOMS_PER_FLOOR, "Too many rooms to reserve");
        rooms.reserve(count);
    }
private:
    Vector2 floorSize{};
    std::vector<st_Room> rooms;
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
