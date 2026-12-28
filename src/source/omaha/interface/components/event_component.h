#ifndef __EVENT_COMPONENT_H__
#define __EVENT_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_event_component : public c_cui_object_component
{
public:
    c_event_component(void);
    virtual ~c_event_component(void);

    c_cui_string_id get_event_name(void) const;
    void set_event_name(c_cui_string_id event_name);

protected:
    c_event_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_event_component(s_cui_component_description const * description, c_cui_object_property_table * property_table, long event_name);
    c_event_component(c_event_component const & other);

    long m_event_name; // +0x38
};

/* ---------- prototypes */

extern bool cui_property_value_get(s_cui_property_value const * property_value, c_event_component ** out_value);
extern void cui_property_value_set(s_cui_property_value * property_value, c_event_component * value);
/* ---------- globals */

/* ---------- public code */

inline void c_event_component::set_event_name(c_cui_string_id event_name)
{
    m_event_name = event_name;
}

#endif // __EVENT_COMPONENT_H__


