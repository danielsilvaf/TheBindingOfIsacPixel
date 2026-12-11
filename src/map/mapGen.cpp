#include "mapGen.h"

#include <array>
#include <queue>
#include <random>
#include <vector>
#include "logger.h"
#include "map.h"
#include "roomDesign.h"

constexpr Vector2 directions[] = {
    {0, -1}, // North
    {0, 1},  // South
    {1, 0},  // East
    {-1, 0}  // West
};

typedef struct tileMapNeighours
{
    bool center;
    bool north;
    bool northEast;
    bool northWest;
    bool south;
    bool southEast;
    bool southWest;
    bool west;
    bool east;
} tileMapNeighours;

constexpr e_RoomLayout layouts[] = {
    ROOM_LAYOUT_EMPTY, ROOM_LAYOUT_N, ROOM_LAYOUT_S, ROOM_LAYOUT_NS,
    ROOM_LAYOUT_E, ROOM_LAYOUT_NE, ROOM_LAYOUT_SE, ROOM_LAYOUT_NSE,
    ROOM_LAYOUT_W, ROOM_LAYOUT_NW, ROOM_LAYOUT_SW, ROOM_LAYOUT_NSW,
    ROOM_LAYOUT_EW, ROOM_LAYOUT_NEW, ROOM_LAYOUT_SEW, ROOM_LAYOUT_NSEW};

struct st_MapGenerator
{
    std::array<e_RoomType, MAX_ROOMS> rooms{};
    std::array<int, MAX_ROOMS> distances{};
    std::queue<Vector2> pending;
    std::mt19937 random;
    int roomCount = 0;
    int greatestDistance = 0;
    std::vector<Vector2> farthestRooms;
    st_MapGenTunning tunning;
};

st_MapGenerator mapGen;

bool isInsideLimits(Vector2 room)
{
    if (room.x < 0)
    {
        return false;
    }
    if (room.x >= MAX_ROOMS_X)
    {
        return false;
    }
    if (room.y < 0)
    {
        return false;
    }
    if (room.y >= MAX_ROOMS_Y)
    {
        return false;
    }

    return true;
}

int tileIndexOf(Vector2 tile)
{
    return tile.y * MAX_TILES_X + tile.x;
}

int indexOf(Vector2 room)
{
    return room.y * MAX_ROOMS_X + room.x;
}

Vector2 neighbour(Vector2 room, Vector2 direction)
{
    return {room.x + direction.x, room.y + direction.y};
}

bool isEmptyCell(Vector2 room)
{
    // RULE ROOM_ALL: New rooms must be inside the grid.
    if (!isInsideLimits(room))
    {
        return false;
    }

    // RULE ROOM_ALL: New rooms must use an empty cell.
    if (mapGen.rooms[indexOf(room)] != ROOM_EMPTY)
    {
        return false;
    }

    return true;
}

int randomBelow(int limit)
{
    return std::uniform_int_distribution<int>(0, limit - 1)(mapGen.random);
}

int neighbourCount(Vector2 room)
{
    int count = 0;

    for (Vector2 direction : directions)
    {
        Vector2 next = neighbour(room, direction);

        if (!isInsideLimits(next))
        {
            continue;
        }
        if (mapGen.rooms[indexOf(next)] == ROOM_EMPTY)
        {
            continue;
        }

        ++count;
    }

    return count;
}

bool hasNeighbourOfType(Vector2 room, e_RoomType type)
{
    for (Vector2 direction : directions)
    {
        Vector2 next = neighbour(room, direction);

        if (!isInsideLimits(next))
        {
            continue;
        }
        if (mapGen.rooms[indexOf(next)] == type)
        {
            return true;
        }
    }

    return false;
}

void resetAttempt()
{
    mapGen.rooms.fill(ROOM_EMPTY);
    mapGen.distances.fill(0);
    mapGen.pending = std::queue<Vector2>{};
    mapGen.roomCount = 0;
    mapGen.greatestDistance = 0;
    mapGen.farthestRooms.clear();
}

