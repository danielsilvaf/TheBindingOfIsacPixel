#include <stdint.h>
#include <stdbool.h>
#include <raylib.h>
#include "datatypes.h"

void Map_Init(st_GameState *state);
void Map_Update(st_GameState *state);
void Map_Render(st_GameState *state);
bool Map_CanMove(st_GameState *state, e_Direction direction);
e_RoomType Map_GetRoomType(st_GameState *state, Vector2 indexInLevel);
void Map_SetRoomType(st_GameState *state, Vector2 indexInLevel, e_RoomType data);
bool Map_GetVisited(st_GameState *state, Vector2 indexInLevel);
void Map_SetVisited(st_GameState *state, Vector2 indexInLevel, bool visited);
bool Map_GetBlocked(st_GameState *state, Vector2 indexInLevel);
void Map_SetBlocked(st_GameState *state, Vector2 indexInLevel, bool blocked);
