#include "game.h"
#include "enemies/enemies.h"
#include "floor/floor.h"
#include "hero/hero.h"
#include "renderer.h"
#include <cstdio>
#include <memory>
#include <random>
#include <utility>

struct GameInstance
{
    st_GameState state{};
};

namespace
{
constexpr uint32_t kGameApiVersion = 3;
constexpr const char *kSpriteAtlasPaths[] = {
    "assets/MazeForgeTDSprite.png",
    "../assets/MazeForgeTDSprite.png",
    "../../assets/MazeForgeTDSprite.png"};

void UpdateInputs(st_GameState *state, GameInstance &instance);

bool GetStartupConfig(GameStartupConfig *outConfig)
{
    if (outConfig == nullptr)
    {
        return false;
    }

    RuntimeConfig config{};
    Config_SetDefaults(&config);
    if (!Config_LoadRuntimeConfig(&config))
    {
        if (!Config_SaveRuntimeConfig(&config))
        {
            return false;
        }
    }

    outConfig->screenWidth = config.video.screenWidth;
    outConfig->screenHeight = config.video.screenHeight;
    outConfig->targetFps = config.video.targetFps;
    return true;
}

void UpdateSpriteAtlas()
{
    for (const char *path : kSpriteAtlasPaths)
    {
        if (rdHotReloadSpriteAtlas(path))
        {
            return;
        }
    }
}

void InitializeRun(GameInstance &instance)
{
    st_GameState &state = instance.state;
    state.saveData = {};
    state.runtime = {};
    state.runtime.isPaused = false;

    Floor_Init(&state);
    Hero_Init(&state);
    Enemies_Init(&state);
}

GameInstance *CreateGame(const GameStartupConfig *config)
{
    if (config == nullptr || config->screenWidth <= 0 || config->screenHeight <= 0 ||
        config->targetFps <= 0)
    {
        return nullptr;
    }

    std::unique_ptr<GameInstance> instance(new GameInstance{});
    instance->state.config.video.screenWidth = config->screenWidth;
    instance->state.config.video.screenHeight = config->screenHeight;
    instance->state.config.video.targetFps = config->targetFps;
    InitializeRun(*instance);
    return instance.release();
}

void UpdateGame(GameInstance *instance)
{
    if (instance == nullptr)
    {
        return;
    }

    st_GameState &state = instance->state;
    state.runtime.dt = GetFrameTime();
    Floor_Update(&state);
    UpdateInputs(&state, *instance);
    Hero_Update(&state);
    if (!state.runtime.isPaused)
    {
        Enemies_Update(&state);
    }

    if (state.runtime.atlasUpdateFrames == 0)
    {
        UpdateSpriteAtlas();
    }
    state.runtime.atlasUpdateFrames = (state.runtime.atlasUpdateFrames + 1) % 10;
    state.saveData.runStatistics.timeElapsed += state.runtime.dt;
}

void RenderOptions(st_GameState *state)
{
    if (!state->runtime.debugEnabled)
    {
        return;
    }

    const Vector2 mousePos = GetMousePosition();
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "Mouse: %.0f, %.0f", mousePos.x, mousePos.y);
    rdAddText(LAYER_UI, mousePos, buffer);
    const Vector2 tileCoord = {mousePos.x / TILE_SIZE, mousePos.y / TILE_SIZE};
    snprintf(buffer, sizeof(buffer), "Tile: %.0f, %.0f", tileCoord.x, tileCoord.y);
    rdAddText(LAYER_UI, {mousePos.x, mousePos.y + 20}, buffer);
}

void RenderGame(GameInstance *instance)
{
    if (instance == nullptr)
    {
        return;
    }

    st_GameState &state = instance->state;
    rdBeginFrame(Color{12, 15, 20, 255});
    Floor_Render(&state);
    Hero_Render(&state);
    Enemies_Render(&state);
    RenderOptions(&state);
    rdRender();
    rdEndFrame();
}

void PrepareUnload()
{
    rdUnloadSpriteAtlas();
}

void OnReload(GameInstance *instance)
{
    instance->state.runtime.atlasUpdateFrames = 0;
    Enemies_RecalculateFlowField(&instance->state);
}

void DestroyGame(GameInstance *instance)
{
    if (instance == nullptr)
    {
        return;
    }
    PrepareUnload();
    delete instance;
}

void UpdateInputs(st_GameState *state, GameInstance &instance)
{
    static bool debugEnabled = false;
    static bool restartRequested = false;
    static bool pauseRequested = false;

    if (!IsKeyDown(KEY_LEFT_CONTROL))
    {
        state->runtime.inputs.up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
        state->runtime.inputs.down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
        state->runtime.inputs.left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
        state->runtime.inputs.right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
    }

    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyDown(KEY_D))
    {
        if (!debugEnabled)
        {
            state->runtime.debugEnabled = !state->runtime.debugEnabled;
            debugEnabled = true;
        }
    }
    else
    {
        debugEnabled = false;
    }

    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyDown(KEY_P))
    {
        if (!pauseRequested)
        {
            state->runtime.isPaused = !state->runtime.isPaused;
            pauseRequested = true;
        }
    }
    else
    {
        pauseRequested = false;
    }

    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyDown(KEY_R))
    {
        if (!restartRequested)
        {
            InitializeRun(instance);
            restartRequested = true;
        }
    }
    else
    {
        restartRequested = false;
    }
}

const GameApiV3 kGameApi = {
    kGameApiVersion,
    sizeof(GameApiV3),
    GetStartupConfig,
    CreateGame,
    UpdateGame,
    RenderGame,
    PrepareUnload,
    OnReload,
    DestroyGame};
}

const GameApiV3 *Game_GetApi(void)
{
    return &kGameApi;
}
