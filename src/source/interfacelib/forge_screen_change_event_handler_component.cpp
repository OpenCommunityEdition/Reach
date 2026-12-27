/* ---------- headers */

#include "interfacelib\forge_screen_change_event_handler_component.h"

#include "omaha\input\controllers.h"
#include "omaha\interface\components\forge_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_cui_component_type_forge_screen_change_event_handler = 0x00100080,
    k_cui_component_category_event_handler = 13,
    k_string_id_pipe_component = 0x000E0568,
    k_cui_property_flags_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_forge_screen_change_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_forge_screen_change_event_handler,
    k_cui_component_category_event_handler,
    &cui_component_create<c_forge_screen_change_event_handler_component>,
    &cui_component_clone<c_forge_screen_change_event_handler_component>,
    &cui_component_destroy,
};

static s_cui_object_property_table_entry g_forge_screen_change_event_handler_property_entries[] =
{
    {
        {
            k_string_id_pipe_component,
            _cui_property_type_component_ptr,
            k_cui_property_flags_read_write,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_forge_screen_change_event_handler_component,
            c_screen_pipe_component *,
            &c_forge_screen_change_event_handler_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_forge_screen_change_event_handler_component,
            c_screen_pipe_component *,
            &c_forge_screen_change_event_handler_component::set_pipe_component>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_forge_screen_change_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_forge_screen_change_event_handler_property_entries,
    sizeof(g_forge_screen_change_event_handler_property_entries) / sizeof(g_forge_screen_change_event_handler_property_entries[0]));

/* ---------- public code */

c_forge_screen_change_event_handler_component::c_forge_screen_change_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_forge_screen_change_event_handler_component>::get(),
        c_cui_class_property_table<c_forge_screen_change_event_handler_component>::get_instance()),
    m_pipe_component(0)
{
}

c_forge_screen_change_event_handler_component::c_forge_screen_change_event_handler_component(
    c_forge_screen_change_event_handler_component const & other) :
    c_event_handler_component(other),
    m_pipe_component(other.m_pipe_component)
{
}

c_screen_pipe_component * c_forge_screen_change_event_handler_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_forge_screen_change_event_handler_component::set_pipe_component(
    c_screen_pipe_component * pipe_component)
{
    m_pipe_component = pipe_component;
}

/* ---------- private code */

c_forge_screen_change_event_handler_component::c_forge_screen_change_event_handler_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_event_handler_component(description, property_table),
    m_pipe_component(0)
{
}

void c_forge_screen_change_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_forge_pipe_component * forge_pipe_component = cui_dynamic_cast<c_forge_pipe_component *>(m_pipe_component);
        c_forge_pipe * forge_pipe = forge_pipe_component != 0 ? forge_pipe_component->get_pipe() : 0;
        if (forge_pipe != 0)
        {
            forge_pipe->ascend();
        }
    }
}
