#include "enemies.h"
#include "enemiesDesign.h"
#include "floor/floor.h"
#include "hero/hero.h"
#include "logger.h"
#include "raymath.h"
#include "renderer.h"

static e_EnemyType ChooseEnemyType(st_GameState *state);
static int ChooseEnemyCount(st_GameState *state);
static bool ChooseEnemyPosition(const st_Room *room, Vector2 heroPos, st_Enemy &enemy);
static void generateRoom(st_GameState *state, int roomIndex);
st_Enemy CreateEnemyDefault(e_EnemyType type);

void Enemies_Init(st_GameState *state) {}

void Enemies_Update(st_GameState *state)
{
    const Vector2 currentRoom = state->hero.posInFloor;
    st_Room *room = Floor_GetRoom(&state->floor, currentRoom);
    for (st_Enemy &enemy : room->enemies.enemies)
    {
        // Update enemy collision box
        enemy.collisionBox = {enemy.pos.x, enemy.pos.y, enemy.def.size.x, enemy.def.size.y};
    }
}

void Enemies_Render(st_GameState *state)
{
    const Vector2 currentRoom = state->hero.posInFloor;
    st_Room *room = Floor_GetRoom(&state->floor, currentRoom);
    for (const st_Enemy &enemy : room->enemies.enemies)
    {
        Color enemyColor = RED;
        switch (enemy.type)
        {
        case ENEMY_BASIC:
            enemyColor = RED;
            break;
        case ENEMY_FAST:
            enemyColor = BLUE;
            break;
        default:
            break;
        }

        rdAddRect(LAYER_OBJECTS_TOP, enemy.collisionBox, {.color = enemyColor, .filled = true});
    }
}

static void generateRoom(st_GameState *state, int roomIndex)
{
    st_Room *room = Floor_GetRoom(&state->floor, roomIndex);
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
            const int enemyCount = ChooseEnemyCount(state);
            const e_EnemyType enemyType = ChooseEnemyType(state);
            Log_Message("Spawning %d enemies of type %d for room %d", enemyCount, enemyType, roomIndex);
            for (int i = 0; i < enemyCount; i++)
            {
                st_Enemy enemy = CreateEnemyDefault(enemyType);
                if (!ChooseEnemyPosition(room, state->hero.posInRoom, enemy))
                {
                    SM_WARNING("Could not find a valid enemy spawn position in room %d", roomIndex);
                    break;
                }
                enemy.collisionBox = {enemy.pos.x, enemy.pos.y, enemy.def.size.x, enemy.def.size.y};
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

static e_EnemyType ChooseEnemyType(st_GameState *state)
{
    const st_EnemyFloorDef &floorDef = ENEMY_FLOOR_DEF_LIST[state->floor.level];
    return (e_EnemyType)GetRandomValue(floorDef.minEnemyLevel, floorDef.maxEnemyLevel);
}

static int ChooseEnemyCount(st_GameState *state)
{
    const st_EnemyFloorDef &floorDef = ENEMY_FLOOR_DEF_LIST[state->floor.level];
    return GetRandomValue(floorDef.minEnemyCountPerRoom, floorDef.maxEnemyCountPerRoom);
}

static bool ChooseEnemyPosition(const st_Room *room, Vector2 heroPos, st_Enemy &enemy)
{
    if (enemy.def.size.x <= 0 || enemy.def.size.y <= 0 || enemy.def.size.x > ROOM_SIZE_X || enemy.def.size.y > ROOM_SIZE_Y)
    {
        return false;
    }

    const int maxAttempts = 100;
    for (int attempts = 0; attempts < maxAttempts; ++attempts)
    {
        const Vector2 pos = {static_cast<float>(GetRandomValue(0, static_cast<int>(ROOM_SIZE_X - enemy.def.size.x))), static_cast<float>(GetRandomValue(0, static_cast<int>(ROOM_SIZE_Y - enemy.def.size.y)))};
        if (Vector2Distance(pos, heroPos) < MIN_DISTANCE_TO_HERO)
        {
            continue;
        }

        const Rectangle enemyBounds = {pos.x, pos.y, enemy.def.size.x, enemy.def.size.y};
        bool blocked = false;
        for (const st_Objects &object : room->objects)
        {
            if ((object.type == OBJECT_WALL || object.type == OBJECT_ROCK || object.type == OBJECT_WATER) && CheckCollisionRecs(enemyBounds, Room_GetObjectBounds(object)))
            {
                blocked = true;
                break;
            }
        }
        if (!blocked)
        {
            enemy.pos = pos;
            return true;
        }
    }
    return false;
}

void Enemies_GenerateEnemies2Floor(st_GameState *state)
{
    const int numberOfRooms = state->floor.rooms.size();
    for (int i = 0; i < numberOfRooms; i++)
    {
        generateRoom(state, i);
    }
}

void Enemies_AddEnemy(st_GameState *state, st_Enemy enemie, int roomIndex)
{
    st_Room *room = Floor_GetRoom(&state->floor, roomIndex);
    SM_ASSERT(!room, "Cannot add an enemy to an invalid room");
    SM_ASSERT(room->enemies.enemies.size() >= MAX_ENEMIES_PER_ROOM, "Failed to add enemy to room");
    room->enemies.enemies.push_back(std::move(enemie));
}

int Enemies_GetEnemiesCount(st_GameState *state)
{
    st_Room *room = Floor_GetRoom(&state->floor, Floor_GetCurrentRoomIndex(state));
    if (room)
    {
        return room->enemies.enemies.size();
    }
    return 0;
}

st_Enemy *Enemies_GetEnemy(st_GameState *state, size_t index)
{
    st_Room *room = Floor_GetRoom(&state->floor, Floor_GetCurrentRoomIndex(state));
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
    const int numberOfRooms = state->floor.rooms.size();
    for (int i = 0; i < numberOfRooms; i++)
    {
        st_Room *room = Floor_GetRoom(&state->floor, i);
        if (room)
        {
            room->enemies.enemies.clear();
        }
    }
}

void Enemies_ClearAllRooms(st_GameState *state)
{
    const int numberOfRooms = state->floor.rooms.size();
    for (int i = 0; i < numberOfRooms; i++)
    {
        Enemies_ClearRoom(state, i);
    }
}

void Enemies_ClearCurrentRoom(st_GameState *state) { Enemies_ClearRoom(state, Floor_GetCurrentRoomIndex(state)); }

void Enemies_ClearRoom(st_GameState *state, int roomIndex)
{
    st_Room *room = Floor_GetRoom(&state->floor, roomIndex);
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
    return enemy;
}
