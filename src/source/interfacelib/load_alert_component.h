#pragma once
#ifndef __LOAD_ALERT_COMPONENT_H__
#define __LOAD_ALERT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_load_alert_component :
    public c_event_handler_component
{
public:
    c_load_alert_component(void);
    c_load_alert_component(c_load_alert_component const & other);

    c_cui_string_id get_alert_name(void) const
    {
        return c_cui_string_id(m_alert_name);
    }

    void set_alert_name(c_cui_string_id alert_name)
    {
        m_alert_name = alert_name;
    }

    wchar_t const * get_message_text(void) const
    {
        return m_message_text;
    }

    void set_message_text(wchar_t const * message_text)
    {
        m_message_text = message_text;
    }

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    long m_alert_name;
    wchar_t const * m_message_text;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LOAD_ALERT_COMPONENT_H__

