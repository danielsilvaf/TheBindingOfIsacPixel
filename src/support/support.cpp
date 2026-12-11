#include "support.h"

void clamp(float *value, float min, float max)
{
    if (*value < min)
        *value = min;
    if (*value > max)
        *value = max;
}

bool inRange(float value, float min, float max)
{
    return value >= min && value <= max;
}
