#include "enemies.h"
#include "hero/hero.h"
#include "logger.h"
#include "floor/floor.h"
#include "raymath.h"
#include "renderer.h"

static e_EnemyType ChooseEnemyType(st_GameState *state);
static int ChooseEnemyCount(st_GameState *state);
static void GenerateRoom(st_GameState *state, int roomIndex);

void Enemies_Init(st_GameState *state) {}

void Enemies_Update(st_GameState *state)
{
    const Vector2 currentRoom = state->hero.posInFloor;
    st_Room *room = Floor_GetRoom(&state->floor, currentRoom);
    for (st_Enemy &enemy : room->enemies.enemies)
    {
        // Update enemy collision box
        enemy.collisionBox = {enemy.pos.x, enemy.pos.y, enemy.size.x, enemy.size.y};
    }
}

void Enemies_Render(st_GameState *state)
{
    const Vector2 currentRoom = state->hero.posInFloor;
    st_Room *room = Floor_GetRoom(&state->floor, currentRoom);
    for (const st_Enemy &enemy : room->enemies.enemies)
    {
        // Render each enemy here

        rdAddRect(LAYER_OBJECTS_TOP, enemy.collisionBox, {.color = RED, .filled = true});
    }
}

static void GenerateRoom(st_GameState *state, int roomIndex)
{
    Log_Message("Spawning enemies for the room");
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
            // choose enemy position to be within the room boundaries and with a minimum distance to hero
            const Vector2 heroPos = state->hero.posInRoom;
            Vector2 enemyPos = {0, 0};
            while (true)
            {
                enemyPos.x = GetRandomValue(0, ROOM_SIZE_X);
                enemyPos.y = GetRandomValue(0, ROOM_SIZE_Y);
                if (Vector2Distance(enemyPos, heroPos) >= MIN_DISTANCE_TO_HERO)
                {
                    // Evaluate if the chosen position is valid (e.g., not colliding with obstacles)
                    {
                        const int objectsCount = room->objects.size();
                        for (int i = 0; i < objectsCount; i++)
                        {
                            const st_Objects *object = &Room_GetObject(room, i);
                            Rectangle objectRect = {object->cb.x1, object->cb.y1, object->cb.x2 - object->cb.x1, object->cb.y2 - object->cb.y1};
                            if (CheckCollisionRecs({enemyPos.x, enemyPos.y, 20, 20}, objectRect))
                            {
                                continue;
                            }
                        }
                    }

                    break;
                }
            }

            for (int i = 0; i < enemyCount; i++)
            {
                // Add enemy to the room with some random offset
                float offsetX = GetRandomValue(-100, 100);
                float offsetY = GetRandomValue(-100, 100);
                st_Enemy enemy{};
                enemy.type = enemyType;
                enemy.pos = {enemyPos.x + offsetX, enemyPos.y + offsetY};
                enemy.size = {20, 20};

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
    // TODO: at the moment just return basic. Later need to implement proper enemy selection logic
    // based on floor, room type, and other game state factors
    return ENEMY_BASIC;
}

static int ChooseEnemyCount(st_GameState *state)
{
    // TODO: at the moment just return a random count. Later need to implement proper enemy count selection logic
    // based on floor, room type, and other game state factors
    return GetRandomValue(0, static_cast<int>(MAX_ENEMIES_PER_ROOM) - 1);
}

void Enemies_GenerateFloor(st_GameState *state)
{
    const int numberOfRooms = state->floor.rooms.size();
    for (int i = 0; i < numberOfRooms; i++)
    {
        GenerateRoom(state, i);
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
