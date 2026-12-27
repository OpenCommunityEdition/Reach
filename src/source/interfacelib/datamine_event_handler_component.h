#pragma once
#ifndef __DATAMINE_EVENT_HANDLER_COMPONENT_H__
#define __DATAMINE_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_datamine_event_handler_component :
    public c_event_handler_component
{
public:
    enum e_datamine_event_types
    {
        _datamine_event_type_daily_challenge_screen_selected = 0,
        _datamine_event_type_social_settings_screen_selected,

        k_datamine_event_type_count
    };

    typedef c_enum<e_datamine_event_types, char, _datamine_event_type_daily_challenge_screen_selected, k_datamine_event_type_count> t_datamine_event_type;

    c_datamine_event_handler_component(void);
    c_datamine_event_handler_component(c_datamine_event_handler_component const & other);

    t_datamine_event_type get_datamine_event_type(void) const
    {
        return m_datamine_event_type;
    }

    void set_datamine_event_type(t_datamine_event_type datamine_event_type)
    {
        m_datamine_event_type = datamine_event_type;
    }

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    t_datamine_event_type m_datamine_event_type;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DATAMINE_EVENT_HANDLER_COMPONENT_H__

