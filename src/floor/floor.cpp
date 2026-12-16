#include "floor.h"
#include "enemies/enemies.h"
#include "floorDesign.h"
#include "floorGen.h"
#include "logger.h"
#include "renderer.h"
#include "room.h"
#include "roomDesign.h"
#include <cstdlib>
#include <random>

static void minimapRender(st_GameState *state);
static SpriteID Floor_GetSpriteForTile(e_TileType tileType);

st_Room *Floor_GetRoom(st_FloorDefinition *floor, Vector2 position)
{
    if (position.x < 0 || position.y < 0 || position.x >= floor->floorSize.x || position.y >= floor->floorSize.y)
        return nullptr;
    for (st_Room &room : floor->rooms)
    {
        if (room.gridPosition.x == position.x && room.gridPosition.y == position.y)
            return &room;
    }
    return nullptr;
}

st_Room *Floor_GetRoom(st_FloorDefinition *floor, int index)
{
    if (index < 0 || static_cast<size_t>(index) >= floor->rooms.size())
        return nullptr;
    return &floor->rooms[index];
}

void Floor_AddRoom(st_FloorDefinition *floor, st_Room room)
{
    SM_ASSERT(floor->rooms.size() >= MAX_ROOMS_PER_FLOOR, "Failed to add room to floor");
    const Vector2 position = room.gridPosition;
    SM_ASSERT(position.x < 0 || position.y < 0 || position.x >= floor->floorSize.x || position.y >= floor->floorSize.y || Floor_GetRoom(floor, position) != nullptr, "Invalid room position");
    floor->rooms.push_back(std::move(room));
}

void Floor_ReserveRooms(st_FloorDefinition *floor, size_t count)
{
    SM_ASSERT(count > MAX_ROOMS_PER_FLOOR, "Too many rooms to reserve");
    floor->rooms.reserve(count);
}

size_t Floor_GetAllocatedSize(const st_FloorDefinition *floor)
{
    size_t bytes = sizeof(*floor) + floor->rooms.capacity() * sizeof(st_Room);
    for (const st_Room &room : floor->rooms)
        bytes += room.objects.capacity() * sizeof(st_Objects);
    return bytes;
}

void Floor_Init(st_GameState *state)
{
    const unsigned int seed = std::random_device{}();
    std::mt19937 random(seed);
    state->saveData.runSeed = seed;
    state->saveData.floor.level = FLOOR_L2;
    if (!FloorGen_Generate(state, random, FLOOR_3_TUNING))
    {
        SM_ERROR("Could not generate a map within the requested room count");
        std::abort();
    }

    state->saveData.hero.posInFloor = {
        static_cast<float>(MAX_ROOMS_X / 2), static_cast<float>(MAX_ROOMS_Y / 2)};
    state->saveData.hero.centerPosInRoom = {ROOM_SIZE_X / 2.0f, ROOM_SIZE_Y / 2.0f};
    Enemies_GenerateEnemies2Floor(state, random);
    Log_Message("Map rooms: %zu", state->saveData.floor.rooms.size());
    Log_Message("Map allocated size: %zu bytes", Floor_GetAllocatedSize(&state->saveData.floor));
}

void Floor_Update(st_GameState *state) {}

