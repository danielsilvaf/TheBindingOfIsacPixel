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
         y < static_cast<int>(object.tileBounds.y + object.tileBounds.height); y++)
    {
        for (int x = static_cast<int>(object.tileBounds.x);
             x < static_cast<int>(object.tileBounds.x + object.tileBounds.width); x++)
        {
            tileIndices[index++] = y * MAX_TILES_X + x;
        }
    }
}
