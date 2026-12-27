#pragma once
#ifndef __FORGE_PIPE_COMPONENT_H__
#define __FORGE_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_forge_pipe
{
public:
    enum e_forge_menu_type
    {
        k_forge_menu_type_count = 3
    };

    long get_stack_index(long stack_depth) const;
    void ascend(void);
    void set_current_item_index(long stack_index, long item_index);
    void set_item_spinner_index(long stack_index, long item_index, long spinner_index) const;
};

class c_forge_pipe_component :
    public c_screen_pipe_component
{
public:
    c_forge_pipe * get_pipe(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FORGE_PIPE_COMPONENT_H__
