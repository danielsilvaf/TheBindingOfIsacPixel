#include "room.h"
#include "logger.h"
#include <utility>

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
    return {object.cb.x1 * TILE_SIZE, object.cb.y1 * TILE_SIZE,
            (object.cb.x2 - object.cb.x1 + 1) * TILE_SIZE,
            (object.cb.y2 - object.cb.y1 + 1) * TILE_SIZE};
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
