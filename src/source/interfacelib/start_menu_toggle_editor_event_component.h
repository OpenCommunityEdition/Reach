#pragma once
#ifndef __START_MENU_TOGGLE_EDITOR_EVENT_COMPONENT_H__
#define __START_MENU_TOGGLE_EDITOR_EVENT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_start_menu_toggle_editor_event_component : public c_event_handler_component
{
public:
    c_start_menu_toggle_editor_event_component(void);
    c_start_menu_toggle_editor_event_component(c_start_menu_toggle_editor_event_component const & other);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __START_MENU_TOGGLE_EDITOR_EVENT_COMPONENT_H__

