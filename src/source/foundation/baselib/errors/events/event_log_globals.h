#pragma once
#ifndef __EVENT_LOG_GLOBALS_H__
#define __EVENT_LOG_GLOBALS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\errors\events\event_log_cache.h"
#include "foundation\baselib\errors\events\event_log_folder_manager.h"
#include "foundation\baselib\errors\events\event_log_interface.h"
#include "foundation\baselib\errors\events\event_log_manager.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_event_windows.h"

/* ---------- constants */

/* ---------- definitions */

struct s_event_log_globals
{
    bool initialized;
    s_critical_section critical_section;
    s_synchronization_event flush_event;
    c_event_log_thread_interface * thread_interface;
    s_static_string<128> initial_subfolder;
    c_event_log_folder_manager folder_manager;
    c_event_log_manager log_manager;
    c_event_log_cache cache;
};

/* ---------- prototypes */

/* ---------- globals */

extern s_event_log_globals g_event_log_globals;

/* ---------- public code */

#endif // __EVENT_LOG_GLOBALS_H__
