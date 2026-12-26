#pragma once
#ifndef __EVENT_HANDLER_COMPONENT_H__
#define __EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_component.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_event_handler_component : public c_cui_object_component
{
public:
    c_event_handler_component(void);
    virtual ~c_event_handler_component(void);

protected:
    c_event_handler_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_event_handler_component(c_event_handler_component const & other);

    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event) = 0;

private:
    bool m_suppress_default_sound;
    bool m_enabled;
    c_event_component * m_event;
    long m_test_event_name;
    s_tag_reference m_sound_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EVENT_HANDLER_COMPONENT_H__

