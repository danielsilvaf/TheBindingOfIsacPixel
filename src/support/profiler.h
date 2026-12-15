#ifndef SIMPLE_PROFILER_H
#define SIMPLE_PROFILER_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_PROFILES 128
#define HISTORY_SECONDS 5

typedef struct
{
    uint64_t call_count[HISTORY_SECONDS];
    double total_time[HISTORY_SECONDS];
    double max_time[HISTORY_SECONDS];
    time_t second[HISTORY_SECONDS];
} ProfileHistory;

typedef struct
{
    const char *name;
    ProfileHistory history;
} ProfileEntry;

typedef struct ProfilerState
{
    ProfileEntry entries[MAX_PROFILES];
    size_t count;
    double start_time;
    time_t last_report_time;
} ProfilerState;

extern ProfilerState g_profiler;

double profiler_now(void);
time_t profiler_time_sec(void);

void profiler_init(void);
ProfileEntry *profiler_get_entry(const char *name);
void profiler_maybe_report(void);

typedef struct
{
    const char *name;
    double start;
} _ScopeTimer;

_ScopeTimer _profiler_start(const char *name);
void _profiler_stop(_ScopeTimer *t);

#define _PASTE(a, b) a##b
#define _PASTE2(a, b) _PASTE(a, b)

#if defined(__GNUC__) || defined(__clang__)
#define MEASURE_SCOPE(name) _ScopeTimer _PASTE2(_scope_timer_, __LINE__) __attribute__((cleanup(_profiler_stop))) = _profiler_start(name)
#else
// Fallback: Manual start/stop needed if no cleanup attribute support
#define MEASURE_SCOPE(name) _ScopeTimer _PASTE2(_scope_timer_, __LINE__) = _profiler_start(name)
#endif

#endif // SIMPLE_PROFILER_H
