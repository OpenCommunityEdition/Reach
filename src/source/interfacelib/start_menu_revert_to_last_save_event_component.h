#pragma once
#ifndef __START_MENU_REVERT_TO_LAST_SAVE_EVENT_COMPONENT_H__
#define __START_MENU_REVERT_TO_LAST_SAVE_EVENT_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\dialog_event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_start_menu_revert_to_last_save_event_component :
    public c_dialog_event_handler_component
{
public:
    c_start_menu_revert_to_last_save_event_component(void);
    c_start_menu_revert_to_last_save_event_component(c_start_menu_revert_to_last_save_event_component const & other);

protected:
    virtual void do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __START_MENU_REVERT_TO_LAST_SAVE_EVENT_COMPONENT_H__

