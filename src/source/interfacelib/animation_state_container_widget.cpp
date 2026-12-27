/* ---------- headers */

#include "interfacelib\animation_state_container_widget.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\cui\animation\cui_component_animation.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"

/* ---------- constants */

enum
{
    k_cui_component_type_animation_state_container_widget = 0x0010000A,
    k_cui_component_type_flags_animation_state_container_widget = 0x0000001E,
    k_cui_property_animation_name = 0x000E0023,
    k_cui_property_allow_looping = 0x000E0016,
    k_cui_property_finish_on_stop = 0x000E0227,
    k_cui_property_auto_stop = 0x000E0032,
    k_cui_property_flags_default = 3,
    k_string_id_invalid = -1,
    k_string_id_empty_string = 0,
};

enum e_animation_state_container_widget_flags
{
    _animation_state_container_widget_flag_allow_looping = 8,
    _animation_state_container_widget_flag_auto_stop = 9,
    _animation_state_container_widget_flag_finish_on_stop = 10,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const
    c_cui_class_component_description<c_animation_state_container_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_container_widget>::get()),
    k_cui_component_type_animation_state_container_widget,
    k_cui_component_type_flags_animation_state_container_widget,
    &cui_component_create<c_animation_state_container_widget>,
    &cui_component_clone<c_animation_state_container_widget>,
    &cui_component_destroy,
};

static s_cui_object_property_table_entry g_animation_state_container_widget_properties[] =
{
    {
        { k_cui_property_animation_name, _cui_property_type_string_id, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_animation_state_container_widget, c_cui_string_id, &c_animation_state_container_widget::get_animation_name>,
        cui_set_scalar_property_by_value<c_animation_state_container_widget, c_cui_string_id, &c_animation_state_container_widget::set_animation_name>,
    },
    {
        { k_cui_property_allow_looping, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_animation_state_container_widget, bool, &c_animation_state_container_widget::get_allow_looping>,
        cui_set_scalar_property_by_value<c_animation_state_container_widget, bool, &c_animation_state_container_widget::set_allow_looping>,
    },
    {
        { k_cui_property_finish_on_stop, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_animation_state_container_widget, bool, &c_animation_state_container_widget::get_finish_on_stop>,
        cui_set_scalar_property_by_value<c_animation_state_container_widget, bool, &c_animation_state_container_widget::set_finish_on_stop>,
    },
    {
        { k_cui_property_auto_stop, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_animation_state_container_widget, bool, &c_animation_state_container_widget::get_auto_stop>,
        cui_set_scalar_property_by_value<c_animation_state_container_widget, bool, &c_animation_state_container_widget::set_auto_stop>,
    },
};

c_cui_object_property_table
    c_cui_class_property_table<c_animation_state_container_widget>::g_instance(
        c_cui_class_property_table<c_cui_container_widget>::get_instance(),
        g_animation_state_container_widget_properties,
        NUMBEROF(g_animation_state_container_widget_properties));

/* ---------- public code */

c_animation_state_container_widget::c_animation_state_container_widget(void) :
    c_cui_container_widget(
        c_cui_class_component_description<c_animation_state_container_widget>::get(),
        c_cui_class_property_table<c_animation_state_container_widget>::get_instance(),
        FLAG(_animation_state_container_widget_flag_allow_looping)),
    m_active_animation_name(k_string_id_invalid),
    m_animation_name(k_string_id_invalid)
{
}

c_animation_state_container_widget::c_animation_state_container_widget(
    c_animation_state_container_widget const & other) :
    c_cui_container_widget(other),
    m_active_animation_name(other.m_active_animation_name),
    m_animation_name(other.m_animation_name)
{
}

c_cui_string_id c_animation_state_container_widget::get_animation_name(void) const
{
    return c_cui_string_id(m_animation_name);
}

void c_animation_state_container_widget::set_animation_name(c_cui_string_id animation_name)
{
    m_animation_name = animation_name;
}

bool c_animation_state_container_widget::get_allow_looping(void) const
{
    return test_flag(_animation_state_container_widget_flag_allow_looping);
}

void c_animation_state_container_widget::set_allow_looping(bool allow_looping)
{
    set_flag(_animation_state_container_widget_flag_allow_looping, allow_looping);
}

bool c_animation_state_container_widget::get_finish_on_stop(void) const
{
    return test_flag(_animation_state_container_widget_flag_finish_on_stop);
}

void c_animation_state_container_widget::set_finish_on_stop(bool finish_on_stop)
{
    set_flag(_animation_state_container_widget_flag_finish_on_stop, finish_on_stop);
}

bool c_animation_state_container_widget::get_auto_stop(void) const
{
    return test_flag(_animation_state_container_widget_flag_auto_stop);
}

void c_animation_state_container_widget::set_auto_stop(bool auto_stop)
{
    set_flag(_animation_state_container_widget_flag_auto_stop, auto_stop);
}

/* ---------- private code */

void c_animation_state_container_widget::do_initialize(c_cui_update_context * update_context)
{
    c_cui_widget::do_initialize(update_context);
    if (animation_enabled() &&
        m_active_animation_name != k_string_id_invalid &&
        m_active_animation_name != k_string_id_empty_string)
    {
        cui_component_finish_animation(
            this,
            m_active_animation_name,
            get_allow_looping(),
            get_auto_stop(),
            true);
    }
}

void c_animation_state_container_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);
    if (m_active_animation_name != m_animation_name)
    {
        if (animation_enabled())
        {
            if (m_active_animation_name != k_string_id_invalid &&
                m_active_animation_name != k_string_id_empty_string)
            {
                if (get_finish_on_stop())
                {
                    cui_component_finish_animation(this, m_active_animation_name, false, true, true);
                }
                else
                {
                    cui_component_stop_animation(this, m_active_animation_name, true);
                }
            }
            if (m_animation_name != k_string_id_invalid &&
                m_animation_name != k_string_id_empty_string)
            {
                cui_component_start_animation(
                    this,
                    m_animation_name,
                    get_allow_looping(),
                    get_auto_stop(),
                    true);
            }
        }
        m_active_animation_name = m_animation_name;
    }
}
