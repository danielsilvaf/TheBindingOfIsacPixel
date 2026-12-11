#pragma once

#include "datatypes.h"

// Generates room types and their matching door layouts. Leaves level unchanged on failure.
bool MapGen_Generate(st_GameState *state, unsigned int seed, const st_MapGenTunning tunning);
