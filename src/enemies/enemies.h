#pragma once

#include "enemies/enemy_types.h"
#include "game/game_state.h"
#include <random>

void Enemies_Init(st_GameState *state);
void Enemies_Update(st_GameState *state);
void Enemies_Render(st_GameState *state);
void Enemies_GenerateEnemies2Floor(st_GameState *state, std::mt19937 &random);

void Enemies_AddEnemy(st_GameState *state, st_Enemy enemie, int roomIndex);
int Enemies_GetEnemiesCount(st_GameState *state);
void Enemies_ClearAllRooms(st_GameState *state);
void Enemies_ClearCurrentRoom(st_GameState *state);
void Enemies_ClearRoom(st_GameState *state, int roomIndex);
st_Enemy *Enemies_GetEnemy(st_GameState *state, size_t index);
Vector2 Enemies_GetFlowDirection(e_EnemyFlowDirection flow);
void Enemies_RecalculateFlowField(st_GameState *state);
