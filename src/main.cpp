#include <stdbool.h>
#include <memory>
#include <stdio.h>
#include <string.h>
#include "logger.h"
#include "profiler.h"

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER
#include <windows.h>

struct st_GameState;

typedef void (*GameInitFn)(struct st_GameState *state);
typedef void (*GameUpdateFn)(struct st_GameState *state);
typedef void (*GameRenderFn)(const struct st_GameState *state);
typedef _ScopeTimer (*GameProfileStartFn)(const char *name);
typedef void (*GameProfileStopFn)(_ScopeTimer *timer);

typedef struct GameCode
{
    HMODULE module;
    FILETIME lastWriteTime;
    char sourceDllPath[MAX_PATH];
    char hotDllPath[MAX_PATH];
    GameInitFn init;
    GameUpdateFn update;
    GameRenderFn render;
    GameProfileStartFn profileStart;
    GameProfileStopFn profileStop;
} GameCode;

/**
 * @brief Checks whether a file exists and is not a directory.
 * @param path Path to test.
 * @return true when the path points to an existing file.
 */
static bool PathExists(const char *path)
{
    DWORD attrs = GetFileAttributesA(path);
    return (attrs != INVALID_FILE_ATTRIBUTES) && ((attrs & FILE_ATTRIBUTE_DIRECTORY) == 0);
}

/**
 * @brief Deletes all files that match a wildcard pattern.
 * @param pattern Search pattern for file cleanup.
 * @return Nothing.
 */
