#include "logger.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#define APP_LOGGING_ENABLED
/**
 * @brief Formats and writes a timestamped log message.
 * @param message printf-style format string.
 * @param ... Arguments referenced by message.
 * @return Nothing.
 */
void Log_Message(const char *message, ...)
{
#ifdef APP_LOGGING_ENABLED
    va_list args;
    char buffer[4096];
    static long messageCounter = 0;

    if (message == NULL)
    {
        return;
    }

    va_start(args, message);
    vsnprintf(buffer, sizeof(buffer), message, args);
    va_end(args);

    {
        time_t nowTime = time(NULL);
        struct tm *ptm = localtime(&nowTime);
        char timeBuffer[32];

        if (ptm != NULL)
        {
            strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", ptm);
        }
        else
        {
            strncpy(timeBuffer, "0000-00-00 00:00:00", sizeof(timeBuffer));
            timeBuffer[sizeof(timeBuffer) - 1] = '\0';
        }

        printf("[%ld] %s: %s\n", messageCounter, timeBuffer, buffer);
        fflush(stdout);
        messageCounter++;
    }
#else
    (void)message;
#endif
}

/**
 * @brief Builds a structured log line and dispatches it to outputs.
 * @param file Source file path where log macro/call originated.
 * @param line Source line number where log macro/call originated.
 * @param type Log severity/type label.
 * @param message printf-style message format string.
 * @param ... Arguments referenced by message.
 * @return Nothing.
 */
void Log_Print(const char *file, int line, const char *type, const char *message, ...)
{
    va_list args;
    char extractBuffer[1024];
    char outBuffer[4096];

    va_start(args, message);
    vsnprintf(extractBuffer, sizeof(extractBuffer), message, args);
    va_end(args);

    snprintf(outBuffer, sizeof(outBuffer), "%s > %s(%d): %s", type, file, line, extractBuffer);

#ifdef LOG_ERROR_TO_FILE
    static bool firstTime = true;
    FILE *outfile;

    if (firstTime)
    {
        outfile = fopen("err.log", "w");
        firstTime = false;
    }
    else
    {
        outfile = fopen("err.log", "a");
    }

    if (outfile != NULL)
    {
        fprintf(outfile, "%s\n", outBuffer);
        fclose(outfile);
    }
#endif

#ifdef USE_STD_FOR_ERROR
    printf("%s\n", outBuffer);
    fflush(stdout);
#else
    Log_Message("%s", outBuffer);
#endif
}
