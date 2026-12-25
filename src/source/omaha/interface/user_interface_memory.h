#ifndef __USER_INTERFACE_MEMORY_H__
#define __USER_INTERFACE_MEMORY_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_ui_allocation_marker
{
    _ui_allocation_marker_default = 0
};

/* ---------- definitions */

/* ---------- prototypes */

extern void * operator new(unsigned int size, char const * file, long line, e_ui_allocation_marker marker);

template<typename t_type>
void ui_track_delete(t_type const * object);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_MEMORY_H__
