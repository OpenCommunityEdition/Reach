#pragma once
#ifndef __FORGE_PIPE_COMPONENT_H__
#define __FORGE_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\input\controllers.h"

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
    virtual ~c_forge_pipe(void);
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);

private:
    long m_reference_count;
    e_controller_index m_driving_controller_index;
};

class c_forge_pipe_component :
    public c_screen_pipe_component
{
public:
    c_forge_pipe * get_pipe(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

class c_cui_long_property_enum_table;
extern c_cui_long_property_enum_table g_forge_menu_type_enum_table;

/* ---------- public code */

inline c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_forge_pipe::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

#endif // __FORGE_PIPE_COMPONENT_H__
