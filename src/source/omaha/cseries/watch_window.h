#pragma once
#ifndef __WATCH_WINDOW_H__
#define __WATCH_WINDOW_H__

/* ---------- headers */

#include "omaha\objects\object_types.h"

/* ---------- constants */

/* ---------- definitions */

struct s_watch_object_results
{
    char const * description;
    struct object_datum * object;
};

struct s_scenario_object_name
{
    long name;
    short object_type;
    short object_index;
};

/* ---------- prototypes */

extern char const * tag_get_name_safe(long tag_index);
extern char const * object_type_get_name(e_object_type type);
extern bool object_index_valid_for_try_and_get(long object_index);
extern unsigned long clear_watch_window_globals(void);
extern char const * watch_object_describe_internal(long object_index, char * buffer, long buffer_size);

/* ---------- globals */

/* ---------- public code */

extern void watch_window_initialize(void);
extern void watch_window_dispose(void);
extern char const * watch_object_describe(long object_index);
extern s_watch_object_results & watch_object(long object_index);

#endif // __WATCH_WINDOW_H__

