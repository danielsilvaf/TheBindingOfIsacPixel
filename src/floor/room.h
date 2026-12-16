#pragma once

#include "floor/room_types.h"

e_TileType Room_GetTileType(const st_Room *room, size_t index);
void Room_SetTileType(st_Room *room, size_t index, e_TileType value);
const st_Objects &Room_GetObject(const st_Room *room, size_t index);
Rectangle Room_GetObjectBounds(const st_Objects &object);
e_DoorLocked Room_GetDoorState(const st_Room *room, e_Direction direction);
// Updates only this room's side of the door.
void Room_SetDoorState(st_Room *room, e_Direction direction, e_DoorLocked state);
void Room_SetObject(st_Room *room, size_t index, const st_Objects &value);
void Room_SetObjects(st_Room *room, std::vector<st_Objects> objects);
int Room_GetObjectTileCount(const st_Objects &object);
void Room_GetObjectTileIndices(const st_Objects &object, int *tileIndices);
// Returns an object/enemy index or door direction, depending on type; -1 means no collision.
// A moving enemy is ignored and can move out of an existing overlap.
int Room_CheckCollision(
    const st_Room *room, const Rectangle &bounds, e_RoomCollisionCheckType type,
    const st_Enemy *movingEnemy = nullptr);

const st_Enemy &Room_GetEnemy(const st_Room *room, size_t index);
