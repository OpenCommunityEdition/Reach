#pragma once
#ifndef __DATA_MINE_EVENTS_H__
#define __DATA_MINE_EVENTS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void datamine_event_handler(enum e_event_level level, char const * context, char const * format, char * arg_list);

/* ---------- globals */

/* ---------- public code */

#endif // __DATA_MINE_EVENTS_H__

