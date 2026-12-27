#pragma once
#ifndef __EVENT_TRIGGER_COMPONENT_H__
#define __EVENT_TRIGGER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_event_trigger_component :
    public c_event_handler_component
{
public:
    c_event_trigger_component(void);
    c_event_trigger_component(c_event_trigger_component const & other);

    bool get_trigger(void) const
    {
        return m_trigger;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    bool m_trigger;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EVENT_TRIGGER_COMPONENT_H__

