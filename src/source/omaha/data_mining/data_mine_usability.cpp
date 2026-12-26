/* ---------- headers */

#include "omaha\data_mining\data_mine_usability.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\debug_menu\debug_menu.h"
#include "omaha\interface\debug_menu\debug_menu_item.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "omaha\interface\interface.h"
#include "omaha\interface\interface_constants.h"
#include "omaha\items\weapons.h"
#include "omaha\main\console.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\profiler\profiler_datamine.h"
#include "omaha\rasterizer\rasterizer_text.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_resource_cache_thread_lock.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\data_mining\\data_mine_usability.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void add_weapon_status(c_datamine * datamine, char const * parameter_name, long weapon_index);

/* ---------- globals */

char const * k_default_mission_segment = "NONE";
char const * k_user_experience_default_string = "NONE";
bool g_datamine_spam_enabled;
long g_sp_debug_menu_update_interval;
long g_mp_player_update_interval;
long g_sp_player_update_interval;
s_usability_globals g_usability_globals;
s_persisted_usability_globals g_persisted_usability_globals;
t_restricted_allocation_manager<1, NULL, NULL, &__tls_set_g_usability_globals_backup_allocator> g_usability_globals_backup_allocator;
__declspec(thread) s_persisted_usability_globals * g_usability_globals_backup;

/* ---------- public code */

void __tls_set_g_usability_globals_backup_allocator(void * new_address)
{
    g_usability_globals_backup = static_cast<s_persisted_usability_globals *>(new_address);
}

void data_mine_usability_initialize(void)
{
    g_usability_globals_backup = static_cast<s_persisted_usability_globals *>(
        g_usability_globals_backup_allocator.reserve_memory("usability_globals", "global", sizeof(s_persisted_usability_globals), 0));
    g_persisted_usability_globals.display_mission_segment = false;
    g_persisted_usability_globals.mission_segment.set(k_default_mission_segment);
    g_persisted_usability_globals.user_experience.set(k_user_experience_default_string);
    g_usability_globals.last_sp_debug_menu_prompt_time = system_seconds_since_1970();
    g_usability_globals.last_sp_update_time = system_seconds_since_1970();
    g_usability_globals.last_mp_update_time = system_seconds_since_1970();
    g_sp_debug_menu_update_interval = NONE;
    g_sp_player_update_interval = NONE;
    g_mp_player_update_interval = NONE;
    g_datamine_spam_enabled = false;
}

void data_mine_usability_dispose(void)
{
}

void data_mine_usability_update(void)
{
    __int64 current_time = system_seconds_since_1970();
    if (game_in_progress() && !game_is_playback())
    {
        if (tag_resources_locked_for_current_thread_UGLY())
        {
            c_game_tag_defense_push_scope scope(false);
            if (game_is_server())
            {
                if (game_is_campaign_or_survival() && !game_time_get_paused())
                {
                    long sp_update_interval = get_network_configuration().sub_17F0.m_u32_17FC;
                    if (g_sp_player_update_interval != NONE)
                    {
                        sp_update_interval = g_sp_player_update_interval;
                    }
                    if (sp_update_interval >= 0 && current_time - g_usability_globals.last_sp_update_time >= sp_update_interval)
                    {
                        c_data_iterator<player_datum> player_iterator;
                        player_iterator.begin(player_data);
                        while (player_iterator.next())
                        {
                            if (player_iterator.get_datum()->unit_index != NONE)
                            {
                                c_datamine datamine(0, "status", 2, "usability", "campaign");
                                datamine.add_long("player absolute index", DATUM_INDEX_TO_ABSOLUTE_INDEX(player_iterator.get_index()));
                                data_mine_usability_add_basic_information(&datamine);
                                data_mine_usability_add_player_status(&datamine, player_iterator.get_datum()->unit_index);
                            }
                        }
                        g_usability_globals.last_sp_update_time = current_time;
                    }
                    if (g_sp_debug_menu_update_interval >= 0 && current_time - g_usability_globals.last_sp_debug_menu_prompt_time >= g_sp_debug_menu_update_interval)
                    {
                        data_mine_usability_open_debug_menu();
                        g_usability_globals.last_sp_debug_menu_prompt_time = current_time;
                    }
                }
                else if (game_is_multiplayer())
                {
                    long mp_update_interval = get_network_configuration().sub_17F0.m_u32_1800;
                    if (g_mp_player_update_interval != NONE)
                    {
                        mp_update_interval = g_mp_player_update_interval;
                    }
                    if (mp_update_interval >= 0 && current_time - g_usability_globals.last_mp_update_time >= mp_update_interval)
                    {
                        c_data_iterator<player_datum> player_iterator;
                        player_iterator.begin(player_data);
                        while (player_iterator.next())
                        {
                            if (player_iterator.get_datum()->unit_index != NONE)
                            {
                                c_datamine datamine(0, "status", 2, "usability", "multiplayer");
                                datamine.add_long("player absolute index", DATUM_INDEX_TO_ABSOLUTE_INDEX(player_iterator.get_index()));
                                data_mine_usability_add_basic_information(&datamine);
                                data_mine_usability_add_player_status(&datamine, player_iterator.get_datum()->unit_index);
                            }
                        }
                        g_usability_globals.last_mp_update_time = current_time;
                    }
                }
            }
        }
    }
    else
    {
        g_usability_globals.last_sp_update_time = current_time;
        g_usability_globals.last_mp_update_time = current_time;
        g_usability_globals.last_sp_debug_menu_prompt_time = current_time;
    }
}

