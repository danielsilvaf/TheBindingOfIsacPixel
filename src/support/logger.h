#ifndef LOGGER_H
#define LOGGER_H

#include <stdbool.h>

#ifdef _WIN32
#define DEBUG_BREAK() __debugbreak()
#elif defined(__linux__) || defined(__APPLE__)
#define DEBUG_BREAK() __builtin_trap()
#else
#define DEBUG_BREAK()             \
    do                            \
    {                             \
        *((volatile int *)0) = 0; \
    } while (0)
#endif

#define SM_ERROR(msg, ...) Log_Print(__FILE__, __LINE__, "ERROR", msg, ##__VA_ARGS__)
#define SM_WARNING(msg, ...) Log_Print(__FILE__, __LINE__, "WARNING", msg, ##__VA_ARGS__)
#define SM_DEBUG(msg, ...) Log_Print(__FILE__, __LINE__, "DEBUG", msg, ##__VA_ARGS__)
#define SM_TRACE(msg, ...) Log_Print(__FILE__, __LINE__, "TRACE", msg, ##__VA_ARGS__)
#define SM_ASSERT(cond, msg, ...)         \
    {                                     \
        if ((cond))                       \
        {                                 \
            DEBUG_BREAK();                \
            SM_ERROR(msg, ##__VA_ARGS__); \
        }                                 \
    }

void Log_Message(const char *message, ...);
void Log_Print(const char *file, int line, const char *type, const char *message, ...);

#endif
