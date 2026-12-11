#include "mapGen.h"

#include <array>
#include <queue>
#include <random>
#include <vector>
#include "logger.h"
#include "map.h"

constexpr Vector2 directions[] = {
    {0, -1}, // North
    {0, 1},  // South
    {1, 0},  // East
    {-1, 0}  // West
};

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
        }
    }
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
                    int tileIndex = ty * MAX_TILES_X + tx;
                    // Check if tile is inside of bounding box for room layout. If so we kown that is a wall
                    if (tx == 0 || tx == MAX_TILES_X - 1 || ty == 0 || ty == MAX_TILES_Y - 1)
                    {
                        // We known this tile is a wall. Need to check if it is a external corner,
                        // internal corner, or just a regular wall by searching the neighboring tiles.

                        currentRoom->tileType[tileIndex] = TILE_WALL;
                        continue;
                    }

                    // Here you can set the tile type based on the room layout or other criteria.
                    // currentRoom->tileType[tileIndex] = TILE_FLOOR; // Example: set all tiles to floor.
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
        generateTiles(state);
        writeLevel(state);
        return true;
    }

    return false;
}
