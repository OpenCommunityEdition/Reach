/* ---------- headers */

#include "interfacelib\close_screen_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

enum
{
    k_close_screen_component_type_name = 0x00100025,
    k_close_screen_component_category = 13,
    k_close_screen_property_transition_out_animation_name = 0x000E064F,
    k_close_screen_property_close_root = 0x000E00ED,
    k_string_id_screen_transition_out = 0x000A000B,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_close_screen_component_properties[] =
{
    {
        { k_close_screen_property_transition_out_animation_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_close_screen_component, c_cui_string_id, &c_close_screen_component::get_transition_out_animation_name>,
        cui_set_scalar_property_by_value<c_close_screen_component, c_cui_string_id, &c_close_screen_component::set_transition_out_animation_name>,
    },
    {
        { k_close_screen_property_close_root, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_close_screen_component, bool, &c_close_screen_component::get_close_root>,
        cui_set_scalar_property_by_value<c_close_screen_component, bool, &c_close_screen_component::set_close_root>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_close_screen_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_close_screen_component_type_name,
    k_close_screen_component_category,
    cui_component_create<c_close_screen_component>,
    cui_component_clone<c_close_screen_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_close_screen_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_close_screen_component_properties,
    sizeof(g_close_screen_component_properties) / sizeof(g_close_screen_component_properties[0]));

/* ---------- public code */

c_close_screen_component::c_close_screen_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_close_screen_component>::get(),
        c_cui_class_property_table<c_close_screen_component>::get_instance()),
    m_close_root(false),
    m_transition_out_animation_name(k_string_id_screen_transition_out)
{
}

c_close_screen_component::c_close_screen_component(c_close_screen_component const & other) :
    c_event_handler_component(other),
    m_close_root(other.m_close_root),
    m_transition_out_animation_name(other.m_transition_out_animation_name)
{
}

c_cui_string_id c_close_screen_component::get_transition_out_animation_name(void) const
{
    return c_cui_string_id(m_transition_out_animation_name);
}

void c_close_screen_component::set_transition_out_animation_name(c_cui_string_id transition_out_animation_name)
{
    m_transition_out_animation_name = transition_out_animation_name;
}

bool c_close_screen_component::get_close_root(void) const
{
    return m_close_root;
}

void c_close_screen_component::set_close_root(bool close_root)
{
    m_close_root = close_root;
}

/* ---------- private code */

void c_close_screen_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        if (m_close_root)
        {
            update_context->close_root_screen(m_transition_out_animation_name);
        }
        else
        {
            update_context->close_screen(m_transition_out_animation_name);
        }
    }
}