void addRoom(Vector2 room, e_RoomType type, int distance)
{
    mapGen.rooms[indexOf(room)] = type;
    mapGen.distances[indexOf(room)] = distance;
    ++mapGen.roomCount;

    if (type != ROOM_NORMAL)
    {
        return;
    }

    // RULE ROOM_END: Track all normal rooms at the greatest distance.
    if (distance > mapGen.greatestDistance)
    {
        mapGen.greatestDistance = distance;
        mapGen.farthestRooms.clear();
    }

    if (distance == mapGen.greatestDistance)
    {
        mapGen.farthestRooms.push_back(room);
    }
}

void generateMap()
{
    const Vector2 start = {MAX_ROOMS_X / 2, MAX_ROOMS_Y / 2};

    // RULE ROOM_START: Place the start room at the center.
    addRoom(start, ROOM_START, 0);
    mapGen.pending.push(start);

    // RULE ROOM_NORMAL: Start with n branches adjacent to the start.
    for (Vector2 direction : directions)
    {
        Vector2 branch = {start.x + direction.x, start.y + direction.y};
        if (randomBelow(100) >= 33)
        {
            addRoom(branch, ROOM_NORMAL, 1);
            mapGen.pending.push(branch);
        }
    }

    // RULE ROOM_NORMAL: Reserve slots for the end and special rooms.
    while (!mapGen.pending.empty())
    {
        // RULE ROOM_NORMAL: Stop when the generation limit is reached.
        if (mapGen.roomCount >= mapGen.tunning.maxGeneratedRooms)
        {
            break;
        }

        Vector2 room = mapGen.pending.front();
        mapGen.pending.pop();

        for (Vector2 direction : directions)
        {
            // RULE ROOM_NORMAL: Stop when the generation limit is reached.
            if (mapGen.roomCount >= mapGen.tunning.maxGeneratedRooms)
            {
                break;
            }

            Vector2 next = neighbour(room, direction);

            if (!isEmptyCell(next))
            {
                continue;
            }

            // RULE ROOM_NORMAL: Apply the room placement chance.
            if (randomBelow(100) >= mapGen.tunning.density)
            {
                continue;
            }

            // RULE ROOM_NORMAL: A new room must touch exactly one existing room.
            if (neighbourCount(next) != 1)
            {
                continue;
            }

            // RULE ROOM_NORMAL: The maximum distance from the start is limited.
            if (mapGen.distances[indexOf(room)] >= mapGen.tunning.maxDistanceFromStart)
            {
                continue;
            }

            addRoom(next, ROOM_NORMAL,
                    mapGen.distances[indexOf(room)] + 1);
            mapGen.pending.push(next);
        }
    }
}

bool placeEnd()
{
    std::vector<Vector2> candidates;

    // RULE ROOM_END: Attach the end to a farthest normal room.
    for (Vector2 room : mapGen.farthestRooms)
    {
        for (Vector2 direction : directions)
        {
            Vector2 next = neighbour(room, direction);

            if (!isEmptyCell(next))
            {
                continue;
            }

            // RULE ROOM_END: The end must touch exactly one room.
            if (neighbourCount(next) != 1)
            {
                continue;
            }

            candidates.push_back(next);
        }
    }

    if (candidates.empty())
    {
        return false;
    }

    Vector2 end = candidates[randomBelow(static_cast<int>(candidates.size()))];
    addRoom(end, ROOM_END, mapGen.greatestDistance + 1);
    return true;
}

bool placeSpecial()
{
    std::vector<Vector2> candidates;

    for (int y = 0; y < MAX_ROOMS_Y; ++y)
    {
        for (int x = 0; x < MAX_ROOMS_X; ++x)
        {
            Vector2 room = {x, y};

            if (!isEmptyCell(room))
            {
                continue;
            }

            // RULE ROOM_SPECIAL: Touch at least one room; multiple are allowed.
            if (neighbourCount(room) == 0)
            {
                continue;
            }

            // RULE ROOM_SPECIAL: Touch no more than 3 rooms.
            if (neighbourCount(room) > 3)
            {
                continue;
            }

            // RULE ROOM_SPECIAL: Must not touch an end room or blacksmith room.
            if (hasNeighbourOfType(room, ROOM_END) || hasNeighbourOfType(room, ROOM_BLACKSMITH) || hasNeighbourOfType(room, ROOM_SPECIAL) || hasNeighbourOfType(room, ROOM_START))
            {
                continue;
            }

            candidates.push_back(room);
        }
    }

    if (candidates.empty())
    {
        return false;
    }

    // RULE ROOM_SPECIAL: Preserve existing routes by adding a new room.
    Vector2 special = candidates[randomBelow(static_cast<int>(candidates.size()))];
    addRoom(special, ROOM_SPECIAL, 0);
    return true;
}

