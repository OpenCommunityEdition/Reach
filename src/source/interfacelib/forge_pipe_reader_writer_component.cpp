/* ---------- headers */

#include "interfacelib\forge_pipe_reader_writer_component.h"

#include "omaha\cseries\cseries.h"
#include "omaha\interface\components\forge_pipe_component.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_forge_pipe_reader_writer_component::c_forge_pipe_reader_writer_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_screen_pipe_client_component(description, property_table),
    m_stack_index(NONE),
    m_option_index(NONE),
    m_set_current_item_index_pending(false),
    m_set_item_spinner_index_pending(false)
{
}

void c_forge_pipe_reader_writer_component::do_update(
    c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running)
    {
        c_forge_pipe * pipe = get_forge_pipe();
        if (pipe != NULL)
        {
            if (m_stack_index == NONE)
            {
                m_stack_index = pipe->get_stack_index(0);
            }
            if (m_stack_index != NONE)
            {
                if (m_set_current_item_index_pending)
                {
                    m_set_current_item_index_pending = false;
                    pipe->set_current_item_index(m_stack_index, m_pending_current_item_index);
                }
                if (m_set_item_spinner_index_pending)
                {
                    m_set_item_spinner_index_pending = false;
                    pipe->set_item_spinner_index(m_stack_index, m_option_index, m_pending_item_spinner_index);
                }
            }
        }
    }
}

/* ---------- private code */
