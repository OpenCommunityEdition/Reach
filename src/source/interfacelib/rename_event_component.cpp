/* ---------- headers */

#include "interfacelib\rename_event_component.h"

#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_rename_event_component_type_name = 0x00100114,
    k_rename_event_component_category = 13,
    k_rename_event_property_event_name = 0x000E0207,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_rename_event_component_properties[] =
{
    {
        { k_rename_event_property_event_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_rename_event_component, c_cui_string_id, &c_rename_event_component::get_event_name>,
        cui_set_scalar_property_by_value<c_rename_event_component, c_cui_string_id, &c_rename_event_component::set_event_name>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_rename_event_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_rename_event_component_type_name,
    k_rename_event_component_category,
    &cui_component_create<c_rename_event_component>,
    &cui_component_clone<c_rename_event_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_rename_event_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_rename_event_component_properties,
    NUMBEROF(g_rename_event_component_properties));

/* ---------- public code */

c_rename_event_component::c_rename_event_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_rename_event_component>::get(),
        c_cui_class_property_table<c_rename_event_component>::get_instance()),
    m_previous_event(NULL),
    m_event_name(NONE)
{
}

c_rename_event_component::c_rename_event_component(c_rename_event_component const & other) :
    c_event_handler_component(other),
    m_previous_event(other.m_previous_event),
    m_event_name(other.m_event_name)
{
}

c_cui_string_id c_rename_event_component::get_event_name(void) const
{
    return c_cui_string_id(m_event_name);
}

void c_rename_event_component::set_event_name(c_cui_string_id event_name)
{
    m_event_name = event_name;
}

/* ---------- private code */

void c_rename_event_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (is_enabled() && event_valid() && test_event())
    {
        get_event()->set_event_name(m_event_name);
    }
}

void c_rename_event_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
}
