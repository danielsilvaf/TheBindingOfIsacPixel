#include "enemies.h"
#include "enemiesDesign.h"
#include "floor/floor.h"
#include "floor/room.h"
#include "hero/hero.h"
#include "logger.h"
#include "raymath.h"
#include "renderer.h"
#include "support/random.h"
#include "support/support.h"

static e_EnemyType ChooseEnemyType(st_GameState *state, std::mt19937 &random);
static int ChooseEnemyCount(st_GameState *state, std::mt19937 &random);
static bool
ChooseEnemyPosition(const st_Room *room, Vector2 heroPos, st_Enemy &enemy, std::mt19937 &random);
static void generateRoom(st_GameState *state, int roomIndex, std::mt19937 &random);
st_Enemy CreateEnemyDefault(e_EnemyType type);

// Order must match the directional values in e_EnemyFlowDirection.
static constexpr struct
{
    int x;
    int y;
    e_EnemyFlowDirection reverse;
} directions[] = {
    {0, -1, ENEMIES_FLOW_SOUTH},
    {0, 1, ENEMIES_FLOW_NORTH},
    {1, 0, ENEMIES_FLOW_WEST},
    {-1, 0, ENEMIES_FLOW_EAST},
    {1, 1, ENEMIES_FLOW_NORTH_WEST},
    {-1, 1, ENEMIES_FLOW_NORTH_EAST},
    {1, -1, ENEMIES_FLOW_SOUTH_WEST},
    {-1, -1, ENEMIES_FLOW_SOUTH_EAST}};

Vector2 Enemies_GetFlowDirection(e_EnemyFlowDirection flow)
{
    const int directionIndex = (flow & ~ENEMIES_FLOW_BLOCKED) - ENEMIES_FLOW_NORTH;
    if (directionIndex >= 0 &&
        directionIndex < static_cast<int>(sizeof(directions) / sizeof(directions[0])))
    {
        const auto &direction = directions[directionIndex];
        return {static_cast<float>(direction.x), static_cast<float>(direction.y)};
    }
    return {0, 0};
}

static bool EnemyCanMoveTo(const st_Room *room, Vector2 proposedPosition, const st_Enemy &enemy)
{
    const Rectangle bounds = BoundsFromCenter(proposedPosition, enemy.def.size);
    return Room_CheckCollision(room, bounds, ROOM_COLLISION_CHECK_SOLID_OBJECTS, &enemy) == -1 &&
           Room_CheckCollision(room, bounds, ROOM_COLLISION_CHECK_ENEMIES, &enemy) == -1;
}

void Enemies_Init(st_GameState *state) {}

void Enemies_Update(st_GameState *state)
{
    const Vector2 currentRoom = state->saveData.hero.posInFloor;
    st_Room *room = Floor_GetRoom(&state->saveData.floor, currentRoom);
    for (st_Enemy &enemy : room->enemies.enemies)
    {
        switch (enemy.state)
        {
        case ENEMY_STATE_IDLE:
            break;
        case ENEMY_STATE_WALK:
        {
            const Vector2 currentEnemyPos = enemy.centerPos;
            const Vector2 tile = {
                static_cast<float>(currentEnemyPos.x / TILE_SIZE),
                static_cast<float>(currentEnemyPos.y / TILE_SIZE)};
            if (currentEnemyPos.x < 0 || currentEnemyPos.y < 0 || tile.x >= MAX_TILES_X ||
                tile.y >= MAX_TILES_Y)
            {
                SM_WARNING("Enemy outside the room cannot follow the flow field");
                continue;
            }
            const int currentEnemyTileIndex =
                static_cast<int>(tile.x) + static_cast<int>(tile.y) * MAX_TILES_X;

            Vector2 bestDirection = {0, 0};
            // Check if the current enemy is in range for attacking the hero
            {
                const Vector2 heroPos = state->saveData.hero.centerPosInRoom;
                if (Vector2Distance(currentEnemyPos, heroPos) <= enemy.def.attackRange &&
                    Vector2Distance(currentEnemyPos, heroPos) >= enemy.def.minRange)
                {
                    // TODO: attack
                    // enemy.state = ENEMY_STATE_ATTACK;
                    continue;
                }

                // if the enemy is less than the minimum range, it should move back
                if (Vector2Distance(currentEnemyPos, heroPos) < enemy.def.minRange)
                {
                    // calculate the normalized direction vector away from the hero
                    bestDirection.x = currentEnemyPos.x - heroPos.x;
                    bestDirection.y = currentEnemyPos.y - heroPos.y;
                    bestDirection = Vector2Normalize(bestDirection);
                }
            }

            // If bestDirection is still {0, 0}, use the flow field direction
            {
                if (bestDirection.x == 0 && bestDirection.y == 0)
                {
                    bestDirection = Vector2Normalize(Enemies_GetFlowDirection(
                        state->runtime.enemiesFlowField[currentEnemyTileIndex]));
                }
            }

            const float movingAmmount = enemy.def.velocity * state->runtime.dt;

            // Test on X axis
            {
                Vector2 proposedPos = {
                    enemy.centerPos.x + bestDirection.x * movingAmmount,
                    enemy.centerPos.y};
                if (bestDirection.x != 0 && EnemyCanMoveTo(room, proposedPos, enemy))
                {
                    enemy.centerPos.x = proposedPos.x;
                    enemy.boundingBox = BoundsFromCenter(enemy.centerPos, enemy.def.size);
                }
            }

            // Test on Y Axis
            {
                Vector2 proposedPos = {
                    enemy.centerPos.x,
                    enemy.centerPos.y + bestDirection.y * movingAmmount};
                if (bestDirection.y != 0 && EnemyCanMoveTo(room, proposedPos, enemy))
                {
                    enemy.centerPos.y = proposedPos.y;
                }
                enemy.boundingBox = BoundsFromCenter(enemy.centerPos, enemy.def.size);
            }
        }
        break;
        case ENEMY_STATE_ATTACK:
            continue;
        }
    }
}

