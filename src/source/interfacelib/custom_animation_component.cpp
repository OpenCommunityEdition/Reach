/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\cui_bool_property.h"
#include "interfacelib\custom_animation_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_widget.h"
#include "omaha\interface\cui\animation\cui_component_animation.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_custom_animation_component_type_name = 0x00100032,
    k_custom_animation_component_category = 13,
    k_custom_animation_property_component = 0x000E0111,
    k_custom_animation_property_trigger_on_action = 0x000E0656,
    k_custom_animation_property_trigger_on_animation_name = 0x000E0658,
    k_custom_animation_property_trigger_on_allow_looping = 0x000E0657,
    k_custom_animation_property_trigger_on_finish_on_stop = 0x000E065A,
    k_custom_animation_property_trigger_on_auto_stop = 0x000E0659,
    k_custom_animation_property_trigger_off_action = 0x000E0651,
    k_custom_animation_property_trigger_off_animation_name = 0x000E0653,
    k_custom_animation_property_trigger_off_allow_looping = 0x000E0652,
    k_custom_animation_property_trigger_off_finish_on_stop = 0x000E0655,
    k_custom_animation_property_trigger_off_auto_stop = 0x000E0654,
    k_custom_animation_property_trigger = 0x000E0650,
    k_string_id_empty_string = 0
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_trigger_action_enum_entries[c_custom_animation_component::k_trigger_action_count] =
{
    { c_custom_animation_component::_trigger_action_start, -1 },
    { c_custom_animation_component::_trigger_action_restart, -1 },
    { c_custom_animation_component::_trigger_action_start_or_restart, -1 },
    { c_custom_animation_component::_trigger_action_finish, -1 }
};

static c_cui_long_property_enum_table g_trigger_action_enum_table(
    g_trigger_action_enum_entries,
    c_custom_animation_component::k_trigger_action_count);

