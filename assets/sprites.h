#pragma once

#include "raylib.h"

typedef struct rdSpriteDef {
  Rectangle rect;
  int baseSprite;
  int frameCount;
  float animationDuration;
  Vector2 offset;
  Rectangle collisionRectTiles;
  float rotation;
} rdSpriteDef;

typedef enum SpriteID {
  SPRITE_NONE,
  SPRITE_HERO,
  SPRITE_WALL_EXT_CORNER_NW,
  SPRITE_WALL_EXT_CORNER_NE,
  SPRITE_WALL_EXT_CORNER_SW,
  SPRITE_WALL_EXT_CORNER_SE,
  SPRITE_WALL_EXT_HORIZONTAL_N,
  SPRITE_WALL_EXT_HORIZONTAL_S,
  SPRITE_WALL_EXT_VERTICAL_W,
  SPRITE_WALL_EXT_VERTICAL_E,
  SPRITE_WALL_EXT_INNER_CORNER_NW,
  SPRITE_WALL_EXT_INNER_CORNER_NE,
  SPRITE_WALL_EXT_INNER_CORNER_SW,
  SPRITE_WALL_EXT_INNER_CORNER_SE,
  SPRITE_WALL_INT_PILLAR,
  SPRITE_WALL_INT_END_N,
  SPRITE_WALL_INT_END_S,
  SPRITE_WALL_INT_END_E,
  SPRITE_WALL_INT_END_W,
  SPRITE_WALL_INT_THIN_V,
  SPRITE_WALL_INT_THIN_H,
  SPRITE_WALL_INT_T_N,
  SPRITE_WALL_INT_T_S,
  SPRITE_WALL_INT_T_E,
  SPRITE_WALL_INT_T_W,
  SPRITE_WALL_INT_CROSS,
  SPRITE_WALL_INT_CORNER_NW,
  SPRITE_WALL_INT_CORNER_NE,
  SPRITE_WALL_INT_CORNER_SW,
  SPRITE_WALL_INT_CORNER_SE,

  SPRITE_FLOOR,
  SPRITE_FLOOR_CORNER_NW,
  SPRITE_FLOOR_CORNER_NE,
  SPRITE_FLOOR_CORNER_SW,
  SPRITE_FLOOR_CORNER_SE,
  SPRITE_FLOOR_HORIZONTAL_N,
  SPRITE_FLOOR_HORIZONTAL_S,
  SPRITE_FLOOR_VERTICAL_W,
  SPRITE_FLOOR_VERTICAL_E,
  SPRITE_FLOOR_INNER_NW,
  SPRITE_FLOOR_INNER_NE,
  SPRITE_FLOOR_INNER_SW,
  SPRITE_FLOOR_INNER_SE,

  SPRITE_DOOR_OPENED_N,
  SPRITE_DOOR_OPENED_S,
  SPRITE_DOOR_OPENED_W,
  SPRITE_DOOR_OPENED_E,

  SPRITE_DOOR_CLOSED_N,
  SPRITE_DOOR_CLOSED_S,
  SPRITE_DOOR_CLOSED_W,
  SPRITE_DOOR_CLOSED_E,

  SPRITE_WATER,

  SPRITE_WATER_N,
  SPRITE_WATER_S,
  SPRITE_WATER_E,
  SPRITE_WATER_W,

  SPRITE_WATER_CORNER_NW,
  SPRITE_WATER_CORNER_NE,
  SPRITE_WATER_CORNER_SW,
  SPRITE_WATER_CORNER_SE,

  SPRITE_WATER_INNER_NW,
  SPRITE_WATER_INNER_NE,
  SPRITE_WATER_INNER_SW,
  SPRITE_WATER_INNER_SE,

  SPRITE_ROCK,
  SPRITE_COUNT
} SpriteID;

