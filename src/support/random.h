#pragma once

#include <random>

inline int RandomIntInclusive(std::mt19937 &random, int minimum, int maximum)
{
    return std::uniform_int_distribution<int>(minimum, maximum)(random);
}
