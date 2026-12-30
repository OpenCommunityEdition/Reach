/* ---------- headers */

#include "interfacelib\film_camera_list_data_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\camera\camera.h"
#include "omaha\camera\director.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_coop_spawning.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_survival.h"
#include "omaha\game\location_name_definitions.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\players.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_cui_component_type_film_camera_list_data = 0x0010006A,
    k_cui_component_category_data = 9,
    k_cui_property_driving_controller_index = 0x000E01F0,
    k_cui_property_item_count = 0x000E032F,
    k_cui_property_player_configuration = 0x000E049D,
    k_cui_property_emblem_info = 0x000E01FC,
    k_cui_property_current_selection = 0x000E01B8,
    k_cui_property_player_configuration_valid = 0x000E049F,
    k_cui_property_display_name = 0x000E0336,
    k_cui_property_can_change_target = 0x000E009E,
    k_cui_property_can_use_flying_camera = 0x000E00A3,
    k_cui_property_can_choose_spawn_location = 0x000E009F,
    k_cui_property_is_before_round_start = 0x000E02FD,
    k_cui_property_has_lives_remaining = 0x000E0296,
    k_cui_property_is_respawning_allowed = 0x000E0315,
    k_cui_property_respawn_time = 0x000E0540,
    k_cui_property_safety_status = 0x000E0555,
    k_cui_property_flag_read_write = 1,
    k_cui_property_flag_read_only = 2,
    k_player_respawn_failure_target_near_enemy = 14,
};

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
typedef c_enum<e_player_respawn_failure, unsigned char, _player_respawn_failure_none, k_player_respawn_failure_count> t_safety_status_enum;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const k_player_respawn_failure_enum_table_entries[] =
{
    { 0, -1 },
    { 1, -1 },
    { 2, -1 },
    { 3, -1 },
    { 4, -1 },
    { 5, -1 },
    { 6, -1 },
    { 7, -1 },
    { 8, -1 },
    { 9, -1 },
    { 10, -1 },
    { 11, -1 },
    { 12, -1 },
    { 13, -1 },
    { 14, -1 },
};

static c_cui_long_property_enum_table g_player_respawn_failure_enum_table(
    k_player_respawn_failure_enum_table_entries,
    NUMBEROF(k_player_respawn_failure_enum_table_entries));

