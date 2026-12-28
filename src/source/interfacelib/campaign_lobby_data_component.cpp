/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\campaign_lobby_data_component.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\gui_pregame_setup_manager.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\saved_games\saved_game_files.h"

/* ---------- constants */

enum
{
    k_cui_component_type_campaign_lobby_data = 0x00100018,
    k_cui_component_category_data = 9,

    k_cui_property_is_coop = 0x000E018B,
    k_cui_property_first_signed_in_controller_index = 0x000E0245,
    k_cui_property_player_count = 0x000E04A2,
    k_cui_property_is_solo = 0x000E05D4,
    k_cui_property_saved_game_enumeration_active = 0x000E055D,
    k_cui_property_saved_game_exists = 0x000E055E,
    k_cui_property_is_start_ready = 0x000E05DA,
    k_cui_property_start_string = 0x000E05DB,

    k_cui_property_flag_read_only = 2,

    k_string_id_start_coop = 0x00020120,
    k_string_id_start_solo = 0x00080058,
    k_string_id_resume_solo = 0x00080059,
    k_string_id_resume_coop = 0x0008005A,
    k_string_id_campaign_resume_failed_to_read_saved_game = 0x0004000F,
};

/* ---------- definitions */

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;

/* ---------- prototypes */

/* ---------- globals */

static c_cui_string_id_property_enum_table::s_entry const g_start_string_enum_entries[] =
{
    { k_string_id_start_solo },
    { k_string_id_start_coop },
    { k_string_id_resume_solo },
    { k_string_id_resume_coop },
};

static c_cui_string_id_property_enum_table g_start_string_enum_table(
    g_start_string_enum_entries,
    sizeof(g_start_string_enum_entries) / sizeof(g_start_string_enum_entries[0]));

