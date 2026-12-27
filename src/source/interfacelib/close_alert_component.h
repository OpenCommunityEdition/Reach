#pragma once
#ifndef __CLOSE_ALERT_COMPONENT_H__
#define __CLOSE_ALERT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_alert_pipe;
class c_screen_pipe_component;

class c_close_alert_component :
    public c_event_handler_component
{
public:
    c_close_alert_component(void);
    c_close_alert_component(c_close_alert_component const & other);

    c_screen_pipe_component * get_screen_pipe_component(void) const
    {
        return m_screen_pipe_component;
    }

    void set_screen_pipe_component(c_screen_pipe_component * screen_pipe_component)
    {
        m_screen_pipe_component = screen_pipe_component;
    }

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_cui_alert_pipe * get_alert_pipe(void) const;

    c_screen_pipe_component * m_screen_pipe_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CLOSE_ALERT_COMPONENT_H__

