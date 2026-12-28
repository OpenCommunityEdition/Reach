/* ---------- headers */

#include "interfacelib\timer_event_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template c_cui_component * cui_component_create<c_timer_event_component>(void);
template c_cui_component * cui_component_clone<c_timer_event_component>(c_cui_component const *);

template bool cui_get_scalar_property_by_return_value<
    c_timer_event_component,
    c_timer_event_component::t_controller_index_enum,
    &c_timer_event_component::get_driving_controller_index>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_timer_event_component,
    c_timer_event_component::t_controller_index_enum,
    &c_timer_event_component::set_driving_controller_index>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_timer_event_component,
    bool,
    &c_timer_event_component::get_running>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_timer_event_component,
    bool,
    &c_timer_event_component::set_running>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_timer_event_component,
    float,
    &c_timer_event_component::get_timer_seconds>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_timer_event_component,
    float,
    &c_timer_event_component::set_timer_seconds>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_timer_event_component,
    c_input_event_component *,
    &c_timer_event_component::get_timer_event>(void const *, long, s_cui_property_value *);

template bool cui_get_scalar_property_by_return_value<
    c_timer_event_component,
    c_event_component *,
    &c_timer_event_component::get_restart_event>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_timer_event_component,
    c_event_component *,
    &c_timer_event_component::set_restart_event>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_timer_event_component,
    c_cui_string_id,
    &c_timer_event_component::get_test_restart_event_name>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_timer_event_component,
    c_cui_string_id,
    &c_timer_event_component::set_test_restart_event_name>(void *, long, s_cui_property_value const *);

static s_cui_object_property_table_entry g_timer_event_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 1, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_timer_event_component,
            c_timer_event_component::t_controller_index_enum,
            &c_timer_event_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_timer_event_component,
            c_timer_event_component::t_controller_index_enum,
            &c_timer_event_component::set_driving_controller_index>
    },
    {
        { 0x000E0316, _cui_property_type_bool, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_timer_event_component,
            bool,
            &c_timer_event_component::get_running>,
        cui_set_scalar_property_by_value<
            c_timer_event_component,
            bool,
            &c_timer_event_component::set_running>
    },
    {
        { 0x000E063C, _cui_property_type_real, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_timer_event_component,
            float,
            &c_timer_event_component::get_timer_seconds>,
        cui_set_scalar_property_by_value<
            c_timer_event_component,
            float,
            &c_timer_event_component::set_timer_seconds>
    },
    {
        { 0x000E063B, _cui_property_type_component_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_timer_event_component,
            c_input_event_component *,
            &c_timer_event_component::get_timer_event>,
        0
    },
    {
        { 0x000E0542, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_timer_event_component,
            c_event_component *,
            &c_timer_event_component::get_restart_event>,
        cui_set_scalar_property_by_value<
            c_timer_event_component,
            c_event_component *,
            &c_timer_event_component::set_restart_event>
    },
    {
        { 0x000E0632, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_timer_event_component,
            c_cui_string_id,
            &c_timer_event_component::get_test_restart_event_name>,
        cui_set_scalar_property_by_value<
            c_timer_event_component,
            c_cui_string_id,
            &c_timer_event_component::set_test_restart_event_name>
    }
};

c_cui_object_property_table c_cui_class_property_table<c_timer_event_component>::g_instance(
    g_timer_event_component_properties,
    sizeof(g_timer_event_component_properties) / sizeof(g_timer_event_component_properties[0]));

/* ---------- public code */

c_timer_event_component::c_timer_event_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_timer_event_component>::get(),
        c_cui_class_property_table<c_timer_event_component>::get_instance()),
    m_restart_event(0),
    m_test_restart_event_name(k_string_id_invalid),
    m_timer_event(0),
    m_driving_controller_index(k_no_controller),
    m_running(true),
    m_timer_seconds(0.0f),
    m_start_milliseconds(NONE)
{
}

c_timer_event_component::c_timer_event_component(c_timer_event_component const & other) :
    c_cui_object_component(other),
    m_restart_event(other.m_restart_event),
    m_test_restart_event_name(other.m_test_restart_event_name),
    m_timer_event(other.m_timer_event),
    m_driving_controller_index(other.m_driving_controller_index),
    m_running(other.m_running),
    m_timer_seconds(other.m_timer_seconds),
    m_start_milliseconds(other.m_start_milliseconds)
{
}

c_timer_event_component::~c_timer_event_component(void)
{
    if (m_timer_event)
    {
        ui_track_delete(m_timer_event);
        m_timer_event = 0;
    }
}

c_timer_event_component::t_controller_index_enum c_timer_event_component::get_driving_controller_index(void) const
{
    return t_controller_index_enum(m_driving_controller_index);
}

void c_timer_event_component::set_driving_controller_index(t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

bool c_timer_event_component::get_running(void) const
{
    return m_running;
}

void c_timer_event_component::set_running(bool running)
{
    m_running = running;
}

float c_timer_event_component::get_timer_seconds(void) const
{
    return m_timer_seconds;
}

void c_timer_event_component::set_timer_seconds(float timer_seconds)
{
    m_timer_seconds = timer_seconds;
}

c_input_event_component * c_timer_event_component::get_timer_event(void) const
{
    return m_timer_event;
}

c_event_component * c_timer_event_component::get_restart_event(void) const
{
    return m_restart_event;
}

void c_timer_event_component::set_restart_event(c_event_component * restart_event)
{
    m_restart_event = restart_event;
}

c_cui_string_id c_timer_event_component::get_test_restart_event_name(void) const
{
    return c_cui_string_id(m_test_restart_event_name);
}

void c_timer_event_component::set_test_restart_event_name(c_cui_string_id test_restart_event_name)
{
    m_test_restart_event_name = test_restart_event_name;
}

/* ---------- private code */

void c_timer_event_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running)
    {
        if (m_timer_event)
        {
            ui_track_delete(m_timer_event);
            m_timer_event = 0;
        }

        if (event_valid(m_restart_event) && test_event(m_restart_event, m_test_restart_event_name))
        {
            m_running = true;
            m_start_milliseconds = NONE;
        }

        if (m_running)
        {
            if (m_start_milliseconds == NONE)
            {
                m_start_milliseconds = update_context->get_milliseconds();
            }

            if ((update_context->get_milliseconds() - m_start_milliseconds) > (m_timer_seconds * 1000.0f))
            {
                c_cui_input_event input_event(
                    _event_type_none,
                    m_driving_controller_index,
                    static_cast<e_controller_component>(30),
                    0);
                if (c_input_event_component::create_or_update(&m_timer_event, &input_event))
                {
                    m_timer_event->set_event_name(0x0002003B);
                }
                m_running = false;
                m_start_milliseconds = NONE;
            }
        }
    }
}

bool c_timer_event_component::event_valid(c_event_component * event) const
{
    return event != 0
        && event->get_event_name() != k_string_id_invalid
        && event->get_event_name() != _string_id_empty_string;
}

bool c_timer_event_component::test_event(c_event_component * event, long test_event_name) const
{
    return event != 0
        && (event->get_event_name() == test_event_name
            || test_event_name == k_string_id_invalid
            || test_event_name == _string_id_empty_string);
}
