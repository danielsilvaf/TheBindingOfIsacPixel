#pragma once

#include "floor/room_types.h"

e_TileType Room_GetTileType(const st_Room *room, size_t index);
void Room_SetTileType(st_Room *room, size_t index, e_TileType value);
const st_Objects &Room_GetObject(const st_Room *room, size_t index);
Rectangle Room_GetObjectBounds(const st_Objects &object);
void Room_SetObject(st_Room *room, size_t index, const st_Objects &value);
void Room_SetObjects(st_Room *room, std::vector<st_Objects> objects);
int Room_GetObjectTileCount(const st_Objects &object);
void Room_GetObjectTileIndices(const st_Objects &object, int *tileIndices);
