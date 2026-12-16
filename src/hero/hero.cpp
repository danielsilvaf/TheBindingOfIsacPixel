#include "hero.h"
#include "enemies/enemies.h"
#include "floor/floor.h"
#include "floor/roomDesign.h"
#include "logger.h"
#include "profiler.h"
#include "renderer.h"
#include <cstdio>

static int collidesWithWalls(st_GameState *state, Vector2 proposedPosition);
static bool collidesWithDoor(Vector2 proposedPosition, Vector2 heroSize, e_Direction doorDirection);
static bool isDoorBlocked(st_GameState *state, e_Direction dir);
static bool collidesWithBlockedDoor(st_GameState *state, Vector2 position);

void Hero_Init(st_GameState *state)
{
    if (!state->options.hotReload)
    {
        // Initialize player position
        state->hero.posInRoom = (Vector2){ROOM_SIZE_X / 2, ROOM_SIZE_Y / 2};
        state->hero.posInFloor = (Vector2){MAX_ROOMS_X / 2, MAX_ROOMS_Y / 2};
        state->runStatistics.roomsVisited = 1;
        Floor_GetRoom(&state->floor, state->hero.posInFloor)->visited = true;
        state->hero.velocity = 400.0f;        // Example initial velocity
        state->hero.size = (Vector2){32, 96}; // Example player size
        state->hero.health = 100.0f;          // Example initial health
        Enemies_RecalculateFlowField(state);
    }
}

