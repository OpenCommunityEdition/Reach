#pragma once
#ifndef __ONLINE_SESSION_SEARCH_XENON_H__
#define __ONLINE_SESSION_SEARCH_XENON_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\online\online_constants_xenon.h"

/* ---------- constants */

/* ---------- definitions */

struct s_online_session_search_parameters
{
    e_online_session_search_query_id query; // 0x000
    e_controller_index controller_index; // 0x004
    long context_count; // 0x008
    s_static_array<s_online_context, 6> contexts; // 0x00C
    long property_count; // 0x03C
    s_static_array<s_online_property, 23> properties; // 0x040
    long weighted_context_count; // 0x268
    s_static_array<s_online_context, 6> weighted_contexts; // 0x26C
    long weighted_property_count; // 0x29C
    s_static_array<s_online_weighted_property, 17> weighted_properties; // 0x2A0
};

/* ---------- prototypes */

extern void online_session_search_initialize(void);
extern void online_session_search_dispose(void);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_SESSION_SEARCH_XENON_H__