void data_mine_usability_restore_from_gamestate(long game_state_proc_flags)
{
    bool effects_location_after_death = !((game_state_proc_flags & FLAG(3)) != 0);
    if (effects_location_after_death && g_usability_globals_backup != NULL)
    {
        memcpy(&g_persisted_usability_globals, g_usability_globals_backup, sizeof(s_persisted_usability_globals));
        profiler_notify_map_or_session_change(g_persisted_usability_globals.mission_segment.get_string());
    }
}

void data_mine_usability_set_mission_segment(char const * mission_segment)
{
    if (mission_segment != NULL)
    {
        g_persisted_usability_globals.mission_segment.set(mission_segment);
        g_persisted_usability_globals.user_experience.set(k_user_experience_default_string);
        if (g_usability_globals_backup != NULL)
        {
            memcpy(g_usability_globals_backup, &g_persisted_usability_globals, sizeof(s_persisted_usability_globals));
        }
        profiler_notify_map_or_session_change(mission_segment);
    }
}

char const * data_mine_usability_get_mission_segment(void)
{
    return g_persisted_usability_globals.mission_segment.get_string();
}

void data_mine_usability_set_user_experience_setting(char const * setting)
{
    if (setting != NULL)
    {
        g_persisted_usability_globals.user_experience.set(setting);
        if (g_usability_globals_backup != NULL)
        {
            memcpy(g_usability_globals_backup, &g_persisted_usability_globals, sizeof(s_persisted_usability_globals));
        }
    }
}

char const * data_mine_usability_get_user_experience(void)
{
    return g_persisted_usability_globals.user_experience.get_string();
}

void data_mine_usability_open_debug_menu(void)
{
    if (game_in_progress() && game_is_campaign_or_survival() && !cinematic_in_progress() && player_input_enabled() && !debugging_system_has_focus())
    {
        debug_menu_open();
        c_debug_menu * main_debug_menu = debug_menu_get_active_menu();
        if (main_debug_menu != NULL && main_debug_menu->get_num_items() > 0)
        {
            debug_menu_set_active_menu(main_debug_menu->get_item(0)->get_child(), false);
        }
    }
}

void data_mine_usability_set_user_experience_setting_and_close_debug_menu(char const * user_experience_setting)
{
    if (game_in_progress() && game_is_campaign_or_survival())
    {
        c_datamine datamine(0, "player status", 1, "usability");
        data_mine_usability_set_user_experience_setting(user_experience_setting);
        data_mine_usability_add_basic_information(&datamine);
        data_mine_usability_add_all_players_status(&datamine, k_maximum_campaign_players);
        debug_menu_close();
        g_usability_globals.last_sp_debug_menu_prompt_time = system_seconds_since_1970();
        if (g_usability_globals_backup != NULL)
        {
            memcpy(g_usability_globals_backup, &g_persisted_usability_globals, sizeof(s_persisted_usability_globals));
        }
    }
}

