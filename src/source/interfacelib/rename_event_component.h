#pragma once
#ifndef __RENAME_EVENT_COMPONENT_H__
#define __RENAME_EVENT_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_rename_event_component : public c_event_handler_component
{
public:
    c_rename_event_component(void);
    c_rename_event_component(c_rename_event_component const & other);

    c_cui_string_id get_event_name(void) const;
    void set_event_name(c_cui_string_id event_name);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_event_component * m_previous_event;
    long m_event_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENAME_EVENT_COMPONENT_H__