void Enemies_Render(st_GameState *state)
{
    const Vector2 currentRoom = state->saveData.hero.posInFloor;
    st_Room *room = Floor_GetRoom(&state->saveData.floor, currentRoom);
    for (const st_Enemy &enemy : room->enemies.enemies)
    {
        SpriteID sprite = SPRITE_NONE;
        switch (enemy.state)
        {
        case ENEMY_STATE_IDLE:
            sprite = enemy.def.idle;
            break;
        case ENEMY_STATE_ATTACK:
            sprite = enemy.def.attack;
            break;
        case ENEMY_STATE_DEAD:
            sprite = enemy.def.death;
            break;
        case ENEMY_STATE_HURT:
            sprite = enemy.def.hurt;
            break;
        case ENEMY_STATE_WALK:
            sprite = enemy.def.walk;
            break;
        default:
            break;
        }
        if (sprite != SPRITE_NONE)
        {
            // Check if sprite requires flip based on enemy direction
            bool flipH = false;
            if (enemy.centerPos.x > state->saveData.hero.centerPosInRoom.x)
            {
                flipH = true;
            }
            st_rSpriteOptions options = rdSpriteOptionsDefault();
            options.flipH = flipH;
            rdAddSprite(
                LAYER_OBJECTS_TOP,
                sprite,
                {enemy.boundingBox.x, enemy.boundingBox.y},
                options);
            // Draw hitbox for debugging
            if (state->runtime.debugEnabled)
            {
                rdAddRect(LAYER_OBJECTS_TOP, enemy.boundingBox, {.color = YELLOW, .filled = false});
            }
        }
        else
        {
            // TODO: remove later. Just for the enemies that don't have sprites
            rdAddRect(LAYER_OBJECTS_TOP, enemy.boundingBox, {.color = RED, .filled = true});
        }
    }
}

static void generateRoom(st_GameState *state, int roomIndex, std::mt19937 &random)
{
    st_Room *room = Floor_GetRoom(&state->saveData.floor, roomIndex);
    SM_ASSERT(!room, "Cannot generate enemies for an invalid room");
    room->enemies.enemies.clear();
    switch (room->type)
    {
    case ROOM_START:
        // Spawn enemies for start room
        break;
    case ROOM_NORMAL:
        // Spawn enemies for normal room
        {
            const int enemyCount = ChooseEnemyCount(state, random);
            const e_EnemyType enemyType = ChooseEnemyType(state, random);
            Log_Message(
                "Spawning %d enemies of type %d for room %d",
                enemyCount,
                enemyType,
                roomIndex);
            for (int i = 0; i < enemyCount; i++)
            {
                st_Enemy enemy = CreateEnemyDefault(enemyType);
                if (!ChooseEnemyPosition(room, state->saveData.hero.centerPosInRoom, enemy, random))
                {
                    SM_WARNING("Could not find a valid enemy spawn position in room %d", roomIndex);
                    break;
                }
                enemy.boundingBox = BoundsFromCenter(enemy.centerPos, enemy.def.size);
                Enemies_AddEnemy(state, std::move(enemy), roomIndex);
            }
        }
        break;
    case ROOM_END:
        // Spawn enemies for boss room
        break;
    case ROOM_SPECIAL:
        // Spawn enemies for special room
        break;
    case ROOM_BLACKSMITH:
        // Spawn enemies for blacksmith room
        break;
    default:
        break;
    }
}