void Hero_Update(st_GameState *state)
{
    const Vector2 previousRoom = state->hero.posInFloor;
    const int previousTileX = static_cast<int>(state->hero.posInRoom.x / TILE_SIZE);
    const int previousTileY = static_cast<int>(state->hero.posInRoom.y / TILE_SIZE);
    const bool hasPlayerInputed =
        state->inputs.up || state->inputs.down || state->inputs.left || state->inputs.right;
    // Move the player within the current room based on the direction and velocity
    if (hasPlayerInputed)
    {
        float delta = state->hero.velocity * state->runtime.dt;
        Vector2 moveAmmount = {0};
        moveAmmount.y = (state->inputs.up * -delta + state->inputs.down * delta);
        moveAmmount.x = (state->inputs.left * -delta) + (state->inputs.right * delta);
        if (moveAmmount.x != 0 && moveAmmount.y != 0)
        {
            moveAmmount.x *= 0.70710678f; // 1/sqrt(2)
            moveAmmount.y *= 0.70710678f; // 1/sqrt(2)
        }
        // Handle hero collision with bb in the room
        {
            st_Room *currentRoom = Floor_GetRoom(&state->floor, state->hero.posInFloor);
            const e_RoomLayout roomLayout = currentRoom->layout;

            // Test in x Axis
            {
                Vector2 testingPosition = {
                    state->hero.posInRoom.x + moveAmmount.x,
                    state->hero.posInRoom.y};
                int wall = collidesWithWalls(state, testingPosition);
                if (wall == -1 && !collidesWithBlockedDoor(state, testingPosition))
                {
                    state->hero.posInRoom.x += moveAmmount.x;
                }
                else
                {
                    if (wall != -1)
                    {
                        // Align with the wall based on the collision index
                        const st_Objects &object = Room_GetObject(currentRoom, wall);
                        if (moveAmmount.x > 0)
                        {
                            state->hero.posInRoom.x =
                                object.cb.x1 * TILE_SIZE - state->hero.size.x / 2;
                        }
                        else if (moveAmmount.x < 0)
                        {
                            state->hero.posInRoom.x =
                                (object.cb.x2 + 1) * TILE_SIZE + state->hero.size.x / 2;
                        }
                    }
                }
            }
            // Test in y Axis
            {
                Vector2 testingPosition = {
                    state->hero.posInRoom.x,
                    state->hero.posInRoom.y + moveAmmount.y};
                int wall = collidesWithWalls(state, testingPosition);
                if (wall == -1 && !collidesWithBlockedDoor(state, testingPosition))
                {
                    state->hero.posInRoom.y += moveAmmount.y;
                }
                else
                {
                    if (wall != -1)
                    {
                        // Align with the wall based on the collision index
                        const st_Objects &object = Room_GetObject(currentRoom, wall);
                        if (moveAmmount.y > 0)
                        {
                            state->hero.posInRoom.y =
                                object.cb.y1 * TILE_SIZE - state->hero.size.y / 2;
                        }
                        else if (moveAmmount.y < 0)
                        {
                            state->hero.posInRoom.y =
                                (object.cb.y2 + 1) * TILE_SIZE + state->hero.size.y / 2;
                        }
                    }
                }
            }
        }
    }

    // Check if the player can move to a different room
    if (hasPlayerInputed)
    {
        bool hasPlayerMovedToNewRoom = false;
        for (int dir = DIR_UP; dir <= DIR_RIGHT; dir++)
        {
            e_Direction doorDirection = (e_Direction)dir;
            if (collidesWithDoor(state->hero.posInRoom, state->hero.size, doorDirection) &&
                Floor_CanMove(state, doorDirection))
            {

                // Handle room transition here
                switch (doorDirection)
                {
                case DIR_UP:
                    if (state->inputs.up && !isDoorBlocked(state, DIR_UP))
                    {
                        state->hero.posInFloor.y--;
                        state->hero.posInRoom = {
                            ROOM_SIZE_X / 2,
                            ROOM_SIZE_Y - TILE_SIZE * SPAWN_TILES_FROM_EDGE};
                        hasPlayerMovedToNewRoom = true;
                    }
                    break;
                case DIR_DOWN:
                    if (state->inputs.down && !isDoorBlocked(state, DIR_DOWN))
                    {
                        state->hero.posInFloor.y++;
                        state->hero.posInRoom = {
                            ROOM_SIZE_X / 2,
                            TILE_SIZE * SPAWN_TILES_FROM_EDGE};
                        hasPlayerMovedToNewRoom = true;
                    }
                    break;
                case DIR_LEFT:
                    if (state->inputs.left && !isDoorBlocked(state, DIR_LEFT))
                    {
                        state->hero.posInFloor.x--;
                        state->hero.posInRoom = {
                            ROOM_SIZE_X - TILE_SIZE * SPAWN_TILES_FROM_EDGE,
                            ROOM_SIZE_Y / 2};
                        hasPlayerMovedToNewRoom = true;
                    }
                    break;
                case DIR_RIGHT:
                    if (state->inputs.right && !isDoorBlocked(state, DIR_RIGHT))
                    {
                        state->hero.posInFloor.x++;
                        state->hero.posInRoom = {
                            TILE_SIZE * SPAWN_TILES_FROM_EDGE,
                            ROOM_SIZE_Y / 2};
                        hasPlayerMovedToNewRoom = true;
                    }
                    break;
                default:
                    break;
                }
            }
        }

        if (hasPlayerMovedToNewRoom)
        {
            st_Room *room = Floor_GetRoom(&state->floor, state->hero.posInFloor);
            SM_ASSERT(!room, "Cannot visit an empty room");
            if (!room->visited)
            {
                state->runStatistics.roomsVisited++;
                room->visited = true;
            }
        }
    }

    if (previousRoom.x != state->hero.posInFloor.x || previousRoom.y != state->hero.posInFloor.y ||
        previousTileX != static_cast<int>(state->hero.posInRoom.x / TILE_SIZE) ||
        previousTileY != static_cast<int>(state->hero.posInRoom.y / TILE_SIZE))
    {
        if (Enemies_GetEnemiesCount(state) > 0)
        {
            _ScopeTimer frameTimer = _profiler_start("Recalculate Flow Field");
            Enemies_RecalculateFlowField(state);
            _profiler_stop(&frameTimer);
        }
    }

    state->hero.collisionBox = (Rectangle){
        state->hero.posInRoom.x - state->hero.size.x / 2,
        state->hero.posInRoom.y - state->hero.size.y / 2,
        state->hero.size.x,
        state->hero.size.y};
}

