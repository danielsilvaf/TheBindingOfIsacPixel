#include "floorGen.h"
#include "enemies.h"
#include "logger.h"
#include "floor.h"
#include "roomDesign.h"
#include <array>
#include <queue>
#include <random>
#include <vector>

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
    ROOM_LAYOUT_EMPTY,
    ROOM_LAYOUT_N,
    ROOM_LAYOUT_S,
    ROOM_LAYOUT_NS,
    ROOM_LAYOUT_E,
    ROOM_LAYOUT_NE,
    ROOM_LAYOUT_SE,
    ROOM_LAYOUT_NSE,
    ROOM_LAYOUT_W,
    ROOM_LAYOUT_NW,
    ROOM_LAYOUT_SW,
    ROOM_LAYOUT_NSW,
    ROOM_LAYOUT_EW,
    ROOM_LAYOUT_NEW,
    ROOM_LAYOUT_SEW,
    ROOM_LAYOUT_NSEW};

struct st_FloorGenerator
{
    std::array<e_RoomType, MAX_ROOMS> rooms{};
    std::array<int, MAX_ROOMS> distances{};
    std::queue<Vector2> pending;
    std::mt19937 random;
    int roomCount = 0;
    int greatestDistance = 0;
    std::vector<Vector2> farthestRooms;
    st_FloorGenTunning tunning;
};

st_FloorGenerator floorGen;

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

int tileIndexOf(Vector2 tile) { return tile.y * MAX_TILES_X + tile.x; }

int indexOf(Vector2 room) { return room.y * MAX_ROOMS_X + room.x; }

Vector2 neighbour(Vector2 room, Vector2 direction) { return {room.x + direction.x, room.y + direction.y}; }

bool isEmptyCell(Vector2 room)
{
    // RULE ROOM_ALL: New rooms must be inside the grid.
    if (!isInsideLimits(room))
    {
        return false;
    }

    // RULE ROOM_ALL: New rooms must use an empty cell.
    if (floorGen.rooms[indexOf(room)] != ROOM_EMPTY)
    {
        return false;
    }

    return true;
}

int randomBelow(int limit) { return std::uniform_int_distribution<int>(0, limit - 1)(floorGen.random); }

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
        if (floorGen.rooms[indexOf(next)] == ROOM_EMPTY)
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
        if (floorGen.rooms[indexOf(next)] == type)
        {
            return true;
        }
    }

    return false;
}

void resetAttempt()
{
    floorGen.rooms.fill(ROOM_EMPTY);
    floorGen.distances.fill(0);
    floorGen.pending = std::queue<Vector2>{};
    floorGen.roomCount = 0;
    floorGen.greatestDistance = 0;
    floorGen.farthestRooms.clear();
}

void addRoom(Vector2 room, e_RoomType type, int distance)
{
    floorGen.rooms[indexOf(room)] = type;
    floorGen.distances[indexOf(room)] = distance;
    ++floorGen.roomCount;

    if (type != ROOM_NORMAL)
    {
        return;
    }

    // RULE ROOM_END: Track all normal rooms at the greatest distance.
    if (distance > floorGen.greatestDistance)
    {
        floorGen.greatestDistance = distance;
        floorGen.farthestRooms.clear();
    }

    if (distance == floorGen.greatestDistance)
    {
        floorGen.farthestRooms.push_back(room);
    }
}

