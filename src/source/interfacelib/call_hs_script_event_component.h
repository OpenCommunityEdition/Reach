#pragma once
#ifndef __CALL_HS_SCRIPT_EVENT_COMPONENT_H__
#define __CALL_HS_SCRIPT_EVENT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\user_interface_hs.h"

/* ---------- constants */

/* ---------- definitions */

class c_call_hs_script_event_component : public c_event_handler_component
{
public:
    c_call_hs_script_event_component(void);
    c_call_hs_script_event_component(c_call_hs_script_event_component const & other);

    c_cui_string_id get_script_name(void) const
    {
        return c_cui_string_id(m_script_name);
    }

    void set_script_name(c_cui_string_id script_name)
    {
        m_script_name = script_name;
    }

    bool get_restart_script(void) const
    {
        return m_restart_script;
    }

    void set_restart_script(bool restart_script)
    {
        m_restart_script = restart_script;
    }

    bool get_fire_and_forget(void) const
    {
        return m_fire_and_forget;
    }

    void set_fire_and_forget(bool fire_and_forget)
    {
        m_fire_and_forget = fire_and_forget;
    }

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    bool m_restart_script;
    bool m_fire_and_forget;
    long m_script_name;
    c_hs_thread_handle m_thread_handle;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CALL_HS_SCRIPT_EVENT_COMPONENT_H__