void data_mine_usability_add_basic_information(c_datamine * datamine)
{
#line 378
    assert_tag_debug_untracked_jul_11_2011(378, datamine);

    datamine->add_float("unpaused_time", game_ticks_to_seconds(static_cast<float>(saved_film_manager_get_current_tick_estimate())));
    datamine->add_camera();
    if (game_is_campaign_or_survival())
    {
        datamine->add_string("mission segment", data_mine_usability_get_mission_segment());
        datamine->add_string("user experience", data_mine_usability_get_user_experience());
    }
    else if (game_is_multiplayer())
    {
        c_game_variant const * variant = current_game_variant();
        datamine->add_long("game type", variant->get_game_engine_index());
        if (variant->get_game_engine_index() == _game_engine_type_custom)
        {
            datamine->add_utf8_string("base variant", variant->get_custom_variant()->get_engine_base_name());
        }
        datamine->add_wchar_string("variant", variant->get_active_variant()->get_name());
        if (game_options_valid())
        {
            s_game_options const * current_game_options = game_options_get();
            datamine->add_long("map id", current_game_options->map_id);
            if (current_game_options->matchmaking_enabled)
            {
                datamine->add_long("hopper id", current_game_options->matchmaking_options.hopper_identifier);
                datamine->add_wchar_string("hopper name", current_game_options->matchmaking_options.hopper_name);
            }
        }
    }
}

void data_mine_usability_add_all_players_status(c_datamine * datamine, long maximum_player_count)
{
#line 423
    assert_tag_debug_untracked_jul_11_2011(423, 0<=maximum_player_count && maximum_player_count<=k_maximum_players);

    long player_count = 0;
    c_data_iterator<player_datum> player_iterator;
    player_iterator.begin(player_data);
    while (player_iterator.next() && player_count < maximum_player_count)
    {
        player_datum const * player = player_iterator.get_datum();
        if (player->unit_index != NONE)
        {
            data_mine_usability_add_player_status(datamine, player->unit_index);
            player_count++;
        }
    }

    for (long player_index = player_count; player_index < maximum_player_count; player_index++)
    {
        data_mine_usability_add_player_status(datamine, NONE);
    }
}