static void renderFlowFieldTile(int x, int y, e_EnemyFlowDirection flow)
{
    const Vector2 center = {static_cast<float>(x * TILE_SIZE + TILE_SIZE / 2),
                            static_cast<float>(y * TILE_SIZE + TILE_SIZE / 2)};
    if (flow & ENEMIES_FLOW_BLOCKED)
    {
        rdAddLine(LAYER_DEBUG, {center.x - 6, center.y - 6}, {center.x + 6, center.y + 6}, {.color = RED});
        rdAddLine(LAYER_DEBUG, {center.x - 6, center.y + 6}, {center.x + 6, center.y - 6}, {.color = RED});
    }
    else if (flow == ENEMIES_FLOW_TARGET)
    {
        rdAddLine(LAYER_DEBUG, {center.x - 6, center.y}, {center.x + 6, center.y}, {.color = GREEN});
        rdAddLine(LAYER_DEBUG, {center.x, center.y - 6}, {center.x, center.y + 6}, {.color = GREEN});
    }
    else if (flow == ENEMIES_FLOW_UNREACHABLE)
    {
        rdAddLine(LAYER_DEBUG, {center.x - 4, center.y}, {center.x + 4, center.y}, {.color = GRAY});
    }
    else
    {
        Vector2 direction = Enemies_GetFlowDirection(flow);
        if (direction.x != 0 && direction.y != 0)
        {
            direction.x *= 0.70710678f;
            direction.y *= 0.70710678f;
        }
        const Vector2 start = {center.x - direction.x * 12, center.y - direction.y * 12};
        const Vector2 end = {center.x + direction.x * 12, center.y + direction.y * 12};
        const Vector2 left = {end.x - direction.x * 6 - direction.y * 4, end.y - direction.y * 6 + direction.x * 4};
        const Vector2 right = {end.x - direction.x * 6 + direction.y * 4, end.y - direction.y * 6 - direction.x * 4};
        rdAddLine(LAYER_DEBUG, start, end, {.color = YELLOW});
        rdAddLine(LAYER_DEBUG, end, left, {.color = YELLOW});
        rdAddLine(LAYER_DEBUG, end, right, {.color = YELLOW});
    }
}

