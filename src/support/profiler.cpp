#include "profiler.h"
#include <string.h>

ProfilerState g_profiler = {0};

double profiler_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

time_t profiler_time_sec(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec;
}

void profiler_init(void)
{
    memset(&g_profiler, 0, sizeof(g_profiler));
    g_profiler.start_time = profiler_now();
    g_profiler.last_report_time = (time_t)g_profiler.start_time;
}

ProfileEntry *profiler_get_entry(const char *name)
{
    if (g_profiler.count == 0 && g_profiler.start_time == 0)
    {
        profiler_init();
    }

    for (size_t i = 0; i < g_profiler.count; ++i)
    {
        if (strcmp(g_profiler.entries[i].name, name) == 0)
            return &g_profiler.entries[i];
    }
    if (g_profiler.count < MAX_PROFILES)
    {
        ProfileEntry *e = &g_profiler.entries[g_profiler.count++];
        e->name = name;
        memset(&e->history, 0, sizeof(ProfileHistory));
        return e;
    }
    return NULL;
}

static void profiler_report_at(double timestamp)
{
    const time_t now = (time_t)timestamp;

    if (now > g_profiler.last_report_time)
    {
        g_profiler.last_report_time = now;
        const double elapsed = (double)now - g_profiler.start_time;
        const double window = elapsed < HISTORY_SECONDS ? elapsed : HISTORY_SECONDS;

        printf("\n=== Profiler Report (last %.2f seconds) ===\n", window);
        for (size_t i = 0; i < g_profiler.count; ++i)
        {
            ProfileEntry *e = &g_profiler.entries[i];
            uint64_t total_calls = 0;
            double total_time = 0.0;
            double max_time = 0.0;

            for (int j = 0; j < HISTORY_SECONDS; ++j)
            {
                if (e->history.second[j] < now - HISTORY_SECONDS || e->history.second[j] >= now)
                    continue;
                total_calls += e->history.call_count[j];
                total_time += e->history.total_time[j];
                if (e->history.max_time[j] > max_time)
                    max_time = e->history.max_time[j];
            }

            double avg = (total_calls > 0) ? (total_time / total_calls) : 0.0;

            printf("%-30s | calls/s: %6.1f | avg: %7.3f ms | max: %7.3f ms\n", e->name, total_calls / window, avg * 1000.0, max_time * 1000.0);
        }
        printf("===========================================\n");
    }
}

void profiler_maybe_report(void)
{
    if (g_profiler.start_time == 0)
        profiler_init();
    profiler_report_at(profiler_now());
}

_ScopeTimer _profiler_start(const char *name)
{
    if (g_profiler.start_time == 0)
        profiler_init();
    return (_ScopeTimer){name, profiler_now()};
}

void _profiler_stop(_ScopeTimer *t)
{
    const double timestamp = profiler_now();
    const double elapsed = timestamp - t->start;
    const time_t second = (time_t)timestamp;
    const int time_index = second % HISTORY_SECONDS;
    profiler_report_at(timestamp);
    ProfileEntry *e = profiler_get_entry(t->name);
    if (!e)
        return;

    if (e->history.second[time_index] != second)
    {
        e->history.second[time_index] = second;
        e->history.call_count[time_index] = 0;
        e->history.total_time[time_index] = 0.0;
        e->history.max_time[time_index] = 0.0;
    }
    e->history.call_count[time_index] += 1;
    e->history.total_time[time_index] += elapsed;
    if (elapsed > e->history.max_time[time_index])
        e->history.max_time[time_index] = elapsed;
}
