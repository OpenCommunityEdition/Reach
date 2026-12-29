#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\prepare_game_for_challenge_event_handler_component.cpp"

/* ---------- headers */

#include "omaha\interface\components\prepare_game_for_challenge_event_handler_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\game\game_mode_definitions.h"
#include "omaha\interface\components\active_challenges_list_data_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\gui_game_setup_storage.h"
#include "omaha\interface\gui_location_manager.h"
#include "omaha\interface\gui_pregame_setup_manager.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\saved_games\saved_game_files.h"
#include "omaha\tag_files\string_ids.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_prepare_game_for_challenge_event_handler_component_type_name = 0x0010010C,
    k_prepare_game_for_challenge_event_handler_component_category = 9,
    k_in_progress_title_waiting_for_campaign_save = 0x000200F2,
    k_in_progress_message_waiting_for_campaign_save = 0x000200F3,
    k_dialog_overwrite_campaign_save = 0x00060023,
    k_event_prepare_game_complete = 0x0008009F,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool saved_game_files_controller_campaign_save_exists(e_controller_index controller_index);

/* ---------- globals */

static s_cui_object_property_table_entry g_prepare_game_for_challenge_event_handler_component_properties[] =
{
    {
        { 0x000E058F, _cui_property_type_long, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_prepare_game_for_challenge_event_handler_component,
            long,
            &c_prepare_game_for_challenge_event_handler_component::get_selected_challenge_index>,
        cui_set_scalar_property_by_value<
            c_prepare_game_for_challenge_event_handler_component,
            long,
            &c_prepare_game_for_challenge_event_handler_component::set_selected_challenge_index>,
    },
    {
        { 0x000E00DF, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_prepare_game_for_challenge_event_handler_component,
            c_active_challenges_list_data_component *,
            &c_prepare_game_for_challenge_event_handler_component::get_challenge_list_component>,
        cui_set_scalar_property_by_value<
            c_prepare_game_for_challenge_event_handler_component,
            c_active_challenges_list_data_component *,
            &c_prepare_game_for_challenge_event_handler_component::set_challenge_list_component>,
    },
    {
        { 0x000E00BA, _cui_property_type_long, 2, &g_game_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_prepare_game_for_challenge_event_handler_component,
            t_game_type_enum,
            &c_prepare_game_for_challenge_event_handler_component::get_game_type>,
        NULL,
    },
    {
        { 0x000E00B9, _cui_property_type_long, 2, &g_game_type_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_prepare_game_for_challenge_event_handler_component,
            t_game_activity_type_enum,
            &c_prepare_game_for_challenge_event_handler_component::get_game_activity_type>,
        NULL,
    },
    {
        { 0x000E0545, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_pointer<
            c_prepare_game_for_challenge_event_handler_component,
            c_input_event_component *,
            &c_prepare_game_for_challenge_event_handler_component::get_result_event_component>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_prepare_game_for_challenge_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_prepare_game_for_challenge_event_handler_component_type_name,
    k_prepare_game_for_challenge_event_handler_component_category,
    cui_component_create<c_prepare_game_for_challenge_event_handler_component>,
    cui_component_clone<c_prepare_game_for_challenge_event_handler_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_prepare_game_for_challenge_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_prepare_game_for_challenge_event_handler_component_properties,
    sizeof(g_prepare_game_for_challenge_event_handler_component_properties) / sizeof(g_prepare_game_for_challenge_event_handler_component_properties[0]));

/* ---------- public code */

c_prepare_game_for_challenge_event_handler_component::c_prepare_game_for_challenge_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_prepare_game_for_challenge_event_handler_component>::get(),
        c_cui_class_property_table<c_prepare_game_for_challenge_event_handler_component>::get_instance()),
    m_state(_state_idle),
    m_selected_challenge_index(NONE),
    m_challenge_list_component(NULL),
    m_game_type(k_game_type_count),
    m_game_activity_type(k_game_activity_type_count),
    m_game_setup_storage(),
    m_in_progress_reference(),
    m_dialog_reference(),
    m_result_event_component()
{
}

c_prepare_game_for_challenge_event_handler_component::c_prepare_game_for_challenge_event_handler_component(
    c_prepare_game_for_challenge_event_handler_component const & other) :
    c_event_handler_component(other),
    m_state(other.m_state),
    m_selected_challenge_index(other.m_selected_challenge_index),
    m_challenge_list_component(other.m_challenge_list_component),
    m_challenge_definition(other.m_challenge_definition),
    m_game_type(other.m_game_type),
    m_game_activity_type(other.m_game_activity_type),
    m_game_setup_storage(other.m_game_setup_storage),
    m_in_progress_reference(other.m_in_progress_reference),
    m_dialog_reference(other.m_dialog_reference),
    m_result_event_component(other.m_result_event_component)
{
}

/* ---------- protected code */

void c_prepare_game_for_challenge_event_handler_component::do_update(c_cui_update_context * update_context)
{
    m_game_type = k_game_type_count;
    m_game_activity_type = k_game_activity_type_count;
    m_result_event_component.set_event_name(k_string_id_invalid);

    if (get_mode() != _cui_component_mode_running)
    {
        generate_event(_event_error, "cui:prepare_game_for_challenge_event_handler_component: not in runtime mode");
    }
    else
    {
        switch (m_state)
        {
        case _state_idle:
            c_event_handler_component::do_update(update_context);
            break;

        case _state_wait_for_campaign_save_enumeration:
            update_wait_for_campaign_save_enumeration(update_context);
            break;

        case _state_prompt_campaign_save_deletion:
            update_prompt_campaign_save_deletion(update_context);
            break;
        }
    }

    if (get_mode() == _cui_component_mode_running)
    {
        s_active_challenge const * challenge_info = m_challenge_list_component->get_challenge_info(m_selected_challenge_index);
        if (challenge_info != NULL)
        {
            c_flags_no_init<e_game_activity_type, unsigned char, k_game_activity_type_count, s_default_enum_string_resolver> activity_types;
            c_flags_no_init<e_game_type, unsigned char, k_game_type_count, s_default_enum_string_resolver> game_types;
            {
                s_challenge_definition const * definition = challenge_info->definition;
                activity_types = definition->permitted_game_types.activity_types;
                game_types = definition->permitted_game_types.game_types;

            if (activity_types.is_clear() || activity_types.test(_game_activity_type_custom_game))
            {
                m_game_activity_type = _game_activity_type_custom_game;
                if (game_types.is_clear() || game_types.test(_game_type_campaign))
                {
                    m_game_type = _game_type_campaign;
                }
                else if (game_types.test(_game_type_firefight))
                {
                    m_game_type = _game_type_firefight;
                }
                else if (game_types.test(_game_type_multiplayer))
                {
                    m_game_type = _game_type_multiplayer;
                }
            }
            else if (activity_types.test(_game_activity_type_matchmaking))
            {
                m_game_activity_type = _game_activity_type_matchmaking;
                if (game_types.is_clear() || game_types.test(_game_type_multiplayer))
                {
                    m_game_type = _game_type_multiplayer;
                }
                else if (game_types.test(_game_type_campaign))
                {
                    m_game_type = _game_type_campaign;
                }
                else if (game_types.test(_game_type_firefight))
                {
                    m_game_type = _game_type_firefight;
                }
            }
            }
        }
    }
}

void c_prepare_game_for_challenge_event_handler_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event_component = cui_dynamic_cast<c_input_event_component const *>(event);
    if (m_challenge_list_component == NULL)
    {
        generate_event(_event_error, "cui:prepare_game_for_challenge_event_handler_component: missing challenge list data");
    }
    else if (m_selected_challenge_index < 0 || m_selected_challenge_index >= m_challenge_list_component->get_item_count())
    {
        generate_event(_event_error, "cui:prepare_game_for_challenge_event_handler_component: invalid selected challenge index");
    }
    else if (input_event_component == NULL)
    {
        generate_event(_event_error, "cui:prepare_game_for_challenge_event_handler_component: invalid event");
    }
    else
    {
        s_active_challenge const * challenge_info = m_challenge_list_component->get_challenge_info(m_selected_challenge_index);
        m_result_event_component.set_input_event(input_event_component->get_input_event());
        m_challenge_definition = *challenge_info->definition;

        c_flags_no_init<e_game_activity_type, unsigned char, k_game_activity_type_count, s_default_enum_string_resolver> activity_types;
        c_flags_no_init<e_game_type, unsigned char, k_game_type_count, s_default_enum_string_resolver> game_types;
        activity_types = m_challenge_definition.permitted_game_types.activity_types;
        game_types = m_challenge_definition.permitted_game_types.game_types;

        if (activity_types.is_clear() || activity_types.test(_game_activity_type_custom_game))
        {
            if (game_types.is_clear() || game_types.test(_game_type_campaign))
            {
                long player_count = user_interface_squad_get_player_count();
                if (player_count <= 1 && saved_game_files_controller_campaign_save_enumeration_in_progress(m_result_event_component.get_controller_index()))
                {
                    wait_for_campaign_save_enumeration(update_context);
                }
                else if (player_count <= 1 && saved_game_files_controller_campaign_save_exists(m_result_event_component.get_controller_index()))
                {
                    prompt_campaign_save_deletion(update_context);
                }
                else
                {
                    prepare_campaign_challenge();
                }
            }
            else if (game_types.test(_game_type_firefight))
            {
                prepare_survival_challenge();
            }
            else if (game_types.test(_game_type_multiplayer))
            {
                prepare_multiplayer_challenge();
            }
            else
            {
                generate_event(_event_error, "cui:prepare_game_for_challenge_event_handler_component: %s missing game type",
                    string_id_get_string_const(m_challenge_definition.challenge_name));
            }
        }
        else if (activity_types.test(_game_activity_type_matchmaking))
        {
            prepare_matchmaking_challenge();
        }
        else
        {
            generate_event(_event_error, "cui:prepare_game_for_challenge_event_handler_component: %s missing game activity type",
                string_id_get_string_const(m_challenge_definition.challenge_name));
        }
    }
}

/* ---------- private code */

void c_prepare_game_for_challenge_event_handler_component::wait_for_campaign_save_enumeration(c_cui_update_context * update_context)
{
    c_cui_in_progress_parameters parameters(k_in_progress_title_waiting_for_campaign_save, k_in_progress_message_waiting_for_campaign_save);
    cui_in_progress_reference_create(&m_in_progress_reference, update_context, m_result_event_component.get_controller_index(), &parameters);
    m_state = _state_wait_for_campaign_save_enumeration;
}

void c_prepare_game_for_challenge_event_handler_component::prompt_campaign_save_deletion(c_cui_update_context * update_context)
{
    cui_dialog_reference_create(&m_dialog_reference, update_context, m_result_event_component.get_controller_index(), k_dialog_overwrite_campaign_save);
    m_state = _state_prompt_campaign_save_deletion;
}

void c_prepare_game_for_challenge_event_handler_component::update_wait_for_campaign_save_enumeration(c_cui_update_context * update_context)
{
    if (!saved_game_files_controller_campaign_save_enumeration_in_progress(m_result_event_component.get_controller_index()))
    {
        m_in_progress_reference.destroy();
        if (user_interface_squad_get_player_count() > 1 || !saved_game_files_controller_campaign_save_exists(m_result_event_component.get_controller_index()))
        {
            prepare_campaign_challenge();
            m_state = _state_idle;
        }
        else
        {
            prompt_campaign_save_deletion(update_context);
        }
    }
}

void c_prepare_game_for_challenge_event_handler_component::update_prompt_campaign_save_deletion(c_cui_update_context * update_context)
{
    s_cui_dialog_result dialog_result;
    if (m_dialog_reference.get_result(&dialog_result))
    {
        if (dialog_result.selection_index == 0)
        {
            saved_game_files_delete_campaign_save(m_result_event_component.get_controller_index());
            user_interface_set_reload_from_persistent_storage(k_no_controller);
            prepare_campaign_challenge();
        }
        m_state = _state_idle;
    }
    else if (!m_dialog_reference.is_valid())
    {
        m_state = _state_idle;
    }
}

void c_prepare_game_for_challenge_event_handler_component::prepare_campaign_challenge(void)
{
    m_game_setup_storage.set_game_mode(_gui_game_mode_campaign_lobby);
    s_gui_game_setup_storage::s_campaign_settings * settings = m_game_setup_storage.get_campaign();
    global_preferences_get_last_campaign_settings(settings);
    if (!settings->is_valid())
    {
        *settings = s_gui_game_setup_storage::s_campaign_settings();
        settings->game_variant_settings.create_default_variant(_game_engine_type_campaign);
    }

    settings->campaign_id = 1;
    if (m_challenge_definition.map_id > 0)
    {
        settings->map_id = m_challenge_definition.map_id;
    }
    settings->insertion_point = 0;

    if (!m_challenge_definition.permitted_game_types.difficulty_levels.is_clear() &&
        !m_challenge_definition.permitted_game_types.difficulty_levels.test(settings->difficulty))
    {
        settings->difficulty = m_challenge_definition.permitted_game_types.difficulty_levels.get_lowest_bit_set();
    }

    if (m_challenge_definition.minimum_score > 0)
    {
        settings->metagame_scoring = 2;
    }
    settings->skulls = m_challenge_definition.skulls;

    global_preferences_set_last_campaign_settings(settings);
    user_interface_networking_enter_pregame_location(_gui_game_mode_campaign_lobby);
    c_gui_pregame_setup_manager::get()->restore_game_setup(&m_game_setup_storage);
    m_state = _state_idle;
    m_result_event_component.set_event_name(k_event_prepare_game_complete);
}

void c_prepare_game_for_challenge_event_handler_component::prepare_survival_challenge(void)
{
    m_game_setup_storage.set_game_mode(_gui_game_mode_custom_game_6);
    s_gui_game_setup_storage::s_survival_settings * settings = m_game_setup_storage.get_survival();
    global_preferences_get_last_survival_settings(settings);
    if (!settings->is_valid())
    {
        *settings = s_gui_game_setup_storage::s_survival_settings();
        settings->game_variant_settings.create_default_variant(_game_engine_type_survival);
    }

    if (m_challenge_definition.map_id > 0)
    {
        settings->map_id = m_challenge_definition.map_id;
    }

    if (!m_challenge_definition.permitted_game_types.difficulty_levels.is_clear() &&
        !m_challenge_definition.permitted_game_types.difficulty_levels.test(settings->difficulty))
    {
        settings->difficulty = m_challenge_definition.permitted_game_types.difficulty_levels.get_lowest_bit_set();
    }

    global_preferences_set_last_survival_settings(settings);
    user_interface_networking_enter_pregame_location(_gui_game_mode_custom_game_6);
    c_gui_pregame_setup_manager::get()->restore_game_setup(&m_game_setup_storage);
    m_result_event_component.set_event_name(k_event_prepare_game_complete);
}

void c_prepare_game_for_challenge_event_handler_component::prepare_multiplayer_challenge(void)
{
    user_interface_networking_enter_pregame_location(_gui_game_mode_custom_games_lobby);
    c_gui_pregame_setup_manager::get()->restore_game_setup(&m_game_setup_storage);
    m_result_event_component.set_event_name(k_event_prepare_game_complete);
}

void c_prepare_game_for_challenge_event_handler_component::prepare_matchmaking_challenge(void)
{
    e_hopper_game_type required_game_type;
    m_game_setup_storage.set_game_mode(_gui_game_mode_matchmaking_lobby);
    s_gui_game_setup_storage::s_matchmaking_settings * setup = m_game_setup_storage.get_matchmaking();
    global_preferences_get_last_matchmaking_settings(setup);
    if (!setup->is_valid())
    {
        *setup = s_gui_game_setup_storage::s_matchmaking_settings();
    }

    required_game_type = k_hopper_game_type_count;
    c_flags_no_init<e_game_type, unsigned char, k_game_type_count, s_default_enum_string_resolver> game_types;
    game_types = m_challenge_definition.permitted_game_types.game_types;
    if (game_types.is_clear() || game_types.test(_game_type_multiplayer))
    {
        required_game_type = _hopper_game_type_none;
    }
    else if (game_types.test(_game_type_campaign))
    {
        required_game_type = _hopper_game_type_2;
    }
    else if (game_types.test(_game_type_firefight))
    {
        required_game_type = _hopper_game_type_1;
    }

    s_hopper_information hopper_information;
    if (required_game_type != k_hopper_game_type_count)
    {
        if (!user_interface_matchmaking_get_hopper_information(setup->hopper_identifier, &hopper_information) ||
            hopper_information.game_type != required_game_type)
        {
            short category_ids[16];
            long category_count = user_interface_matchmaking_get_category_ids(category_ids);
            setup->hopper_identifier = static_cast<unsigned short>(NONE);
            for (long category_index = 0; category_index < category_count; category_index++)
            {
                unsigned short hopper_ids[32];
                long hopper_count = user_interface_matchmaking_get_hopper_ids(category_ids[category_index], hopper_ids);
                for (long hopper_index = 0; hopper_index < hopper_count; hopper_index++)
                {
                    s_hopper_information candidate_information;
                    if (user_interface_matchmaking_get_hopper_information(hopper_ids[hopper_index], &candidate_information) &&
                        candidate_information.field_48 != 0 &&
                        candidate_information.game_type == required_game_type)
                    {
                        setup->hopper_identifier = hopper_ids[hopper_index];
                        break;
                    }
                }
                if (setup->hopper_identifier != static_cast<unsigned short>(NONE))
                {
                    break;
                }
            }
        }
    }

    global_preferences_set_last_matchmaking_settings(setup);
    user_interface_networking_enter_pregame_location(_gui_game_mode_matchmaking_lobby);
    c_gui_pregame_setup_manager::get()->restore_game_setup(&m_game_setup_storage);
    m_result_event_component.set_event_name(k_event_prepare_game_complete);
}