static void DeleteMatchingFiles(const char *pattern)
{
    WIN32_FIND_DATAA findData;
    HANDLE findHandle = INVALID_HANDLE_VALUE;
    char baseDir[MAX_PATH] = {0};
    const char *slash = strrchr(pattern, '/');
    const char *backslash = strrchr(pattern, '\\');
    const char *sep = (slash != NULL && backslash != NULL) ? ((slash > backslash) ? slash : backslash) : (slash != NULL ? slash : backslash);

    if (sep != NULL)
    {
        size_t dirLen = (size_t)(sep - pattern + 1);
        if (dirLen < sizeof(baseDir))
        {
            memcpy(baseDir, pattern, dirLen);
            baseDir[dirLen] = '\0';
        }
    }

    findHandle = FindFirstFileA(pattern, &findData);
    if (findHandle == INVALID_HANDLE_VALUE)
    {
        return;
    }

    do
    {
        char fullPath[MAX_PATH] = {0};

        if ((findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
        {
            continue;
        }

        if (snprintf(fullPath, sizeof(fullPath), "%s%s", baseDir, findData.cFileName) > 0)
        {
            DeleteFileA(fullPath);
        }
    } while (FindNextFileA(findHandle, &findData));

    FindClose(findHandle);
}

/**
 * @brief Removes stale hot-reload DLL copies from known locations.
 * @return Nothing.
 */
static void CleanupStaleHotDlls(void)
{
    const char *patterns[] = {
        "libFactorioGame_hot_*.dll",
        "FactorioGame_hot_*.dll",
        "build/bin/libFactorioGame_hot_*.dll",
        "build/bin/FactorioGame_hot_*.dll",
        "../bin/libFactorioGame_hot_*.dll",
        "../bin/FactorioGame_hot_*.dll"};
    size_t i = 0;

    for (i = 0; i < sizeof(patterns) / sizeof(patterns[0]); i++)
    {
        DeleteMatchingFiles(patterns[i]);
    }
}

/**
 * @brief Resolves the active game DLL path from a list of candidates.
 * @param[out] outPath Destination buffer for the selected DLL path.
 * @param[out] outPathSize Size of outPath in bytes.
 * @return true when a valid DLL path is found.
 */
static bool ResolveGameDllPath(char *outPath, size_t outPathSize)
{
    const char *directCandidates[] = {
        "libFactorioGame.dll",
        "FactorioGame.dll",
        "build/bin/libFactorioGame.dll",
        "build/bin/FactorioGame.dll",
        "../bin/libFactorioGame.dll",
        "../bin/FactorioGame.dll"};
    size_t i = 0;

    for (i = 0; i < sizeof(directCandidates) / sizeof(directCandidates[0]); i++)
    {
        if (PathExists(directCandidates[i]))
        {
            strncpy(outPath, directCandidates[i], outPathSize - 1);
            outPath[outPathSize - 1] = '\0';
            return true;
        }
    }

    return false;
}

/**
 * @brief Reads last-write timestamp for a file.
 * @param path File path to inspect.
 * @param[out] outTime Receives file timestamp.
 * @return true when file metadata is read successfully.
 */
static bool GetLastWriteTime(const char *path, FILETIME *outTime)
{
    WIN32_FILE_ATTRIBUTE_DATA data;
    if (!GetFileAttributesExA(path, GetFileExInfoStandard, &data))
    {
        return false;
    }
    *outTime = data.ftLastWriteTime;
    return true;
}

/**
 * @brief Builds a unique hot-reload DLL filename from source and timestamp.
 * @param sourcePath Source DLL path.
 * @param timestamp Source file timestamp.
 * @param[out] outPath Destination buffer for generated hot DLL path.
 * @param[out] outPathSize Size of outPath in bytes.
 * @return true when the hot DLL path is generated successfully.
 */
static bool BuildHotDllPath(const char *sourcePath, const FILETIME *timestamp, char *outPath, size_t outPathSize)
{
    char *dot = NULL;

    strncpy(outPath, sourcePath, outPathSize - 1);
    outPath[outPathSize - 1] = '\0';

    dot = strrchr(outPath, '.');
    if (dot != NULL)
    {
        *dot = '\0';
    }

    return snprintf(
               outPath + strlen(outPath),
               outPathSize - strlen(outPath),
               "_hot_%08lX%08lX.dll",
               (unsigned long)timestamp->dwHighDateTime,
               (unsigned long)timestamp->dwLowDateTime) > 0;
}

/**
 * @brief Unloads current game module and removes its hot DLL file.
 * @param code Loaded game code bundle.
 * @return Nothing.
 */
static void UnloadGameCode(GameCode *code)
{
    char oldHotPath[MAX_PATH] = {0};

    strncpy(oldHotPath, code->hotDllPath, sizeof(oldHotPath) - 1);
    oldHotPath[sizeof(oldHotPath) - 1] = '\0';

    if (code->module != NULL)
    {
        FreeLibrary(code->module);
    }

    if (oldHotPath[0] != '\0')
    {
        DeleteFileA(oldHotPath);
    }

    memset(code, 0, sizeof(*code));
}

/**
 * @brief Copies, loads, and resolves exported game functions from a DLL.
 * @param sourceDllPath Source DLL path.
 * @param[out] outCode Receives loaded game code handles.
 * @return true when the DLL is loaded and required symbols are resolved.
 */
static bool LoadGameCodeFromPath(const char *sourceDllPath, GameCode *outCode)
{
    GameCode code = {0};

    strncpy(code.sourceDllPath, sourceDllPath, sizeof(code.sourceDllPath) - 1);
    code.sourceDllPath[sizeof(code.sourceDllPath) - 1] = '\0';

    if (!GetLastWriteTime(code.sourceDllPath, &code.lastWriteTime))
    {
        return false;
    }

    if (!BuildHotDllPath(code.sourceDllPath, &code.lastWriteTime, code.hotDllPath, sizeof(code.hotDllPath)))
    {
        return false;
    }

    if (!CopyFileA(code.sourceDllPath, code.hotDllPath, FALSE))
    {
        return false;
    }

    code.module = LoadLibraryA(code.hotDllPath);
    if (code.module == NULL)
    {
        return false;
    }

    code.init = (GameInitFn)GetProcAddress(code.module, "Game_Init");
    code.update = (GameUpdateFn)GetProcAddress(code.module, "Game_Update");
    code.render = (GameRenderFn)GetProcAddress(code.module, "Game_Render");
    code.profileStart = (GameProfileStartFn)GetProcAddress(code.module, "Game_ProfileStart");
    code.profileStop = (GameProfileStopFn)GetProcAddress(code.module, "Game_ProfileStop");

    if (code.init == NULL || code.update == NULL || code.render == NULL ||
        code.profileStart == NULL || code.profileStop == NULL)
    {
        UnloadGameCode(&code);
        return false;
    }

    *outCode = code;
    return true;
}

/**
 * @brief Checks whether the source game DLL changed since last load.
 * @param code Loaded game code metadata.
 * @return true when the source DLL timestamp differs.
 */
static bool HasGameDllChanged(const GameCode *code)
{
    FILETIME latest;
    if (!GetLastWriteTime(code->sourceDllPath, &latest))
    {
        return false;
    }
    return CompareFileTime(&latest, &code->lastWriteTime) != 0;
}

/**
 * @brief Reloads game code in-place using hot-reload path workflow.
 * @param code Loaded game code bundle to replace.
 * @return true when reload completes successfully.
 */
static bool ReloadGameCode(GameCode *code)
{
    GameCode newCode;
    if (!LoadGameCodeFromPath(code->sourceDllPath, &newCode))
    {
        return false;
    }

    UnloadGameCode(code);
    *code = newCode;
    return true;
}
#endif

#include <raylib.h>
#include "game.h"

/**
 * @brief Runs the application host loop and hot-reload integration.
 * @return Process exit code.
 */
int main()
{
#if defined(_WIN32)
    char gameDllPath[MAX_PATH];
    GameCode gameCode;
    float reloadTimer = 0.0f;

    CleanupStaleHotDlls();

    if (!ResolveGameDllPath(gameDllPath, sizeof(gameDllPath)))
    {
        SM_ERROR("[HOT-RELOAD] FactorioGame.dll was not found. Build the project first.");
        return 1;
    }

    if (!LoadGameCodeFromPath(gameDllPath, &gameCode))
    {
        SM_ERROR("[HOT-RELOAD] Failed to load game library: %s", gameDllPath);
        return 1;
    }

    std::unique_ptr<st_GameState> gameState = std::make_unique<st_GameState>();
    gameCode.init(gameState.get());

    // Initialize raylib
    InitWindow(
        gameState->runtime.config.video.screenWidth,
        gameState->runtime.config.video.screenHeight,
        "Factorio");
    SetExitKey(KEY_NULL);
    SetTargetFPS(gameState->runtime.config.video.targetFps);

    // Main game loop
    while (!WindowShouldClose())
    {
        _ScopeTimer frameTimer = gameCode.profileStart("FRAME_RATE");
        reloadTimer += GetFrameTime();

        if (IsKeyPressed(KEY_F5) || reloadTimer >= 0.50f)
        {
            reloadTimer = 0.0f;

            if (HasGameDllChanged(&gameCode))
            {
                if (ReloadGameCode(&gameCode))
                {
                    gameCode.init(gameState.get());
                    SM_DEBUG("[HOT-RELOAD] Reloaded %s", gameCode.sourceDllPath);
                    SetTargetFPS(gameState->runtime.config.video.targetFps);
                }
                else
                {
                    SM_WARNING("[HOT-RELOAD] Reload failed. Keeping currently loaded code.");
                }
            }
        }

        gameCode.update(gameState.get());
        gameCode.render(gameState.get());
        gameCode.profileStop(&frameTimer);
    }

    UnloadGameCode(&gameCode);
    CloseWindow();

    return 0;
#else
    SM_ERROR("Hot reload host is currently implemented for Windows only.");
    return 1;
#endif
}