static s_cui_object_property_table_entry g_custom_animation_component_properties[] =
{
    {
        { k_custom_animation_property_component, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, c_cui_widget *, &c_custom_animation_component::get_component>,
        cui_set_scalar_property_by_value<c_custom_animation_component, c_cui_widget *, &c_custom_animation_component::set_component>
    },
    {
        { k_custom_animation_property_trigger_on_action, _cui_property_type_long, 3, &g_trigger_action_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, c_custom_animation_component::t_trigger_action, &c_custom_animation_component::get_trigger_on_action>,
        cui_set_scalar_property_by_value<c_custom_animation_component, c_custom_animation_component::t_trigger_action, &c_custom_animation_component::set_trigger_on_action>
    },
    {
        { k_custom_animation_property_trigger_on_animation_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, c_cui_string_id, &c_custom_animation_component::get_trigger_on_animation_name>,
        cui_set_scalar_property_by_value<c_custom_animation_component, c_cui_string_id, &c_custom_animation_component::set_trigger_on_animation_name>
    },
    {
        { k_custom_animation_property_trigger_on_allow_looping, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, bool, &c_custom_animation_component::get_trigger_on_allow_looping>,
        cui_set_scalar_property_by_value<c_custom_animation_component, bool, &c_custom_animation_component::set_trigger_on_allow_looping>
    },
    {
        { k_custom_animation_property_trigger_on_finish_on_stop, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, bool, &c_custom_animation_component::get_trigger_on_finish_on_stop>,
        cui_set_scalar_property_by_value<c_custom_animation_component, bool, &c_custom_animation_component::set_trigger_on_finish_on_stop>
    },
    {
        { k_custom_animation_property_trigger_on_auto_stop, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, bool, &c_custom_animation_component::get_trigger_on_auto_stop>,
        cui_set_scalar_property_by_value<c_custom_animation_component, bool, &c_custom_animation_component::set_trigger_on_auto_stop>
    },
    {
        { k_custom_animation_property_trigger_off_action, _cui_property_type_long, 3, &g_trigger_action_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, c_custom_animation_component::t_trigger_action, &c_custom_animation_component::get_trigger_off_action>,
        cui_set_scalar_property_by_value<c_custom_animation_component, c_custom_animation_component::t_trigger_action, &c_custom_animation_component::set_trigger_off_action>
    },
    {
        { k_custom_animation_property_trigger_off_animation_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, c_cui_string_id, &c_custom_animation_component::get_trigger_off_animation_name>,
        cui_set_scalar_property_by_value<c_custom_animation_component, c_cui_string_id, &c_custom_animation_component::set_trigger_off_animation_name>
    },
    {
        { k_custom_animation_property_trigger_off_allow_looping, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, bool, &c_custom_animation_component::get_trigger_off_allow_looping>,
        cui_set_scalar_property_by_value<c_custom_animation_component, bool, &c_custom_animation_component::set_trigger_off_allow_looping>
    },
    {
        { k_custom_animation_property_trigger_off_finish_on_stop, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, bool, &c_custom_animation_component::get_trigger_off_finish_on_stop>,
        cui_set_scalar_property_by_value<c_custom_animation_component, bool, &c_custom_animation_component::set_trigger_off_finish_on_stop>
    },
    {
        { k_custom_animation_property_trigger_off_auto_stop, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, bool, &c_custom_animation_component::get_trigger_off_auto_stop>,
        cui_set_scalar_property_by_value<c_custom_animation_component, bool, &c_custom_animation_component::set_trigger_off_auto_stop>
    },
    {
        { k_custom_animation_property_trigger, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_custom_animation_component, bool, &c_custom_animation_component::get_trigger>,
        cui_set_scalar_property_by_value<c_custom_animation_component, bool, &c_custom_animation_component::set_trigger>
    }
};

s_cui_component_description const c_cui_class_component_description<c_custom_animation_component>::g_instance =
{
    NULL,
    k_custom_animation_component_type_name,
    k_custom_animation_component_category,
    cui_component_create<c_custom_animation_component>,
    cui_component_clone<c_custom_animation_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_custom_animation_component>::g_instance(
    g_custom_animation_component_properties,
    sizeof(g_custom_animation_component_properties) / sizeof(g_custom_animation_component_properties[0]));

/* ---------- public code */

c_custom_animation_component::c_custom_animation_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_custom_animation_component>::get(),
        c_cui_class_property_table<c_custom_animation_component>::get_instance()),
    m_component(NULL),
    m_flags(),
    m_trigger_on_action(_trigger_action_start),
    m_trigger_off_action(_trigger_action_start),
    m_trigger_on_animation_name(k_string_id_invalid),
    m_trigger_off_animation_name(k_string_id_invalid)
{
    m_flags.set(_flag_trigger_on_allow_looping, true);
    m_flags.set(_flag_trigger_on_auto_stop, true);
    m_flags.set(_flag_trigger_on_finish_on_stop, true);
    m_flags.set(_flag_trigger_off_allow_looping, true);
    m_flags.set(_flag_trigger_off_auto_stop, true);
    m_flags.set(_flag_trigger_off_finish_on_stop, true);
}

c_custom_animation_component::c_custom_animation_component(c_custom_animation_component const & other) :
    c_cui_object_component(other),
    m_component(other.m_component),
    m_flags(other.m_flags),
    m_trigger_on_action(other.m_trigger_on_action),
    m_trigger_off_action(other.m_trigger_off_action),
    m_trigger_on_animation_name(other.m_trigger_on_animation_name),
    m_trigger_off_animation_name(other.m_trigger_off_animation_name)
{
}

c_cui_widget * c_custom_animation_component::get_component(void) const
{
    return m_component;
}

void c_custom_animation_component::set_component(c_cui_widget * component)
{
    m_component = component;
}

c_custom_animation_component::t_trigger_action c_custom_animation_component::get_trigger_on_action(void) const
{
    return t_trigger_action(m_trigger_on_action);
}

void c_custom_animation_component::set_trigger_on_action(t_trigger_action action)
{
    m_trigger_on_action = action;
}

c_cui_string_id c_custom_animation_component::get_trigger_on_animation_name(void) const
{
    return c_cui_string_id(m_trigger_on_animation_name);
}

void c_custom_animation_component::set_trigger_on_animation_name(c_cui_string_id animation_name)
{
    m_trigger_on_animation_name = animation_name;
}

bool c_custom_animation_component::get_trigger_on_allow_looping(void) const
{
    return test_flag(_flag_trigger_on_allow_looping);
}

void c_custom_animation_component::set_trigger_on_allow_looping(bool allow_looping)
{
    set_flag(_flag_trigger_on_allow_looping, allow_looping);
}

bool c_custom_animation_component::get_trigger_on_finish_on_stop(void) const
{
    return test_flag(_flag_trigger_on_finish_on_stop);
}

void c_custom_animation_component::set_trigger_on_finish_on_stop(bool finish_on_stop)
{
    set_flag(_flag_trigger_on_finish_on_stop, finish_on_stop);
}

bool c_custom_animation_component::get_trigger_on_auto_stop(void) const
{
    return test_flag(_flag_trigger_on_auto_stop);
}

void c_custom_animation_component::set_trigger_on_auto_stop(bool auto_stop)
{
    set_flag(_flag_trigger_on_auto_stop, auto_stop);
}

c_custom_animation_component::t_trigger_action c_custom_animation_component::get_trigger_off_action(void) const
{
    return t_trigger_action(m_trigger_off_action);
}

void c_custom_animation_component::set_trigger_off_action(t_trigger_action action)
{
    m_trigger_off_action = action;
}

c_cui_string_id c_custom_animation_component::get_trigger_off_animation_name(void) const
{
    return c_cui_string_id(m_trigger_off_animation_name);
}

void c_custom_animation_component::set_trigger_off_animation_name(c_cui_string_id animation_name)
{
    m_trigger_off_animation_name = animation_name;
}

bool c_custom_animation_component::get_trigger_off_allow_looping(void) const
{
    return test_flag(_flag_trigger_off_allow_looping);
}

void c_custom_animation_component::set_trigger_off_allow_looping(bool allow_looping)
{
    set_flag(_flag_trigger_off_allow_looping, allow_looping);
}

bool c_custom_animation_component::get_trigger_off_finish_on_stop(void) const
{
    return test_flag(_flag_trigger_off_finish_on_stop);
}

void c_custom_animation_component::set_trigger_off_finish_on_stop(bool finish_on_stop)
{
    set_flag(_flag_trigger_off_finish_on_stop, finish_on_stop);
}

bool c_custom_animation_component::get_trigger_off_auto_stop(void) const
{
    return test_flag(_flag_trigger_off_auto_stop);
}

void c_custom_animation_component::set_trigger_off_auto_stop(bool auto_stop)
{
    set_flag(_flag_trigger_off_auto_stop, auto_stop);
}

bool c_custom_animation_component::get_trigger(void) const
{
    return test_flag(_flag_trigger);
}

void c_custom_animation_component::set_trigger(bool trigger)
{
    bool previous_trigger = get_trigger();
    set_flag(_flag_trigger, trigger);
    set_trigger_changed(trigger != previous_trigger);
}

/* ---------- private code */

void c_custom_animation_component::do_initialize(c_cui_update_context * update_context)
{
    c_cui_component::do_initialize(update_context);
    if (m_component != NULL && m_component->animation_enabled())
    {
        update_animation_state();
    }
}

void c_custom_animation_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_trigger_changed())
    {
        if (m_component != NULL && m_component->animation_enabled())
        {
            update_animation_state();
        }
        set_trigger_changed(false);
    }
}

bool c_custom_animation_component::test_flag(e_flags flag) const
{
    return m_flags.test(flag);
}

void c_custom_animation_component::set_flag(e_flags flag, bool value)
{
    m_flags.set(flag, value);
}

bool c_custom_animation_component::get_trigger_changed(void) const
{
    return test_flag(_flag_trigger_changed);
}

void c_custom_animation_component::set_trigger_changed(bool changed)
{
    set_flag(_flag_trigger_changed, changed);
}

void c_custom_animation_component::execute_play_action(e_trigger_action action, long animation_name, bool allow_looping, bool auto_stop)
{
    switch (action)
    {
    case _trigger_action_start:
        cui_component_start_animation(m_component, animation_name, allow_looping, auto_stop, true);
        break;
    case _trigger_action_restart:
        cui_component_restart_animation(m_component, animation_name, allow_looping, auto_stop, true);
        break;
    case _trigger_action_start_or_restart:
        cui_component_start_or_restart_animation(m_component, animation_name, allow_looping, auto_stop, true);
        break;
    case _trigger_action_finish:
        cui_component_finish_animation(m_component, animation_name, allow_looping, auto_stop, true);
        break;
    }
}

void c_custom_animation_component::execute_stop_action(long animation_name, bool finish_on_stop)
{
    if (finish_on_stop)
    {
        cui_component_finish_animation(m_component, animation_name, false, true, true);
    }
    else
    {
        cui_component_stop_animation(m_component, animation_name, true);
    }
}

void c_custom_animation_component::update_animation_state(void)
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
