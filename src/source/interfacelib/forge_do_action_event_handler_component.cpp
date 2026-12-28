/* ---------- headers */

#include "interfacelib\forge_do_action_event_handler_component.h"

#include "omaha\cseries\cseries.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\forge_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_cui_component_type_forge_do_action_event_handler = 0x0010007C,
    k_cui_component_category_event_handler = 13,
    k_string_id_pipe_component = 0x000E0568,
    k_string_id_option_index = 0x000E01AB,
    k_cui_property_flags_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_forge_do_action_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    k_cui_component_type_forge_do_action_event_handler,
    k_cui_component_category_event_handler,
    &cui_component_create<c_forge_do_action_event_handler_component>,
    &cui_component_clone<c_forge_do_action_event_handler_component>,
    &cui_component_destroy,
};

static s_cui_object_property_table_entry g_forge_do_action_event_handler_property_entries[] =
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
            c_forge_do_action_event_handler_component,
            c_screen_pipe_component *,
            &c_forge_do_action_event_handler_component::get_pipe_component>,
        cui_set_scalar_property_by_value<
            c_forge_do_action_event_handler_component,
            c_screen_pipe_component *,
            &c_forge_do_action_event_handler_component::set_pipe_component>,
    },
    {
        {
            k_string_id_option_index,
            _cui_property_type_long,
            k_cui_property_flags_read_write,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_forge_do_action_event_handler_component,
            long,
            &c_forge_do_action_event_handler_component::get_option_index>,
        cui_set_scalar_property_by_value<
            c_forge_do_action_event_handler_component,
            long,
            &c_forge_do_action_event_handler_component::set_option_index>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_forge_do_action_event_handler_component>::g_instance(
    c_cui_class_property_table<c_dialog_event_handler_component>::get_instance(),
    g_forge_do_action_event_handler_property_entries,
    sizeof(g_forge_do_action_event_handler_property_entries) / sizeof(g_forge_do_action_event_handler_property_entries[0]));

/* ---------- public code */

c_forge_do_action_event_handler_component::c_forge_do_action_event_handler_component(void) :
    c_dialog_event_handler_component(
        c_cui_class_component_description<c_forge_do_action_event_handler_component>::get(),
        c_cui_class_property_table<c_forge_do_action_event_handler_component>::get_instance()),
    m_pipe_component(0),
    m_option_index(NONE),
    m_stack_index(NONE)
{
}

c_forge_do_action_event_handler_component::c_forge_do_action_event_handler_component(
    c_forge_do_action_event_handler_component const & other) :
    c_dialog_event_handler_component(other),
    m_pipe_component(other.m_pipe_component),
    m_option_index(other.m_option_index),
    m_stack_index(other.m_stack_index)
{
}

c_screen_pipe_component * c_forge_do_action_event_handler_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_forge_do_action_event_handler_component::set_pipe_component(
    c_screen_pipe_component * pipe_component)
{
    m_pipe_component = pipe_component;
}

long c_forge_do_action_event_handler_component::get_option_index(void) const
{
    return m_option_index;
}

void c_forge_do_action_event_handler_component::set_option_index(long option_index)
{
    m_option_index = option_index;
}

/* ---------- private code */

c_forge_do_action_event_handler_component::c_forge_do_action_event_handler_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_dialog_event_handler_component(description, property_table),
    m_pipe_component(0),
    m_option_index(NONE),
    m_stack_index(NONE)
{
}

void c_forge_do_action_event_handler_component::do_update(
    c_cui_update_context * update_context)
{
    c_dialog_event_handler_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running && m_stack_index == NONE)
    {
        c_forge_pipe_component * forge_pipe_component = cui_dynamic_cast<c_forge_pipe_component *>(m_pipe_component);
        c_forge_pipe * forge_pipe = forge_pipe_component != 0 ? forge_pipe_component->get_pipe() : 0;
        if (forge_pipe != 0)
        {
            m_stack_index = forge_pipe->get_stack_index(0);
        }
    }
}

void c_forge_do_action_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_forge_pipe_component * forge_pipe_component = cui_dynamic_cast<c_forge_pipe_component *>(m_pipe_component);
        c_forge_pipe * forge_pipe = forge_pipe_component != 0 ? forge_pipe_component->get_pipe() : 0;
        if (forge_pipe != 0 && m_option_index >= 0 && m_option_index < forge_pipe->get_item_count(m_stack_index))
        {
            long dialog_name = forge_pipe->get_item_action_dialog_name(m_stack_index, m_option_index);
            if (dialog_name != -1)
            {
                set_dialog_name(dialog_name);
                c_dialog_event_handler_component::do_handle_event(update_context, event);
            }
            else
            {
                forge_pipe->do_item_action(m_stack_index, m_option_index);
            }
        }
    }
}

void c_forge_do_action_event_handler_component::do_handle_dialog_result(
    c_cui_update_context * update_context,
    s_cui_dialog_result * dialog_result)
{
    if (dialog_result->selection_index == 0)
    {
        c_forge_pipe_component * forge_pipe_component = cui_dynamic_cast<c_forge_pipe_component *>(m_pipe_component);
        c_forge_pipe * forge_pipe = forge_pipe_component != 0 ? forge_pipe_component->get_pipe() : 0;
        if (forge_pipe != 0 && m_option_index >= 0 && m_option_index < forge_pipe->get_item_count(m_stack_index))
        {
            forge_pipe->do_item_action(m_stack_index, m_option_index);
        }
    }
}
