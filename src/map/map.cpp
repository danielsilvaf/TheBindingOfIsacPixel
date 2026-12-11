#include "map.h"
#include "mapGen.h"
#include "renderer.h"
#include "logger.h"
#include <cstdlib>
#include <random>
#include "roomDesign.h"
#include "mapDesign.h"
#include <chrono>
#include <cstring>

static void minimapRender(st_GameState *state);

void Map_Init(st_GameState *state)
{
    if (!state->options.hotReload)
    {
        memset(state->level.mapDefinition.map, 0, sizeof(state->level.mapDefinition.map));
        memset(state->level.mapDefinition.visited, 0, sizeof(state->level.mapDefinition.visited));
        memset(state->level.mapDefinition.blocked, 0, sizeof(state->level.mapDefinition.blocked));
        if (!MapGen_Generate(state, std::random_device{}(), MAP_3_TUNNING))
        {
            SM_ERROR("Could not generate a map within the requested room count");
            std::abort();
        }

        state->hero.indexInLevel = {
            static_cast<float>(MAX_ROOMS_X / 2),
            static_cast<float>(MAX_ROOMS_Y / 2)};
        ;
    }
}

void Map_Update(st_GameState *state)
{
}

void Map_Render(st_GameState *state)
{
    // Draw room
    {
        // Render the player at their current position in the room
        // rdAddRect(LAYER_BACKGROUND, {0, 0, ROOM_SIZE, ROOM_SIZE}, {.color = DARKGRAY, .filled = true});
        // rdAddSprite(LAYER_BACKGROUND, SPRITE_MAP_1, {0, 0});
    }

    // Draw doors to other rooms
    {
        const int doorThickness = 10;
        Color doorColor = BROWN;

        if (Map_CanMove(state, DIR_UP))
        {
            if (Map_GetBlocked(state, {state->hero.indexInLevel.x, state->hero.indexInLevel.y - 1}))
            {
                doorColor = PURPLE;
            }
            rdAddRect(LAYER_OBJECTS, {ROOM_SIZE / 2 - DOOR_SIZE / 2, 0, DOOR_SIZE, doorThickness}, {.color = doorColor, .filled = true});
        }
        if (Map_CanMove(state, DIR_DOWN))
        {
            if (Map_GetBlocked(state, {state->hero.indexInLevel.x, state->hero.indexInLevel.y + 1}))
            {
                doorColor = PURPLE;
            }
            rdAddRect(LAYER_OBJECTS, {ROOM_SIZE / 2 - DOOR_SIZE / 2, ROOM_SIZE - doorThickness, DOOR_SIZE, doorThickness}, {.color = doorColor, .filled = true});
        }
        if (Map_CanMove(state, DIR_LEFT))
        {
            if (Map_GetBlocked(state, {state->hero.indexInLevel.x - 1, state->hero.indexInLevel.y}))
            {
                doorColor = PURPLE;
            }
            rdAddRect(LAYER_OBJECTS, {0, ROOM_SIZE / 2 - DOOR_SIZE / 2, doorThickness, DOOR_SIZE}, {.color = doorColor, .filled = true});
        }
        if (Map_CanMove(state, DIR_RIGHT))
        {
            if (Map_GetBlocked(state, {state->hero.indexInLevel.x + 1, state->hero.indexInLevel.y}))
            {
                doorColor = PURPLE;
            }
            rdAddRect(LAYER_OBJECTS, {ROOM_SIZE - doorThickness, ROOM_SIZE / 2 - DOOR_SIZE / 2, doorThickness, DOOR_SIZE}, {.color = doorColor, .filled = true});
        }
    }

    // Draw bounding box around the room
    {
        const int currentRoomIndex = state->hero.indexInLevel.y * state->level.width + state->hero.indexInLevel.x;
        const e_RoomLayout roomLayout = state->level.roomLayouts[currentRoomIndex];
        for (int i = 0; i < MAX_COLLISIONSBOX_PER_ROOM; ++i)
        {
            const st_CollisionBox &box = ROOM_DESIGN[roomLayout][i];
            Rectangle r = {box.p1.x * TILE_SIZE, box.p1.y * TILE_SIZE, (box.p2.x - box.p1.x + 1) * TILE_SIZE, (box.p2.y - box.p1.y + 1) * TILE_SIZE};
            rdAddRect(LAYER_OBJECTS, r, {.color = {255, 0, 0, 95}, .filled = true});
        }
    }
    // Draw the minimap
    minimapRender(state);

    // Draw grid
    {
        if (state->options.debugEnabled)
        {
            for (int x = 0; x <= ROOM_SIZE; x += TILE_SIZE * 2)
            {
                rdAddLine(LAYER_UI, {x, 0}, {x, ROOM_SIZE}, {.color = Color{200, 200, 200, 123}});
            }
            for (int y = 0; y <= ROOM_SIZE; y += TILE_SIZE * 2)
            {
                rdAddLine(LAYER_UI, {0, y}, {ROOM_SIZE, y}, {.color = Color{200, 200, 200, 123}});
            }
        }
    }
}