void generateMap()
{
    const Vector2 start = {MAX_ROOMS_X / 2, MAX_ROOMS_Y / 2};

    // RULE ROOM_START: Place the start room at the center.
    addRoom(start, ROOM_START, 0);
    floorGen.pending.push(start);

    // RULE ROOM_NORMAL: Start with n branches adjacent to the start.
    for (Vector2 direction : directions)
    {
        Vector2 branch = {start.x + direction.x, start.y + direction.y};
        if (randomBelow(100) >= 33)
        {
            addRoom(branch, ROOM_NORMAL, 1);
            floorGen.pending.push(branch);
        }
    }

    // RULE ROOM_NORMAL: Reserve slots for the end and special rooms.
    while (!floorGen.pending.empty())
    {
        // RULE ROOM_NORMAL: Stop when the generation limit is reached.
        if (floorGen.roomCount >= floorGen.tunning.maxGeneratedRooms)
        {
            break;
        }

        Vector2 room = floorGen.pending.front();
        floorGen.pending.pop();

        for (Vector2 direction : directions)
        {
            // RULE ROOM_NORMAL: Stop when the generation limit is reached.
            if (floorGen.roomCount >= floorGen.tunning.maxGeneratedRooms)
            {
                break;
            }

            Vector2 next = neighbour(room, direction);

            if (!isEmptyCell(next))
            {
                continue;
            }

            // RULE ROOM_NORMAL: Apply the room placement chance.
            if (randomBelow(100) >= floorGen.tunning.density)
            {
                continue;
            }

            // RULE ROOM_NORMAL: A new room must touch exactly one existing room.
            if (neighbourCount(next) != 1)
            {
                continue;
            }

            // RULE ROOM_NORMAL: The maximum distance from the start is limited.
            if (floorGen.distances[indexOf(room)] >= floorGen.tunning.maxDistanceFromStart)
            {
                continue;
            }

            addRoom(next, ROOM_NORMAL, floorGen.distances[indexOf(room)] + 1);
            floorGen.pending.push(next);
        }
    }
}

bool placeEnd()
{
    std::vector<Vector2> candidates;

    // RULE ROOM_END: Attach the end to a farthest normal room.
    for (Vector2 room : floorGen.farthestRooms)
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
    addRoom(end, ROOM_END, floorGen.greatestDistance + 1);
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
    if (randomBelow(100) >= static_cast<int>(floorGen.tunning.blacksmithRoomChance * 100))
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
    floor->rooms.clear();
    Floor_ReserveRooms(floor, floorGen.roomCount);
    floor->floorSize = {MAX_ROOMS_X, MAX_ROOMS_Y};

    for (int y = 0; y < MAX_ROOMS_Y; ++y)
    {
        for (int x = 0; x < MAX_ROOMS_X; ++x)
        {
            Vector2 room = {x, y};
            int index = indexOf(room);
            e_RoomType type = floorGen.rooms[index];
            if (type == ROOM_EMPTY)
            {
                continue;
            }

            int mask = 0;

            for (int i = 0; i < 4; ++i)
            {
                Vector2 next = neighbour(room, directions[i]);

                if (!isInsideLimits(next) || floorGen.rooms[indexOf(next)] == ROOM_EMPTY)
                {
                    continue;
                }

                mask |= 1 << i;
            }

            st_Room newRoom{};
            newRoom.gridPosition = room;
            newRoom.type = type;
            newRoom.blocked = type == ROOM_SPECIAL || type == ROOM_BLACKSMITH;
            newRoom.layout = layouts[mask];
            Room_SetObjects(&newRoom, GetRoomDesign(newRoom.layout, type));
            Floor_AddRoom(floor, std::move(newRoom));
        }
    }
    Enemies_GenerateFloor(state);
}

bool tileIsWall(st_GameState *state, Vector2 roomGridPosition, Vector2 tile)
{
    for (st_Objects object : Floor_GetRoom(&state->floor, roomGridPosition)->objects)
    {
        if (object.type == OBJECT_WALL)
        {
            if (tile.x >= object.cb.x1 && tile.x <= object.cb.x2 && tile.y >= object.cb.y1 && tile.y <= object.cb.y2)
            {
                return true;
            }
        }
    }
    return false;
}

bool tileIsRock(st_GameState *state, Vector2 roomGridPosition, Vector2 tile)
{
    for (st_Objects object : Floor_GetRoom(&state->floor, roomGridPosition)->objects)
    {
        if (object.type == OBJECT_ROCK && tile.x >= object.cb.x1 && tile.x <= object.cb.x2 && tile.y >= object.cb.y1 && tile.y <= object.cb.y2)
        {
            return true;
        }
    }
    return false;
}

