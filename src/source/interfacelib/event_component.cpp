/* ---------- headers */

#include "omaha\interface\components\event_component.h"
#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

enum
{
    k_event_component_type_name = 0x00100049,
    k_event_component_category = 13
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_event_component>::g_instance =
{
    NULL,
    k_event_component_type_name,
    k_event_component_category,
    NULL,
    NULL,
    NULL
};

/* ---------- public code */

/* ---------- private code */

c_event_component::c_event_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    long event_name) :
    c_cui_object_component(description, property_table),
    m_event_name(event_name)
{
}

c_event_component::c_event_component(c_event_component const & other) :
    c_cui_object_component(other),
    m_event_name(other.m_event_name)
{
}
