/* ---------- headers */

#include "omaha\interface\components\send_game_invite_component.h"
#include "omaha\interface\user_interface_error_manager.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_send_game_invite_component_type_name = 0x00100131,
    k_send_game_invite_component_category = 13,
    k_send_game_invite_in_progress_title = 0x00020662,
    k_send_game_invite_in_progress_message = 0x00020663,
    k_toast_game_invite_sent = 0x0004009B,
    k_toast_game_invite_failed = 0x0004009A,
    k_event_game_invite_sent = 0x0008009F,
    k_event_game_invite_failed = 0x000800A0
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_send_game_invite_component_properties[] =
{
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_send_game_invite_component, s_player_configuration const *, &c_send_game_invite_component::get_player_configuration>,
        cui_set_scalar_property_by_value<c_send_game_invite_component, s_player_configuration const *, &c_send_game_invite_component::set_player_configuration>
    },
    {
        { 0x000E0545, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<c_send_game_invite_component, c_input_event_component *, &c_send_game_invite_component::get_result_event_component>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_send_game_invite_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_send_game_invite_component_type_name,
    k_send_game_invite_component_category,
    cui_component_create<c_send_game_invite_component>,
    cui_component_clone<c_send_game_invite_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_send_game_invite_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_send_game_invite_component_properties,
    sizeof(g_send_game_invite_component_properties) / sizeof(g_send_game_invite_component_properties[0]));

/* ---------- public code */

c_send_game_invite_component::c_send_game_invite_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_send_game_invite_component>::get(),
        c_cui_class_property_table<c_send_game_invite_component>::get_instance()),
    m_invite_task(),
    m_result_event_component(),
    m_in_progress_reference()
{
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

c_send_game_invite_component::~c_send_game_invite_component(void)
{
    if (m_invite_task.busy())
    {
        overlapped_task_block_until_finished(&m_invite_task);
    }
}

s_player_configuration const * c_send_game_invite_component::get_player_configuration(void) const
{
    return &m_player_configuration;
}

void c_send_game_invite_component::set_player_configuration(s_player_configuration const * player_configuration)
{
    if (player_configuration != NULL)
    {
        memcpy(&m_player_configuration, player_configuration, sizeof(m_player_configuration));
    }
}

void c_send_game_invite_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    if (!m_invite_task.busy() && m_invite_task.get_task_state() != _overlapped_task_state_none)
    {
        bool succeeded = (m_invite_task.get_task_state() == _overlapped_task_state_succeeded);
        long toast_name = succeeded ? k_toast_game_invite_sent : k_toast_game_invite_failed;
        long event_name = succeeded ? k_event_game_invite_sent : k_event_game_invite_failed;

        user_interface_error_manager_get()->post_toast(toast_name);
        m_result_event_component.set_event_name(event_name);
        m_in_progress_reference.destroy();
        m_invite_task.reset();
    }
    else
    {
        m_result_event_component.set_event_name(-1);
    }
}

void c_send_game_invite_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event_component = cui_dynamic_cast<c_input_event_component *>(event);
        if (input_event_component != NULL)
        {
            unsigned __int64 target_xuid = m_player_configuration.client.player_xuid;
            if (target_xuid != 0 && !m_invite_task.busy())
            {
                cui_in_progress_reference_create(
                    &m_in_progress_reference,
                    update_context,
                    input_event_component->get_controller_index(),
                    k_send_game_invite_in_progress_title,
                    k_send_game_invite_in_progress_message);
                m_result_event_component.set_input_event(input_event_component->get_input_event());
                m_invite_task.reset();
                m_invite_task.set_controller_index(input_event_component->get_controller_index());
                m_invite_task.set_target_xuid(target_xuid);
                m_invite_task.set_message_text(NULL);
                overlapped_task_start_internal(
                    &m_invite_task,
                    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\send_game_invite_component.cpp",
                    158);
            }
        }
    }
}

/* ---------- private code */

void c_invite_task::set_controller_index(e_controller_index controller_index)
{
    m_controller_index = controller_index;
}

void c_invite_task::set_target_xuid(unsigned __int64 target_xuid)
{
    m_target_xuid = target_xuid;
}
