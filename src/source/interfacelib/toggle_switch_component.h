#pragma once
#ifndef __TOGGLE_SWITCH_COMPONENT_H__
#define __TOGGLE_SWITCH_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_binary_switch_component;

class c_toggle_switch_component :
    public c_event_handler_component
{
public:
    c_toggle_switch_component(void);
    c_toggle_switch_component(c_toggle_switch_component const & other);

    c_binary_switch_component * get_binary_switch(void) const
    {
        return m_binary_switch;
    }

    void set_binary_switch(c_binary_switch_component * binary_switch)
    {
        m_binary_switch = binary_switch;
    }

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_binary_switch_component * m_binary_switch;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TOGGLE_SWITCH_COMPONENT_H__


