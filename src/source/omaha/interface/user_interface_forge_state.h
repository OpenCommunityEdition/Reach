#pragma once
#ifndef __USER_INTERFACE_FORGE_STATE_H__
#define __USER_INTERFACE_FORGE_STATE_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\forge_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_user_interface_forge_state
{
public:
    c_user_interface_forge_state(void);
    bool initialize(void);
    void dispose(void);
    void clear(c_forge_pipe::e_forge_menu_type menu_type);
    long get_stack_item_name(c_forge_pipe::e_forge_menu_type menu_type, long stack_index);
    void set_stack_item_name(c_forge_pipe::e_forge_menu_type menu_type, long stack_index, long item_name);
    long get_stack_item_count(c_forge_pipe::e_forge_menu_type menu_type);

private:
    struct s_menu_stack_state
    {
        long stack_item_names[3];
        long stack_item_count;
    };

    s_menu_stack_state m_menus[c_forge_pipe::k_forge_menu_type_count];
};

/* ---------- prototypes */

extern void user_interface_forge_state_initialize(void);
extern void user_interface_forge_state_dispose(void);
extern void user_interface_forge_state_initialize_for_new_map(void);
extern void user_interface_forge_state_dispose_from_old_map(void);
extern void user_interface_forge_state_update(void);
extern c_user_interface_forge_state * user_interface_forge_state_get(e_controller_index controller_index);
extern c_user_interface_forge_state * user_interface_forge_state_try_and_get(e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_FORGE_STATE_H__