void data_mine_usability_add_player_status(c_datamine * datamine, long unit_index)
{
#line 455
    assert_tag_debug_untracked_jul_11_2011(455, datamine);

    bool added = false;
    real_point3d position = { 0.0f };

    object_datum const * unit = static_cast<object_datum const *>(object_try_and_get_and_verify_type(unit_index, _object_type_mask_unit));
    if (unit != NULL && unit->unit.player_index != NONE)
    {
        player_datum const * player = static_cast<player_datum const *>(datum_try_and_get(player_data, unit->unit.player_index));
        if (player != NULL && player->unit_index != NONE)
        {
            datamine->add_wchar_string("player name", player->current_configuration.host.name);
            unit_get_body_position(player->unit_index, &position);
            if (game_is_multiplayer())
            {
                c_static_wchar_string<32> location_name;
                {
                    real_point3d location_position;
                    scenario_get_location_name_by_unit(player->unit_index, &location_name, &location_position);
                }
                datamine->add_wchar_string("mp_location", location_name.get_string());
                datamine->add_long("mp_team", player->team.get_multiplayer_team());
                datamine->add_long("team_designator", game_engine_team_index_to_team_designator(player->team.get_multiplayer_team()));
            }
            datamine->add_long("player index", player->machine_input_user_index);
            datamine->add_point("player position", &position);
            datamine->add_float("health", object_get_body_vitality(unit_index));
            datamine->add_float("shields", object_get_shield_vitality(unit_index));
            datamine->add_long("grenade count 1", unit->unit.grenade_counts_all[0]);
            datamine->add_long("grenade count 2", unit->unit.grenade_counts_all[1]);
            datamine->add_long("grenade count 3", unit->unit.grenade_counts_all[2]);
            datamine->add_long("grenade count 4", unit->unit.grenade_counts_all[3]);

            {
                c_static_string<32> equipment_name("none");
                long equipment_index = unit_get_current_equipment(player->unit_index);
                if (equipment_index != NONE)
                {
                    object_datum const * equipment = static_cast<object_datum const *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));
                    equipment_name.set(data_mine_get_tag_name(equipment->object.definition_index));
                }
                datamine->add_string("equipment", equipment_name.get_string());
            }

            {
                c_static_string<32> weapon_column;
                weapon_column.print("primary weapon");
                add_weapon_status(
                    datamine,
                    weapon_column.get_string(),
                    unit_inventory_get_weapon(
                        player->unit_index,
                        static_cast<object_datum const *>(object_get_and_verify_type_const(player->unit_index, _object_type_mask_unit))->unit.weapon_indices[0]));
                weapon_column.print("secondary weapon");
                add_weapon_status(
                    datamine,
                    weapon_column.get_string(),
                    unit_inventory_get_weapon(
                        player->unit_index,
                        static_cast<object_datum const *>(object_get_and_verify_type_const(player->unit_index, _object_type_mask_unit))->unit.weapon_indices[1]));
                weapon_column.print("backpack weapon");
                add_weapon_status(datamine, weapon_column.get_string(), unit_get_current_backpack_weapon(player->unit_index));
            }

            {
                c_static_string<32> vehicle_name("none");
                c_static_string<32> seat_name("none");
                if (unit->unit.parent_seat_index != NONE
                    && unit->object.parent_object_index != NONE
                    && (FLAG(object_get_type(unit->object.parent_object_index)) & _object_type_mask_unit) != 0)
                {
                    object_datum const * parent_unit = static_cast<object_datum const *>(object_get_and_verify_type(unit->object.parent_object_index, _object_type_mask_unit));
                    s_unit_definition const * parent_unit_definition = static_cast<s_unit_definition const *>(tag_get(UNIT_DEFINITION_TAG, parent_unit->object.definition_index));
                    s_unit_seat * seat = static_cast<s_unit_seat *>(tag_block_get_element_with_size(&parent_unit_definition->seats, unit->unit.parent_seat_index, sizeof(s_unit_seat)));
                    long vehicle_definition_index = parent_unit->object.definition_index;

                    vehicle_name.set(data_mine_get_tag_name(vehicle_definition_index));
                    seat_name.set(seat->label.get_string());
                }
                datamine->add_string("player vehicle", vehicle_name.get_string());
                datamine->add_string("player seat", seat_name.get_string());
            }

            added = true;
        }
    }

    if (!added)
    {
        datamine->add_long("player index", NONE);
        datamine->add_point("player position", &position);
        datamine->add_float("health", 0.0f);
        datamine->add_float("shields", 0.0f);
        datamine->add_long("grenade count 1", 0);
        datamine->add_long("grenade count 2", 0);
        datamine->add_long("grenade count 3", 0);
        datamine->add_long("grenade count 4", 0);
        datamine->add_string("equipment", "unknown");

        {
            c_static_string<32> weapon_column;
            weapon_column.print("primary weapon");
            add_weapon_status(datamine, weapon_column.get_string(), NONE);
            weapon_column.print("secondary weapon");
            add_weapon_status(datamine, weapon_column.get_string(), NONE);
            weapon_column.print("backpack weapon");
            add_weapon_status(datamine, weapon_column.get_string(), NONE);
        }

        datamine->add_string("player vehicle", "unknown");
        datamine->add_string("player seat", "unknown");
    }
}

void data_mine_usability_add_all_player_positions(c_datamine * datamine, long maximum_player_count)
{
#line 593
    assert_tag_debug_untracked_jul_11_2011(593, maximum_player_count >= 0 && maximum_player_count < k_maximum_players);

    long player_count = 0;
    c_data_iterator<player_datum> player_iterator;
    player_iterator.begin(player_data);
    while (player_iterator.next() && player_count < maximum_player_count)
    {
        player_datum const * player = player_iterator.get_datum();
        if (player->unit_index != NONE)
        {
            data_mine_usability_add_player_position(datamine, player->unit_index);
            player_count++;
        }
    }

    for (long player_index = player_count; player_index < maximum_player_count; player_index++)
    {
        data_mine_usability_add_player_position(datamine, NONE);
    }
}

void data_mine_usability_add_player_position(c_datamine * datamine, long unit_index)
{
#line 625
    assert_tag_debug_untracked_jul_11_2011(625, datamine);

    bool added = false;
    real_point3d position = { 0.0f };

    object_datum const * unit = static_cast<object_datum const *>(object_try_and_get_and_verify_type(unit_index, _object_type_mask_unit));
    if (unit != NULL && unit->unit.player_index != NONE)
    {
        player_datum const * player = static_cast<player_datum const *>(datum_try_and_get(player_data, unit->unit.player_index));
        if (player != NULL && player->unit_index != NONE)
        {
            unit_get_body_position(player->unit_index, &position);
            datamine->add_long("player index", player->machine_input_user_index);
            datamine->add_point("player position", &position);
            added = true;
        }
    }

    if (!added)
    {
        datamine->add_long("player index", NONE);
        datamine->add_point("player position", &position);
    }
}

