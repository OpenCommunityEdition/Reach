/* ---------- headers */

#define __GAME_STATE_WITH_OPTIONS__
#include "interfacelib\resume_campaign_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\gui_pregame_setup_manager.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\main\game_preferences.h"
#include "omaha\main\levels.h"
#include "omaha\main\loading.h"

/* ---------- constants */

enum
{
    k_resume_campaign_component_type_name = 0x0002011F,
    k_resume_campaign_component_category = 9,
    k_title_menu_item_campaign = 0,
    _string_id_campaign_resume_campaign_failed_to_read_saved_game = 0x0004000F,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_resume_campaign_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_resume_campaign_component_type_name,
    k_resume_campaign_component_category,
    &cui_component_create<c_resume_campaign_component>,
    &cui_component_clone<c_resume_campaign_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_resume_campaign_component::c_resume_campaign_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_resume_campaign_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance()),
    m_game_state_header()
{
}

c_resume_campaign_component::c_resume_campaign_component(c_resume_campaign_component const & other) :
    c_event_handler_component(other),
    m_game_state_header(other.m_game_state_header)
{
}

/* ---------- private code */

void c_resume_campaign_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component const * input_event_comp = cui_dynamic_cast<c_input_event_component const *>(event);
        t_input_event_controller_index controller_index = input_event_comp->get_controller_index();
        if (input_event_comp != NULL)
        {
            if (!game_state_read_header_from_persistent_storage_blocking(controller_index, &m_game_state_header))
            {
                user_interface_error_manager_get()->post_error(
                    _string_id_campaign_resume_campaign_failed_to_read_saved_game,
                    controller_index,
                    false);
                generate_event(
                    _event_error,
                    "c_resume_campaign_component:do_handle_event: Failed to read saved game - corrupted.");
            }
            else
            {
                s_level_datum level_datum;
                global_preferences_set_last_title_menu_item(k_title_menu_item_campaign);
                if (user_interface_networking_enter_pregame_location(_gui_game_mode_campaign_lobby))
                {
                    bool map_loading = false;
                    if (levels_try_and_get_campaign_map(m_game_state_header.options.map_id, &level_datum))
                    {
                        e_map_load_status load_status = main_load_map_status_with_insertion_point(NONE, level_datum.scenario_file);
                        map_loading = (load_status >= _map_load_status_load_in_progress);
                    }
                    if (map_loading)
                    {
                        if (c_gui_pregame_setup_manager::get()->restore_campaign_setup_from_game_state_header(&m_game_state_header))
                        {
                            user_interface_set_reload_from_persistent_storage(controller_index);
                            user_interface_networking_set_start_game_when_ready(true, controller_index);
                        }
                    }
                }
            }
        }
    }
}