static e_EnemyType ChooseEnemyType(st_GameState *state, std::mt19937 &random)
{
    const st_EnemyFloorDef &floorDef = ENEMY_FLOOR_DEF_LIST[state->saveData.floor.level];
    return static_cast<e_EnemyType>(
        RandomIntInclusive(random, floorDef.minEnemyLevel, floorDef.maxEnemyLevel));
}

static int ChooseEnemyCount(st_GameState *state, std::mt19937 &random)
{
    const st_EnemyFloorDef &floorDef = ENEMY_FLOOR_DEF_LIST[state->saveData.floor.level];
    return RandomIntInclusive(random, floorDef.minEnemyCountPerRoom, floorDef.maxEnemyCountPerRoom);
}

static bool
ChooseEnemyPosition(const st_Room *room, Vector2 heroPos, st_Enemy &enemy, std::mt19937 &random)
{
    if (enemy.def.size.x <= 0 || enemy.def.size.y <= 0 || enemy.def.size.x > ROOM_SIZE_X ||
        enemy.def.size.y > ROOM_SIZE_Y)
    {
        return false;
    }

    const int maxAttempts = 100;
    for (int attempts = 0; attempts < maxAttempts; ++attempts)
    {
        const Vector2 topLeft = {
            static_cast<float>(
                RandomIntInclusive(random, 0, static_cast<int>(ROOM_SIZE_X - enemy.def.size.x))),
            static_cast<float>(
                RandomIntInclusive(random, 0, static_cast<int>(ROOM_SIZE_Y - enemy.def.size.y)))};
        const Vector2 centerPos = {
            topLeft.x + enemy.def.size.x / 2.0f,
            topLeft.y + enemy.def.size.y / 2.0f};
        if (Vector2Distance(centerPos, heroPos) < MIN_DISTANCE_TO_HERO)
        {
            continue;
        }

        const Rectangle enemyBounds = BoundsFromCenter(centerPos, enemy.def.size);
        if (Room_CheckCollision(room, enemyBounds, ROOM_COLLISION_CHECK_SOLID_OBJECTS) == -1 &&
            Room_CheckCollision(room, enemyBounds, ROOM_COLLISION_CHECK_ENEMIES) == -1)
        {
            enemy.centerPos = centerPos;
            return true;
        }
    }
    return false;
}

void Enemies_GenerateEnemies2Floor(st_GameState *state, std::mt19937 &random)
{
    const int numberOfRooms = state->saveData.floor.rooms.size();
    for (int i = 0; i < numberOfRooms; i++)
    {
        generateRoom(state, i, random);
    }
}

void Enemies_AddEnemy(st_GameState *state, st_Enemy enemie, int roomIndex)
{
    st_Room *room = Floor_GetRoom(&state->saveData.floor, roomIndex);
    SM_ASSERT(!room, "Cannot add an enemy to an invalid room");
    SM_ASSERT(room->enemies.enemies.size() >= MAX_ENEMIES_PER_ROOM, "Failed to add enemy to room");
    room->enemies.enemies.push_back(std::move(enemie));
}

int Enemies_GetEnemiesCount(st_GameState *state)
{
    st_Room *room = Floor_GetRoom(&state->saveData.floor, Floor_GetCurrentRoomIndex(state));
    if (room)
    {
        return room->enemies.enemies.size();
    }
    return 0;
}

st_Enemy *Enemies_GetEnemy(st_GameState *state, size_t index)
{
    st_Room *room = Floor_GetRoom(&state->saveData.floor, Floor_GetCurrentRoomIndex(state));
    if (room)
    {
        st_Enemies &enemies = room->enemies;
        if (index < enemies.enemies.size())
        {
            return &enemies.enemies[index];
        }
    }
    return nullptr;
}

void Enemies_ClearEnemies(st_GameState *state)
{
    const int numberOfRooms = state->saveData.floor.rooms.size();
    for (int i = 0; i < numberOfRooms; i++)
    {
        st_Room *room = Floor_GetRoom(&state->saveData.floor, i);
        if (room)
        {
            room->enemies.enemies.clear();
        }
    }
}

void Enemies_ClearAllRooms(st_GameState *state)
{
    const int numberOfRooms = state->saveData.floor.rooms.size();
    for (int i = 0; i < numberOfRooms; i++)
    {
        Enemies_ClearRoom(state, i);
    }
}

void Enemies_ClearCurrentRoom(st_GameState *state)
{
    Enemies_ClearRoom(state, Floor_GetCurrentRoomIndex(state));
}

void Enemies_ClearRoom(st_GameState *state, int roomIndex)
{
    st_Room *room = Floor_GetRoom(&state->saveData.floor, roomIndex);
    if (room)
    {
        room->enemies.enemies.clear();
    }
}

