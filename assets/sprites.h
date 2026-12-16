#pragma once

#include "raylib.h"
#include "support/render_types.h"

static const rdSpriteDef SPRITE_LIST[SPRITE_COUNT] = {
    [SPRITE_NONE] =
        {
            .rect = {0.0f, 0.0f, 0.0f, 0.0f},
        },
    [SPRITE_HERO] =
        {
            .rect = {3888.0f, 16.0f, 32.0f, 96.0f},
        },

    [SPRITE_WALL_EXT_CORNER_NW] =
        {
            .rect = {64.0f, 1408.0f, 64.0f, 64.0f},
        },
    [SPRITE_WALL_EXT_CORNER_NE] = {.baseSprite = SPRITE_WALL_EXT_CORNER_NW, .rotation = 90},
    [SPRITE_WALL_EXT_CORNER_SW] = {.baseSprite = SPRITE_WALL_EXT_CORNER_NW, .rotation = -90},
    [SPRITE_WALL_EXT_CORNER_SE] = {.baseSprite = SPRITE_WALL_EXT_CORNER_NW, .rotation = 180},

    [SPRITE_WALL_EXT_HORIZONTAL_N] =
        {
            .rect = {64.0f, 1472.0f, 64.0f, 64.0f},
        },
    [SPRITE_WALL_EXT_HORIZONTAL_S] = {.baseSprite = SPRITE_WALL_EXT_HORIZONTAL_N, .rotation = 180},
    [SPRITE_WALL_EXT_VERTICAL_W] =
        {
            .baseSprite = SPRITE_WALL_EXT_HORIZONTAL_N,
            .rotation = -90,
        },
    [SPRITE_WALL_EXT_VERTICAL_E] =
        {
            .baseSprite = SPRITE_WALL_EXT_HORIZONTAL_N,
            .rotation = 90,
        },

    [SPRITE_WALL_EXT_INNER_CORNER_NW] =
        {
            .rect = {64.0f, 1344.0f, 64.0f, 64.0f},
        },
    [SPRITE_WALL_EXT_INNER_CORNER_NE] =
        {.baseSprite = SPRITE_WALL_EXT_INNER_CORNER_NW, .rotation = -90},
    [SPRITE_WALL_EXT_INNER_CORNER_SW] =
        {.baseSprite = SPRITE_WALL_EXT_INNER_CORNER_NW, .rotation = 90},
    [SPRITE_WALL_EXT_INNER_CORNER_SE] =
        {.baseSprite = SPRITE_WALL_EXT_INNER_CORNER_NW, .rotation = 180},

    [SPRITE_WALL_INT_PILLAR] =
        {
            .rect = {128.0f, 1600.0f, 64.0f, 64.0f},
        },

    [SPRITE_WALL_INT_END_N] =
        {
            .rect = {128.0f, 1472.0f, 64.0f, 64.0f},
        },
    [SPRITE_WALL_INT_END_S] = {.baseSprite = SPRITE_WALL_INT_END_N, .rotation = 180},
    [SPRITE_WALL_INT_END_E] = {.baseSprite = SPRITE_WALL_INT_END_N, .rotation = 90},
    [SPRITE_WALL_INT_END_W] = {.baseSprite = SPRITE_WALL_INT_END_N, .rotation = -90},

    [SPRITE_WALL_INT_THIN_V] =
        {
            .rect = {64.0f, 1536.0f, 64.0f, 64.0f},
        },
    [SPRITE_WALL_INT_THIN_H] = {.baseSprite = SPRITE_WALL_INT_THIN_V, .rotation = -90},

    [SPRITE_WALL_INT_T_N] =
        {
            .rect = {128.0f, 1344.0f, 64.0f, 64.0f},
        },
    [SPRITE_WALL_INT_T_S] = {.baseSprite = SPRITE_WALL_INT_T_N, .rotation = 180},
    [SPRITE_WALL_INT_T_E] = {.baseSprite = SPRITE_WALL_INT_T_N, .rotation = 90},
    [SPRITE_WALL_INT_T_W] = {.baseSprite = SPRITE_WALL_INT_T_N, .rotation = -90},

    [SPRITE_WALL_INT_CROSS] =
        {
            .rect = {128.0f, 1536.0f, 64.0f, 64.0f},
        },

    [SPRITE_WALL_INT_CORNER_NW] =
        {
            .rect = {128.0f, 1408.0f, 64.0f, 64.0f},
        },
    [SPRITE_WALL_INT_CORNER_NE] = {.baseSprite = SPRITE_WALL_INT_CORNER_NW, .rotation = -90},
    [SPRITE_WALL_INT_CORNER_SW] = {.baseSprite = SPRITE_WALL_INT_CORNER_NW, .rotation = 90},
    [SPRITE_WALL_INT_CORNER_SE] = {.baseSprite = SPRITE_WALL_INT_CORNER_NW, .rotation = 180},

    [SPRITE_FLOOR] =
        {
            .rect = {192.0f, 1472.0f, 64.0f, 64.0f},
        },

    [SPRITE_DOOR_OPENED_N] =
        {
            .rect = {192.0f, 1408.0f, 64.0f, 64.0f},
        },
    [SPRITE_DOOR_OPENED_S] = {.baseSprite = SPRITE_DOOR_OPENED_N, .rotation = 180},
    [SPRITE_DOOR_OPENED_W] = {.baseSprite = SPRITE_DOOR_OPENED_N, .rotation = -90},
    [SPRITE_DOOR_OPENED_E] = {.baseSprite = SPRITE_DOOR_OPENED_N, .rotation = 90},

    [SPRITE_DOOR_CLOSED_N] =
        {
            .rect = {192.0f, 1344.0f, 64.0f, 64.0f},
        },
    [SPRITE_DOOR_CLOSED_S] = {.baseSprite = SPRITE_DOOR_CLOSED_N, .rotation = 180},
    [SPRITE_DOOR_CLOSED_W] = {.baseSprite = SPRITE_DOOR_CLOSED_N, .rotation = -90},
    [SPRITE_DOOR_CLOSED_E] = {.baseSprite = SPRITE_DOOR_CLOSED_N, .rotation = 90},

    [SPRITE_WATER] =
        {
            .rect = {0.0f, 64.0f, 64.0f, 64.0f},
        },

    [SPRITE_WATER_N] =
        {
            .rect = {32.0f, 64.0f, 64.0f, 64.0f},
        },
    [SPRITE_WATER_S] = {.baseSprite = SPRITE_WATER_S, .rotation = 90},
    [SPRITE_WATER_E] = {.baseSprite = SPRITE_WATER_S, .rotation = 90},
    [SPRITE_WATER_W] = {.baseSprite = SPRITE_WATER_S, .rotation = 90},

    [SPRITE_WATER_CORNER_NW] =
        {
            .rect = {160.0f, 64.0f, 64.0f, 64.0f},
        },
    [SPRITE_WATER_CORNER_NE] = {.baseSprite = SPRITE_WATER_CORNER_NW, .rotation = 90},
    [SPRITE_WATER_CORNER_SW] = {.baseSprite = SPRITE_WATER_CORNER_NW, .rotation = 90},
    [SPRITE_WATER_CORNER_SE] = {.baseSprite = SPRITE_WATER_CORNER_NW, .rotation = 90},

    [SPRITE_WATER_INNER_NW] =
        {
            .rect = {288.0f, 64.0f, 64.0f, 64.0f},
        },
    [SPRITE_WATER_INNER_NE] = {.baseSprite = SPRITE_WATER_INNER_NW, .rotation = 90},
    [SPRITE_WATER_INNER_SW] = {.baseSprite = SPRITE_WATER_INNER_NW, .rotation = 90},
    [SPRITE_WATER_INNER_SE] = {.baseSprite = SPRITE_WATER_INNER_NW, .rotation = 90},

    [SPRITE_ROCK] =
        {
            .rect = {192.0f, 1536.0f, 64.0f, 64.0f},
        },

    [SPRITE_ORC_WALK] =
        {.rect = {0.0f, 7680.0f, 64.0f, 64.0f},
         .frameCount = 8,
         .animationDuration = 1.0f,
         .offset = {-14.0f, -18.0f}}

};