bool tileIsWater(st_GameState *state, Vector2 roomGridPosition, Vector2 tile)
{
    for (st_Objects object : Floor_GetRoom(&state->floor, roomGridPosition)->objects)
    {
        if (object.type == OBJECT_WATER && tile.x >= object.cb.x1 && tile.x <= object.cb.x2 && tile.y >= object.cb.y1 && tile.y <= object.cb.y2)
        {
            return true;
        }
    }
    return false;
}

tileMapNeighours getWallMapCentered(st_GameState *state, Vector2 roomGridPosition, Vector2 tile)
{
    tileMapNeighours result = {false, false, false, false, false};
    result.center = tileIsWall(state, roomGridPosition, tile);
    result.north = tileIsWall(state, roomGridPosition, (Vector2){tile.x, tile.y - 1});
    result.south = tileIsWall(state, roomGridPosition, (Vector2){tile.x, tile.y + 1});
    result.west = tileIsWall(state, roomGridPosition, (Vector2){tile.x - 1, tile.y});
    result.east = tileIsWall(state, roomGridPosition, (Vector2){tile.x + 1, tile.y});
    result.northEast = tileIsWall(state, roomGridPosition, (Vector2){tile.x + 1, tile.y - 1});
    result.northWest = tileIsWall(state, roomGridPosition, (Vector2){tile.x - 1, tile.y - 1});
    result.southEast = tileIsWall(state, roomGridPosition, (Vector2){tile.x + 1, tile.y + 1});
    result.southWest = tileIsWall(state, roomGridPosition, (Vector2){tile.x - 1, tile.y + 1});
    return result;
}