void data_mine_usability_add_all_players_positions(c_datamine * datamine, long maximum_player_count)
{
    s_game_options const * current_game_options = (game_in_progress() && game_options_get()->machines.local_machine_exists) ? game_options_get() : NULL;
    long player_count = 0;

    if (current_game_options != NULL)
    {
        for (long player_index = 0; player_index < k_maximum_players; player_index++)
        {
            if (current_game_options->players[player_index].valid
                && !current_game_options->players[player_index].player_left_game
                && memcmp(&current_game_options->players[player_index].machine_identifier, &current_game_options->machines.local_machine_identifier, sizeof(s_machine_identifier)) == 0
                && VALID_INDEX(current_game_options->players[player_index].controller_index, k_number_of_controllers))
            {
                data_mine_usability_add_player_profile(datamine, current_game_options->players[player_index].controller_index);
                player_count++;
            }
        }
    }
}

void data_mine_usability_add_player_profile(c_datamine * datamine, e_controller_index controller_index)
{
    c_controller_interface * controller = controller_get(controller_index);
    c_player_profile_interface const * player_profile = controller->get_player_profile_interface();
    c_static_string<32> player_name(controller->get_display_name());

    datamine->add_string("player name", player_name.get_string());
    datamine->add_long("primary color index", player_profile->get_primary_change_color());
    datamine->add_long("button preset", player_profile->get_button_preset());
    datamine->add_long("joystick preset", player_profile->get_joystick_preset());
    datamine->add_long("look sensitivity", player_profile->get_look_sensitivity());
    datamine->add_long("invert look", player_profile->get_controller_look_inverted());
    datamine->add_long("vibration disabled", 0);
    datamine->add_long("flight stick aircraft controls", player_profile->get_controller_flight_stick_aircraft_controls());
    datamine->add_long("autocenter", player_profile->get_controller_auto_center_look());
    datamine->add_long("crouchlock", player_profile->get_controller_crouch_lock_enabled());
    datamine->add_long("southpaw", player_profile->get_controller_southpaw());
    datamine->add_long("clench protection", player_profile->get_controller_clench_protection());
}

void data_mine_insert_weapon_event(char const * action, long unit_index, long definition_index)
{
    if (game_is_server())
    {
#line 727
        assert_tag_debug_untracked_jul_11_2011(727, action);

        s_weapon_definition const * weapon_definition = static_cast<s_weapon_definition const *>(tag_get(WEAPON_DEFINITION_TAG, definition_index));
        char const * object_name = "unknown";
        if (weapon_definition->model_definition_index != NONE)
        {
            object_name = data_mine_get_tag_name(weapon_definition->model_definition_index);
        }

        c_datamine datamine(0, action, 3, "units", "action system", "weapons");
        data_mine_usability_add_basic_information(&datamine);
        data_mine_usability_add_player_status(&datamine, unit_index);
        datamine.add_string("weapon", object_name);
    }
}

void data_mine_insert_player_vehicle_event(char const * action, long unit_index, long parent_index, long seat_index, bool forced, bool immediate)
{
    if (game_is_server())
    {
#line 759
        assert_tag_debug_untracked_jul_11_2011(759, action);

        object_datum const * unit = static_cast<object_datum const *>(object_try_and_get_and_verify_type(unit_index, _object_type_mask_unit));
        object_datum const * parent = static_cast<object_datum const *>(object_try_and_get_and_verify_type(parent_index, _object_type_mask_unit));
        if (unit != NULL && parent != NULL && unit->unit.player_index != NONE)
        {
            s_unit_definition const * parent_unit_definition = static_cast<s_unit_definition const *>(tag_get(UNIT_DEFINITION_TAG, parent->object.definition_index));
            s_unit_seat * seat = static_cast<s_unit_seat *>(tag_block_get_element_with_size(&parent_unit_definition->seats, seat_index, sizeof(s_unit_seat)));
            if (seat != NULL)
            {
                c_datamine datamine(0, action, 3, "units", "action system", "vehicles");
                data_mine_usability_add_basic_information(&datamine);
                data_mine_usability_add_player_status(&datamine, unit_index);

                char const * parent_name = "unknown";
                if (parent_unit_definition->model_definition_index != NONE)
                {
                    parent_name = data_mine_get_tag_name(parent_unit_definition->model_definition_index);
                }

                datamine.add_string("parent", parent_name);
                datamine.add_string("seat", seat->label.get_string());
                datamine.add_string("forced", forced ? "yes" : "no");
                datamine.add_string("immediate", immediate ? "yes" : "no");
            }
        }
    }
}