bool placeBlacksmith()
{
    // RULE ROOM_BLACKSMITH: Random chance to place the blacksmith room. Not mandatory in the level.
    if (randomBelow(100) >= static_cast<int>(mapGen.tunning.blacksmithRoomChance * 100))
    {
        return false;
    }
    std::vector<Vector2> candidates;

    for (int y = 0; y < MAX_ROOMS_Y; ++y)
    {
        for (int x = 0; x < MAX_ROOMS_X; ++x)
        {
            Vector2 room = {x, y};

            if (!isEmptyCell(room))
            {
                continue;
            }

            // RULE ROOM_BLACKSMITH: Touch at least one room and no more than 1 room.
            if (neighbourCount(room) != 1)
            {
                continue;
            }

            // RULE ROOM_BLACKSMITH: Must not touch a special room or end room.
            if (hasNeighbourOfType(room, ROOM_SPECIAL) || hasNeighbourOfType(room, ROOM_END))
            {
                continue;
            }

            candidates.push_back(room);
        }
    }

    if (candidates.empty())
    {
        return false;
    }

    // RULE ROOM_BLACKSMITH: Preserve existing routes by adding a new room.
    Vector2 blackSmith = candidates[randomBelow(static_cast<int>(candidates.size()))];
    addRoom(blackSmith, ROOM_BLACKSMITH, 0);
    return true;
}

void writeLevel(st_GameState *state)
{
    st_FloorDefinition *floor = &state->floor;
    floor->width = MAX_ROOMS_X;
    floor->height = MAX_ROOMS_Y;

    for (int y = 0; y < MAX_ROOMS_Y; ++y)
    {
        for (int x = 0; x < MAX_ROOMS_X; ++x)
        {
            Vector2 room = {x, y};
            int index = indexOf(room);
            floor->rooms[index].type = mapGen.rooms[index];

            int mask = 0;

            if (mapGen.rooms[index] != ROOM_EMPTY)
            {
                for (int i = 0; i < 4; ++i)
                {
                    Vector2 next = neighbour(room, directions[i]);

                    if (!isInsideLimits(next))
                    {
                        continue;
                    }
                    if (mapGen.rooms[indexOf(next)] == ROOM_EMPTY)
                    {
                        continue;
                    }

                    mask |= 1 << i;
                }
            }
            e_RoomType type = mapGen.rooms[index];

            if (type == ROOM_SPECIAL || type == ROOM_BLACKSMITH)
            {
                Map_SetBlocked(state, room, true);
            }
            floor->rooms[index].layout = layouts[mask];
            GetRoomDesign(floor->rooms[index].layout, type, floor->rooms[index].objects);
        }
    }
}

bool tileIsWall(st_GameState *state, int roomIndex, Vector2 tile)
{
    for (st_Objects object : state->floor.rooms[roomIndex].objects)
    {
        if (object.type == OBJECT_WALL)
        {
            if (tile.x >= object.cb.x1 && tile.x <= object.cb.x2 &&
                tile.y >= object.cb.y1 && tile.y <= object.cb.y2)
            {
                return true;
            }
        }
    }
    return false;
}

bool tileIsRock(st_GameState *state, int roomIndex, Vector2 tile)
{
    for (st_Objects object : state->floor.rooms[roomIndex].objects)
    {
        if (object.type == OBJECT_ROCK &&
            tile.x >= object.cb.x1 && tile.x <= object.cb.x2 &&
            tile.y >= object.cb.y1 && tile.y <= object.cb.y2)
        {
            return true;
        }
    }
    return false;
}

bool tileIsWater(st_GameState *state, int roomIndex, Vector2 tile)
{
    for (st_Objects object : state->floor.rooms[roomIndex].objects)
    {
        if (object.type == OBJECT_WATER &&
            tile.x >= object.cb.x1 && tile.x <= object.cb.x2 &&
            tile.y >= object.cb.y1 && tile.y <= object.cb.y2)
        {
            return true;
        }
    }
    return false;
}