static const rdSpriteDef SPRITE_LIST[SPRITE_COUNT] = {
    [SPRITE_NONE] = {
      .rect = {0.0f, 0.0f, 0.0f, 0.0f},
    },
    [SPRITE_HERO] = {
      .rect = {3888.0f, 16.0f, 32.0f, 96.0f},
    },

    [SPRITE_WALL_EXT_CORNER_NW] = {
      .rect = {64.0f, 1408.0f, 64.0f, 64.0f},
    },
    [SPRITE_WALL_EXT_CORNER_NE] = {
      .baseSprite = SPRITE_WALL_EXT_CORNER_NW,
      .rotation = 90
    },
    [SPRITE_WALL_EXT_CORNER_SW] = {
      .baseSprite = SPRITE_WALL_EXT_CORNER_NW,
      .rotation = -90
    },
    [SPRITE_WALL_EXT_CORNER_SE] = {
      .baseSprite = SPRITE_WALL_EXT_CORNER_NW,
      .rotation = 180
    },

    [SPRITE_WALL_EXT_HORIZONTAL_N] = {
      .rect = {64.0f, 1472.0f, 64.0f, 64.0f},
    },
    [SPRITE_WALL_EXT_HORIZONTAL_S] = {
      .baseSprite = SPRITE_WALL_EXT_HORIZONTAL_N,
      .rotation = 180
    },
    [SPRITE_WALL_EXT_VERTICAL_W] = {
      .baseSprite = SPRITE_WALL_EXT_HORIZONTAL_N,
      .rotation = -90,
    },
    [SPRITE_WALL_EXT_VERTICAL_E] = {
      .baseSprite = SPRITE_WALL_EXT_HORIZONTAL_N,
      .rotation = 90,
    },

    [SPRITE_WALL_EXT_INNER_CORNER_NW] = {
      .rect = {64.0f, 1344.0f, 64.0f, 64.0f},
    },
    [SPRITE_WALL_EXT_INNER_CORNER_NE] = {
      .baseSprite = SPRITE_WALL_EXT_INNER_CORNER_NW,
      .rotation = -90
    },
    [SPRITE_WALL_EXT_INNER_CORNER_SW] = {
      .baseSprite = SPRITE_WALL_EXT_INNER_CORNER_NW,
      .rotation = 90
    },
    [SPRITE_WALL_EXT_INNER_CORNER_SE] = {
      .baseSprite = SPRITE_WALL_EXT_INNER_CORNER_NW,
      .rotation = 180
    },

    [SPRITE_WALL_INT_PILLAR] = {
      .rect = {128.0f, 1600.0f, 64.0f, 64.0f},
    },

    [SPRITE_WALL_INT_END_N] = {
      .rect = {128.0f, 1472.0f, 64.0f, 64.0f},
    },
    [SPRITE_WALL_INT_END_S] = {
      .baseSprite = SPRITE_WALL_INT_END_N,
      .rotation = 180
    },
    [SPRITE_WALL_INT_END_E] = {
      .baseSprite = SPRITE_WALL_INT_END_N,
      .rotation = 90
    },
    [SPRITE_WALL_INT_END_W] = {
      .baseSprite = SPRITE_WALL_INT_END_N,
      .rotation = -90
    },

    [SPRITE_WALL_INT_THIN_V] = {
      .rect = {64.0f, 1536.0f, 64.0f, 64.0f},
    },
    [SPRITE_WALL_INT_THIN_H] = {
      .baseSprite = SPRITE_WALL_INT_THIN_V,
      .rotation = -90
    },

    [SPRITE_WALL_INT_T_N] = {
      .rect = {128.0f, 1344.0f, 64.0f, 64.0f},
    },
    [SPRITE_WALL_INT_T_S] = {
      .baseSprite = SPRITE_WALL_INT_T_N,
      .rotation = 180
    },
    [SPRITE_WALL_INT_T_E] = {
      .baseSprite = SPRITE_WALL_INT_T_N,
      .rotation = 90
    },
    [SPRITE_WALL_INT_T_W] = {
      .baseSprite = SPRITE_WALL_INT_T_N,
      .rotation = -90
    },

    [SPRITE_WALL_INT_CROSS] = {
      .rect = {128.0f, 1536.0f, 64.0f, 64.0f},
    },

    [SPRITE_WALL_INT_CORNER_NW] = {
      .rect = {128.0f, 1408.0f, 64.0f, 64.0f},
    },
    [SPRITE_WALL_INT_CORNER_NE] = {
      .baseSprite = SPRITE_WALL_INT_CORNER_NW,
      .rotation = -90
    },
    [SPRITE_WALL_INT_CORNER_SW] = {
      .baseSprite = SPRITE_WALL_INT_CORNER_NW,
      .rotation = 90
    },
    [SPRITE_WALL_INT_CORNER_SE] = {
      .baseSprite = SPRITE_WALL_INT_CORNER_NW,
      .rotation = 180
    },

    [SPRITE_FLOOR] = {
      .rect = {192.0f, 1472.0f, 64.0f, 64.0f},
    },

    [SPRITE_FLOOR_CORNER_NW] = {
      .rect = {32.0f, 64.0f, 64.0f, 64.0f},
    },
    [SPRITE_FLOOR_CORNER_NE] = {
      .baseSprite = SPRITE_FLOOR_CORNER_NE,
      .rotation = 90
    },
    [SPRITE_FLOOR_CORNER_SW] = {
      .baseSprite = SPRITE_FLOOR_CORNER_NE,
      .rotation = 90
    },
    [SPRITE_FLOOR_CORNER_SE] = {
      .baseSprite = SPRITE_FLOOR_CORNER_NE,
      .rotation = 90
    },

    [SPRITE_FLOOR_HORIZONTAL_N] = {
      .baseSprite = SPRITE_FLOOR_HORIZONTAL_N,
      .rotation = 90
    },
    [SPRITE_FLOOR_HORIZONTAL_S] = {
      .baseSprite = SPRITE_FLOOR_HORIZONTAL_N,
      .rotation = 90
    },
    [SPRITE_FLOOR_VERTICAL_W] = {
      .baseSprite = SPRITE_FLOOR_HORIZONTAL_N,
      .rotation = 90
    },
    [SPRITE_FLOOR_VERTICAL_E] = {
      .baseSprite = SPRITE_FLOOR_HORIZONTAL_N,
      .rotation = 90
    },

    [SPRITE_FLOOR_INNER_NW] = {
      .rect = {640.0f, 0.0f, 64.0f, 64.0f},
    },
    [SPRITE_FLOOR_INNER_NE] = {
      .baseSprite = SPRITE_FLOOR_INNER_NE,
      .rotation = 90
    },
    [SPRITE_FLOOR_INNER_SW] = {
      .baseSprite = SPRITE_FLOOR_INNER_NE,
      .rotation = 90
    },
    [SPRITE_FLOOR_INNER_SE] = {
      .baseSprite = SPRITE_FLOOR_INNER_NE,
      .rotation = 90
    },

    [SPRITE_DOOR_OPENED_N] = {
      .rect = {192.0f, 1408.0f, 64.0f, 64.0f},
    },
    [SPRITE_DOOR_OPENED_S] = {
      .baseSprite = SPRITE_DOOR_OPENED_N,
      .rotation = 180
    },
    [SPRITE_DOOR_OPENED_W] = {
      .baseSprite = SPRITE_DOOR_OPENED_N,
      .rotation = -90
    },
    [SPRITE_DOOR_OPENED_E] = {
      .baseSprite = SPRITE_DOOR_OPENED_N,
      .rotation = 90
    },

    [SPRITE_DOOR_CLOSED_N] = {
      .rect = {192.0f, 1344.0f, 64.0f, 64.0f},
    },
    [SPRITE_DOOR_CLOSED_S] = {
      .baseSprite = SPRITE_DOOR_CLOSED_N,
      .rotation = 180
    },
    [SPRITE_DOOR_CLOSED_W] = {
      .baseSprite = SPRITE_DOOR_CLOSED_N,
      .rotation = -90
    },
    [SPRITE_DOOR_CLOSED_E] = {
      .baseSprite = SPRITE_DOOR_CLOSED_N,
      .rotation = 90
    },

    [SPRITE_WATER] = {
      .rect = {0.0f, 64.0f, 64.0f, 64.0f},
    },

    [SPRITE_WATER_N] = {
      .rect = {32.0f, 64.0f, 64.0f, 64.0f},
    },
    [SPRITE_WATER_S] = {
      .baseSprite = SPRITE_WATER_S,
      .rotation = 90
    },
    [SPRITE_WATER_E] = {
      .baseSprite = SPRITE_WATER_S,
      .rotation = 90
    },
    [SPRITE_WATER_W] = {
      .baseSprite = SPRITE_WATER_S,
      .rotation = 90
    },

    [SPRITE_WATER_CORNER_NW] = {
      .rect = {160.0f, 64.0f, 64.0f, 64.0f},
    },
    [SPRITE_WATER_CORNER_NE] = {
      .baseSprite = SPRITE_WATER_CORNER_NW,
      .rotation = 90
    },
    [SPRITE_WATER_CORNER_SW] = {
      .baseSprite = SPRITE_WATER_CORNER_NW,
      .rotation = 90
    },
    [SPRITE_WATER_CORNER_SE] = {
      .baseSprite = SPRITE_WATER_CORNER_NW,
      .rotation = 90
    },

    [SPRITE_WATER_INNER_NW] = {
      .rect = {288.0f, 64.0f, 64.0f, 64.0f},
    },
    [SPRITE_WATER_INNER_NE] = {
      .baseSprite = SPRITE_WATER_INNER_NW,
      .rotation = 90
    },
    [SPRITE_WATER_INNER_SW] = {
      .baseSprite = SPRITE_WATER_INNER_NW,
      .rotation = 90
    },
    [SPRITE_WATER_INNER_SE] = {
      .baseSprite = SPRITE_WATER_INNER_NW,
      .rotation = 90
    },

    [SPRITE_ROCK] = {
      .rect = {1152.0f, 0.0f, 64.0f, 64.0f},
    }

};