void data_mine_insert_equipment_event(char const * action, long unit_index, long definition_index, long quantity)
{
    if (game_is_server())
    {
        char const * object_name = "unknown";
        if (definition_index != NONE)
        {
            object_name = data_mine_get_tag_name(definition_index);
        }

        c_datamine datamine(0, action, 2, "players", "equipment");
        datamine.add_string("equipment", object_name);
        datamine.add_long("count", quantity);
        data_mine_usability_add_basic_information(&datamine);
        data_mine_usability_add_player_status(&datamine, unit_index);
    }
}

void data_mine_set_display_mission_segment(bool display)
{
    g_persisted_usability_globals.display_mission_segment = display;
}

void data_mine_render_mission_segment(void)
{
    if (g_persisted_usability_globals.display_mission_segment && game_in_progress() && game_is_campaign_or_survival())
    {
        c_rasterizer_draw_string draw_string;
        short_rectangle2d bounds;
        c_font_cache_mt_safe font_cache;
        short_rectangle2d frame_bounds;

        interface_get_current_display_settings(NULL, NULL, NULL, &frame_bounds);

        bounds.x0 = frame_bounds.x0;
        bounds.y0 = frame_bounds.y1 - 80;
        bounds.x1 = 32767;
        bounds.y1 = 32767;

        interface_set_bitmap_text_draw_mode(&draw_string, _font_terminal, _text_style_none, _text_justification_left, 0, 5, 0);
        draw_string.set_color(global_real_argb_yellow);
        draw_string.set_tab_stops(NULL, 0);
        draw_string.set_bounds(&bounds);
        draw_string.draw(&font_cache, g_persisted_usability_globals.mission_segment.get_string());
    }
}

/* ---------- private code */

static void add_weapon_status(c_datamine * datamine, char const * parameter_name, long weapon_index)
{
    bool added = false;
    c_static_string<32> column_name;
    c_static_string<32> column_rounds_loaded;
    c_static_string<32> column_rounds_total;

    column_name.print("%s name", parameter_name);
    column_rounds_loaded.print("%s rounds loaded", parameter_name);
    column_rounds_total.print("%s rounds total", parameter_name);

    if (weapon_index != NONE)
    {
        object_datum const * weapon = static_cast<object_datum const *>(object_try_and_get_and_verify_type(weapon_index, _object_type_mask_weapon));
        if (weapon != NULL)
        {
            s_weapon_definition const * weapon_definition = static_cast<s_weapon_definition const *>(tag_get(WEAPON_DEFINITION_TAG, weapon->object.definition_index));

            if (weapon_definition->model_definition_index != NONE)
            {
                datamine->add_string(column_name.get_string(), data_mine_get_tag_name(weapon_definition->model_definition_index));
            }
            else
            {
                datamine->add_string(column_name.get_string(), "unknown");
            }

            if (weapon->weapon.age != 0.0f)
            {
                datamine->add_long(column_rounds_loaded.get_string(), static_cast<long>((1.0f - weapon->weapon.age) * 100.0f));
                datamine->add_long(column_rounds_total.get_string(), 0);
            }
            else if (weapon_definition->magazines.count > 0)
            {
                datamine->add_long(column_rounds_loaded.get_string(), weapon_get_rounds_loaded(weapon_index, 0));
                datamine->add_long(column_rounds_total.get_string(), weapon_get_rounds_total(weapon_index, 0, true));
            }
            else
            {
                datamine->add_long(column_rounds_loaded.get_string(), 0);
                datamine->add_long(column_rounds_total.get_string(), 0);
            }

            added = true;
        }
    }

    if (!added)
    {
        datamine->add_string(column_name.get_string(), "");
        datamine->add_long(column_rounds_loaded.get_string(), 0);
        datamine->add_long(column_rounds_total.get_string(), 0);
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
