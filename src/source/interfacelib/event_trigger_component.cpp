/* ---------- headers */

#include "interfacelib\event_trigger_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

enum
{
    k_event_trigger_component_type_name = 0x0010004C,
    k_event_trigger_component_category = 13,
    k_event_trigger_property_trigger = 0x000E0650
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_event_trigger_component_properties[] =
{
    {
        { k_event_trigger_property_trigger, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_event_trigger_component, bool, &c_event_trigger_component::get_trigger>,
        NULL
    }
};

template<>
s_cui_component_description const c_cui_class_component_description<c_event_trigger_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_event_trigger_component_type_name,
    k_event_trigger_component_category,
    cui_component_create<c_event_trigger_component>,
    cui_component_clone<c_event_trigger_component>,
    cui_component_destroy
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_event_trigger_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_event_trigger_component_properties,
    sizeof(g_event_trigger_component_properties) / sizeof(g_event_trigger_component_properties[0]));

/* ---------- public code */

c_event_trigger_component::c_event_trigger_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_event_trigger_component>::get(),
        c_cui_class_property_table<c_event_trigger_component>::get_instance()),
    m_trigger(false)
{
}

c_event_trigger_component::c_event_trigger_component(c_event_trigger_component const & other) :
    c_event_handler_component(other),
    m_trigger(other.m_trigger)
{
}

/* ---------- private code */

void c_event_trigger_component::do_update(c_cui_update_context * update_context)
{
    m_trigger &= is_enabled();
    c_event_handler_component::do_update(update_context);
}

void c_event_trigger_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    m_trigger = is_enabled();
}
