#pragma once
#ifndef __PROFILER_DATAMINE_H__
#define __PROFILER_DATAMINE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool profiler_datamine_active(void);
extern void profiler_notify_map_or_session_change(char const * name);

/* ---------- globals */

extern bool g_profiler_datamine_uploads_enabled;

/* ---------- public code */

#endif // __PROFILER_DATAMINE_H__

