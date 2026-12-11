#include <cstdio>
#include "game.h"
#include "map/map.h"
#include "hero/hero.h"
#include "renderer.h"

static void gameUpdateSpriteAtlas(void);
static void gameUpdateInputs(st_GameState *state);

static const char *kSpriteAtlasPaths[] = {
    "assets/MazeForgeTDSprite.png",
    "../assets/MazeForgeTDSprite.png",
    "../../assets/MazeForgeTDSprite.png",
};

/**
 * @brief Attempts hot-reload of the sprite atlas from known asset paths.
 * @return Nothing.
 */
static void gameUpdateSpriteAtlas(void)
{
    int i;
    for (i = 0; i < (int)(sizeof(kSpriteAtlasPaths) / sizeof(kSpriteAtlasPaths[0])); i++)
    {
        if (rdHotReloadSpriteAtlas(kSpriteAtlasPaths[i]))
        {
            return;
        }
    }
}
static void gameRenderOptions(st_GameState *state);

void Game_Init(st_GameState *state)
{
    Config_SetDefaults(&state->runtime.config);
    if (!Config_LoadRuntimeConfig(&state->runtime.config))
    {
        Config_SaveRuntimeConfig(&state->runtime.config);
    }

    state->runStatistics = {0};
    state->runtime.dt = 0.0f;
    Map_Init(state);
    Hero_Init(state);
    gameUpdateSpriteAtlas();
    if (!state->options.hotReload)
    {
        state->options.hotReload = true;
    }
}

void Game_Update(st_GameState *state)
{
    state->runtime.dt = GetFrameTime();
    Map_Update(state);
    gameUpdateInputs(state);
    Hero_Update(state);

    // Update atlas periodically
    {
        static const int updateSpriteCount = 10; // Every 10 frames
        static int frame = 0;
        if (frame % updateSpriteCount == 0)
        {
            gameUpdateSpriteAtlas();
            frame = 0;
        }
        frame++;
    }

    state->runStatistics.timeElapsed += state->runtime.dt;
}

void Game_Render(st_GameState *state)
{
    (void)state;
    rdBeginFrame(Color{12, 15, 20, 255});
    Map_Render(state);
    Hero_Render(state);
    gameRenderOptions(state);
    rdRender();
    rdEndFrame();
}

static void gameUpdateInputs(st_GameState *state)
{
    static bool debugEnabled = false;
    static bool restartRequested = false;
    // TODO: map to keybings from user settigns
    if (!IsKeyDown(KEY_LEFT_CONTROL))
    {
        state->inputs.up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
        state->inputs.down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
        state->inputs.left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
        state->inputs.right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
    }

    // Enabled debug mode with Ctrl + D
    {
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyDown(KEY_D))
        {
            if (!debugEnabled)
            {
                state->options.debugEnabled = !state->options.debugEnabled;
                debugEnabled = true;
            }
        }
        else
        {
            debugEnabled = false;
        }
    }

    // Restart run with Ctrl + R
    {
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyDown(KEY_R))
        {
            if (!restartRequested)
            {
                state->options.hotReload = false;
                Game_Init(state);
                restartRequested = true;
            }
        }
        else
        {
            restartRequested = false;
        }
    }
}

static void gameRenderOptions(st_GameState *state)
{
    if (state->options.debugEnabled)
    {
        Vector2 mousePos = GetMousePosition();
        char buffer[20];
        snprintf(buffer, sizeof(buffer), "Mouse: %.0f, %.0f", mousePos.x, mousePos.y);
        rdAddText(LAYER_UI, mousePos, buffer);
        // Draw tile coordinates
        Vector2 tileCoord = {mousePos.x / TILE_SIZE, mousePos.y / TILE_SIZE};
        snprintf(buffer, sizeof(buffer), "Tile: %.0f, %.0f", tileCoord.x, tileCoord.y);
        rdAddText(LAYER_UI, (Vector2){mousePos.x, mousePos.y + 20}, buffer);
        // Draw tile type
        // TODO: can be remvoed later. just for debug purposes
        int tileIndex = (int)tileCoord.y * MAX_TILES_X + (int)tileCoord.x;
        if (tileIndex >= 0 && tileIndex < MAX_TILES)
        {
            e_TileType tileType = state->floor.rooms[0].tileType[tileIndex]; // Assuming room 0 for now
            switch (tileType)
            {
            case TILE_EMPTY:
                snprintf(buffer, sizeof(buffer), "Tile type: EMPTY");
                break;
            case TILE_WALL:
                snprintf(buffer, sizeof(buffer), "Tile type: WALL");
                break;
            case TILE_WALL_EXTERNAL_CORNER:
                snprintf(buffer, sizeof(buffer), "Tile type: WALL_EXTERNAL_CORNER");
                break;
            case TILE_WALL_INTERNAL_CORNER:
                snprintf(buffer, sizeof(buffer), "Tile type: WALL_INTERNAL_CORNER");
                break;
            case TILE_FLOOR:
                snprintf(buffer, sizeof(buffer), "Tile type: FLOOR");
                break;
            case TILE_FLOOR_EXTERNAL_CORNER:
                snprintf(buffer, sizeof(buffer), "Tile type: FLOOR_EXTERNAL_CORNER");
                break;
            case TILE_FLOOR_INTERNAL_CORNER:
                snprintf(buffer, sizeof(buffer), "Tile type: FLOOR_INTERNAL_CORNER");
                break;
            case TILE_DOOR:
                snprintf(buffer, sizeof(buffer), "Tile type: DOOR");
                break;
            case TILE_LIMIT:
                snprintf(buffer, sizeof(buffer), "Tile type: LIMIT");
                break;
            default:
                snprintf(buffer, sizeof(buffer), "Tile type: UNKNOWN");
                break;
            }
            rdAddText(LAYER_UI, (Vector2){mousePos.x, mousePos.y + 40}, buffer);
        }
    }
}
