/* ---------- headers */

#include "interfacelib\game_settings_screen_change_event_handler_component.h"

#include "omaha\input\controllers.h"
#include "omaha\interface\components\game_settings_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_cui_component_type_game_settings_screen_change_event_handler = 0x0010008A,
    k_cui_component_category_event_handler = 13,
    k_string_id_moving_forward = 0x000E0449,
    k_string_id_pipe_component = 0x000E0568,
    k_cui_property_flags_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_game_settings_screen_change_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_game_settings_screen_change_event_handler,
    k_cui_component_category_event_handler,
    &cui_component_create<c_game_settings_screen_change_event_handler_component>,
    &cui_component_clone<c_game_settings_screen_change_event_handler_component>,
    &cui_component_destroy,
};

static s_cui_object_property_table_entry g_game_settings_screen_change_event_handler_property_entries[] =
{
    {
        {
            k_string_id_moving_forward,
            _cui_property_type_bool,
            k_cui_property_flags_read_write,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_game_settings_screen_change_event_handler_component,
            bool,
            &c_game_settings_screen_change_event_handler_component::get_moving_forward>,
        cui_set_scalar_property_by_value<
            c_game_settings_screen_change_event_handler_component,
            bool,
            &c_game_settings_screen_change_event_handler_component::set_moving_forward>,
    },
    {
        {
            k_string_id_pipe_component,
            _cui_property_type_component_ptr,
            k_cui_property_flags_read_write,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_game_settings_screen_change_event_handler_component,
            c_screen_pipe_component *,
            &c_game_settings_screen_change_event_handler_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_game_settings_screen_change_event_handler_component,
            c_screen_pipe_component *,
            &c_game_settings_screen_change_event_handler_component::set_pipe_component>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_game_settings_screen_change_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_game_settings_screen_change_event_handler_property_entries,
    sizeof(g_game_settings_screen_change_event_handler_property_entries) / sizeof(g_game_settings_screen_change_event_handler_property_entries[0]));

/* ---------- public code */

c_game_settings_screen_change_event_handler_component::c_game_settings_screen_change_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_game_settings_screen_change_event_handler_component>::get(),
        c_cui_class_property_table<c_game_settings_screen_change_event_handler_component>::get_instance()),
    m_moving_forward(false),
    m_pipe_component(0)
{
}

c_game_settings_screen_change_event_handler_component::c_game_settings_screen_change_event_handler_component(
    c_game_settings_screen_change_event_handler_component const & other) :
    c_event_handler_component(other),
    m_moving_forward(other.m_moving_forward),
    m_pipe_component(other.m_pipe_component)
{
}

bool c_game_settings_screen_change_event_handler_component::get_moving_forward(void) const
{
    return m_moving_forward;
}

void c_game_settings_screen_change_event_handler_component::set_moving_forward(bool moving_forward)
{
    m_moving_forward = moving_forward;
}

c_screen_pipe_component * c_game_settings_screen_change_event_handler_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_game_settings_screen_change_event_handler_component::set_pipe_component(
    c_screen_pipe_component * pipe_component)
{
    m_pipe_component = pipe_component;
}

/* ---------- private code */

c_game_settings_screen_change_event_handler_component::c_game_settings_screen_change_event_handler_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_event_handler_component(description, property_table),
    m_moving_forward(false),
    m_pipe_component(0)
{
}

void c_game_settings_screen_change_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_game_settings_pipe_component * game_settings_pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
        c_game_settings_pipe * game_settings_pipe = game_settings_pipe_component != 0 ? game_settings_pipe_component->get_pipe() : 0;
        if (game_settings_pipe != 0)
        {
            if (m_moving_forward)
            {
                game_settings_pipe->descend();
            }
            else
            {
                game_settings_pipe->ascend();
            }
        }
    }
}