static s_cui_object_property_table_entry g_campaign_lobby_data_component_properties[] =
{
    {
        { k_cui_property_is_coop, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_campaign_lobby_data_component, bool, &c_campaign_lobby_data_component::is_coop>,
        NULL
    },
    {
        { k_cui_property_first_signed_in_controller_index, _cui_property_type_long, k_cui_property_flag_read_only, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_campaign_lobby_data_component, t_controller_index_enum, &c_campaign_lobby_data_component::get_first_signed_in_controller_index>,
        NULL
    },
    {
        { k_cui_property_player_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_campaign_lobby_data_component, long, &c_campaign_lobby_data_component::get_player_count>,
        NULL
    },
    {
        { k_cui_property_is_solo, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_campaign_lobby_data_component, bool, &c_campaign_lobby_data_component::is_solo>,
        NULL
    },
    {
        { k_cui_property_saved_game_enumeration_active, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_campaign_lobby_data_component, bool, &c_campaign_lobby_data_component::is_saved_game_enumeration_active>,
        NULL
    },
    {
        { k_cui_property_saved_game_exists, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_campaign_lobby_data_component, bool, &c_campaign_lobby_data_component::get_saved_game_exists>,
        NULL
    },
    {
        { k_cui_property_is_start_ready, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_campaign_lobby_data_component, bool, &c_campaign_lobby_data_component::is_start_ready>,
        NULL
    },
    {
        { k_cui_property_start_string, _cui_property_type_string_id, k_cui_property_flag_read_only, &g_start_string_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_campaign_lobby_data_component, c_cui_string_id, &c_campaign_lobby_data_component::get_start_string>,
        NULL
    },
};

s_cui_component_description const c_cui_class_component_description<c_campaign_lobby_data_component>::g_instance =
{
    NULL,
    k_cui_component_type_campaign_lobby_data,
    k_cui_component_category_data,
    cui_component_create<c_campaign_lobby_data_component>,
    cui_component_clone<c_campaign_lobby_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_campaign_lobby_data_component>::g_instance(
    g_campaign_lobby_data_component_properties,
    sizeof(g_campaign_lobby_data_component_properties) / sizeof(g_campaign_lobby_data_component_properties[0]));

/* ---------- public code */

c_campaign_lobby_data_component::c_campaign_lobby_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_campaign_lobby_data_component>::get(),
        c_cui_class_property_table<c_campaign_lobby_data_component>::get_instance()),
    m_initial_game_mode(user_interface_squad_get_ui_game_mode()),
    m_player_count(0),
    m_saved_game_owner_controller_index(k_no_controller),
    m_saved_game_exists(false),
    m_saved_game_header()
{
    memset(&m_saved_game_owner_player_identifier, 0, sizeof(m_saved_game_owner_player_identifier));
}

c_campaign_lobby_data_component::c_campaign_lobby_data_component(
    c_campaign_lobby_data_component const & other) :
    c_cui_object_component(other),
    m_initial_game_mode(other.m_initial_game_mode),
    m_player_count(other.m_player_count),
    m_saved_game_owner_controller_index(other.m_saved_game_owner_controller_index),
    m_saved_game_owner_player_identifier(other.m_saved_game_owner_player_identifier),
    m_saved_game_exists(other.m_saved_game_exists),
    m_saved_game_header(other.m_saved_game_header)
{
}

bool c_campaign_lobby_data_component::is_coop(void) const
{
    return m_player_count > 1;
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_campaign_lobby_data_component::get_first_signed_in_controller_index(void) const
{
    return c_enum<e_controller_index, short, k_no_controller, k_any_controller>(controller_get_first_signed_in_controller());
}

long c_campaign_lobby_data_component::get_player_count(void) const
{
    return m_player_count;
}

bool c_campaign_lobby_data_component::is_solo(void) const
{
    return m_player_count == 1;
}

bool c_campaign_lobby_data_component::is_saved_game_enumeration_active(void) const
{
    return saved_game_files_controller_campaign_save_enumeration_in_progress(k_any_controller);
}

bool c_campaign_lobby_data_component::get_saved_game_exists(void) const
{
    return m_saved_game_exists;
}

bool c_campaign_lobby_data_component::is_start_ready(void) const
{
    return (m_player_count == 1 ? !is_saved_game_enumeration_active() : true) &&
        user_interface_squad_get_game_start_status(NULL, NULL, NULL, NULL) == _session_game_start_status_ready;
}

c_cui_string_id c_campaign_lobby_data_component::get_start_string(void) const
{
    long start_string_id = 0;

    if (m_player_count == 1)
    {
        start_string_id = m_saved_game_exists ? k_string_id_resume_solo : k_string_id_start_solo;
    }
    else
    {
        start_string_id = k_string_id_start_coop;
    }

    return c_cui_string_id(start_string_id);
}

/* ---------- private code */

void c_campaign_lobby_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    s_player_identifier saved_game_owner_identifier;

    if (user_interface_squad_exists() &&
        user_interface_get_session_game_mode() == _session_game_mode_pregame &&
        m_initial_game_mode == _gui_game_mode_campaign_lobby &&
        user_interface_squad_get_ui_game_mode() == _gui_game_mode_campaign_lobby)
    {
        long player_count = user_interface_squad_get_player_count();
        e_controller_index saved_game_owner_controller = k_no_controller;
        bool saved_game_available = saved_game_files_get_tracked_campaign_save_owner(
            &saved_game_owner_controller,
            &saved_game_owner_identifier);

        if (player_count > 1)
        {
            saved_game_owner_controller = k_no_controller;
            memset(&saved_game_owner_identifier, 0, sizeof(saved_game_owner_identifier));
            saved_game_available = false;
        }

        bool solo_transition = (m_player_count == 0) || (player_count == 1);
        bool player_count_changed = (player_count != m_player_count);
        bool saved_game_exists_changed = (saved_game_available != m_saved_game_exists);
        bool saved_game_owner_changed =
            (saved_game_owner_controller != m_saved_game_owner_controller_index) ||
            !player_identifier_compare(&saved_game_owner_identifier, &m_saved_game_owner_player_identifier);

        if (solo_transition && (player_count_changed || saved_game_exists_changed || saved_game_owner_changed))
        {
            c_gui_pregame_setup_manager::get()->restore_from_last(_gui_game_mode_campaign_lobby);

            if (saved_game_available && restore_saved_game_setup(saved_game_owner_controller))
            {
                user_interface_set_reload_from_persistent_storage(saved_game_owner_controller);
            }
            else
            {
                user_interface_set_reload_from_persistent_storage(k_no_controller);
            }
        }

        m_player_count = player_count;
        m_saved_game_owner_controller_index = saved_game_owner_controller;
        m_saved_game_owner_player_identifier = saved_game_owner_identifier;
        m_saved_game_exists = saved_game_available;
    }
}

bool c_campaign_lobby_data_component::restore_saved_game_setup(e_controller_index controller_index)
{
    bool success = false;

    if (!game_state_read_header_from_persistent_storage_blocking(controller_index, &m_saved_game_header))
    {
        user_interface_error_manager_get()->post_error(
            k_string_id_campaign_resume_failed_to_read_saved_game,
            controller_index,
            false);
        generate_event(
            _event_error,
            "c_campaign_lobby_data_component:restore_saved_game_setup: Failed to read saved game - corrupted.");
    }
    else
    {
        success = c_gui_pregame_setup_manager::get()->restore_campaign_setup_from_game_state_header(&m_saved_game_header);
    }

    return success;
}
