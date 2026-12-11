#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>
#include <stddef.h>

typedef struct VideoConfig
{
    int screenWidth;
    int screenHeight;
    int targetFps;
} VideoConfig;

typedef struct RuntimeConfig
{
    VideoConfig video;
} RuntimeConfig;

void Config_SetDefaults(RuntimeConfig *config);
bool Config_LoadRuntimeConfig(RuntimeConfig *config);
bool Config_SaveRuntimeConfig(const RuntimeConfig *config);

#endif
