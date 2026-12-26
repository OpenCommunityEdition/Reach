#pragma once
#ifndef __CSERIES_EVENTS_DEFAULTS_H__
#define __CSERIES_EVENTS_DEFAULTS_H__

/* ---------- headers */

#include "foundation\baselib\errors\events\event_manager.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void build_networking_buffer_for_log(char * buffer, long buffer_size);

/* ---------- globals */

extern long const k_event_category_default_configuration_count;
extern s_event_category_default_configuration const k_event_category_default_configurations[];

/* ---------- public code */

#endif // __CSERIES_EVENTS_DEFAULTS_H__