void getWaterTileRules(st_GameState *state, Vector2 roomGridPosition, Vector2 tile)
{
    // Walls count as part of the pool so water touching a wall has no shore edge there.
    auto closed = [&](float dx, float dy)
    {
        Vector2 t = {tile.x + dx, tile.y + dy};
        return tileIsWater(state, roomGridPosition, t) || tileIsWall(state, roomGridPosition, t);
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
    Room_SetTileType(Floor_GetRoom(&state->floor, roomGridPosition), tileIndexOf(tile), type);
}

// Exterior walls are the room border; they are always one tile thick and may have doors.
static void getExteriorWallTileRules(st_GameState *state, tileMapNeighours tileMap, Vector2 roomGridPosition, Vector2 tile)
{
    const int lastX = MAX_TILES_X - 1;
    const int lastY = MAX_TILES_Y - 1;
    const int x = (int)tile.x;
    const int y = (int)tile.y;
    e_TileType type = TILE_EMPTY;

    if (x == 0 && y == 0)
        type = TILE_WALL_EXT_CORNER_NW;
    else if (x == lastX && y == 0)
        type = TILE_WALL_EXT_CORNER_NE;
    else if (x == 0 && y == lastY)
        type = TILE_WALL_EXT_CORNER_SW;
    else if (x == lastX && y == lastY)
        type = TILE_WALL_EXT_CORNER_SE;
    else if (y == 0)
        type = TILE_WALL_EXT_HORIZONTAL_S;
    else if (y == lastY)
        type = TILE_WALL_EXT_HORIZONTAL_N;
    else if (x == 0)
        type = TILE_WALL_EXT_VERTICAL_E;
    else if (x == lastX)
        type = TILE_WALL_EXT_VERTICAL_W;

    Room_SetTileType(Floor_GetRoom(&state->floor, roomGridPosition), tileIndexOf(tile), type);
}

// Interior walls are always one tile thick, so the shape only depends on the four wall neighbours.
static void getInteriorWallTileRules(st_GameState *state, tileMapNeighours tileMap, Vector2 roomGridPosition, Vector2 tile)
{
    const int mask = (tileMap.north ? 1 : 0) | (tileMap.east ? 2 : 0) | (tileMap.south ? 4 : 0) | (tileMap.west ? 8 : 0);
    // Indexed by mask (N=1, E=2, S=4, W=8). The INNER_* corners are named after the diagonal that
    // is floor.
    static const e_TileType types[16] = {
        TILE_WALL_INT_PILLAR,     // none
        TILE_WALL_INT_END_S,      // N
        TILE_WALL_INT_END_W,      // E
        TILE_WALL_INT_CORNER_SW,  // N+E
        TILE_WALL_INT_END_N,      // S
        TILE_WALL_INT_VERTICAL,   // N+S
        TILE_WALL_INT_CORNER_NW,  // E+S
        TILE_WALL_INT_T_W,        // N+E+S (free W)
        TILE_WALL_INT_END_E,      // W
        TILE_WALL_INT_CORNER_SE,  // N+W
        TILE_WALL_INT_HORIZONTAL, // E+W
        TILE_WALL_INT_T_S,        // N+E+W (free S)
        TILE_WALL_INT_CORNER_NE,  // S+W
        TILE_WALL_INT_T_E,        // N+S+W (free E)
        TILE_WALL_INT_T_N,        // E+S+W (free N)
        TILE_WALL_INT_CROSS};     // all
    Room_SetTileType(Floor_GetRoom(&state->floor, roomGridPosition), tileIndexOf(tile), types[mask]);
}

void getWallTileRules(st_GameState *state, tileMapNeighours tileMap, Vector2 roomGridPosition, Vector2 tile)
{
    const bool isExterior = tile.x == 0 || tile.y == 0 || tile.x == MAX_TILES_X - 1 || tile.y == MAX_TILES_Y - 1;
    if (isExterior)
    {
        getExteriorWallTileRules(state, tileMap, roomGridPosition, tile);
    }
    else
    {
        getInteriorWallTileRules(state, tileMap, roomGridPosition, tile);
    }
}

void getFloorTileRules(st_GameState *state, tileMapNeighours, Vector2 roomGridPosition, Vector2 tile) { Room_SetTileType(Floor_GetRoom(&state->floor, roomGridPosition), tileIndexOf(tile), TILE_FLOOR); }

void getDoorTileRules(st_GameState *state, tileMapNeighours tileMap, Vector2 roomGridPosition, Vector2 tile)
{
    // Implement door tile rules here
    Vector2 doorPosNorth = {9, 0};
    Vector2 doorPosSouth = {9, 14};
    Vector2 doorPosWest = {0, 7};
    Vector2 doorPosEast = {18, 7};
    // RULE: Door North
    {
        if (!tileMap.north && !tileMap.south && tileMap.west && tileMap.east && tile.x == doorPosNorth.x && tile.y == doorPosNorth.y)
        {
            Room_SetTileType(Floor_GetRoom(&state->floor, roomGridPosition), tileIndexOf(tile),
                                                                TILE_DOOR_N); // Mark the tile as floor corner for reference
        }
    }
    // RULE: Door South
    {
        if (!tileMap.north && !tileMap.south && tileMap.west && tileMap.east && tile.x == doorPosSouth.x && tile.y == doorPosSouth.y)
        {
            Room_SetTileType(Floor_GetRoom(&state->floor, roomGridPosition), tileIndexOf(tile),
                                                                TILE_DOOR_S); // Mark the tile as floor corner for reference
        }
    }
    // RULE: Door West
    {
        if (tileMap.north && tileMap.south && !tileMap.west && !tileMap.east && tile.x == doorPosWest.x && tile.y == doorPosWest.y)
        {
            Room_SetTileType(Floor_GetRoom(&state->floor, roomGridPosition), tileIndexOf(tile),
                                                                TILE_DOOR_W); // Mark the tile as floor corner for reference
        }
    }
    // RULE: Door East
    {
        if (tileMap.north && tileMap.south && !tileMap.west && !tileMap.east && tile.x == doorPosEast.x && tile.y == doorPosEast.y)
        {
            Room_SetTileType(Floor_GetRoom(&state->floor, roomGridPosition), tileIndexOf(tile),
                                                                TILE_DOOR_E); // Mark the tile as floor corner for reference
        }
    }
}

void getRockTileRules(st_GameState *state, Vector2 roomGridPosition, Vector2 tile)
{
    Room_SetTileType(Floor_GetRoom(&state->floor, roomGridPosition), tileIndexOf(tile), TILE_ROCK); // Mark the tile as floor corner for reference
}

void generateTiles(st_GameState *state)
{
    st_FloorDefinition *floor = &state->floor;
    for (int y = 0; y < MAX_ROOMS_Y; ++y)
    {
        for (int x = 0; x < MAX_ROOMS_X; ++x)
        {
            Vector2 room = {x, y};
            st_Room *currentRoom = Floor_GetRoom(floor, room);
            if (currentRoom == nullptr)
            {
                continue;
            }
            // We known that the current room is not empty, so we can proceed with tile generation.
            // Loop through each tile in the room and generate it based on the room layout.
            for (int ty = 0; ty < MAX_TILES_Y; ++ty)
            {
                for (int tx = 0; tx < MAX_TILES_X; ++tx)
                {
                    tileMapNeighours wallMap = getWallMapCentered(state, room, (Vector2){tx, ty});
                    if (wallMap.center)
                    {
                        // Current tile is a wall
                        getWallTileRules(state, wallMap, room, (Vector2){tx, ty});
                    }
                    else if (tileIsWater(state, room, (Vector2){tx, ty}))
                    {
                        getWaterTileRules(state, room, (Vector2){tx, ty});
                    }
                    else if (tileIsRock(state, room, (Vector2){tx, ty}))
                    {
                        getRockTileRules(state, room, (Vector2){tx, ty});
                    }
                    else
                    {
                        getFloorTileRules(state, wallMap, room, (Vector2){tx, ty});
                        getDoorTileRules(state, wallMap, room, (Vector2){tx, ty});
                    }
                }
            }
        }
    }
}

bool FloorGen_Generate(st_GameState *state, unsigned int seed, const st_FloorGenTunning tunning)
{
    SM_ASSERT(MAX_ROOMS_X <= 5, "The grid must fit the starting branches");
    SM_ASSERT(MAX_ROOMS_Y <= 5, "The grid must fit the starting branches");
    SM_ASSERT(tunning.minGeneratedRooms < 5, "At least five rooms are required");
    SM_ASSERT(tunning.minGeneratedRooms >= tunning.maxGeneratedRooms, "Invalid room count range");
    SM_ASSERT(tunning.maxGeneratedRooms > MAX_ROOMS + 1, "Maximum exceeds the grid capacity");
    SM_ASSERT(tunning.maxDistanceFromStart < 2, "The distance must fit a starting branch and the end room");

    floorGen.tunning = tunning;
    floorGen.random.seed(seed);

    for (int attempt = 0; attempt < floorGen.tunning.maxAttempts; ++attempt)
    {
        resetAttempt();
        generateMap();

        // Validate the generated map according to the rules.
        {
            // RULE ROOM_NORMAL: Retry if the total is below the minimum.
            if (floorGen.roomCount < floorGen.tunning.minGeneratedRooms)
            {
                continue;
            }

            // RULE ROOM_NORMAL: The total must be below the exclusive maximum.
            if (floorGen.roomCount >= floorGen.tunning.maxGeneratedRooms)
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
            if (randomBelow(100) < static_cast<int>(floorGen.tunning.specialDoubleRoomChance * 100))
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
        if (floorGen.roomCount > MAX_ROOMS_PER_FLOOR)
        {
            continue;
        }
        writeLevel(state);
        generateTiles(state);
        return true;
    }

    return false;
}
