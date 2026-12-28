/* ---------- headers */

#include "interfacelib\one_off_animation_container_widget.h"

#include "omaha\interface\components\event_component.h"
#include "omaha\interface\cui\animation\cui_component_animation.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_one_off_animation_container_widget_type_name = 0x001000D8,
    k_one_off_animation_container_widget_category = 30,

    k_property_animation_name = 0x000E0023,
    k_property_allow_looping = 0x000E0016,
    k_property_auto_stop = 0x000E0032,
    k_property_restart = 0x000E0541,
    k_property_event = 0x000E0206,
    k_property_test_event_name = 0x000E062E,
    k_property_counter = 0x000E0192,

    k_one_off_animation_widget_flag_allow_looping = 8,
    k_one_off_animation_widget_flag_auto_stop = 9,
    k_one_off_animation_widget_flag_restart = 10,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_one_off_animation_container_widget_properties[] =
{
    {
        { k_property_animation_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_one_off_animation_container_widget, c_cui_string_id, &c_one_off_animation_container_widget::get_animation_name>,
        cui_set_scalar_property_by_value<c_one_off_animation_container_widget, c_cui_string_id, &c_one_off_animation_container_widget::set_animation_name>,
    },
    {
        { k_property_allow_looping, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_one_off_animation_container_widget, bool, &c_one_off_animation_container_widget::get_allow_looping>,
        cui_set_scalar_property_by_value<c_one_off_animation_container_widget, bool, &c_one_off_animation_container_widget::set_allow_looping>,
    },
    {
        { k_property_auto_stop, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_one_off_animation_container_widget, bool, &c_one_off_animation_container_widget::get_auto_stop>,
        cui_set_scalar_property_by_value<c_one_off_animation_container_widget, bool, &c_one_off_animation_container_widget::set_auto_stop>,
    },
    {
        { k_property_restart, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_one_off_animation_container_widget, bool, &c_one_off_animation_container_widget::get_restart>,
        cui_set_scalar_property_by_value<c_one_off_animation_container_widget, bool, &c_one_off_animation_container_widget::set_restart>,
    },
    {
        { k_property_event, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_one_off_animation_container_widget, c_event_component *, &c_one_off_animation_container_widget::get_event>,
        cui_set_scalar_property_by_value<c_one_off_animation_container_widget, c_event_component *, &c_one_off_animation_container_widget::set_event>,
    },
    {
        { k_property_test_event_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_one_off_animation_container_widget, c_cui_string_id, &c_one_off_animation_container_widget::get_test_event_name>,
        cui_set_scalar_property_by_value<c_one_off_animation_container_widget, c_cui_string_id, &c_one_off_animation_container_widget::set_test_event_name>,
    },
    {
        { k_property_counter, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_one_off_animation_container_widget, long, &c_one_off_animation_container_widget::get_counter>,
        cui_set_scalar_property_by_value<c_one_off_animation_container_widget, long, &c_one_off_animation_container_widget::set_counter>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_one_off_animation_container_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_container_widget>::get()),
    k_one_off_animation_container_widget_type_name,
    k_one_off_animation_container_widget_category,
    cui_component_create<c_one_off_animation_container_widget>,
    cui_component_clone<c_one_off_animation_container_widget>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_one_off_animation_container_widget>::g_instance(
    c_cui_class_property_table<c_cui_container_widget>::get_instance(),
    g_one_off_animation_container_widget_properties,
    sizeof(g_one_off_animation_container_widget_properties) / sizeof(g_one_off_animation_container_widget_properties[0]));

/* ---------- public code */

c_one_off_animation_container_widget::c_one_off_animation_container_widget(void) :
    c_cui_container_widget(
        c_cui_class_component_description<c_one_off_animation_container_widget>::get(),
        c_cui_class_property_table<c_one_off_animation_container_widget>::get_instance(),
        0x200),
    m_animation_name(k_string_id_invalid),
    m_counter(-1),
    m_last_counter(-1),
    m_event(NULL),
    m_test_event_name(k_string_id_invalid)
{
}

c_one_off_animation_container_widget::c_one_off_animation_container_widget(c_one_off_animation_container_widget const & other) :
    c_cui_container_widget(other),
    m_animation_name(other.m_animation_name),
    m_counter(other.m_counter),
    m_last_counter(other.m_last_counter),
    m_event(other.m_event),
    m_test_event_name(other.m_test_event_name)
{
}

c_cui_string_id c_one_off_animation_container_widget::get_animation_name(void) const
{
    return c_cui_string_id(m_animation_name);
}

void c_one_off_animation_container_widget::set_animation_name(c_cui_string_id animation_name)
{
    m_animation_name = animation_name;
}

bool c_one_off_animation_container_widget::get_allow_looping(void) const
{
    return test_flag(k_one_off_animation_widget_flag_allow_looping);
}

void c_one_off_animation_container_widget::set_allow_looping(bool allow_looping)
{
    set_flag(k_one_off_animation_widget_flag_allow_looping, allow_looping);
}

bool c_one_off_animation_container_widget::get_auto_stop(void) const
{
    return test_flag(k_one_off_animation_widget_flag_auto_stop);
}

void c_one_off_animation_container_widget::set_auto_stop(bool auto_stop)
{
    set_flag(k_one_off_animation_widget_flag_auto_stop, auto_stop);
}

bool c_one_off_animation_container_widget::get_restart(void) const
{
    return test_flag(k_one_off_animation_widget_flag_restart);
}

void c_one_off_animation_container_widget::set_restart(bool restart)
{
    set_flag(k_one_off_animation_widget_flag_restart, restart);
}

c_cui_string_id c_one_off_animation_container_widget::get_test_event_name(void) const
{
    return c_cui_string_id(m_test_event_name);
}

void c_one_off_animation_container_widget::set_test_event_name(c_cui_string_id test_event_name)
{
    m_test_event_name = test_event_name;
}

/* ---------- private code */

void c_one_off_animation_container_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);

    bool counter_changed = m_counter > m_last_counter;
    bool event_triggered = m_event != NULL
        && (m_event->get_event_name() == m_test_event_name
            || m_test_event_name == k_string_id_invalid
            || m_test_event_name == 0);

    if ((counter_changed || event_triggered)
        && animation_enabled()
        && m_animation_name != k_string_id_invalid
        && m_animation_name != 0)
    {
        if (get_restart())
        {
            cui_component_start_or_restart_animation(this, m_animation_name, get_allow_looping(), get_auto_stop(), true);
        }
        else
        {
            cui_component_start_animation(this, m_animation_name, get_allow_looping(), get_auto_stop(), true);
        }
    }

    m_last_counter = m_counter;
}