static s_cui_object_property_table_entry g_film_camera_list_data_component_property_entries[] =
{
    {
        { k_cui_property_driving_controller_index, _cui_property_type_long, k_cui_property_flag_read_write, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, t_controller_index_enum, &c_film_camera_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_film_camera_list_data_component, t_controller_index_enum, &c_film_camera_list_data_component::set_driving_controller_index>,
    },
    {
        { k_cui_property_item_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, long, &c_film_camera_list_data_component::get_item_count>,
        NULL,
    },
    {
        { k_cui_property_player_configuration, _cui_property_type_player_configuration_ptr, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_film_camera_list_data_component, &c_film_camera_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_film_camera_list_data_component, s_player_configuration const *, &c_film_camera_list_data_component::get_item_count, &c_film_camera_list_data_component::get_player_configuration>,
        NULL,
    },
    {
        { k_cui_property_emblem_info, _cui_property_type_emblem_info, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_film_camera_list_data_component, &c_film_camera_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_film_camera_list_data_component, s_emblem_info, &c_film_camera_list_data_component::get_item_count, &c_film_camera_list_data_component::get_emblem_info>,
        NULL,
    },
    {
        { k_cui_property_current_selection, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_reference<c_film_camera_list_data_component, long, &c_film_camera_list_data_component::get_current_selection>,
        NULL,
    },
    {
        { k_cui_property_player_configuration_valid, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, bool, &c_film_camera_list_data_component::player_configuration_valid>,
        NULL,
    },
    {
        { k_cui_property_display_name, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, wchar_t const *, &c_film_camera_list_data_component::get_display_name>,
        NULL,
    },
    {
        { k_cui_property_can_change_target, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, bool, &c_film_camera_list_data_component::get_can_change_target>,
        NULL,
    },
    {
        { k_cui_property_can_use_flying_camera, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, bool, &c_film_camera_list_data_component::get_can_use_flying_camera>,
        NULL,
    },
    {
        { k_cui_property_can_choose_spawn_location, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, bool, &c_film_camera_list_data_component::get_can_choose_spawn_location>,
        NULL,
    },
    {
        { k_cui_property_is_before_round_start, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, bool, &c_film_camera_list_data_component::get_is_before_round_start>,
        NULL,
    },
    {
        { k_cui_property_has_lives_remaining, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, bool, &c_film_camera_list_data_component::get_has_lives_remaining>,
        NULL,
    },
    {
        { k_cui_property_is_respawning_allowed, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, bool, &c_film_camera_list_data_component::get_is_respawning_allowed>,
        NULL,
    },
    {
        { k_cui_property_respawn_time, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, long, &c_film_camera_list_data_component::get_respawn_time>,
        NULL,
    },
    {
        { k_cui_property_safety_status, _cui_property_type_long, k_cui_property_flag_read_only, &g_player_respawn_failure_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_camera_list_data_component, t_safety_status_enum, &c_film_camera_list_data_component::get_safety_status>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_film_camera_list_data_component>::g_instance =
{
    NULL,
    k_cui_component_type_film_camera_list_data,
    k_cui_component_category_data,
    cui_component_create<c_film_camera_list_data_component>,
    cui_component_clone<c_film_camera_list_data_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_film_camera_list_data_component>::g_instance(
    g_film_camera_list_data_component_property_entries,
    NUMBEROF(g_film_camera_list_data_component_property_entries));

/* ---------- public code */

c_film_camera_list_data_component::c_film_camera_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_film_camera_list_data_component>::get(),
        c_cui_class_property_table<c_film_camera_list_data_component>::get_instance()),
    m_driving_controller_index(k_no_controller),
    m_camera_entries(),
    m_display_name(),
    m_safety_status()
{
}

c_film_camera_list_data_component::~c_film_camera_list_data_component(void)
{
}

t_controller_index_enum c_film_camera_list_data_component::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

void c_film_camera_list_data_component::set_driving_controller_index(t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

long c_film_camera_list_data_component::get_item_count(void) const
{
    return m_camera_entries.count();
}

s_player_configuration const * c_film_camera_list_data_component::get_player_configuration(long item_index) const
{
    return &m_player_configurations[item_index];
}

bool c_film_camera_list_data_component::get_emblem_info(long item_index, s_emblem_info * out_emblem_info) const
{
    memcpy(out_emblem_info, &m_player_configurations[item_index].client.appearance.emblem_info, sizeof(s_emblem_info));
    return true;
}

bool c_film_camera_list_data_component::get_current_selection(long & out_selection) const
{
    bool result = false;
    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        c_controller_interface const * controller = controller_get(m_driving_controller_index);
        long currently_viewed_player = director_get(controller->get_output_user_index())->get_currently_viewed_player();
        for (long index = 0; index < m_camera_entries.count(); index++)
        {
            if (m_camera_entries[index].type == _camera_entry_type_player &&
                currently_viewed_player == m_camera_entries[index].index)
            {
                out_selection = index;
                result = true;
                break;
            }
        }
    }
    return result;
}

bool c_film_camera_list_data_component::player_configuration_valid(void) const
{
    bool result = false;
    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        c_controller_interface const * controller = controller_get(m_driving_controller_index);
        result = director_get(controller->get_output_user_index())->get_currently_viewed_player() != NONE;
    }
    return result;
}

wchar_t const * c_film_camera_list_data_component::get_display_name(void) const
{
    return m_display_name.get_string();
}

bool c_film_camera_list_data_component::get_can_change_target(void) const
{
    return m_can_change_target;
}

bool c_film_camera_list_data_component::get_can_use_flying_camera(void) const
{
    return m_can_use_flying_camera;
}

bool c_film_camera_list_data_component::get_can_choose_spawn_location(void) const
{
    return m_can_choose_spawn_location;
}

bool c_film_camera_list_data_component::get_is_before_round_start(void) const
{
    return m_is_before_round_start;
}

bool c_film_camera_list_data_component::get_has_lives_remaining(void) const
{
    return m_has_lives_remaining;
}

bool c_film_camera_list_data_component::get_is_respawning_allowed(void) const
{
    return m_is_respawning_allowed;
}

long c_film_camera_list_data_component::get_respawn_time(void) const
{
    return m_respawn_time;
}

t_safety_status_enum c_film_camera_list_data_component::get_safety_status(void) const
{
    return m_safety_status;
}

/* ---------- private code */

void c_film_camera_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        if (!VALID_CONTROLLER(m_driving_controller_index))
        {
            static long s_warning_count = 0;
            if (s_warning_count++ < 1)
            {
                generate_event(_event_warning, "UI:c_film_camera_list_data_component: no driving controller bound, can't set mute");
            }
        }
        if (VALID_CONTROLLER(m_driving_controller_index))
        {
            populate(m_driving_controller_index);
            populate_respawn_state(m_driving_controller_index);
        }
    }
}

void c_film_camera_list_data_component::populate(e_controller_index controller_index)
{
    c_controller_interface const * controller = controller_get(controller_index);
    long player_index = player_mapping_get_player_by_output_user(controller->get_output_user_index());
    c_game_team local_player_team = director_player_get_team_index(player_index);
    m_camera_entries.clear();
    s_camera_entry entry(NONE, _camera_entry_type_player);

    c_player_in_game_iterator player_iterator;
    player_iterator.begin();
    while (player_iterator.next())
    {
        player_datum * player = player_iterator.get_datum();
        c_game_team target_team = director_player_get_team_index(player_iterator.get_index());
        if (target_team == local_player_team)
        {
            if (player != NULL)
            {
                memcpy(&m_player_configurations[m_camera_entries.count()], &player->current_configuration, sizeof(s_player_configuration));
            }
            else
            {
                memset(&m_player_configurations[m_camera_entries.count()], 0, sizeof(s_player_configuration));
            }
            entry.index = player_iterator.get_index();
            m_camera_entries.push_back(entry);
        }
    }

    {
        real_point3d position;
        long target_object_index = director_get(controller->get_output_user_index())->get_camera()->get_target();
        if (target_object_index != NONE)
        {
            object_get_center_of_mass(target_object_index, &position);
            location_names_get_name_string(
                location_names_get_name(location_names_get_name_index_for_point(&position)),
                &m_display_name);
            generate_event(_event_status, "Populated camera list with location %i= %S from camera target", entry.index, m_display_name.get_string());
        }
        else
        {
            director_get(controller->get_output_user_index())->get_position(&position);
            location_names_get_name_string(
                location_names_get_name(location_names_get_name_index_for_point(&position)),
                &m_display_name);
            generate_event(_event_status, "Populated camera list with location %i= %S from camera position", entry.index, m_display_name.get_string());
        }
    }
}

void c_film_camera_list_data_component::populate_respawn_state(e_controller_index controller_index)
{
    c_controller_interface const * controller = controller_get(controller_index);
    long player_index = player_mapping_get_player_by_output_user(controller->get_output_user_index());
    if (player_index != NONE)
    {
        player_datum * player = static_cast<player_datum *>(datum_get(player_data, player_index));
        m_can_choose_spawn_location = game_engine_coop_spawning_enabled(player_index);
        m_is_before_round_start = game_engine_round_condition_test(_game_engine_round_condition_4);
        m_can_use_flying_camera = false;

        if (game_is_campaign() && game_is_cooperative())
        {
            m_is_respawning_allowed = game_coop_allow_respawn();
            m_has_lives_remaining = true;
        }
        else if (game_is_survival())
        {
            m_is_respawning_allowed = game_survival_allow_respawn(player_index) || player->flags.test(_player_flag_15);
            m_has_lives_remaining = survival_mode_has_lives(player->team.get_campaign_team()) || player->flags.test(_player_flag_15);
            m_can_use_flying_camera = !m_is_respawning_allowed || !m_has_lives_remaining;
        }
        else if (game_is_multiplayer())
        {
            m_is_respawning_allowed = true;
            m_has_lives_remaining = !game_engine_player_is_out_of_lives(player_index);
        }
        else
        {
            m_is_respawning_allowed = true;
            m_has_lives_remaining = true;
        }

        m_respawn_time = player->respawn_timer_seconds;
        m_can_change_target = m_camera_entries.count() > 1 ||
            (m_can_choose_spawn_location && m_has_lives_remaining && !m_is_before_round_start);
        m_safety_status = player->respawn_safety_status;

        long target_object_index = director_get(controller->get_output_user_index())->get_camera()->get_target();
        if (target_object_index != NONE &&
            (m_safety_status == _player_respawn_failure_none || m_safety_status == _player_respawn_failure_waiting_on_respawn_timer))
        {
            if (((1 << object_get_type(target_object_index)) & 0x1003) == 0)
            {
                if (c_coop_spawning::target_is_near_enemy(player_index, target_object_index))
                {
                    m_safety_status = static_cast<e_player_respawn_failure>(k_player_respawn_failure_target_near_enemy);
                }
            }
        }
    }
    else
    {
        m_can_change_target = true;
        m_can_use_flying_camera = true;
        m_can_choose_spawn_location = false;
        m_is_before_round_start = false;
        m_is_respawning_allowed = true;
        m_has_lives_remaining = true;
        m_respawn_time = 0;
        m_safety_status = _player_respawn_failure_none;
    }
}
