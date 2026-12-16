#include "room.h"
#include "floor.h"
#include "logger.h"
#include <cstdlib>
#include <utility>

static int DoorIndex(e_Direction direction)
{
    if (direction < DIR_UP || direction > DIR_RIGHT)
    {
        SM_ERROR("Invalid door direction: %d", static_cast<int>(direction));
        std::abort();
    }
    return static_cast<int>(direction) - DIR_UP;
}

e_DoorLocked Room_GetDoorState(const st_Room *room, e_Direction direction)
{
    return room->doorsBlocked[DoorIndex(direction)];
}

void Room_SetDoorState(st_Room *room, e_Direction direction, e_DoorLocked state)
{
    room->doorsBlocked[DoorIndex(direction)] = state;
}

e_TileType Room_GetTileType(const st_Room *room, size_t index)
{
    SM_ASSERT(index >= MAX_TILES, "Invalid tile index");
    return room->tileType[index];
}

void Room_SetTileType(st_Room *room, size_t index, e_TileType value)
{
    SM_ASSERT(index >= MAX_TILES, "Invalid tile index");
    room->tileType[index] = value;
}

const st_Objects &Room_GetObject(const st_Room *room, size_t index)
{
    SM_ASSERT(index >= room->objects.size(), "Invalid object index");
    return room->objects[index];
}

Rectangle Room_GetObjectBounds(const st_Objects &object)
{
    return {
        object.tileBounds.x * TILE_SIZE,
        object.tileBounds.y * TILE_SIZE,
        object.tileBounds.width * TILE_SIZE,
        object.tileBounds.height * TILE_SIZE};
}

void Room_SetObject(st_Room *room, size_t index, const st_Objects &value)
{
    SM_ASSERT(index >= room->objects.size(), "Invalid object index");
    room->objects[index] = value;
}

void Room_SetObjects(st_Room *room, std::vector<st_Objects> objects)
{
    SM_ASSERT(objects.size() > MAX_OBJECTS_PER_ROOM, "Too many room objects");
    room->objects = std::move(objects);
}

int Room_GetObjectTileCount(const st_Objects &object)
{
    // Object bounds are expressed in tile coordinates.
    return static_cast<int>(object.tileBounds.width * object.tileBounds.height);
}

void Room_GetObjectTileIndices(const st_Objects &object, int *tileIndices)
{
    int index = 0;
    for (int y = static_cast<int>(object.tileBounds.y);
         y < static_cast<int>(object.tileBounds.y + object.tileBounds.height);
         y++)
    {
        for (int x = static_cast<int>(object.tileBounds.x);
             x < static_cast<int>(object.tileBounds.x + object.tileBounds.width);
             x++)
        {
            tileIndices[index++] = y * MAX_TILES_X + x;
        }
    }
}

int Room_CheckCollision(
    const st_Room *room,
    const Rectangle &bounds,
    e_RoomCollisionCheckType type,
    e_Direction direction)
{
    if (direction != DIR_NONE &&
        ((type != ROOM_COLLISION_CHECK_OPEN_DOOR && type != ROOM_COLLISION_CHECK_BLOCKED_DOOR) ||
         direction < DIR_UP || direction > DIR_RIGHT))
    {
        SM_ERROR("Invalid direction filter for room collision: %d", static_cast<int>(direction));
        std::abort();
    }

    switch (type)
    {
    case ROOM_COLLISION_CHECK_WALLS:
    case ROOM_COLLISION_CHECK_ROCKS:
    case ROOM_COLLISION_CHECK_WATER:
    case ROOM_COLLISION_CHECK_SOLID_OBJECTS:
    {
        for (size_t i = 0; i < room->objects.size(); ++i)
        {
            const st_Objects &object = Room_GetObject(room, i);
            const bool solid = object.type == OBJECT_WALL || object.type == OBJECT_ROCK ||
                               object.type == OBJECT_WATER;
            const bool matches =
                (type == ROOM_COLLISION_CHECK_SOLID_OBJECTS && solid) ||
                (type == ROOM_COLLISION_CHECK_WALLS && object.type == OBJECT_WALL) ||
                (type == ROOM_COLLISION_CHECK_ROCKS && object.type == OBJECT_ROCK) ||
                (type == ROOM_COLLISION_CHECK_WATER && object.type == OBJECT_WATER);
            if (matches && CheckCollisionRecs(bounds, Room_GetObjectBounds(object)))
            {
                return static_cast<int>(i);
            }
        }
        break;
    }
    case ROOM_COLLISION_CHECK_ENEMIES:
        // Implement enemy collision check here
        break;
    case ROOM_COLLISION_CHECK_OPEN_DOOR:
    case ROOM_COLLISION_CHECK_BLOCKED_DOOR:
    {
        for (int dir = DIR_UP; dir <= DIR_RIGHT; ++dir)
        {
            const e_Direction doorDirection = static_cast<e_Direction>(dir);
            if (direction != DIR_NONE && doorDirection != direction)
            {
                continue;
            }
            const e_DoorLocked doorState = Room_GetDoorState(room, doorDirection);
            const bool matches = type == ROOM_COLLISION_CHECK_OPEN_DOOR
                                     ? doorState == DOOR_OPEN
                                     : doorState == DOOR_TEMPORARILY_LOCKED ||
                                           doorState == DOOR_PERMANENTLY_LOCKED;
            if (matches && CheckCollisionRecs(bounds, Floor_GetDoor(doorDirection)))
            {
                return dir;
            }
        }
        break;
    }
    default:
        SM_ERROR("Invalid collision check type: %d", static_cast<int>(type));
        std::abort();
    }
    return -1;
}
