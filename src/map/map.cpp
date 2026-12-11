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
        memset(state->floor.rooms, 0, sizeof(state->floor.rooms));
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
        // rdAddRect(LAYER_BACKGROUND, {0, 0, ROOM_SIZE_X, ROOM_SIZE_Y}, {.color = DARKGRAY, .filled = true});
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
            rdAddRect(LAYER_OBJECTS, Map_GetDoor(DIR_UP), {.color = doorColor, .filled = true});
        }
        if (Map_CanMove(state, DIR_DOWN))
        {
            if (Map_GetBlocked(state, {state->hero.indexInLevel.x, state->hero.indexInLevel.y + 1}))
            {
                doorColor = PURPLE;
            }
            rdAddRect(LAYER_OBJECTS, Map_GetDoor(DIR_DOWN), {.color = doorColor, .filled = true});
        }
        if (Map_CanMove(state, DIR_LEFT))
        {
            if (Map_GetBlocked(state, {state->hero.indexInLevel.x - 1, state->hero.indexInLevel.y}))
            {
                doorColor = PURPLE;
            }
            rdAddRect(LAYER_OBJECTS, Map_GetDoor(DIR_LEFT), {.color = doorColor, .filled = true});
        }
        if (Map_CanMove(state, DIR_RIGHT))
        {
            if (Map_GetBlocked(state, {state->hero.indexInLevel.x + 1, state->hero.indexInLevel.y}))
            {
                doorColor = PURPLE;
            }
            rdAddRect(LAYER_OBJECTS, Map_GetDoor(DIR_RIGHT), {.color = doorColor, .filled = true});
        }
    }

    // Draw objects around the room
    {
        const int currentRoomIndex = state->hero.indexInLevel.y * state->floor.width + state->hero.indexInLevel.x;
        for (int i = 0; i < MAX_OBJECTS_PER_ROOM; ++i)
        {
            const st_Objects &object = state->floor.rooms[currentRoomIndex].objects[i];
            if (object.type == OBJECT_WALL)
            {
                Rectangle r = {object.cb.x1 * TILE_SIZE, object.cb.y1 * TILE_SIZE, (object.cb.x2 - object.cb.x1 + 1) * TILE_SIZE, (object.cb.y2 - object.cb.y1 + 1) * TILE_SIZE};
                rdAddRect(LAYER_OBJECTS, r, {.color = {255, 0, 0, 95}, .filled = true});
            }
            else if (object.type == OBJECT_ROCK)
            {
                Rectangle r = {object.cb.x1 * TILE_SIZE, object.cb.y1 * TILE_SIZE, (object.cb.x2 - object.cb.x1 + 1) * TILE_SIZE, (object.cb.y2 - object.cb.y1 + 1) * TILE_SIZE};
                rdAddRect(LAYER_OBJECTS, r, {.color = {128, 128, 128, 95}, .filled = true});
            }
            else if (object.type == OBJECT_WATER)
            {
                Rectangle r = {object.cb.x1 * TILE_SIZE, object.cb.y1 * TILE_SIZE, (object.cb.x2 - object.cb.x1 + 1) * TILE_SIZE, (object.cb.y2 - object.cb.y1 + 1) * TILE_SIZE};
                rdAddRect(LAYER_OBJECTS, r, {.color = {0, 0, 255, 95}, .filled = true});
            }
        }
    }

    // Draw tile info in debug mode
    {
        if (state->options.debugEnabled)
        {
            const int currentRoomIndex = state->hero.indexInLevel.y * state->floor.width + state->hero.indexInLevel.x;
            for (int x = 0; x < MAX_TILES_X; ++x)
            {
                for (int y = 0; y < MAX_TILES_Y; ++y)
                {
                    char buffer[32];
                    switch (state->floor.rooms[currentRoomIndex].tileType[y * MAX_TILES_X + x])
                    {
                    case TILE_EMPTY:
                        snprintf(buffer, sizeof(buffer), "E");
                        break;
                    case TILE_WALL:
                        snprintf(buffer, sizeof(buffer), "W");
                        break;
                    case TILE_WALL_CORNER_NW:
                        snprintf(buffer, sizeof(buffer), "NW");
                        break;
                    case TILE_WALL_CORNER_NE:
                        snprintf(buffer, sizeof(buffer), "NE");
                        break;
                    case TILE_WALL_CORNER_SW:
                        snprintf(buffer, sizeof(buffer), "SW");
                        break;
                    case TILE_WALL_CORNER_SE:
                        snprintf(buffer, sizeof(buffer), "SE");
                        break;
                    case TILE_WALL_VERTICAL_W:
                        snprintf(buffer, sizeof(buffer), "VW");
                        break;
                    case TILE_WALL_VERTICAL_E:
                        snprintf(buffer, sizeof(buffer), "VE");
                        break;
                    case TILE_WALL_HORIZONTAL_N:
                        snprintf(buffer, sizeof(buffer), "HN");
                        break;
                    case TILE_WALL_HORIZONTAL_S:
                        snprintf(buffer, sizeof(buffer), "HS");
                        break;
                    case TILE_WALL_PILLAR:
                        snprintf(buffer, sizeof(buffer), "WP");
                        break;
                    case TILE_WALL_END_N:
                        snprintf(buffer, sizeof(buffer), "ENDN");
                        break;
                    case TILE_WALL_END_S:
                        snprintf(buffer, sizeof(buffer), "ENDS");
                        break;
                    case TILE_WALL_END_E:
                        snprintf(buffer, sizeof(buffer), "ENDE");
                        break;
                    case TILE_WALL_END_W:
                        snprintf(buffer, sizeof(buffer), "ENDW");
                        break;
                    case TILE_WALL_THIN_V:
                        snprintf(buffer, sizeof(buffer), "TV");
                        break;
                    case TILE_WALL_THIN_H:
                        snprintf(buffer, sizeof(buffer), "TH");
                        break;
                    case TILE_WALL_T_N:
                        snprintf(buffer, sizeof(buffer), "TN");
                        break;
                    case TILE_WALL_T_S:
                        snprintf(buffer, sizeof(buffer), "TS");
                        break;
                    case TILE_WALL_T_E:
                        snprintf(buffer, sizeof(buffer), "TE");
                        break;
                    case TILE_WALL_T_W:
                        snprintf(buffer, sizeof(buffer), "TW");
                        break;
                    case TILE_FLOOR:
                        snprintf(buffer, sizeof(buffer), "F");
                        break;
                    case TILE_FLOOR_CORNER_NW:
                        snprintf(buffer, sizeof(buffer), "FNW");
                        break;
                    case TILE_FLOOR_CORNER_NE:
                        snprintf(buffer, sizeof(buffer), "FNE");
                        break;
                    case TILE_FLOOR_CORNER_SW:
                        snprintf(buffer, sizeof(buffer), "FSW");
                        break;
                    case TILE_FLOOR_CORNER_SE:
                        snprintf(buffer, sizeof(buffer), "FSE");
                        break;
                    case TILE_FLOOR_VERTICAL_W:
                        snprintf(buffer, sizeof(buffer), "FVW");
                        break;
                    case TILE_FLOOR_VERTICAL_E:
                        snprintf(buffer, sizeof(buffer), "FVE");
                        break;
                    case TILE_FLOOR_HORIZONTAL_N:
                        snprintf(buffer, sizeof(buffer), "FHN");
                        break;
                    case TILE_FLOOR_HORIZONTAL_S:
                        snprintf(buffer, sizeof(buffer), "FHS");
                        break;
                    case TILE_FLOOR_INNER_NW:
                        snprintf(buffer, sizeof(buffer), "FINW");
                        break;
                    case TILE_FLOOR_INNER_NE:
                        snprintf(buffer, sizeof(buffer), "FINE");
                        break;
                    case TILE_FLOOR_INNER_SW:
                        snprintf(buffer, sizeof(buffer), "FISW");
                        break;
                    case TILE_FLOOR_INNER_SE:
                        snprintf(buffer, sizeof(buffer), "FISE");
                        break;
                    case TILE_WATER:
                        snprintf(buffer, sizeof(buffer), "WA");
                        break;
                    case TILE_WATER_N:
                        snprintf(buffer, sizeof(buffer), "WAN");
                        break;
                    case TILE_WATER_S:
                        snprintf(buffer, sizeof(buffer), "WAS");
                        break;
                    case TILE_WATER_E:
                        snprintf(buffer, sizeof(buffer), "WAE");
                        break;
                    case TILE_WATER_W:
                        snprintf(buffer, sizeof(buffer), "WAW");
                        break;
                    case TILE_WATER_CORNER_NW:
                        snprintf(buffer, sizeof(buffer), "WCNW");
                        break;
                    case TILE_WATER_CORNER_NE:
                        snprintf(buffer, sizeof(buffer), "WCNE");
                        break;
                    case TILE_WATER_CORNER_SW:
                        snprintf(buffer, sizeof(buffer), "WCSW");
                        break;
                    case TILE_WATER_CORNER_SE:
                        snprintf(buffer, sizeof(buffer), "WCSE");
                        break;
                    case TILE_WATER_INNER_NW:
                        snprintf(buffer, sizeof(buffer), "WINW");
                        break;
                    case TILE_WATER_INNER_NE:
                        snprintf(buffer, sizeof(buffer), "WINE");
                        break;
                    case TILE_WATER_INNER_SW:
                        snprintf(buffer, sizeof(buffer), "WISW");
                        break;
                    case TILE_WATER_INNER_SE:
                        snprintf(buffer, sizeof(buffer), "WISE");
                        break;
                    case TILE_WATER_NARROW:
                        snprintf(buffer, sizeof(buffer), "WNAR");
                        break;
                    case TILE_DOOR_N:
                        snprintf(buffer, sizeof(buffer), "DN");
                        break;
                    case TILE_DOOR_CORNER_NW:
                        snprintf(buffer, sizeof(buffer), "DCNW");
                        break;
                    case TILE_DOOR_CORNER_NE:
                        snprintf(buffer, sizeof(buffer), "DCNE");
                        break;
                    case TILE_DOOR_S:
                        snprintf(buffer, sizeof(buffer), "DS");
                        break;
                    case TILE_DOOR_CORNER_SW:
                        snprintf(buffer, sizeof(buffer), "DCSW");
                        break;
                    case TILE_DOOR_CORNER_SE:
                        snprintf(buffer, sizeof(buffer), "DCSE");
                        break;
                    case TILE_DOOR_W:
                        snprintf(buffer, sizeof(buffer), "DW");
                        break;
                    case TILE_DOOR_CORNER_WN:
                        snprintf(buffer, sizeof(buffer), "DCWN");
                        break;
                    case TILE_DOOR_CORNER_WS:
                        snprintf(buffer, sizeof(buffer), "DCWS");
                        break;
                    case TILE_DOOR_E:
                        snprintf(buffer, sizeof(buffer), "DE");
                        break;
                    case TILE_DOOR_CORNER_EN:
                        snprintf(buffer, sizeof(buffer), "DCEN");
                        break;
                    case TILE_DOOR_CORNER_ES:
                        snprintf(buffer, sizeof(buffer), "DCES");
                        break;
                    case TILE_ROCK:
                        snprintf(buffer, sizeof(buffer), "ROCK");
                        break;
                    default:
                        snprintf(buffer, sizeof(buffer), "?");
                        break;
                    }
                    rdAddText(LAYER_DECALS, (Vector2){x * TILE_SIZE, y * TILE_SIZE}, buffer);
                }
            }
        }
    }

    // Draw the minimap
    minimapRender(state);

    // Draw grid
    {
        if (state->options.debugEnabled)
        {
            for (int x = 0; x <= ROOM_SIZE_X; x += TILE_SIZE)
            {
                rdAddLine(LAYER_UI, {x, 0}, {x, ROOM_SIZE_Y}, {.color = Color{200, 200, 200, 123}});
            }
            for (int y = 0; y <= ROOM_SIZE_Y; y += TILE_SIZE)
            {
                rdAddLine(LAYER_UI, {0, y}, {ROOM_SIZE_X, y}, {.color = Color{200, 200, 200, 123}});
            }
        }
    }
}