tileMapNeighours getWallMapCentered(st_GameState *state, int roomIndex, Vector2 tile)
{
    tileMapNeighours result = {false, false, false, false, false};
    result.center = tileIsWall(state, roomIndex, tile);
    result.north = tileIsWall(state, roomIndex, (Vector2){tile.x, tile.y - 1});
    result.south = tileIsWall(state, roomIndex, (Vector2){tile.x, tile.y + 1});
    result.west = tileIsWall(state, roomIndex, (Vector2){tile.x - 1, tile.y});
    result.east = tileIsWall(state, roomIndex, (Vector2){tile.x + 1, tile.y});
    result.northEast = tileIsWall(state, roomIndex, (Vector2){tile.x + 1, tile.y - 1});
    result.northWest = tileIsWall(state, roomIndex, (Vector2){tile.x - 1, tile.y - 1});
    result.southEast = tileIsWall(state, roomIndex, (Vector2){tile.x + 1, tile.y + 1});
    result.southWest = tileIsWall(state, roomIndex, (Vector2){tile.x - 1, tile.y + 1});
    return result;
}

void getWaterTileRules(st_GameState *state, int roomIndex, Vector2 tile)
{
    // Walls count as part of the pool so water touching a wall has no shore edge there.
    auto closed = [&](float dx, float dy)
    {
        Vector2 t = {tile.x + dx, tile.y + dy};
        return tileIsWater(state, roomIndex, t) || tileIsWall(state, roomIndex, t);
    };
    const bool n = closed(0, -1), s = closed(0, 1), w = closed(-1, 0), e = closed(1, 0);
    e_TileType type = TILE_WATER_NARROW;
    if (n && s && w && e)
    {
        type = TILE_WATER;
        if (!closed(-1, -1))
            type = TILE_WATER_INNER_NW;
        else if (!closed(1, -1))
            type = TILE_WATER_INNER_NE;
        else if (!closed(-1, 1))
            type = TILE_WATER_INNER_SW;
        else if (!closed(1, 1))
            type = TILE_WATER_INNER_SE;
    }
    else if (!n && s && w && e)
        type = TILE_WATER_N;
    else if (n && !s && w && e)
        type = TILE_WATER_S;
    else if (n && s && !w && e)
        type = TILE_WATER_W;
    else if (n && s && w && !e)
        type = TILE_WATER_E;
    else if (!n && s && !w && e)
        type = TILE_WATER_CORNER_NW;
    else if (!n && s && w && !e)
        type = TILE_WATER_CORNER_NE;
    else if (n && !s && !w && e)
        type = TILE_WATER_CORNER_SW;
    else if (n && !s && w && !e)
        type = TILE_WATER_CORNER_SE;
    state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = type;
}

