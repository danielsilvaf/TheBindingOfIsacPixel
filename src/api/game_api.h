#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32) && defined(FACTORIO_GAME_DLL)
#define GAME_API __declspec(dllexport)
#else
#define GAME_API
#endif

#ifdef __cplusplus
extern "C"
{
#endif

    // Hot reload reuses this instance. Restart the game after changing the
    // layout of GameInstance, game state, or any of their contained types.
    typedef struct GameInstance GameInstance;

    typedef struct GameStartupConfig
    {
        int32_t screenWidth;
        int32_t screenHeight;
        int32_t targetFps;
    } GameStartupConfig;

    typedef struct GameApiV3
    {
        uint32_t abiVersion;
        uint32_t structSize;
        bool (*getStartupConfig)(GameStartupConfig *outConfig);
        GameInstance *(*create)(const GameStartupConfig *config);
        void (*update)(GameInstance *instance);
        void (*render)(GameInstance *instance);
        void (*prepareUnload)(void);
        void (*onReload)(GameInstance *instance);
        void (*destroy)(GameInstance *instance);
    } GameApiV3;

    GAME_API const GameApiV3 *Game_GetApi(void);

#ifdef __cplusplus
}
#endif