st_Enemy CreateEnemyDefault(e_EnemyType type)
{
    st_EnemyDef def = ENEMY_DEF_LIST[type];
    st_Enemy enemy{};
    enemy.type = type;
    enemy.def = def;
    // TODO: later change to idle
    enemy.state = ENEMY_STATE_WALK;
    return enemy;
}

void Enemies_RecalculateFlowField(st_GameState *state)
{
    int scores[MAX_TILES];
    for (int i = 0; i < MAX_TILES; i++)
    {
        state->runtime.enemiesFlowField[i] = ENEMIES_FLOW_UNREACHABLE;
        scores[i] = -1;
    }

    const Vector2 heroPos = state->saveData.hero.centerPosInRoom;
    if (heroPos.x < 0 || heroPos.y < 0 || heroPos.x >= ROOM_SIZE_X || heroPos.y >= ROOM_SIZE_Y)
    {
        SM_ERROR("Cannot calculate flow field: hero is outside the room");
        return;
    }

    const st_Room *room = Floor_GetRoom(&state->saveData.floor, state->saveData.hero.posInFloor);
    if (!room)
    {
        SM_ERROR("Cannot calculate flow field: hero is in an invalid room");
        return;
    }

    for (const st_Objects &object : room->objects)
    {
        const Rectangle bounds = object.tileBounds;
        if (bounds.x < 0 || bounds.y < 0 || bounds.width <= 0 || bounds.height <= 0 ||
            bounds.x + bounds.width > MAX_TILES_X || bounds.y + bounds.height > MAX_TILES_Y ||
            bounds.x != static_cast<int>(bounds.x) || bounds.y != static_cast<int>(bounds.y) ||
            bounds.width != static_cast<int>(bounds.width) ||
            bounds.height != static_cast<int>(bounds.height))
        {
            SM_ERROR("Cannot calculate flow field: object is outside the room");
            return;
        }
        for (int y = static_cast<int>(bounds.y); y < static_cast<int>(bounds.y + bounds.height);
             ++y)
        {
            for (int x = static_cast<int>(bounds.x); x < static_cast<int>(bounds.x + bounds.width);
                 ++x)
            {
                state->runtime.enemiesFlowField[y * MAX_TILES_X + x] = ENEMIES_FLOW_BLOCKED;
                scores[y * MAX_TILES_X + x] = MAX_TILES;
            }
        }
    }

    const int heroX = static_cast<int>(heroPos.x / TILE_SIZE);
    const int heroY = static_cast<int>(heroPos.y / TILE_SIZE);
    const int heroTileIndex = heroY * MAX_TILES_X + heroX;
    if (state->runtime.enemiesFlowField[heroTileIndex] == ENEMIES_FLOW_BLOCKED)
    {
        SM_WARNING("Cannot calculate flow field: hero is on a blocked tile");
        return;
    }

    int pending[MAX_TILES];
    int head = 0;
    int tail = 0;
    state->runtime.enemiesFlowField[heroTileIndex] = ENEMIES_FLOW_TARGET;
    scores[heroTileIndex] = 0;
    pending[tail++] = heroTileIndex;
    while (head < tail)
    {
        const int tileIndex = pending[head++];
        const int x = tileIndex % MAX_TILES_X;
        const int y = tileIndex / MAX_TILES_X;
        const int score = scores[tileIndex];
        for (size_t i = 0; i < sizeof(directions) / sizeof(directions[0]); ++i)
        {
            const auto &direction = directions[i];
            const int nextX = x + direction.x;
            const int nextY = y + direction.y;
            if (nextX < 0 || nextY < 0 || nextX >= MAX_TILES_X || nextY >= MAX_TILES_Y)
            {
                continue;
            }
            const int nextIndex = nextY * MAX_TILES_X + nextX;
            const int nextScore = scores[nextIndex];
            const e_EnemyFlowDirection reverse = direction.reverse;
            if (nextScore == -1)
            {
                scores[nextIndex] = score + 1;
                state->runtime.enemiesFlowField[nextIndex] = reverse;
                pending[tail++] = nextIndex;
            }
            else if (state->runtime.enemiesFlowField[nextIndex] & ENEMIES_FLOW_BLOCKED)
            {
                // Blocked tiles keep an escape direction but are never queued.
                const int previous =
                    state->runtime.enemiesFlowField[nextIndex] & ~ENEMIES_FLOW_BLOCKED;
                if (score < nextScore || (score == nextScore && reverse < previous))
                {
                    scores[nextIndex] = score;
                    state->runtime.enemiesFlowField[nextIndex] =
                        static_cast<e_EnemyFlowDirection>(ENEMIES_FLOW_BLOCKED | reverse);
                }
            }
            // Equal-length paths use the original direction priority.
            else if (nextScore == score + 1 && reverse < state->runtime.enemiesFlowField[nextIndex])
                state->runtime.enemiesFlowField[nextIndex] = reverse;
        }
    }
}
