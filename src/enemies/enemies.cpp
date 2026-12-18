#include "enemies.h"
#include "enemies/pathFinding/pathFinding.h"
#include "enemiesDesign.h"
#include "floor/floor.h"
#include "floor/room.h"
#include "hero/hero.h"
#include "logger.h"
#include "profiler.h"
#include "raymath.h"
#include "renderer.h"
#include "support/random.h"
#include "support/support.h"

static e_EnemyType ChooseEnemyType(st_GameState *state, std::mt19937 &random);
static int ChooseEnemyCount(st_GameState *state, std::mt19937 &random);
static bool ChooseEnemyPosition(const st_Room *room, Vector2 heroPos, st_Enemy &enemy, std::mt19937 &random);
static void generateRoom(st_GameState *state, int roomIndex, std::mt19937 &random);
st_Enemy CreateEnemyDefault(e_EnemyType type);
static unsigned long long GenerateUniqueID();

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


    for (int i = 0; i < room->enemies.enemies.size(); ++i)
    {
        st_Enemy &enemy = room->enemies.enemies[i];
        EnemyPath_Compute(state, enemy, i);

        switch (enemy.state)
        {
        case ENEMY_STATE_IDLE:
            break;

        case ENEMY_STATE_WALK:
        {
            // TODO: Implement enemy movement logic based on pathfinding direction.
        }
        break;

        case ENEMY_STATE_ATTACK:
            break;
        }
        // update bounding box based on new center position
        enemy.boundingBox.x = enemy.centerPos.x - enemy.boundingBox.width / 2.0f;
        enemy.boundingBox.y = enemy.centerPos.y - enemy.boundingBox.height / 2.0f;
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
            rdAddSprite(LAYER_OBJECTS_TOP, sprite, {enemy.boundingBox.x, enemy.boundingBox.y}, options);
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

    if (state->runtime.debugEnabled && room->enemies.enemies.size() > 0)
    {
        _ScopeTimer frameTimer = _profiler_start("EnemyPath_Render");
        EnemyPath_Render(state);
        _profiler_stop(&frameTimer);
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
            Log_Message("Spawning %d enemies of type %d for room %d", enemyCount, enemyType, roomIndex);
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
    return static_cast<e_EnemyType>(RandomIntInclusive(random, floorDef.minEnemyLevel, floorDef.maxEnemyLevel));
}

static int ChooseEnemyCount(st_GameState *state, std::mt19937 &random)
{
    const st_EnemyFloorDef &floorDef = ENEMY_FLOOR_DEF_LIST[state->saveData.floor.level];
    return RandomIntInclusive(random, floorDef.minEnemyCountPerRoom, floorDef.maxEnemyCountPerRoom);
}

static bool ChooseEnemyPosition(const st_Room *room, Vector2 heroPos, st_Enemy &enemy, std::mt19937 &random)
{
    if (enemy.def.size.x <= 0 || enemy.def.size.y <= 0 || enemy.def.size.x > ROOM_SIZE_X || enemy.def.size.y > ROOM_SIZE_Y)
    {
        return false;
    }

    const int maxAttempts = 100;
    for (int attempts = 0; attempts < maxAttempts; ++attempts)
    {
        const Vector2 topLeft = {
            static_cast<float>(RandomIntInclusive(random, 0, static_cast<int>(ROOM_SIZE_X - enemy.def.size.x))),
            static_cast<float>(RandomIntInclusive(random, 0, static_cast<int>(ROOM_SIZE_Y - enemy.def.size.y)))};
        const Vector2 centerPos = {topLeft.x + enemy.def.size.x / 2.0f, topLeft.y + enemy.def.size.y / 2.0f};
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

void Enemies_ClearCurrentRoom(st_GameState *state) { Enemies_ClearRoom(state, Floor_GetCurrentRoomIndex(state)); }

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
    enemy.id = GenerateUniqueID();
    enemy.type = type;
    enemy.def = def;
    // TODO: later change to idle
    enemy.state = ENEMY_STATE_WALK;
    return enemy;
}

static unsigned long long GenerateUniqueID()
{
    static unsigned long long currentID = 0;
    return ++currentID;
}
