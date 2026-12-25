#pragma once
#ifndef __DEBUG_MENU_SAVED_FILM_MARKER_GOTO_H__
#define __DEBUG_MENU_SAVED_FILM_MARKER_GOTO_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\interface\debug_menu\debug_menu_scroll.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_menu_saved_film_marker_goto :
    public c_debug_menu_scroll
{
public:
    c_debug_menu_saved_film_marker_goto(c_debug_menu * parent, short num_visible, char const * name);
    virtual void notify_selected(short selection);
};

/* ---------- prototypes */

extern bool saved_film_manager_get_marker_information(long marker_index, long * out_marker_time, c_static_string<256> * out_marker_name);

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MENU_SAVED_FILM_MARKER_GOTO_H__