void Hero_Render(st_GameState *state)
{
    // Render the player at their current position in the room
    if (state->options.debugEnabled)
    {
        rdAddRect(LAYER_OBJECTS, state->hero.collisionBox, {.color = YELLOW, .filled = false});
    }
    rdAddSprite(
        LAYER_OBJECTS,
        SPRITE_HERO,
        {state->hero.collisionBox.x, state->hero.collisionBox.y});

    // Draw UI
    {
        Vector2 p = {1240, 300};
        const float offset = 25;
        char buffer[32];
        st_rTextDrawOptions textOptions = {
            .textSize = 20,
            .color = YELLOW,
            .text = rdTextOptionsDefault()};

        snprintf(buffer, sizeof(buffer), "Health: %.1f", state->hero.health);
        rdAddText(LAYER_UI, p, buffer, textOptions);
        p.y += offset;
        snprintf(
            buffer,
            sizeof(buffer),
            "Position: %.0f, %.0f",
            state->hero.posInRoom.x,
            state->hero.posInRoom.y);
        rdAddText(LAYER_UI, p, buffer, textOptions);
        p.y += offset;
        snprintf(buffer, sizeof(buffer), "Velocity: %.1f", state->hero.velocity);
        rdAddText(LAYER_UI, p, buffer, textOptions);
        p.y += offset;
        snprintf(buffer, sizeof(buffer), "Time Elapsed: %.1f", state->runStatistics.timeElapsed);
        rdAddText(LAYER_UI, p, buffer, textOptions);
        p.y += offset;
        snprintf(buffer, sizeof(buffer), "Rooms Visited: %d", state->runStatistics.roomsVisited);
        rdAddText(LAYER_UI, p, buffer, textOptions);
        p.y += offset;
        snprintf(buffer, sizeof(buffer), "Enemies Spawned: %d", Enemies_GetEnemiesCount(state));
        rdAddText(LAYER_UI, p, buffer, textOptions);
    }
}

static int collidesWithWalls(st_GameState *state, Vector2 proposedPosition)
{
    Rectangle proposedRect = {
        proposedPosition.x - state->hero.size.x / 2,
        proposedPosition.y - state->hero.size.y / 2,
        state->hero.size.x,
        state->hero.size.y};
    Rectangle r;
    const st_Room *room = Floor_GetRoom(&state->floor, state->hero.posInFloor);
    for (size_t i = 0; i < room->objects.size(); ++i)
    {
        const st_Objects &object = Room_GetObject(room, i);
        if (object.type == OBJECT_WALL || object.type == OBJECT_WATER || object.type == OBJECT_ROCK)
        {
            r = Room_GetObjectBounds(object);
            if (CheckCollisionRecs(proposedRect, r))
            {
                return i; // Collision detected
            }
        }
    }
    return -1; // No collision detected
}

static bool collidesWithDoor(Vector2 proposedPosition, Vector2 heroSize, e_Direction doorDirection)
{
    Rectangle proposedRect = {
        proposedPosition.x - heroSize.x / 2,
        proposedPosition.y - heroSize.y / 2,
        heroSize.x,
        heroSize.y};
    Rectangle doorRect = Floor_GetDoor(doorDirection);
    return CheckCollisionRecs(proposedRect, doorRect);
}

static bool isDoorBlocked(st_GameState *state, e_Direction dir)
{
    Vector2 index = state->hero.posInFloor;

    switch (dir)
    {
    case DIR_UP:
        index.y--;
        break;
    case DIR_DOWN:
        index.y++;
        break;
    case DIR_LEFT:
        index.x--;
        break;
    case DIR_RIGHT:
        index.x++;
        break;
    default:
        return false;
    }

    const st_Room *room = Floor_GetRoom(&state->floor, index);
    return room && room->blocked;
}

static bool collidesWithBlockedDoor(st_GameState *state, Vector2 position)
{
    for (int dir = DIR_UP; dir <= DIR_RIGHT; dir++)
    {
        e_Direction doorDirection = (e_Direction)dir;

        if (!isDoorBlocked(state, doorDirection))
        {
            continue;
        }
        if (collidesWithDoor(position, state->hero.size, doorDirection))
        {
            return true;
        }
    }

    return false;
}
