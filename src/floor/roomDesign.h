#pragma once
#include "floor/floor_types.h"
#include <random>

std::vector<st_Objects> GetRoomDesign(
    e_RoomLayout layout, e_RoomType type, std::mt19937 &random);
