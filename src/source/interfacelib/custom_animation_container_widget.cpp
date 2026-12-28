/* ---------- headers */

#include "interfacelib\custom_animation_container_widget.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\cui\animation\cui_component_animation.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

enum
{
    k_cui_component_type_custom_animation_container_widget = 0x00100033,
    k_cui_component_type_flags_custom_animation_container_widget = 0x0000001E,

    k_cui_property_trigger_on_action = 0x000E0656,
    k_cui_property_trigger_on_animation_name = 0x000E0658,
    k_cui_property_trigger_on_allow_looping = 0x000E0657,
    k_cui_property_trigger_on_finish_on_stop = 0x000E065A,
    k_cui_property_trigger_on_auto_stop = 0x000E0659,

    k_cui_property_trigger_off_action = 0x000E0651,
    k_cui_property_trigger_off_animation_name = 0x000E0653,
    k_cui_property_trigger_off_allow_looping = 0x000E0652,
    k_cui_property_trigger_off_finish_on_stop = 0x000E0655,
    k_cui_property_trigger_off_auto_stop = 0x000E0654,

    k_cui_property_trigger = 0x000E0650,
    k_cui_property_flags_default = 3,

    k_string_id_invalid = -1,
    k_string_id_empty_string = 0,
};

enum e_custom_animation_container_widget_flags
{
    _custom_animation_container_widget_flag_trigger_on_allow_looping = 8,
    _custom_animation_container_widget_flag_trigger_on_auto_stop = 9,
    _custom_animation_container_widget_flag_trigger_on_finish_on_stop = 10,
    _custom_animation_container_widget_flag_trigger_off_allow_looping = 11,
    _custom_animation_container_widget_flag_trigger_off_auto_stop = 12,
    _custom_animation_container_widget_flag_trigger_off_finish_on_stop = 13,
    _custom_animation_container_widget_flag_trigger = 14,
    _custom_animation_container_widget_flag_trigger_changed = 15,
};

static c_cui_long_property_enum_table::s_entry const k_trigger_action_enum_table_entries[] =
{
    { c_custom_animation_container_widget::_trigger_action_start, k_string_id_invalid },
    { c_custom_animation_container_widget::_trigger_action_restart, k_string_id_invalid },
    { c_custom_animation_container_widget::_trigger_action_start_or_restart, k_string_id_invalid },
    { c_custom_animation_container_widget::_trigger_action_finish, k_string_id_invalid },
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const
    c_cui_class_component_description<c_custom_animation_container_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_container_widget>::get()),
    k_cui_component_type_custom_animation_container_widget,
    k_cui_component_type_flags_custom_animation_container_widget,
    &cui_component_create<c_custom_animation_container_widget>,
    &cui_component_clone<c_custom_animation_container_widget>,
    &cui_component_destroy,
};

static c_cui_long_property_enum_table g_trigger_action_enum_table(
    k_trigger_action_enum_table_entries,
    NUMBEROF(k_trigger_action_enum_table_entries));

