#include "enemies/enemies.h"
#include <cassert>
#include <cmath>
#include <random>

static void CheckEnemySpawnAndMovement()
{
    st_GameState state{};
    state.saveData.floor.level = FLOOR_L2;
    state.saveData.floor.floorSize = {1, 1};
    st_Room room{};
    room.gridPosition = {0, 0};
    room.type = ROOM_NORMAL;
    state.saveData.floor.rooms.push_back(room);
    state.saveData.hero.posInFloor = {0, 0};
    state.saveData.hero.centerPosInRoom = {ROOM_SIZE_X / 2.0f, ROOM_SIZE_Y / 2.0f};
    std::mt19937 random(123);
    Enemies_GenerateEnemies2Floor(&state, random);

    st_Room &generated = state.saveData.floor.rooms[0];
    assert(!generated.enemies.enemies.empty());
    for (const st_Enemy &enemy : generated.enemies.enemies)
    {
        assert(enemy.boundingBox.x == enemy.centerPos.x - enemy.def.size.x / 2.0f);
        assert(enemy.boundingBox.y == enemy.centerPos.y - enemy.def.size.y / 2.0f);
        assert(enemy.boundingBox.width == enemy.def.size.x);
        assert(enemy.boundingBox.height == enemy.def.size.y);
        assert(enemy.boundingBox.x >= 0 && enemy.boundingBox.y >= 0);
        assert(enemy.boundingBox.x + enemy.boundingBox.width <= ROOM_SIZE_X);
        assert(enemy.boundingBox.y + enemy.boundingBox.height <= ROOM_SIZE_Y);
        assert(std::hypot(
                   enemy.centerPos.x - state.saveData.hero.centerPosInRoom.x,
                   enemy.centerPos.y - state.saveData.hero.centerPosInRoom.y) >=
               MIN_DISTANCE_TO_HERO);
    }

    const st_Enemy before = generated.enemies.enemies[0];
    for (e_EnemyFlowDirection &direction : state.runtime.enemiesFlowField)
    {
        direction = ENEMIES_FLOW_EAST;
    }
    state.runtime.dt = 0.25f;
    Enemies_Update(&state);
    const st_Enemy &after = generated.enemies.enemies[0];
    assert(after.centerPos.x == before.centerPos.x + before.def.velocity * state.runtime.dt);
    assert(after.centerPos.y == before.centerPos.y);
    assert(after.boundingBox.x == after.centerPos.x - after.def.size.x / 2.0f);
    assert(after.boundingBox.y == after.centerPos.y - after.def.size.y / 2.0f);
}

int main()
{
    CheckEnemySpawnAndMovement();
}