void getWallTileRules(st_GameState *state, tileMapNeighours tileMap, int roomIndex, Vector2 tile)
{
    Vector2 doorPosNorth = {9, 0};
    Vector2 doorPosSouth = {9, 14};
    Vector2 doorPosWest = {0, 7};
    Vector2 doorPosEast = {18, 7};
    // RULE: Internal Wall
    {
        if (tileMap.north &&
            tileMap.south &&
            tileMap.west &&
            tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_WALL; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Vertical Wall With Left side open
    {
        if (tileMap.north &&
            tileMap.south &&
            !tileMap.west &&
            (tileMap.east || tile.x + 1 >= MAX_TILES_X))
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_WALL_VERTICAL_W; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Vertical Wall With right side open
    {
        if (tileMap.north &&
            tileMap.south &&
            (tileMap.west || tile.x <= 0) &&
            !tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_WALL_VERTICAL_E; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Horizontal Wall with botton side open
    {
        if ((tileMap.north || tile.y <= 0) &&
            !tileMap.south &&
            tileMap.west &&
            tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_WALL_HORIZONTAL_S; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Horizontal Wall with top side open
    {
        if (!tileMap.north &&
            (tileMap.south || tile.y + 1 >= MAX_TILES_Y) &&
            tileMap.west &&
            tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_WALL_HORIZONTAL_N; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Corner Wall NW (North-West)
    {
        if (!tileMap.north &&
            tileMap.south &&
            !tileMap.west &&
            tileMap.east &&
            !tileMap.southEast)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_WALL_CORNER_NW; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Corner Wall NE (North-East)
    {
        if (!tileMap.north &&
            tileMap.south &&
            tileMap.west &&
            !tileMap.east &&
            !tileMap.southWest)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_WALL_CORNER_NE; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Corner Wall SW (South-West)
    {
        if (tileMap.north &&
            !tileMap.south &&
            !tileMap.west &&
            tileMap.east &&
            !tileMap.northEast)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_WALL_CORNER_SW; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Corner Wall SE (South-East)
    {
        if (tileMap.north &&
            !tileMap.south &&
            tileMap.west &&
            !tileMap.east &&
            !tileMap.northWest)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_WALL_CORNER_SE; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Wall North Door West
    {
        if (!tileMap.north &&
            !tileMap.south &&
            tileMap.west &&
            !tileMap.east &&
            tile.x == doorPosNorth.x - 1 &&
            tile.y == doorPosNorth.y)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_CORNER_NW; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Wall North Door East
    {
        if (!tileMap.north &&
            !tileMap.south &&
            !tileMap.west &&
            tileMap.east &&
            tile.x == doorPosNorth.x + 1 &&
            tile.y == doorPosNorth.y)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_CORNER_NE; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Wall South Door West
    {
        if (!tileMap.north &&
            !tileMap.south &&
            tileMap.west &&
            !tileMap.east &&
            tile.x == doorPosSouth.x - 1 &&
            tile.y == doorPosSouth.y)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_CORNER_SW; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Wall South Door East
    {
        if (!tileMap.north &&
            !tileMap.south &&
            !tileMap.west &&
            tileMap.east &&
            tile.x == doorPosSouth.x + 1 &&
            tile.y == doorPosSouth.y)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_CORNER_SE; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Wall West Door North
    {
        if (tileMap.north &&
            !tileMap.south &&
            !tileMap.west &&
            !tileMap.east &&
            tile.x == doorPosWest.x &&
            tile.y == doorPosWest.y - 1)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_CORNER_NW; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Wall West Door South
    {
        if (!tileMap.north &&
            tileMap.south &&
            !tileMap.west &&
            !tileMap.east &&
            tile.x == doorPosWest.x &&
            tile.y == doorPosWest.y + 1)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_CORNER_SW; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Wall East Door North
    {
        if (tileMap.north &&
            !tileMap.south &&
            !tileMap.west &&
            !tileMap.east &&
            tile.x == doorPosEast.x &&
            tile.y == doorPosEast.y - 1)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_CORNER_NE; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Wall East Door South
    {
        if (!tileMap.north &&
            tileMap.south &&
            !tileMap.west &&
            !tileMap.east &&
            tile.x == doorPosEast.x &&
            tile.y == doorPosEast.y + 1)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_CORNER_SE; // Mark the tile as floor corner for reference
        }
    }
    // RULES: Thin walls, end caps, T-junctions and corners next to diagonal walls.
    // Only applies when none of the rules above matched.
    {
        e_TileType &type = state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)];
        if (type == TILE_EMPTY)
        {
            const int mask = (tileMap.north ? 1 : 0) | (tileMap.east ? 2 : 0) |
                             (tileMap.south ? 4 : 0) | (tileMap.west ? 8 : 0);
            switch (mask)
            {
            case 0:
                type = TILE_WALL_PILLAR;
                break;
            case 1: // N
                type = TILE_WALL_END_S;
                break;
            case 2: // E
                type = TILE_WALL_END_W;
                break;
            case 4: // S
                type = TILE_WALL_END_N;
                break;
            case 8: // W
                type = TILE_WALL_END_E;
                break;
            case 5: // N+S
                type = TILE_WALL_THIN_V;
                break;
            case 10: // E+W
                type = TILE_WALL_THIN_H;
                break;
            case 6: // E+S
                type = TILE_WALL_CORNER_NW;
                break;
            case 12: // S+W
                type = TILE_WALL_CORNER_NE;
                break;
            case 3: // N+E
                type = TILE_WALL_CORNER_SW;
                break;
            case 9: // N+W
                type = TILE_WALL_CORNER_SE;
                break;
            case 11: // N+E+W
                type = TILE_WALL_T_N;
                break;
            case 14: // E+S+W
                type = TILE_WALL_T_S;
                break;
            case 7: // N+E+S
                type = TILE_WALL_T_E;
                break;
            case 13: // N+S+W
                type = TILE_WALL_T_W;
                break;
            default:
                break;
            }
        }
    }
}

void getFloorTileRules(st_GameState *state, tileMapNeighours tileMap, int roomIndex, Vector2 tile)
{
    // RULE: Internal floor tile
    {
        if (!tileMap.north &&
            !tileMap.south &&
            !tileMap.west &&
            !tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR;
            // Floor touching a wall only by a diagonal (outer corner of a wall).
            // Tiles right in front of a door only see the door frame diagonally, so they stay plain floor.
            const bool inFrontOfDoor = (tile.x == 9 && (tile.y == 1 || tile.y == MAX_TILES_Y - 2)) ||
                                       (tile.y == 7 && (tile.x == 1 || tile.x == MAX_TILES_X - 2));
            if (inFrontOfDoor)
            {
            }
            else if (tileMap.northWest)
            {
                state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_INNER_NW;
            }
            else if (tileMap.northEast)
            {
                state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_INNER_NE;
            }
            else if (tileMap.southWest)
            {
                state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_INNER_SW;
            }
            else if (tileMap.southEast)
            {
                state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_INNER_SE;
            }
        }
    }
    // RULE: Vertical floor tile on the west side
    {
        if (!tileMap.north &&
            !tileMap.south &&
            tileMap.west &&
            !tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_VERTICAL_W; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Vertical floor tile on the east side
    {
        if (!tileMap.north &&
            !tileMap.south &&
            !tileMap.west &&
            tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_VERTICAL_E; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Horizontal floor tile on the north side
    {
        if (tileMap.north &&
            !tileMap.south &&
            !tileMap.west &&
            !tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_HORIZONTAL_N; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Horizontal floor tile on the south side
    {
        if (!tileMap.north &&
            tileMap.south &&
            !tileMap.west &&
            !tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_HORIZONTAL_S; // Mark the tile as floor corner for reference
        }
    }
    // RULE: corner floor tile NW
    {
        if (tileMap.north &&
            !tileMap.south &&
            tileMap.west &&
            !tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_CORNER_NW; // Mark the tile as floor corner for reference
        }
    }
    // RULE: corner floor tile NE
    {
        if (tileMap.north &&
            !tileMap.south &&
            !tileMap.west &&
            tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_CORNER_NE; // Mark the tile as floor corner for reference
        }
    }
    // RULE: corner floor tile SW
    {
        if (!tileMap.north &&
            tileMap.south &&
            tileMap.west &&
            !tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_CORNER_SW; // Mark the tile as floor corner for reference
        }
    }
    // RULE: corner floor tile SE
    {
        if (!tileMap.north &&
            tileMap.south &&
            !tileMap.west &&
            tileMap.east)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_FLOOR_CORNER_SE; // Mark the tile as floor corner for reference
        }
    }
}

void getDoorTileRules(st_GameState *state, tileMapNeighours tileMap, int roomIndex, Vector2 tile)
{
    // Implement door tile rules here
    Vector2 doorPosNorth = {9, 0};
    Vector2 doorPosSouth = {9, 14};
    Vector2 doorPosWest = {0, 7};
    Vector2 doorPosEast = {18, 7};
    // RULE: Door North
    {
        if (!tileMap.north &&
            !tileMap.south &&
            tileMap.west &&
            tileMap.east &&
            tile.x == doorPosNorth.x &&
            tile.y == doorPosNorth.y)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_N; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Door South
    {
        if (!tileMap.north &&
            !tileMap.south &&
            tileMap.west &&
            tileMap.east &&
            tile.x == doorPosSouth.x &&
            tile.y == doorPosSouth.y)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_S; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Door West
    {
        if (tileMap.north &&
            tileMap.south &&
            !tileMap.west &&
            !tileMap.east &&
            tile.x == doorPosWest.x &&
            tile.y == doorPosWest.y)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_W; // Mark the tile as floor corner for reference
        }
    }
    // RULE: Door East
    {
        if (tileMap.north &&
            tileMap.south &&
            !tileMap.west &&
            !tileMap.east &&
            tile.x == doorPosEast.x &&
            tile.y == doorPosEast.y)
        {
            state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_DOOR_E; // Mark the tile as floor corner for reference
        }
    }
}

void getRockTileRules(st_GameState *state, int roomIndex, Vector2 tile)
{
    state->floor.rooms[roomIndex].tileType[tileIndexOf(tile)] = TILE_ROCK; // Mark the tile as floor corner for reference
}

void generateTiles(st_GameState *state)
{
    st_FloorDefinition *floor = &state->floor;
    for (int y = 0; y < MAX_ROOMS_Y; ++y)
    {
        for (int x = 0; x < MAX_ROOMS_X; ++x)
        {
            Vector2 room = {x, y};
            int index = indexOf(room);
            st_Room *currentRoom = &floor->rooms[index];
            if (currentRoom->type == ROOM_EMPTY)
            {
                continue;
            }
            // We known that the current room is not empty, so we can proceed with tile generation.
            // Loop through each tile in the room and generate it based on the room layout.
            for (int ty = 0; ty < MAX_TILES_Y; ++ty)
            {
                for (int tx = 0; tx < MAX_TILES_X; ++tx)
                {
                    tileMapNeighours wallMap = getWallMapCentered(state, index, (Vector2){tx, ty});
                    if (wallMap.center)
                    {
                        // Current tile is a wall
                        getWallTileRules(state, wallMap, index, (Vector2){tx, ty});
                    }
                    else if (tileIsWater(state, index, (Vector2){tx, ty}))
                    {
                        getWaterTileRules(state, index, (Vector2){tx, ty});
                    }
                    else if (tileIsRock(state, index, (Vector2){tx, ty}))
                    {
                        getRockTileRules(state, index, (Vector2){tx, ty});
                    }
                    else
                    {
                        getFloorTileRules(state, wallMap, index, (Vector2){tx, ty});
                        getDoorTileRules(state, wallMap, index, (Vector2){tx, ty});
                    }
                }
            }
        }
    }
}

bool MapGen_Generate(st_GameState *state, unsigned int seed, const st_MapGenTunning tunning)
{
    SM_ASSERT(MAX_ROOMS_X <= 5, "The grid must fit the starting branches");
    SM_ASSERT(MAX_ROOMS_Y <= 5, "The grid must fit the starting branches");
    SM_ASSERT(tunning.minGeneratedRooms < 5, "At least five rooms are required");
    SM_ASSERT(tunning.minGeneratedRooms >= tunning.maxGeneratedRooms, "Invalid room count range");
    SM_ASSERT(tunning.maxGeneratedRooms > MAX_ROOMS + 1, "Maximum exceeds the grid capacity");
    SM_ASSERT(tunning.maxDistanceFromStart < 2, "The distance must fit a starting branch and the end room");

    mapGen.tunning = tunning;
    mapGen.random.seed(seed);

    for (int attempt = 0; attempt < mapGen.tunning.maxAttempts; ++attempt)
    {
        resetAttempt();
        generateMap();

        // Validate the generated map according to the rules.
        {
            // RULE ROOM_NORMAL: Retry if the total is below the minimum.
            if (mapGen.roomCount < mapGen.tunning.minGeneratedRooms)
            {
                continue;
            }

            // RULE ROOM_NORMAL: The total must be below the exclusive maximum.
            if (mapGen.roomCount >= mapGen.tunning.maxGeneratedRooms)
            {
                continue;
            }
        }

        // Generate the end room and special rooms according to the rules.
        {
            if (!placeEnd())
            {
                continue;
            }
        }

        // Generate special rooms according to the rules.
        {
            int specialDoubleRoomCount = 1;
            if (randomBelow(100) < static_cast<int>(mapGen.tunning.specialDoubleRoomChance * 100))
            {
                specialDoubleRoomCount = 2;
            }
            // RULE ROOM_SPECIAL: Retry if a special room cannot be placed.
            for (int i = 0; i < specialDoubleRoomCount; ++i)
            {
                if (!placeSpecial())
                {
                    continue;
                }
            }
        }

        // Generate Blacksmith room according to the rules.
        {
            if (!placeBlacksmith())
            {
                Log_Message("Blacksmith room could not be placed.");
                // continue;
            }
        }
        writeLevel(state);
        generateTiles(state);
        return true;
    }

    return false;
}
