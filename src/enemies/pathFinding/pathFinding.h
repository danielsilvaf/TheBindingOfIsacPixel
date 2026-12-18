#include "game/game_state.h"

void EnemyPath_Init(st_GameState *state);
void EnemyPath_Prepare(st_GameState *state);
void EnemyPath_Compute(st_GameState *state, const st_Enemy &enemy, const int index);
st_EnemyPath EnemyPath_GetPath(st_GameState *state, unsigned long long enemyID);
void EnemyPath_Render(st_GameState *state);
Vector2 EnemyPath_GetDirection(const st_GameState *state, Vector2 enemyPos, int enemyIndex);
