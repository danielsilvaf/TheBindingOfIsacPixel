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
    g_profiler.start_time = profiler_time_sec();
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

void profiler_maybe_report(void)
{
    static time_t last_print_time = 0;
    time_t now = profiler_time_sec();

    if (now != last_print_time)
    {
        last_print_time = now;
        int current_index = now % HISTORY_SECONDS;

        // Clear current second's slot for all profiles
        for (size_t i = 0; i < g_profiler.count; ++i)
        {
            ProfileEntry *e = &g_profiler.entries[i];
            e->history.call_count[current_index] = 0;
            e->history.total_time[current_index] = 0.0;
            e->history.max_time[current_index] = 0.0;
        }

        printf("\n=== Profiler Report (avg over last %d seconds) ===\n", HISTORY_SECONDS);
        for (size_t i = 0; i < g_profiler.count; ++i)
        {
            ProfileEntry *e = &g_profiler.entries[i];
            uint64_t total_calls = 0;
            double total_time = 0.0;
            double max_time = 0.0;

            for (int j = 0; j < HISTORY_SECONDS; ++j)
            {
                total_calls += e->history.call_count[j];
                total_time += e->history.total_time[j];
                if (e->history.max_time[j] > max_time)
                    max_time = e->history.max_time[j];
            }

            double avg = (total_calls > 0) ? (total_time / total_calls) : 0.0;

            printf("%-30s | calls: %6llu | avg: %7.3f ms | max: %7.3f ms\n", e->name, (unsigned long long)total_calls / HISTORY_SECONDS, avg * 1000.0, max_time * 1000.0);
        }
        printf("===========================================\n");
    }
}

_ScopeTimer _profiler_start(const char *name)
{
    time_t now = profiler_time_sec();
    return (_ScopeTimer){name, profiler_now(), now % HISTORY_SECONDS};
}

void _profiler_stop(_ScopeTimer *t)
{
    double elapsed = profiler_now() - t->start;
    ProfileEntry *e = profiler_get_entry(t->name);
    if (!e)
        return;

    e->history.call_count[t->time_index] += 1;
    e->history.total_time[t->time_index] += elapsed;
    if (elapsed > e->history.max_time[t->time_index])
        e->history.max_time[t->time_index] = elapsed;

    profiler_maybe_report();
}
