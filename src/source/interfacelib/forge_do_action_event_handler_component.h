#pragma once
#ifndef __FORGE_DO_ACTION_EVENT_HANDLER_COMPONENT_H__
#define __FORGE_DO_ACTION_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\dialog_event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_screen_pipe_component;

class c_forge_do_action_event_handler_component :
    public c_dialog_event_handler_component
{
public:
    c_forge_do_action_event_handler_component(void);
    c_forge_do_action_event_handler_component(c_forge_do_action_event_handler_component const & other);

    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);
    long get_option_index(void) const;
    void set_option_index(long option_index);

protected:
    c_forge_do_action_event_handler_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);
    virtual void do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result);

private:
    c_screen_pipe_component * m_pipe_component;
    long m_option_index;
    long m_stack_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FORGE_DO_ACTION_EVENT_HANDLER_COMPONENT_H__

