#include "config.h"
#include "logger.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *kConfigPaths[] = {
    "config.ini",
    "../config.ini",
    "../../config.ini"};

static bool Config_LoadFromIni(RuntimeConfig *config, const char *path);
static bool Config_LoadWithFallbacks(RuntimeConfig *config, const char *const *paths, size_t pathCount);
static bool Config_SaveToIni(const RuntimeConfig *config, const char *path);
static bool ApplyConfigEntry(RuntimeConfig *config, const char *section, const char *key, const char *value);

/**
 * @brief Trims leading and trailing whitespace from a mutable string.
 * @param text Null-terminated string buffer to normalize in place.
 * @return Nothing.
 */
static void Trim(char *text)
{
    size_t len = strlen(text);
    size_t start = 0;

    while (start < len && isspace((unsigned char)text[start]))
    {
        start++;
    }

    if (start > 0)
    {
        memmove(text, text + start, len - start + 1);
        len = strlen(text);
    }

    while (len > 0 && isspace((unsigned char)text[len - 1]))
    {
        text[len - 1] = '\0';
        len--;
    }
}

/**
 * @brief Parses a positive integer from configuration text.
 * @param value Text value read from INI entry.
 * @param[out] outValue Receives parsed integer when conversion succeeds.
 * @return true when parsing and range validation succeed.
 */
static bool ParseIntValue(const char *value, int *outValue)
{
    char *endPtr = NULL;
    long parsed = strtol(value, &endPtr, 10);

    if (endPtr == value)
    {
        return false;
    }

    while (*endPtr != '\0')
    {
        if (!isspace((unsigned char)*endPtr))
        {
            return false;
        }
        endPtr++;
    }

    if (parsed <= 0 || parsed > 10000)
    {
        return false;
    }

    *outValue = (int)parsed;
    return true;
}

static const char *SelectSavePath(void)
{
    size_t i = 0;

    for (i = 0; i < sizeof(kConfigPaths) / sizeof(kConfigPaths[0]); i++)
    {
        FILE *probe = fopen(kConfigPaths[i], "r");
        if (probe != NULL)
        {
            fclose(probe);
            return kConfigPaths[i];
        }
    }

    return kConfigPaths[0];
}

/**
 * @brief Loads runtime configuration from the first available config path.
 * @param config Runtime configuration object to populate.
 * @return true when any config file is loaded successfully.
 */
bool Config_LoadRuntimeConfig(RuntimeConfig *config)
{
    return Config_LoadWithFallbacks(config, kConfigPaths, sizeof(kConfigPaths) / sizeof(kConfigPaths[0]));
}

/**
 * @brief Loads runtime configuration values from a specific INI file.
 * @param config Runtime configuration object to update.
 * @param path Path to the INI file.
 * @return true when the file is opened and parsed.
 */
static bool Config_LoadFromIni(RuntimeConfig *config, const char *path)
{
    char line[256];
    char currentSection[64] = {0};
    FILE *file = fopen(path, "r");

    if (file == NULL)
    {
        return false;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        char *equals = NULL;
        Trim(line);

        if (line[0] == '\0' || line[0] == ';' || line[0] == '#')
        {
            continue;
        }

        if (line[0] == '[')
        {
            char *closing = strchr(line, ']');
            if (closing != NULL)
            {
                *closing = '\0';
                strncpy(currentSection, line + 1, sizeof(currentSection) - 1);
                currentSection[sizeof(currentSection) - 1] = '\0';
                Trim(currentSection);
            }
            continue;
        }

        equals = strchr(line, '=');
        if (equals == NULL)
        {
            continue;
        }

        *equals = '\0';

        {
            char key[128];
            char value[128];

            strncpy(key, line, sizeof(key) - 1);
            key[sizeof(key) - 1] = '\0';
            Trim(key);

            strncpy(value, equals + 1, sizeof(value) - 1);
            value[sizeof(value) - 1] = '\0';
            Trim(value);

            (void)ApplyConfigEntry(config, currentSection, key, value);
        }
    }

    fclose(file);
    return true;
}

/**
 * @brief Tries multiple config file paths until one loads successfully.
 * @param config Runtime configuration object to update.
 * @param paths Candidate config paths in lookup order.
 * @param pathCount Number of entries in paths.
 * @return true when at least one candidate is loaded.
 */
static bool Config_LoadWithFallbacks(RuntimeConfig *config, const char *const *paths, size_t pathCount)
{
    size_t i = 0;

    for (i = 0; i < pathCount; i++)
    {
        if (Config_LoadFromIni(config, paths[i]))
        {
            return true;
        }
    }

    return false;
}

/**
 * @brief Saves runtime configuration to the selected output path.
 * @param config Runtime configuration object to persist.
 * @return true when configuration is written successfully.
 */
bool Config_SaveRuntimeConfig(const RuntimeConfig *config)
{
    return Config_SaveToIni(config, SelectSavePath());
}

/**
 * @brief Applies default runtime configuration values.
 * @param config Runtime configuration object to initialize.
 * @return Nothing.
 */
void Config_SetDefaults(RuntimeConfig *config)
{
    config->video.screenWidth = 1280;
    config->video.screenHeight = 720;
    config->video.targetFps = 60;
}

/**
 * @brief Applies a parsed INI entry to the runtime configuration.
 * @param config Runtime configuration object to modify.
 * @param section INI section name.
 * @param key INI key name.
 * @param value INI value text.
 * @return true when the section/key is recognized and value is valid.
 */
static bool ApplyConfigEntry(RuntimeConfig *config, const char *section, const char *key, const char *value)
{
    int parsedValue = 0;

    /* Central dispatch point: add new section/key rules here. */
    if (strcmp(section, "screen") == 0 && strcmp(key, "screen_width") == 0)
    {
        if (ParseIntValue(value, &parsedValue))
        {
            config->video.screenWidth = parsedValue;
            return true;
        }
        return false;
    }

    if (strcmp(section, "screen") == 0 && strcmp(key, "screen_height") == 0)
    {
        if (ParseIntValue(value, &parsedValue))
        {
            config->video.screenHeight = parsedValue;
            return true;
        }
        return false;
    }

    if (strcmp(section, "screen") == 0 && strcmp(key, "target_fps") == 0)
    {
        if (ParseIntValue(value, &parsedValue))
        {
            config->video.targetFps = parsedValue;
            return true;
        }
        return false;
    }
    SM_WARNING("Unknown config entry: [%s] %s=%s", section, key, value);
    return false;
}

/**
 * @brief Writes runtime configuration values to an INI file.
 * @param config Runtime configuration object to serialize.
 * @param path Destination INI file path.
 * @return true when the file is written successfully.
 */
static bool Config_SaveToIni(const RuntimeConfig *config, const char *path)
{
    FILE *file = fopen(path, "w");

    if (file == NULL)
    {
        return false;
    }

    fprintf(file, "[screen]\n");
    fprintf(file, "screen_width=%d\n", config->video.screenWidth);
    fprintf(file, "screen_height=%d\n", config->video.screenHeight);
    fprintf(file, "target_fps=%d\n", config->video.targetFps);

    fclose(file);
    return true;
}
