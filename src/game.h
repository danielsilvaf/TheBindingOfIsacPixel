#include <stdint.h>
#include <stdbool.h>
#include <raylib.h>
#include "datatypes.h"
#include "profiler.h"

#if defined(_WIN32) && defined(FACTORIO_GAME_DLL)
#define GAME_API __declspec(dllexport)
#else
#define GAME_API
#endif

#ifdef __cplusplus
extern "C"
{
#endif

    GAME_API void Game_Init(st_GameState *state);
    GAME_API void Game_Update(st_GameState *state);
    GAME_API void Game_Render(st_GameState *state);
    GAME_API _ScopeTimer Game_ProfileStart(const char *name);
    GAME_API void Game_ProfileStop(_ScopeTimer *timer);

#ifdef __cplusplus
}
#endif
