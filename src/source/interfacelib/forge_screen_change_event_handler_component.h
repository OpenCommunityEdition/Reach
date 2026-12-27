#pragma once
#ifndef __FORGE_SCREEN_CHANGE_EVENT_HANDLER_COMPONENT_H__
#define __FORGE_SCREEN_CHANGE_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_screen_pipe_component;

class c_forge_screen_change_event_handler_component :
    public c_event_handler_component
{
public:
    c_forge_screen_change_event_handler_component(void);
    c_forge_screen_change_event_handler_component(c_forge_screen_change_event_handler_component const & other);

    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);

protected:
    c_forge_screen_change_event_handler_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_screen_pipe_component * m_pipe_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FORGE_SCREEN_CHANGE_EVENT_HANDLER_COMPONENT_H__