bool Map_CanMove(st_GameState *state, e_Direction direction)
{
    const int playerIndex = state->hero.indexInLevel.y * state->level.width + state->hero.indexInLevel.x;
    switch (direction)
    {
    case DIR_UP:
        return (state->hero.indexInLevel.y > 0 && state->level.mapDefinition.map[playerIndex - state->level.width] != ROOM_EMPTY);
    case DIR_DOWN:
        return (state->hero.indexInLevel.y < state->level.height - 1 && state->level.mapDefinition.map[playerIndex + state->level.width] != ROOM_EMPTY);
    case DIR_LEFT:
        return (state->hero.indexInLevel.x > 0 && state->level.mapDefinition.map[playerIndex - 1] != ROOM_EMPTY);
    case DIR_RIGHT:
        return (state->hero.indexInLevel.x < state->level.width - 1 && state->level.mapDefinition.map[playerIndex + 1] != ROOM_EMPTY);
    default:
        return false;
    }
}

static void minimapRender(st_GameState *state)
{
    // Render the minimap here
    static const int availableSize = 1280 - ROOM_SIZE;
    static const int tileSize = availableSize / MAX_ROOMS_X;
    static const int playerSize = tileSize / 4;
    static const Vector2 offset = {ROOM_SIZE, 0};
    // Loop through each room in the level
    {
        for (int y = 0; y < state->level.height; ++y)
        {
            for (int x = 0; x < state->level.width; ++x)
            {
                e_RoomType roomType = Map_GetRoomType(state, (Vector2){x, y});
                if (roomType != ROOM_EMPTY)
                {
                    Color color = GRAY;
                    switch (roomType)
                    {
                    case ROOM_START:
                        color = WHITE;
                        break;
                    case ROOM_END:
                        color = RED;
                        break;
                    case ROOM_SPECIAL:
                        color = PURPLE;
                        break;
                    case ROOM_BLACKSMITH:
                        color = BROWN;
                        break;
                    default:
                        break;
                    }
                    bool visited = Map_GetVisited(state, (Vector2){x, y});
                    if (state->options.debugEnabled)
                    {
                        rdAddRect(LAYER_UI, {offset.x + x * tileSize, offset.y + y * tileSize, tileSize, tileSize}, {.color = color, .filled = visited});
                    }
                    else
                    {
                        if (visited)
                        {
                            rdAddRect(LAYER_UI, {offset.x + x * tileSize, offset.y + y * tileSize, tileSize, tileSize}, {.color = color, .filled = true});
                        }
                    }
                }
            }
        }
    }

    // Draw external boarder of minimap
    {
        rdAddLine(LAYER_UI, {offset.x, offset.y}, {offset.x + state->level.width * tileSize, offset.y}, {.color = YELLOW});
        rdAddLine(LAYER_UI, {offset.x + state->level.width * tileSize, offset.y}, {offset.x + state->level.width * tileSize, offset.y + state->level.height * tileSize}, {.color = YELLOW});
        rdAddLine(LAYER_UI, {offset.x + state->level.width * tileSize, offset.y + state->level.height * tileSize}, {offset.x, offset.y + state->level.height * tileSize}, {.color = YELLOW});
        rdAddLine(LAYER_UI, {offset.x, offset.y + state->level.height * tileSize}, {offset.x, offset.y}, {.color = YELLOW});
    }

    // Render the player's position on the minimap
    {
        rdAddCircle(LAYER_UI, {offset.x + state->hero.indexInLevel.x * tileSize + tileSize / 2, offset.y + state->hero.indexInLevel.y * tileSize + tileSize / 2}, playerSize, {.color = BLUE, .filled = true});
    }
}

e_RoomType Map_GetRoomType(st_GameState *state, Vector2 indexInLevel)
{
    int index = (int)(indexInLevel.y * state->level.width + indexInLevel.x);
    return (e_RoomType)state->level.mapDefinition.map[index];
}

void Map_SetRoomType(st_GameState *state, Vector2 indexInLevel, e_RoomType data)
{
    int index = (int)(indexInLevel.y * state->level.width + indexInLevel.x);
    state->level.mapDefinition.map[index] = data;
}

bool Map_GetVisited(st_GameState *state, Vector2 indexInLevel)
{
    int index = (int)(indexInLevel.y * state->level.width + indexInLevel.x);
    return state->level.mapDefinition.visited[index];
}

void Map_SetVisited(st_GameState *state, Vector2 indexInLevel, bool visited)
{
    int index = (int)(indexInLevel.y * state->level.width + indexInLevel.x);
    state->level.mapDefinition.visited[index] = visited;
}

bool Map_GetBlocked(st_GameState *state, Vector2 indexInLevel)
{
    int index = (int)(indexInLevel.y * state->level.width + indexInLevel.x);
    return state->level.mapDefinition.blocked[index];
}

void Map_SetBlocked(st_GameState *state, Vector2 indexInLevel, bool blocked)
{
    int index = (int)(indexInLevel.y * state->level.width + indexInLevel.x);
    state->level.mapDefinition.blocked[index] = blocked;
}
