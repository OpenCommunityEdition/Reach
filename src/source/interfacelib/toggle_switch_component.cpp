/* ---------- headers */

#include "interfacelib\toggle_switch_component.h"

#include "omaha\interface\components\binary_switch_component.h"
#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

enum
{
    k_toggle_switch_component_type_name = 0x00100164,
    k_toggle_switch_component_category = 13,
    k_toggle_switch_property_binary_switch = 0x000E0048,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_toggle_switch_component_properties[] =
{
    {
        {
            k_toggle_switch_property_binary_switch,
            _cui_property_type_component_ptr,
            3,
            0
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_toggle_switch_component,
            c_binary_switch_component *,
            &c_toggle_switch_component::get_binary_switch>,
        cui_set_scalar_property_by_value<
            c_toggle_switch_component,
            c_binary_switch_component *,
            &c_toggle_switch_component::set_binary_switch>
    }
};

s_cui_component_description const c_cui_class_component_description<c_toggle_switch_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_toggle_switch_component_type_name,
    k_toggle_switch_component_category,
    &cui_component_create<c_toggle_switch_component>,
    &cui_component_clone<c_toggle_switch_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_toggle_switch_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_toggle_switch_component_properties,
    sizeof(g_toggle_switch_component_properties) / sizeof(g_toggle_switch_component_properties[0]));

/* ---------- public code */

c_toggle_switch_component::c_toggle_switch_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_toggle_switch_component>::get(),
        c_cui_class_property_table<c_toggle_switch_component>::get_instance()),
    m_binary_switch(0)
{
}

c_toggle_switch_component::c_toggle_switch_component(c_toggle_switch_component const & other) :
    c_event_handler_component(other),
    m_binary_switch(other.m_binary_switch)
{
}

/* ---------- private code */

void c_toggle_switch_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (m_binary_switch != 0)
    {
        m_binary_switch->toggle_value();
    }
}