void Floor_Render(st_GameState *state)
{
    // Draw room
    {
        // Render the player at their current position in the room
        // rdAddRect(LAYER_BACKGROUND, {0, 0, ROOM_SIZE_X, ROOM_SIZE_Y}, {.color = DARKGRAY, .filled
        // = true}); rdAddSprite(LAYER_BACKGROUND, SPRITE_MAP_1, {0, 0});
        const st_Room *room = Floor_GetRoom(&state->saveData.floor, state->saveData.hero.posInFloor);
        for (int x = 0; x < MAX_TILES_X; ++x)
        {
            for (int y = 0; y < MAX_TILES_Y; ++y)
            {
                int tileIndex = y * MAX_TILES_X + x;
                e_TileType tileType = Room_GetTileType(room, tileIndex);
                SpriteID spriteID = Floor_GetSpriteForTile(tileType);

                // If it is door need to check if door is open or closed
                if (spriteID >= SPRITE_DOOR_OPENED_N && spriteID <= SPRITE_DOOR_OPENED_E)
                {

                    Vector2 testingPosition = state->saveData.hero.posInFloor;
                    if (y == 0)
                    {
                        testingPosition.y -= 1;
                    }
                    else if (y == MAX_TILES_Y - 1)
                    {
                        testingPosition.y += 1;
                    }
                    else if (x == 0)
                    {
                        testingPosition.x -= 1;
                    }
                    else if (x == MAX_TILES_X - 1)
                    {
                        testingPosition.x += 1;
                    }

                    const st_Room *target = Floor_GetRoom(&state->saveData.floor, testingPosition);
                    if (target && target->blocked)
                    {
                        switch (spriteID)
                        {
                        case SPRITE_DOOR_OPENED_N:
                            spriteID = SPRITE_DOOR_CLOSED_N;
                            break;
                        case SPRITE_DOOR_OPENED_S:
                            spriteID = SPRITE_DOOR_CLOSED_S;
                            break;
                        case SPRITE_DOOR_OPENED_E:
                            spriteID = SPRITE_DOOR_CLOSED_E;
                            break;
                        case SPRITE_DOOR_OPENED_W:
                            spriteID = SPRITE_DOOR_CLOSED_W;
                            break;
                        }
                    }
                }
                rdAddSprite(LAYER_BACKGROUND, spriteID, {(float)x * TILE_SIZE, (float)y * TILE_SIZE});
            }
        }
    }

    // Draw doors to other rooms
    if (state->runtime.debugEnabled)
    {
        Color doorColor = BROWN;

        if (Floor_CanMove(state, DIR_UP))
        {
            if (Floor_GetRoom(&state->saveData.floor, {state->saveData.hero.posInFloor.x, state->saveData.hero.posInFloor.y - 1})->blocked)
            {
                doorColor = PURPLE;
            }
            rdAddRect(LAYER_OBJECTS, Floor_GetDoor(DIR_UP), {.color = doorColor, .filled = true});
        }
        if (Floor_CanMove(state, DIR_DOWN))
        {
            if (Floor_GetRoom(&state->saveData.floor, {state->saveData.hero.posInFloor.x, state->saveData.hero.posInFloor.y + 1})->blocked)
            {
                doorColor = PURPLE;
            }
            rdAddRect(LAYER_OBJECTS, Floor_GetDoor(DIR_DOWN), {.color = doorColor, .filled = true});
        }
        if (Floor_CanMove(state, DIR_LEFT))
        {
            if (Floor_GetRoom(&state->saveData.floor, {state->saveData.hero.posInFloor.x - 1, state->saveData.hero.posInFloor.y})->blocked)
            {
                doorColor = PURPLE;
            }
            rdAddRect(LAYER_OBJECTS, Floor_GetDoor(DIR_LEFT), {.color = doorColor, .filled = true});
        }
        if (Floor_CanMove(state, DIR_RIGHT))
        {
            if (Floor_GetRoom(&state->saveData.floor, {state->saveData.hero.posInFloor.x + 1, state->saveData.hero.posInFloor.y})->blocked)
            {
                doorColor = PURPLE;
            }
            rdAddRect(LAYER_OBJECTS, Floor_GetDoor(DIR_RIGHT), {.color = doorColor, .filled = true});
        }
    }

    // Draw objects around the room
    /*{
        const st_Room *room = Floor_GetRoom(&state->saveData.floor, state->saveData.hero.posInFloor);
        for (const st_Objects &object : room->objects) {
            if (object.type == OBJECT_WALL) {
                Rectangle r = {
                    object.tileBounds.x * TILE_SIZE,
                    object.tileBounds.y * TILE_SIZE,
                    object.tileBounds.width * TILE_SIZE,
                    object.tileBounds.height * TILE_SIZE};
                // rdAddRect(LAYER_OBJECTS, r, {.color = {255, 0, 0, 95}, .filled = true});
            } else if (object.type == OBJECT_ROCK) {
                Rectangle r = {
                    object.tileBounds.x * TILE_SIZE,
                    object.tileBounds.y * TILE_SIZE,
                    object.tileBounds.width * TILE_SIZE,
                    object.tileBounds.height * TILE_SIZE};
                // rdAddRect(LAYER_OBJECTS, r, {.color = {128, 128, 128, 95}, .filled = true});
            } else if (object.type == OBJECT_WATER) {
                Rectangle r = {
                    object.tileBounds.x * TILE_SIZE,
                    object.tileBounds.y * TILE_SIZE,
                    object.tileBounds.width * TILE_SIZE,
                    object.tileBounds.height * TILE_SIZE};
                rdAddRect(LAYER_OBJECTS, r, {.color = {0, 0, 255, 95}, .filled = true});
            }
        }
    }*/

    // Draw tile info in debug mode
    {
        if (state->runtime.debugEnabled)
        {
            const st_Room *room = Floor_GetRoom(&state->saveData.floor, state->saveData.hero.posInFloor);
            for (int x = 0; x < MAX_TILES_X; ++x)
            {
                for (int y = 0; y < MAX_TILES_Y; ++y)
                {
                    char buffer[32];
                    switch (Room_GetTileType(room, y * MAX_TILES_X + x))
                    {
                    case TILE_EMPTY:
                        snprintf(buffer, sizeof(buffer), "E");
                        break;
                    case TILE_WALL_EXT_CORNER_NW:
                        snprintf(buffer, sizeof(buffer), "ECNW");
                        break;
                    case TILE_WALL_EXT_CORNER_NE:
                        snprintf(buffer, sizeof(buffer), "ECNE");
                        break;
                    case TILE_WALL_EXT_CORNER_SW:
                        snprintf(buffer, sizeof(buffer), "ECSW");
                        break;
                    case TILE_WALL_EXT_CORNER_SE:
                        snprintf(buffer, sizeof(buffer), "ECSE");
                        break;
                    case TILE_WALL_EXT_VERTICAL_W:
                        snprintf(buffer, sizeof(buffer), "EVW");
                        break;
                    case TILE_WALL_EXT_VERTICAL_E:
                        snprintf(buffer, sizeof(buffer), "EVE");
                        break;
                    case TILE_WALL_EXT_HORIZONTAL_N:
                        snprintf(buffer, sizeof(buffer), "EHN");
                        break;
                    case TILE_WALL_EXT_HORIZONTAL_S:
                        snprintf(buffer, sizeof(buffer), "EHS");
                        break;
                    case TILE_WALL_EXT_INNER_CORNER_NW:
                        snprintf(buffer, sizeof(buffer), "EINW");
                        break;
                    case TILE_WALL_EXT_INNER_CORNER_NE:
                        snprintf(buffer, sizeof(buffer), "EINE");
                        break;
                    case TILE_WALL_EXT_INNER_CORNER_SW:
                        snprintf(buffer, sizeof(buffer), "EISW");
                        break;
                    case TILE_WALL_EXT_INNER_CORNER_SE:
                        snprintf(buffer, sizeof(buffer), "EISE");
                        break;
                    case TILE_WALL_INT_CROSS:
                        snprintf(buffer, sizeof(buffer), "IX");
                        break;
                    case TILE_WALL_INT_CORNER_NW:
                        snprintf(buffer, sizeof(buffer), "ICNW");
                        break;
                    case TILE_WALL_INT_CORNER_NE:
                        snprintf(buffer, sizeof(buffer), "ICNE");
                        break;
                    case TILE_WALL_INT_CORNER_SW:
                        snprintf(buffer, sizeof(buffer), "ICSW");
                        break;
                    case TILE_WALL_INT_CORNER_SE:
                        snprintf(buffer, sizeof(buffer), "ICSE");
                        break;
                    case TILE_WALL_INT_PILLAR:
                        snprintf(buffer, sizeof(buffer), "IP");
                        break;
                    case TILE_WALL_INT_END_N:
                        snprintf(buffer, sizeof(buffer), "IEN");
                        break;
                    case TILE_WALL_INT_END_S:
                        snprintf(buffer, sizeof(buffer), "IES");
                        break;
                    case TILE_WALL_INT_END_E:
                        snprintf(buffer, sizeof(buffer), "IEE");
                        break;
                    case TILE_WALL_INT_END_W:
                        snprintf(buffer, sizeof(buffer), "IEW");
                        break;
                    case TILE_WALL_INT_VERTICAL:
                        snprintf(buffer, sizeof(buffer), "IV");
                        break;
                    case TILE_WALL_INT_HORIZONTAL:
                        snprintf(buffer, sizeof(buffer), "IH");
                        break;
                    case TILE_WALL_INT_T_N:
                        snprintf(buffer, sizeof(buffer), "ITN");
                        break;
                    case TILE_WALL_INT_T_S:
                        snprintf(buffer, sizeof(buffer), "ITS");
                        break;
                    case TILE_WALL_INT_T_E:
                        snprintf(buffer, sizeof(buffer), "ITE");
                        break;
                    case TILE_WALL_INT_T_W:
                        snprintf(buffer, sizeof(buffer), "ITW");
                        break;
                    case TILE_FLOOR:
                        snprintf(buffer, sizeof(buffer), "F");
                        break;
                    case TILE_WATER:
                        snprintf(buffer, sizeof(buffer), "A");
                        break;
                    case TILE_WATER_N:
                        snprintf(buffer, sizeof(buffer), "AN");
                        break;
                    case TILE_WATER_S:
                        snprintf(buffer, sizeof(buffer), "AS");
                        break;
                    case TILE_WATER_E:
                        snprintf(buffer, sizeof(buffer), "AE");
                        break;
                    case TILE_WATER_W:
                        snprintf(buffer, sizeof(buffer), "AW");
                        break;
                    case TILE_WATER_CORNER_NW:
                        snprintf(buffer, sizeof(buffer), "ACNW");
                        break;
                    case TILE_WATER_CORNER_NE:
                        snprintf(buffer, sizeof(buffer), "ACNE");
                        break;
                    case TILE_WATER_CORNER_SW:
                        snprintf(buffer, sizeof(buffer), "ACSW");
                        break;
                    case TILE_WATER_CORNER_SE:
                        snprintf(buffer, sizeof(buffer), "ACSE");
                        break;
                    case TILE_WATER_INNER_NW:
                        snprintf(buffer, sizeof(buffer), "AINW");
                        break;
                    case TILE_WATER_INNER_NE:
                        snprintf(buffer, sizeof(buffer), "AINE");
                        break;
                    case TILE_WATER_INNER_SW:
                        snprintf(buffer, sizeof(buffer), "AISW");
                        break;
                    case TILE_WATER_INNER_SE:
                        snprintf(buffer, sizeof(buffer), "AISE");
                        break;
                    case TILE_WATER_NARROW:
                        snprintf(buffer, sizeof(buffer), "ANAR");
                        break;
                    case TILE_DOOR_N:
                        snprintf(buffer, sizeof(buffer), "DN");
                        break;
                    case TILE_DOOR_S:
                        snprintf(buffer, sizeof(buffer), "DS");
                        break;
                    case TILE_DOOR_W:
                        snprintf(buffer, sizeof(buffer), "DW");
                        break;
                    case TILE_DOOR_E:
                        snprintf(buffer, sizeof(buffer), "DE");
                        break;
                    case TILE_ROCK:
                        snprintf(buffer, sizeof(buffer), "ROCK");
                        break;
                    default:
                        snprintf(buffer, sizeof(buffer), "?");
                        break;
                    }
                    rdAddText(LAYER_DECALS, (Vector2){x * TILE_SIZE, y * TILE_SIZE}, buffer);

                    renderFlowFieldTile(x, y, state->runtime.enemiesFlowField[y * MAX_TILES_X + x]);
                }
            }
        }
    }

    // Draw the minimap
    minimapRender(state);

    // Draw grid
    {
        if (state->runtime.debugEnabled)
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

bool Floor_CanMove(st_GameState *state, e_Direction direction)
{
    Vector2 target = state->saveData.hero.posInFloor;
    switch (direction)
    {
    case DIR_UP:
        --target.y;
        break;
    case DIR_DOWN:
        ++target.y;
        break;
    case DIR_LEFT:
        --target.x;
        break;
    case DIR_RIGHT:
        ++target.x;
        break;
    default:
        return false;
    }
    const st_Room *room = Floor_GetRoom(&state->saveData.floor, target);
    return room && room->type != ROOM_EMPTY;
}

static void minimapRender(st_GameState *state)
{
    // Render the minimap here
    static const int availableSize = state->config.video.screenWidth - ROOM_SIZE_X;
    static const int tileSize = availableSize / MAX_ROOMS_X;
    static const int playerSize = tileSize / 4;
    static const Vector2 offset = {ROOM_SIZE_X, 0};
    // Loop through each room in the level
    {
        for (int y = 0; y < state->saveData.floor.floorSize.y; ++y)
        {
            for (int x = 0; x < state->saveData.floor.floorSize.x; ++x)
            {
                st_Room *room = Floor_GetRoom(&state->saveData.floor, (Vector2){x, y});
                if (room && room->type != ROOM_EMPTY)
                {
                    Color color = GRAY;
                    switch (room->type)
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
                    bool visited = room->visited;
                    if (state->runtime.debugEnabled)
                    {
                        rdAddRect(LAYER_UI, {offset.x + x * tileSize + 1, offset.y + y * tileSize + 1, tileSize - 2, tileSize - 2}, {.color = color, .filled = visited});
                    }
                    else
                    {
                        bool filled = true;
                        bool canBeenSeen = false;
                        if (visited)
                        {
                            filled = true;
                        }
                        else
                        {
                            // If near a visited draw with tint
                            const Vector2 neighbours[] = {{(float)(x + 1), (float)y}, {(float)(x - 1), (float)y}, {(float)x, (float)(y + 1)}, {(float)x, (float)(y - 1)}};
                            for (Vector2 position : neighbours)
                            {
                                const st_Room *neighbour = Floor_GetRoom(&state->saveData.floor, position);
                                if (neighbour && neighbour->visited)
                                {
                                    canBeenSeen = true;
                                    break;
                                }
                            }
                            if (canBeenSeen)
                            {
                                filled = false;
                            }
                        }

                        if (visited || canBeenSeen)
                        {
                            rdAddRect(LAYER_UI, {offset.x + x * tileSize + 1, offset.y + y * tileSize + 1, tileSize - 2, tileSize - 2}, {.color = color, .filled = filled});
                        }
                    }
                }
            }
        }
    }

    // Draw external boarder of minimap
    {
        rdAddLine(LAYER_UI, {offset.x, offset.y}, {offset.x + state->saveData.floor.floorSize.x * tileSize, offset.y}, {.color = YELLOW});
        rdAddLine(LAYER_UI, {offset.x + state->saveData.floor.floorSize.x * tileSize, offset.y}, {offset.x + state->saveData.floor.floorSize.x * tileSize, offset.y + state->saveData.floor.floorSize.y * tileSize}, {.color = YELLOW});
        rdAddLine(LAYER_UI, {offset.x + state->saveData.floor.floorSize.x * tileSize, offset.y + state->saveData.floor.floorSize.y * tileSize}, {offset.x, offset.y + state->saveData.floor.floorSize.y * tileSize}, {.color = YELLOW});
        rdAddLine(LAYER_UI, {offset.x, offset.y + state->saveData.floor.floorSize.y * tileSize}, {offset.x, offset.y}, {.color = YELLOW});
    }

    // Render the player's position on the minimap
    {
        rdAddCircle(LAYER_UI, {offset.x + state->saveData.hero.posInFloor.x * tileSize + tileSize / 2, offset.y + state->saveData.hero.posInFloor.y * tileSize + tileSize / 2}, playerSize, {.color = BLUE, .filled = true});
    }
}

static SpriteID Floor_GetSpriteForTile(e_TileType tileType)
{
    switch (tileType)
    {
    case TILE_WALL_EXT_CORNER_NW:
        return SPRITE_WALL_EXT_CORNER_NW;
    case TILE_WALL_EXT_CORNER_NE:
        return SPRITE_WALL_EXT_CORNER_NE;
    case TILE_WALL_EXT_CORNER_SW:
        return SPRITE_WALL_EXT_CORNER_SW;
    case TILE_WALL_EXT_CORNER_SE:
        return SPRITE_WALL_EXT_CORNER_SE;
    case TILE_WALL_EXT_VERTICAL_W:
        return SPRITE_WALL_EXT_VERTICAL_W;
    case TILE_WALL_EXT_VERTICAL_E:
        return SPRITE_WALL_EXT_VERTICAL_E;
    case TILE_WALL_EXT_HORIZONTAL_N:
        return SPRITE_WALL_EXT_HORIZONTAL_N;
    case TILE_WALL_EXT_HORIZONTAL_S:
        return SPRITE_WALL_EXT_HORIZONTAL_S;
    case TILE_WALL_EXT_INNER_CORNER_NW:
        return SPRITE_WALL_EXT_INNER_CORNER_NW;
    case TILE_WALL_EXT_INNER_CORNER_NE:
        return SPRITE_WALL_EXT_INNER_CORNER_NE;
    case TILE_WALL_EXT_INNER_CORNER_SW:
        return SPRITE_WALL_EXT_INNER_CORNER_SW;
    case TILE_WALL_EXT_INNER_CORNER_SE:
        return SPRITE_WALL_EXT_INNER_CORNER_SE;
    case TILE_WALL_INT_PILLAR:
        return SPRITE_WALL_INT_PILLAR;
    case TILE_WALL_INT_END_N:
        return SPRITE_WALL_INT_END_N;
    case TILE_WALL_INT_END_S:
        return SPRITE_WALL_INT_END_S;
    case TILE_WALL_INT_END_E:
        return SPRITE_WALL_INT_END_E;
    case TILE_WALL_INT_END_W:
        return SPRITE_WALL_INT_END_W;
    case TILE_WALL_INT_VERTICAL:
        return SPRITE_WALL_INT_THIN_V;
    case TILE_WALL_INT_HORIZONTAL:
        return SPRITE_WALL_INT_THIN_H;
    case TILE_WALL_INT_T_N:
        return SPRITE_WALL_INT_T_N;
    case TILE_WALL_INT_T_S:
        return SPRITE_WALL_INT_T_S;
    case TILE_WALL_INT_T_E:
        return SPRITE_WALL_INT_T_E;
    case TILE_WALL_INT_T_W:
        return SPRITE_WALL_INT_T_W;
    case TILE_WALL_INT_CROSS:
        return SPRITE_WALL_INT_CROSS;
    case TILE_WALL_INT_CORNER_NW:
        return SPRITE_WALL_INT_CORNER_NW;
    case TILE_WALL_INT_CORNER_NE:
        return SPRITE_WALL_INT_CORNER_NE;
    case TILE_WALL_INT_CORNER_SW:
        return SPRITE_WALL_INT_CORNER_SW;
    case TILE_WALL_INT_CORNER_SE:
        return SPRITE_WALL_INT_CORNER_SE;
    case TILE_FLOOR:
        return SPRITE_FLOOR;
    case TILE_DOOR_N:
        return SPRITE_DOOR_OPENED_N;
    case TILE_DOOR_S:
        return SPRITE_DOOR_OPENED_S;
    case TILE_DOOR_W:
        return SPRITE_DOOR_OPENED_W;
    case TILE_DOOR_E:
        return SPRITE_DOOR_OPENED_E;
    case TILE_WATER:
        return SPRITE_WATER;
    case TILE_WATER_N:
        return SPRITE_WATER_N;
    case TILE_WATER_S:
        return SPRITE_WATER_S;
    case TILE_WATER_E:
        return SPRITE_WATER_E;
    case TILE_WATER_W:
        return SPRITE_WATER_W;
    case TILE_WATER_CORNER_NW:
        return SPRITE_WATER_CORNER_NW;
    case TILE_WATER_CORNER_NE:
        return SPRITE_WATER_CORNER_NE;
    case TILE_WATER_CORNER_SW:
        return SPRITE_WATER_CORNER_SW;
    case TILE_WATER_CORNER_SE:
        return SPRITE_WATER_CORNER_SE;
    case TILE_WATER_INNER_NW:
        return SPRITE_WATER_INNER_NW;
    case TILE_WATER_INNER_NE:
        return SPRITE_WATER_INNER_NE;
    case TILE_WATER_INNER_SW:
        return SPRITE_WATER_INNER_SW;
    case TILE_WATER_INNER_SE:
        return SPRITE_WATER_INNER_SE;
    case TILE_ROCK:
        return SPRITE_ROCK;
    default:
        return SPRITE_NONE;
    }
}

int Floor_GetCurrentRoomIndex(st_GameState *state)
{
    // Convert y and x coordinates of the hero's position in the floor to a single room index
    int roomCount = state->saveData.floor.rooms.size();
    for (int i = 0; i < roomCount; i++)
    {
        st_Room *room = Floor_GetRoom(&state->saveData.floor, i);
        if (room)
        {
            Vector2 pos = room->gridPosition;
            if (pos.x == state->saveData.hero.posInFloor.x && pos.y == state->saveData.hero.posInFloor.y)
            {
                return i;
            }
        }
    }
    return -1; // Return -1 if the current room is not found
}
