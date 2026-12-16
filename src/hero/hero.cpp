#include "hero.h"
#include "enemies/enemies.h"
#include "floor/floor.h"
#include "floor/room.h"
#include "floor/roomDesign.h"
#include "logger.h"
#include "profiler.h"
#include "renderer.h"
#include "support/support.h"
#include <cstdio>

void Hero_Init(st_GameState *state)
{
    state->saveData.hero.centerPosInRoom = {ROOM_SIZE_X / 2.0f, ROOM_SIZE_Y / 2.0f};
    state->saveData.hero.posInFloor = {
        static_cast<float>(MAX_ROOMS_X / 2),
        static_cast<float>(MAX_ROOMS_Y / 2)};
    state->saveData.runStatistics.roomsVisited = 1;
    Floor_GetRoom(&state->saveData.floor, state->saveData.hero.posInFloor)->visited = true;
    state->saveData.hero.velocity = 400.0f;
    state->saveData.hero.size = {32.0f, 96.0f};
    state->saveData.hero.health = 100.0f;
    state->saveData.hero.boundingBox =
        BoundsFromCenter(state->saveData.hero.centerPosInRoom, state->saveData.hero.size);
    Enemies_RecalculateFlowField(state);
}

void Hero_Update(st_GameState *state)
{
    const Vector2 previousRoom = state->saveData.hero.posInFloor;
    const int previousTileX = static_cast<int>(state->saveData.hero.centerPosInRoom.x / TILE_SIZE);
    const int previousTileY = static_cast<int>(state->saveData.hero.centerPosInRoom.y / TILE_SIZE);
    const bool hasPlayerInputed = state->runtime.inputs.up || state->runtime.inputs.down ||
                                  state->runtime.inputs.left || state->runtime.inputs.right;
    // Move the player within the current room based on the direction and velocity
    if (hasPlayerInputed)
    {
        float delta = state->saveData.hero.velocity * state->runtime.dt;
        Vector2 moveAmmount = {0};
        moveAmmount.y = (state->runtime.inputs.up * -delta + state->runtime.inputs.down * delta);
        moveAmmount.x =
            (state->runtime.inputs.left * -delta) + (state->runtime.inputs.right * delta);
        if (moveAmmount.x != 0 && moveAmmount.y != 0)
        {
            moveAmmount.x *= 0.70710678f; // 1/sqrt(2)
            moveAmmount.y *= 0.70710678f; // 1/sqrt(2)
        }
        // Handle hero collision with bb in the room
        {
            st_Room *currentRoom =
                Floor_GetRoom(&state->saveData.floor, state->saveData.hero.posInFloor);
            // Test in x Axis
            {
                const Vector2 testingPosition = {
                    state->saveData.hero.centerPosInRoom.x + moveAmmount.x,
                    state->saveData.hero.centerPosInRoom.y};
                const Rectangle bounds = BoundsFromCenter(testingPosition, state->saveData.hero.size);
                const int wall =
                    Room_CheckCollision(currentRoom, bounds, ROOM_COLLISION_CHECK_SOLID_OBJECTS);
                if (wall == -1 &&
                    Room_CheckCollision(currentRoom, bounds, ROOM_COLLISION_CHECK_BLOCKED_DOOR) == -1)
                {
                    state->saveData.hero.centerPosInRoom.x += moveAmmount.x;
                }
                else if (wall != -1)
                {
                    // Align with the wall based on the collision index
                    const st_Objects &object = Room_GetObject(currentRoom, wall);
                    if (moveAmmount.x > 0)
                    {
                        state->saveData.hero.centerPosInRoom.x =
                            object.tileBounds.x * TILE_SIZE - state->saveData.hero.size.x / 2;
                    }
                    else if (moveAmmount.x < 0)
                    {
                        state->saveData.hero.centerPosInRoom.x =
                            (object.tileBounds.x + object.tileBounds.width) * TILE_SIZE +
                            state->saveData.hero.size.x / 2;
                    }
                }
            }
            // Test in y Axis
            {
                const Vector2 testingPosition = {
                    state->saveData.hero.centerPosInRoom.x,
                    state->saveData.hero.centerPosInRoom.y + moveAmmount.y};
                const Rectangle bounds = BoundsFromCenter(testingPosition, state->saveData.hero.size);
                const int wall =
                    Room_CheckCollision(currentRoom, bounds, ROOM_COLLISION_CHECK_SOLID_OBJECTS);
                if (wall == -1 &&
                    Room_CheckCollision(currentRoom, bounds, ROOM_COLLISION_CHECK_BLOCKED_DOOR) == -1)
                {
                    state->saveData.hero.centerPosInRoom.y += moveAmmount.y;
                }
                else
                {
                    if (wall != -1)
                    {
                        // Align with the wall based on the collision index
                        const st_Objects &object = Room_GetObject(currentRoom, wall);
                        if (moveAmmount.y > 0)
                        {
                            state->saveData.hero.centerPosInRoom.y =
                                object.tileBounds.y * TILE_SIZE - state->saveData.hero.size.y / 2;
                        }
                        else if (moveAmmount.y < 0)
                        {
                            state->saveData.hero.centerPosInRoom.y =
                                (object.tileBounds.y + object.tileBounds.height) * TILE_SIZE +
                                state->saveData.hero.size.y / 2;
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
        const st_Room *currentRoom =
            Floor_GetRoom(&state->saveData.floor, state->saveData.hero.posInFloor);
        const Rectangle heroBounds =
            BoundsFromCenter(state->saveData.hero.centerPosInRoom, state->saveData.hero.size);
        for (int dir = DIR_UP; dir <= DIR_RIGHT; dir++)
        {
            const e_Direction doorDirection = static_cast<e_Direction>(dir);
            if (Room_CheckCollision(
                    currentRoom, heroBounds, ROOM_COLLISION_CHECK_OPEN_DOOR, doorDirection) == dir &&
                Floor_CanMove(state, doorDirection))
            {

                // Handle room transition here
                switch (doorDirection)
                {
                case DIR_UP:
                    if (state->runtime.inputs.up)
                    {
                        state->saveData.hero.posInFloor.y--;
                        state->saveData.hero.centerPosInRoom = {
                            ROOM_SIZE_X / 2,
                            ROOM_SIZE_Y - TILE_SIZE * SPAWN_TILES_FROM_EDGE};
                        hasPlayerMovedToNewRoom = true;
                    }
                    break;
                case DIR_DOWN:
                    if (state->runtime.inputs.down)
                    {
                        state->saveData.hero.posInFloor.y++;
                        state->saveData.hero.centerPosInRoom = {
                            ROOM_SIZE_X / 2,
                            TILE_SIZE * SPAWN_TILES_FROM_EDGE};
                        hasPlayerMovedToNewRoom = true;
                    }
                    break;
                case DIR_LEFT:
                    if (state->runtime.inputs.left)
                    {
                        state->saveData.hero.posInFloor.x--;
                        state->saveData.hero.centerPosInRoom = {
                            ROOM_SIZE_X - TILE_SIZE * SPAWN_TILES_FROM_EDGE,
                            ROOM_SIZE_Y / 2};
                        hasPlayerMovedToNewRoom = true;
                    }
                    break;
                case DIR_RIGHT:
                    if (state->runtime.inputs.right)
                    {
                        state->saveData.hero.posInFloor.x++;
                        state->saveData.hero.centerPosInRoom = {
                            TILE_SIZE * SPAWN_TILES_FROM_EDGE,
                            ROOM_SIZE_Y / 2};
                        hasPlayerMovedToNewRoom = true;
                    }
                    break;
                default:
                    break;
                }
            }
            if (hasPlayerMovedToNewRoom)
            {
                break;
            }
        }

        if (hasPlayerMovedToNewRoom)
        {
            st_Room *room = Floor_GetRoom(&state->saveData.floor, state->saveData.hero.posInFloor);
            SM_ASSERT(!room, "Cannot visit an empty room");
            if (!room->visited)
            {
                state->saveData.runStatistics.roomsVisited++;
                room->visited = true;
            }
        }
    }

    if (previousRoom.x != state->saveData.hero.posInFloor.x ||
        previousRoom.y != state->saveData.hero.posInFloor.y ||
        previousTileX != static_cast<int>(state->saveData.hero.centerPosInRoom.x / TILE_SIZE) ||
        previousTileY != static_cast<int>(state->saveData.hero.centerPosInRoom.y / TILE_SIZE))
    {
        if (Enemies_GetEnemiesCount(state) > 0)
        {
            _ScopeTimer frameTimer = _profiler_start("Recalculate Flow Field");
            Enemies_RecalculateFlowField(state);
            _profiler_stop(&frameTimer);
        }
    }

    state->saveData.hero.boundingBox =
        BoundsFromCenter(state->saveData.hero.centerPosInRoom, state->saveData.hero.size);
}

void Hero_Render(st_GameState *state)
{
    // Render the player at their current position in the room
    if (state->runtime.debugEnabled)
    {
        rdAddRect(
            LAYER_OBJECTS,
            state->saveData.hero.boundingBox,
            {.color = YELLOW, .filled = false});
    }
    rdAddSprite(
        LAYER_OBJECTS,
        SPRITE_HERO,
        {state->saveData.hero.boundingBox.x, state->saveData.hero.boundingBox.y});

    // Draw UI
    {
        Vector2 p = {1240, 300};
        const float offset = 25;
        char buffer[32];
        st_rTextDrawOptions textOptions = {
            .textSize = 20,
            .color = YELLOW,
            .text = rdTextOptionsDefault()};

        snprintf(buffer, sizeof(buffer), "Health: %.1f", state->saveData.hero.health);
        rdAddText(LAYER_UI, p, buffer, textOptions);
        p.y += offset;
        snprintf(
            buffer,
            sizeof(buffer),
            "Position: %.0f, %.0f",
            state->saveData.hero.centerPosInRoom.x,
            state->saveData.hero.centerPosInRoom.y);
        rdAddText(LAYER_UI, p, buffer, textOptions);
        p.y += offset;
        snprintf(buffer, sizeof(buffer), "Velocity: %.1f", state->saveData.hero.velocity);
        rdAddText(LAYER_UI, p, buffer, textOptions);
        p.y += offset;
        snprintf(
            buffer,
            sizeof(buffer),
            "Time Elapsed: %.1f",
            state->saveData.runStatistics.timeElapsed);
        rdAddText(LAYER_UI, p, buffer, textOptions);
        p.y += offset;
        snprintf(
            buffer,
            sizeof(buffer),
            "Rooms Visited: %d",
            state->saveData.runStatistics.roomsVisited);
        rdAddText(LAYER_UI, p, buffer, textOptions);
        p.y += offset;
        snprintf(buffer, sizeof(buffer), "Enemies Spawned: %d", Enemies_GetEnemiesCount(state));
        rdAddText(LAYER_UI, p, buffer, textOptions);
    }
}
