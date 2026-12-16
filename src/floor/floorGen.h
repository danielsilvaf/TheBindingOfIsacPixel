#pragma once

#include "game/game_state.h"
#include <random>

bool FloorGen_Generate(
    st_GameState *state, std::mt19937 &random, const st_FloorGenTuning tuning);