bool Map_CanMove(st_GameState *state, e_Direction direction)
{
    const int playerIndex = state->hero.indexInLevel.y * state->floor.width + state->hero.indexInLevel.x;
    switch (direction)
    {
    case DIR_UP:
        return (state->hero.indexInLevel.y > 0 && state->floor.rooms[playerIndex - state->floor.width].type != ROOM_EMPTY);
    case DIR_DOWN:
        return (state->hero.indexInLevel.y < state->floor.height - 1 && state->floor.rooms[playerIndex + state->floor.width].type != ROOM_EMPTY);
    case DIR_LEFT:
        return (state->hero.indexInLevel.x > 0 && state->floor.rooms[playerIndex - 1].type != ROOM_EMPTY);
    case DIR_RIGHT:
        return (state->hero.indexInLevel.x < state->floor.width - 1 && state->floor.rooms[playerIndex + 1].type != ROOM_EMPTY);
    default:
        return false;
    }
}

static void minimapRender(st_GameState *state)
{
    // Render the minimap here
    static const int availableSize = state->runtime.config.video.screenWidth - ROOM_SIZE_X;
    static const int tileSize = availableSize / MAX_ROOMS_X;
    static const int playerSize = tileSize / 4;
    static const Vector2 offset = {ROOM_SIZE_X, 0};
    // Loop through each room in the level
    {
        for (int y = 0; y < state->floor.height; ++y)
        {
            for (int x = 0; x < state->floor.width; ++x)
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
        rdAddLine(LAYER_UI, {offset.x, offset.y}, {offset.x + state->floor.width * tileSize, offset.y}, {.color = YELLOW});
        rdAddLine(LAYER_UI, {offset.x + state->floor.width * tileSize, offset.y}, {offset.x + state->floor.width * tileSize, offset.y + state->floor.height * tileSize}, {.color = YELLOW});
        rdAddLine(LAYER_UI, {offset.x + state->floor.width * tileSize, offset.y + state->floor.height * tileSize}, {offset.x, offset.y + state->floor.height * tileSize}, {.color = YELLOW});
        rdAddLine(LAYER_UI, {offset.x, offset.y + state->floor.height * tileSize}, {offset.x, offset.y}, {.color = YELLOW});
    }

    // Render the player's position on the minimap
    {
        rdAddCircle(LAYER_UI, {offset.x + state->hero.indexInLevel.x * tileSize + tileSize / 2, offset.y + state->hero.indexInLevel.y * tileSize + tileSize / 2}, playerSize, {.color = BLUE, .filled = true});
    }
}

e_RoomType Map_GetRoomType(st_GameState *state, Vector2 indexInLevel)
{
    int index = (int)(indexInLevel.y * state->floor.width + indexInLevel.x);
    return (e_RoomType)state->floor.rooms[index].type;
}

void Map_SetRoomType(st_GameState *state, Vector2 indexInLevel, e_RoomType data)
{
    int index = (int)(indexInLevel.y * state->floor.width + indexInLevel.x);
    state->floor.rooms[index].type = data;
}

bool Map_GetVisited(st_GameState *state, Vector2 indexInLevel)
{
    int index = (int)(indexInLevel.y * state->floor.width + indexInLevel.x);
    return state->floor.rooms[index].visited;
}

void Map_SetVisited(st_GameState *state, Vector2 indexInLevel, bool visited)
{
    int index = (int)(indexInLevel.y * state->floor.width + indexInLevel.x);
    state->floor.rooms[index].visited = visited;
}

bool Map_GetBlocked(st_GameState *state, Vector2 indexInLevel)
{
    int index = (int)(indexInLevel.y * state->floor.width + indexInLevel.x);
    return state->floor.rooms[index].blocked;
}

void Map_SetBlocked(st_GameState *state, Vector2 indexInLevel, bool blocked)
{
    int index = (int)(indexInLevel.y * state->floor.width + indexInLevel.x);
    state->floor.rooms[index].blocked = blocked;
}
