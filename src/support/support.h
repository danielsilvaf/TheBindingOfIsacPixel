#ifndef SUPPORT_H
#define SUPPORT_H

#include <raylib.h>

void clamp(float *value, float min, float max);
bool inRange(float value, float min, float max);

inline Rectangle BoundsFromCenter(Vector2 center, Vector2 size)
{
    return {center.x - size.x / 2.0f, center.y - size.y / 2.0f, size.x, size.y};
}

#endif // SUPPORT_H