static s_cui_object_property_table_entry g_custom_animation_container_widget_properties[] =
{
    {
        { k_cui_property_trigger_on_action, _cui_property_type_long, k_cui_property_flags_default, &g_trigger_action_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_animation_container_widget,
            c_custom_animation_container_widget::t_trigger_action,
            &c_custom_animation_container_widget::get_trigger_on_action>,
        cui_set_scalar_property_by_value<
            c_custom_animation_container_widget,
            c_custom_animation_container_widget::t_trigger_action,
            &c_custom_animation_container_widget::set_trigger_on_action>,
    },
    {
        { k_cui_property_trigger_on_animation_name, _cui_property_type_string_id, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_animation_container_widget,
            c_cui_string_id,
            &c_custom_animation_container_widget::get_trigger_on_animation_name>,
        cui_set_scalar_property_by_value<
            c_custom_animation_container_widget,
            c_cui_string_id,
            &c_custom_animation_container_widget::set_trigger_on_animation_name>,
    },
    {
        { k_cui_property_trigger_on_allow_looping, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::get_trigger_on_allow_looping>,
        cui_set_scalar_property_by_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::set_trigger_on_allow_looping>,
    },
    {
        { k_cui_property_trigger_on_finish_on_stop, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::get_trigger_on_finish_on_stop>,
        cui_set_scalar_property_by_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::set_trigger_on_finish_on_stop>,
    },
    {
        { k_cui_property_trigger_on_auto_stop, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::get_trigger_on_auto_stop>,
        cui_set_scalar_property_by_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::set_trigger_on_auto_stop>,
    },
    {
        { k_cui_property_trigger_off_action, _cui_property_type_long, k_cui_property_flags_default, &g_trigger_action_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_animation_container_widget,
            c_custom_animation_container_widget::t_trigger_action,
            &c_custom_animation_container_widget::get_trigger_off_action>,
        cui_set_scalar_property_by_value<
            c_custom_animation_container_widget,
            c_custom_animation_container_widget::t_trigger_action,
            &c_custom_animation_container_widget::set_trigger_off_action>,
    },
    {
        { k_cui_property_trigger_off_animation_name, _cui_property_type_string_id, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_animation_container_widget,
            c_cui_string_id,
            &c_custom_animation_container_widget::get_trigger_off_animation_name>,
        cui_set_scalar_property_by_value<
            c_custom_animation_container_widget,
            c_cui_string_id,
            &c_custom_animation_container_widget::set_trigger_off_animation_name>,
    },
    {
        { k_cui_property_trigger_off_allow_looping, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::get_trigger_off_allow_looping>,
        cui_set_scalar_property_by_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::set_trigger_off_allow_looping>,
    },
    {
        { k_cui_property_trigger_off_finish_on_stop, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::get_trigger_off_finish_on_stop>,
        cui_set_scalar_property_by_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::set_trigger_off_finish_on_stop>,
    },
    {
        { k_cui_property_trigger_off_auto_stop, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::get_trigger_off_auto_stop>,
        cui_set_scalar_property_by_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::set_trigger_off_auto_stop>,
    },
    {
        { k_cui_property_trigger, _cui_property_type_bool, k_cui_property_flags_default, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::get_trigger>,
        cui_set_scalar_property_by_value<
            c_custom_animation_container_widget,
            bool,
            &c_custom_animation_container_widget::set_trigger>,
    },
};

c_cui_object_property_table
    c_cui_class_property_table<c_custom_animation_container_widget>::g_instance(
        c_cui_class_property_table<c_cui_container_widget>::get_instance(),
        g_custom_animation_container_widget_properties,
        NUMBEROF(g_custom_animation_container_widget_properties));

/* ---------- public code */

c_custom_animation_container_widget::c_custom_animation_container_widget(void) :
    c_cui_container_widget(
        c_cui_class_component_description<c_custom_animation_container_widget>::get(),
        c_cui_class_property_table<c_custom_animation_container_widget>::get_instance(),
        FLAG(_custom_animation_container_widget_flag_trigger_on_allow_looping) |
        FLAG(_custom_animation_container_widget_flag_trigger_on_auto_stop) |
        FLAG(_custom_animation_container_widget_flag_trigger_on_finish_on_stop) |
        FLAG(_custom_animation_container_widget_flag_trigger_off_allow_looping) |
        FLAG(_custom_animation_container_widget_flag_trigger_off_auto_stop) |
        FLAG(_custom_animation_container_widget_flag_trigger_off_finish_on_stop)),
    m_trigger_on_action(_trigger_action_start),
    m_trigger_off_action(_trigger_action_start),
    m_trigger_on_animation_name(k_string_id_invalid),
    m_trigger_off_animation_name(k_string_id_invalid)
{
}

c_custom_animation_container_widget::c_custom_animation_container_widget(
    c_custom_animation_container_widget const & other) :
    c_cui_container_widget(other),
    m_trigger_on_action(other.m_trigger_on_action),
    m_trigger_off_action(other.m_trigger_off_action),
    m_trigger_on_animation_name(other.m_trigger_on_animation_name),
    m_trigger_off_animation_name(other.m_trigger_off_animation_name)
{
}

c_custom_animation_container_widget::t_trigger_action c_custom_animation_container_widget::get_trigger_on_action(void) const
{
    return t_trigger_action(m_trigger_on_action);
}

void c_custom_animation_container_widget::set_trigger_on_action(t_trigger_action action)
{
    m_trigger_on_action = action;
}

c_cui_string_id c_custom_animation_container_widget::get_trigger_on_animation_name(void) const
{
    return c_cui_string_id(m_trigger_on_animation_name);
}

void c_custom_animation_container_widget::set_trigger_on_animation_name(c_cui_string_id animation_name)
{
    m_trigger_on_animation_name = animation_name;
}

bool c_custom_animation_container_widget::get_trigger_on_allow_looping(void) const
{
    return test_flag(_custom_animation_container_widget_flag_trigger_on_allow_looping);
}

void c_custom_animation_container_widget::set_trigger_on_allow_looping(bool allow_looping)
{
    set_flag(_custom_animation_container_widget_flag_trigger_on_allow_looping, allow_looping);
}

bool c_custom_animation_container_widget::get_trigger_on_finish_on_stop(void) const
{
    return test_flag(_custom_animation_container_widget_flag_trigger_on_finish_on_stop);
}

void c_custom_animation_container_widget::set_trigger_on_finish_on_stop(bool finish_on_stop)
{
    set_flag(_custom_animation_container_widget_flag_trigger_on_finish_on_stop, finish_on_stop);
}

bool c_custom_animation_container_widget::get_trigger_on_auto_stop(void) const
{
    return test_flag(_custom_animation_container_widget_flag_trigger_on_auto_stop);
}

void c_custom_animation_container_widget::set_trigger_on_auto_stop(bool auto_stop)
{
    set_flag(_custom_animation_container_widget_flag_trigger_on_auto_stop, auto_stop);
}

c_custom_animation_container_widget::t_trigger_action c_custom_animation_container_widget::get_trigger_off_action(void) const
{
    return t_trigger_action(m_trigger_off_action);
}

void c_custom_animation_container_widget::set_trigger_off_action(t_trigger_action action)
{
    m_trigger_off_action = action;
}

c_cui_string_id c_custom_animation_container_widget::get_trigger_off_animation_name(void) const
{
    return c_cui_string_id(m_trigger_off_animation_name);
}

void c_custom_animation_container_widget::set_trigger_off_animation_name(c_cui_string_id animation_name)
{
    m_trigger_off_animation_name = animation_name;
}

bool c_custom_animation_container_widget::get_trigger_off_allow_looping(void) const
{
    return test_flag(_custom_animation_container_widget_flag_trigger_off_allow_looping);
}

void c_custom_animation_container_widget::set_trigger_off_allow_looping(bool allow_looping)
{
    set_flag(_custom_animation_container_widget_flag_trigger_off_allow_looping, allow_looping);
}

bool c_custom_animation_container_widget::get_trigger_off_finish_on_stop(void) const
{
    return test_flag(_custom_animation_container_widget_flag_trigger_off_finish_on_stop);
}

void c_custom_animation_container_widget::set_trigger_off_finish_on_stop(bool finish_on_stop)
{
    set_flag(_custom_animation_container_widget_flag_trigger_off_finish_on_stop, finish_on_stop);
}

bool c_custom_animation_container_widget::get_trigger_off_auto_stop(void) const
{
    return test_flag(_custom_animation_container_widget_flag_trigger_off_auto_stop);
}

void c_custom_animation_container_widget::set_trigger_off_auto_stop(bool auto_stop)
{
    set_flag(_custom_animation_container_widget_flag_trigger_off_auto_stop, auto_stop);
}

bool c_custom_animation_container_widget::get_trigger(void) const
{
    return test_flag(_custom_animation_container_widget_flag_trigger);
}

void c_custom_animation_container_widget::set_trigger(bool trigger)
{
    bool previous_trigger = get_trigger();
    set_flag(_custom_animation_container_widget_flag_trigger, trigger);
    set_trigger_changed(trigger != previous_trigger);
}

/* ---------- private code */

void c_custom_animation_container_widget::do_initialize(c_cui_update_context * update_context)
{
    c_cui_widget::do_initialize(update_context);
    update_animation_state();
}

void c_custom_animation_container_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);
    if (get_trigger_changed())
    {
        if (animation_enabled())
        {
            update_animation_state();
        }
        set_trigger_changed(false);
    }
}

bool c_custom_animation_container_widget::get_trigger_changed(void) const
{
    return test_flag(_custom_animation_container_widget_flag_trigger_changed);
}

void c_custom_animation_container_widget::set_trigger_changed(bool trigger_changed)
{
    set_flag(_custom_animation_container_widget_flag_trigger_changed, trigger_changed);
}

void c_custom_animation_container_widget::execute_play_action(
    e_trigger_action action,
    long animation_name,
    bool allow_looping,
    bool auto_stop)
{
    switch (action)
    {
    case _trigger_action_start:
        cui_component_start_animation(this, animation_name, allow_looping, auto_stop, true);
        break;
    case _trigger_action_restart:
        cui_component_restart_animation(this, animation_name, allow_looping, auto_stop, true);
        break;
    case _trigger_action_start_or_restart:
        cui_component_start_or_restart_animation(this, animation_name, allow_looping, auto_stop, true);
        break;
    case _trigger_action_finish:
        cui_component_finish_animation(this, animation_name, allow_looping, auto_stop, true);
        break;
    }
}

void c_custom_animation_container_widget::execute_stop_action(
    long animation_name,
    bool finish_on_stop)
{
    if (finish_on_stop)
    {
        cui_component_finish_animation(this, animation_name, false, true, true);
    }
    else
    {
        cui_component_stop_animation(this, animation_name, true);
    }
}

void c_custom_animation_container_widget::update_animation_state(void)
{
    bool trigger_on = get_trigger();
    e_trigger_action play_action = trigger_on ? m_trigger_on_action : m_trigger_off_action;
    long play_animation_name = trigger_on ? m_trigger_on_animation_name : m_trigger_off_animation_name;
    bool allow_looping = trigger_on ? get_trigger_on_allow_looping() : get_trigger_off_allow_looping();
    bool auto_stop = trigger_on ? get_trigger_on_auto_stop() : get_trigger_off_auto_stop();
    long stop_animation_name = trigger_on ? m_trigger_off_animation_name : m_trigger_on_animation_name;
    bool finish_on_stop = trigger_on ? get_trigger_off_finish_on_stop() : get_trigger_on_finish_on_stop();

    if (stop_animation_name != k_string_id_invalid && stop_animation_name != k_string_id_empty_string)
    {
        execute_stop_action(stop_animation_name, finish_on_stop);
    }
    if (play_animation_name != k_string_id_invalid && play_animation_name != k_string_id_empty_string)
    {
        execute_play_action(play_action, play_animation_name, allow_looping, auto_stop);
    }
}
