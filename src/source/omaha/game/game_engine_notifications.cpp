#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_notifications.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_notifications.h"

#include "omaha\memory\wrapped_arrays.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\camera\director.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_player_traits.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_teleporters.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_statborg.h"
#include "omaha\game\game_time.h"
#include "omaha\game\incidents\incident.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\interface\chud\chud.h"
#include "omaha\items\items.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\models\damage_info.h"
#include "omaha\objects\damage.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\havok.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\game_interface\simulation_game_engine_player.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"

/* ---------- constants */

static float const k_minimum_respawn_time = 1.0f;

/* ---------- definitions */

/* ---------- prototypes */

long game_engine_inherit_respawn_timer(long dead_player_index, long current_respawn_time, long minimum_respawn_time, bool only_if_all_teammates_dead);
short game_engine_get_next_shot_id(void);

/* ---------- globals */

real_point3d const global_invalid_dead_point = { { 0.0f, 0.0f, 500.0f } };

/* ---------- public code */

void game_engine_reset_respawn_stagger_variables(void)
{
    game_engine_globals->game_time_at_last_respawn = 0;
    game_engine_globals->respawn_count_current_tick = 0;
}

void game_engine_handle_deleted_object(long object_index)
{
    if (current_game_engine() != NULL)
    {
        current_game_engine()->handle_deleted_object(object_index);
    }

    game_engine_teleporters_handle_deleted_object(object_index);
}

void game_engine_unit_entered_vehicle(long unit_index, long vehicle_index)
{
    object_datum * unit = static_cast<object_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_unit));

    if (!game_is_predicted() && unit->unit.m_unknown_1CC != NONE && unit->unit.m_unknown_32E != NONE)
    {
        object_datum * parent = static_cast<object_datum *>(object_get_and_verify_type(vehicle_index, _object_type_mask_unit));
        unit_definition * parent_def = static_cast<unit_definition *>(tag_get(UNIT_DEFINITION_TAG, parent->object.definition_index));
        unit_seat * parent_seat = static_cast<unit_seat *>(tag_block_get_element_with_size(&parent_def->unit.seats, unit->unit.m_unknown_32E, sizeof(unit_seat)));

        if (parent_seat->flags.test(_unit_seat_boarding_bit))
        {
            long parent_occupant = unit_seat_get_occupant(vehicle_index, unit->unit.m_unknown_32E);
            {
                s_incident_metadata metadata;

                incident_metadata_initialize(&metadata);
                incident_metadata_set_cause_data_from_object(unit_index, &metadata);
                incident_metadata_set_effect_data_from_object(parent_occupant, &metadata);
                submit_incident(_string_id_incident_boarded_vehicle, metadata);
            }
        }
    }
}

void game_engine_unit_exited_vehicle(long unit_index, long vehicle_index)
{
}

void game_engine_player_nearby_item(long player_index, long item_index)
{
    if (current_game_engine() != NULL)
    {
        object_datum * item = static_cast<object_datum *>(object_get_and_verify_type(item_index, _object_type_mask_weapon | _object_type_mask_equipment));

        if (TEST_BIT(_object_type_mask_weapon, item->object.m_object_identifier.get_type()))
        {
            item_mark_relevance(item_index);
        }
    }
}

void game_engine_player_damaged_player(long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire)
{
    if (player_try_and_get(killing_player_index) == NULL)
    {
        killing_player_index = NONE;
    }

    if (player_try_and_get(dead_player_index) == NULL)
    {
        dead_player_index = NONE;
    }

    if (dead_player_index != NONE)
    {
        game_engine_set_player_navpoint_action(dead_player_index, _player_navpoint_action_taking_damage);
    }

    if (current_game_engine() != NULL && dead_player_index != NONE)
    {
        current_game_engine()->player_damaged_player(killing_player_index, killing_object_index, dead_player_index, friendly_fire);
    }
}

void game_engine_handle_incident_begin(void)
{
    if (current_game_engine() != NULL)
    {
        current_game_engine()->handle_incident_begin();
    }
}

void game_engine_handle_incident_end(void)
{
    if (current_game_engine() != NULL)
    {
        current_game_engine()->handle_incident_end();
    }
}

void game_engine_handle_incident(long incident_name, long cause_player_index, long effect_player_index, s_damage_reporting_info const & damage_reporting_info)
{
    if (current_game_engine() != NULL)
    {
        if (incident_name == _string_id_incident_kill)
        {
            if (effect_player_index != NONE)
            {
                player_datum * dead_player = player_get(effect_player_index);
                dead_player->last_death_was_friendly_fire = false;

                simulation_action_game_engine_player_update(
                    static_cast<short>(DATUM_INDEX_TO_ABSOLUTE_INDEX(effect_player_index)),
                    c_flags_no_init<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_last_death_was_friendly_fire_bit));
            }
        }
        else if (incident_name == _string_id_incident_death)
        {
            if (effect_player_index != NONE)
            {
                player_datum * dead_player = player_get(effect_player_index);
                dead_player->flags.set(_player_revenge_kill_submitted_bit, false);
                dead_player->last_killed_by_player_index = cause_player_index;

                if (game_is_multiplayer() && game_is_authoritative() && game_engine_in_round() && dead_player->remaining_lives != NONE)
                {
                    dead_player->remaining_lives = static_cast<short>(MAX(dead_player->remaining_lives - 1, 0));

                    if (dead_player->remaining_lives == 0 && game_engine_has_teams() && game_engine_teams_use_one_shared_life(dead_player->team.get_multiplayer_team()))
                    {
                        dead_player->remaining_lives += 1;
                    }

                    simulation_action_game_engine_player_update(
                        static_cast<short>(DATUM_INDEX_TO_ABSOLUTE_INDEX(effect_player_index)),
                        c_flags_no_init<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_lives_remaining_bit));
                }

                game_engine_setup_player_for_respawn(effect_player_index);
            }
        }
        else if (incident_name == _string_id_incident_kill_betrayal)
        {
            if (cause_player_index != NONE && effect_player_index != NONE)
            {
                player_datum * dead_player = player_get(effect_player_index);

                if (dead_player->m_unknown_28C == 0)
                {
                    player_datum * killing_player = player_get(cause_player_index);
                    killing_player->respawn_penalty += game_seconds_to_ticks_round(static_cast<float>(current_game_variant()->get_active_variant()->get_team_respawn_options(player_get_multiplayer_team(cause_player_index))->get_betrayal_penalty_seconds()));
                }

                dead_player->last_death_was_friendly_fire = true;

                simulation_action_game_engine_player_update(
                    static_cast<short>(DATUM_INDEX_TO_ABSOLUTE_INDEX(effect_player_index)),
                    c_flags_no_init<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_last_death_was_friendly_fire_bit));
            }
        }
        else if (incident_name == _string_id_incident_suicide)
        {
            if (effect_player_index != NONE)
            {
                player_datum * dead_player = player_get(effect_player_index);
                dead_player->respawn_penalty += game_seconds_to_ticks_round(static_cast<float>(current_game_variant()->get_active_variant()->get_team_respawn_options(player_get_multiplayer_team(effect_player_index))->get_suicide_penalty_seconds()));
            }
        }

        current_game_engine()->handle_incident(incident_name, cause_player_index, effect_player_index, damage_reporting_info);
    }
}

void game_engine_setup_player_for_respawn(long player_index)
{
    short absolute_player_index = static_cast<short>(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));
    player_datum * player = player_get(player_index);
    s_player_navpoint_data * player_navpoint_data = &game_engine_globals->player_navpoint_data[absolute_player_index];
    long base_time_in_ticks = game_seconds_to_ticks_round(static_cast<float>(game_engine_get_player_respawn_time_seconds(player_index)));
    long minimum_time_in_ticks = game_seconds_to_ticks_round(k_minimum_respawn_time);
    long minimum_respawn_time = MAX(player->respawn_penalty, minimum_time_in_ticks);
    long current_respawn_time = MAX(player->respawn_penalty + base_time_in_ticks, minimum_time_in_ticks);

    if (game_engine_has_teams())
    {
        c_game_engine_respawn_options const * respawn_options = current_game_variant()->get_active_variant()->get_team_respawn_options(player_get_multiplayer_team(player_index));

        if (game_engine_coop_spawning_enabled(player_index))
        {
            // coop spawning never inherits a teammate's respawn time
        }
        else if (respawn_options->get_inherit_respawn_time_enabled())
        {
            current_respawn_time = game_engine_inherit_respawn_timer(player_index, current_respawn_time, minimum_respawn_time, false);
        }
    }

    if (current_game_variant()->get_active_variant()->get_team_respawn_options(player_get_multiplayer_team(player_index))->get_respawn_growth_seconds() > 0)
    {
        // the penalty keeps growing until the round ends
    }
    else
    {
        player->respawn_penalty = 0;
    }

    if (player->unit_index != NONE)
    {
        player_navpoint_data->last_living_location_valid = true;
        unit_get_head_position(player->unit_index, &player_navpoint_data->last_living_location);
    }
    else
    {
        player_navpoint_data->last_living_location_valid = false;
        player_navpoint_data->last_living_location = global_invalid_dead_point;
    }

    if (game_is_authoritative())
    {
        long now = game_time_get();

        if (now == game_engine_globals->game_time_at_last_respawn)
        {
            current_respawn_time += 2 * game_engine_globals->respawn_count_current_tick;
        }
        else
        {
            game_engine_globals->respawn_count_current_tick = 0;
        }

        game_engine_globals->game_time_at_last_respawn = now;
        game_engine_globals->respawn_count_current_tick++;

        game_engine_player_set_spawn_timer(player_index, current_respawn_time);
        game_engine_player_set_unsafe_spawn_timer(player_index, 0);
    }

    player_navpoint_data->total_time_to_respawn_in_ticks = static_cast<unsigned short>(current_respawn_time);
    player_navpoint_data->current_time_to_respawn_in_ticks = static_cast<unsigned short>(current_respawn_time);
}

void game_engine_object_killed(long object_index, long killing_player_index, long killing_object_index, c_game_team const & team, s_damage_reporting_info const & damage_reporting_info)
{
    assert_tag_debug_untracked_jul_11_2011(379, killing_player_index==k_player_index_none || player_try_and_get(killing_player_index)!=NULL);

    if (current_game_engine() != NULL)
    {
        current_game_engine()->object_killed(object_index, killing_player_index, killing_object_index, team, damage_reporting_info);
    }
}

void game_engine_player_fired_weapon(long firing_player_index)
{
    game_engine_set_player_navpoint_action(firing_player_index, _player_navpoint_action_firing);
}

short game_engine_notify_shot_fired(long player_index, s_damage_reporting_info const & damage_reporting_info)
{
    short shot_id = NONE;

    if (current_game_engine() != NULL && player_index != NONE)
    {
        long too_old_time = 60 * game_tick_rate();
        player_datum * player = player_get(player_index);
        long replaced_shot_index = 0;
        long oldest_shot_time = 0;
        long current_time = game_time_get();
        long shot_index;

        for (shot_index = 0; shot_index < k_shot_entries_per_player; shot_index++)
        {
            long age = current_time - player->shot_info[shot_index].game_time;

            if (player->shot_info[shot_index].shot_id == NONE)
            {
                replaced_shot_index = shot_index;
                break;
            }
            else if (age > too_old_time)
            {
                replaced_shot_index = shot_index;
                break;
            }
            else if (age > oldest_shot_time)
            {
                replaced_shot_index = shot_index;
                oldest_shot_time = age;
            }
        }

        shot_id = game_engine_get_next_shot_id();
        player->shot_info[replaced_shot_index].shot_id = shot_id;
        player->shot_info[replaced_shot_index].damage_reporting_info = damage_reporting_info;
        player->shot_info[replaced_shot_index].game_time = current_time;
    }

    return shot_id;
}

void game_engine_notify_shot_hit_player(long shooting_player_index, long shot_player_index, short shot_id)
{
}

void game_engine_player_added(long player_index)
{
    if (current_game_engine() != NULL)
    {
        long const k_player_added_message_grace_period = 1;
        long player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);

        if (game_is_authoritative() && game_engine_has_teams())
        {
            player_datum const * player = player_get(player_index);

            game_engine_recompute_active_teams();
            game_engine_adjust_team_score_for_composition(player->team.get_multiplayer_team());
        }

        game_engine_assemble_player_traits(player_index);

        current_game_engine()->player_added(player_index);
        game_engine_get_statborg()->player_added(player_index);

        if (game_is_authoritative() && game_ticks_to_seconds(static_cast<float>(game_time_get())) > k_player_added_message_grace_period)
        {
            s_incident_metadata metadata;

            incident_metadata_initialize(&metadata);
            incident_metadata_set_cause_data_from_player(player_index, &metadata);
            submit_incident(_string_id_incident_player_joined, metadata);
        }

        if (game_is_authoritative())
        {
            player_datum * player = player_get(player_index);

            player->remaining_lives = current_game_variant()->get_active_variant()->get_team_respawn_options(player_get_multiplayer_team(player_index))->get_lives_per_round();

            simulation_action_game_engine_player_update(
                static_cast<short>(player_absolute_index),
                c_flags_no_init<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_lives_remaining_bit));
        }

        {
            float fade_to_black_amount = 0.5f;
            c_player_output_user_iterator user_iterator;

            user_iterator.begin_player(player_index);
            while (user_iterator.next())
            {
                game_engine_fade_to_black_immediately(user_iterator.get_output_user_index(), fade_to_black_amount);
            }
        }

        game_results_notify_player_indices_changed();
        game_results_statistic_set(player_absolute_index, _multiplayer_team_none, _game_results_statistic_games_played, 1);
    }

    chud_handle_global_state_change();
}

void game_engine_player_activated(long player_index)
{
    if (current_game_engine() != NULL)
    {
        current_game_engine()->player_activated(player_index);
    }

    chud_handle_global_state_change();
}

void game_engine_player_left(long player_index)
{
    if (current_game_engine() != NULL)
    {
        if (game_is_authoritative() && game_engine_has_teams())
        {
            player_datum const * player = player_get(player_index);

            game_engine_recompute_active_teams();
            game_engine_adjust_team_score_for_composition(player->team.get_multiplayer_team());
        }

        current_game_engine()->player_left(player_index);
        game_engine_get_statborg()->player_left(player_index);

        {
            s_incident_metadata metadata;

            incident_metadata_initialize(&metadata);
            incident_metadata_set_cause_data_from_player(player_index, &metadata);
            submit_incident_local_only(_string_id_incident_player_quit, metadata);
        }

        game_results_notify_player_indices_changed();

        simulation_action_game_engine_player_update(
            static_cast<short>(player_index),
            c_flags_no_init<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_active_in_game_bit));
    }

    chud_handle_global_state_change();
}

void game_engine_player_rejoined(long player_index)
{
    if (current_game_engine() != NULL)
    {
        long player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);

        if (game_is_authoritative() && game_engine_has_teams())
        {
            player_datum const * player = player_get(player_index);

            game_engine_recompute_active_teams();
            game_engine_adjust_team_score_for_composition(player->team.get_multiplayer_team());
        }

        current_game_engine()->player_rejoined(player_index);
        game_engine_get_statborg()->player_rejoined(player_index);
        game_engine_assemble_player_traits(player_index);

        if (game_is_authoritative())
        {
            simulation_action_game_engine_player_update(
                static_cast<short>(player_absolute_index),
                c_flags_no_init<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_shield_vitality_traits_bit) |
                c_flags_no_init<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_weapons_traits_bit) |
                c_flags_no_init<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_movement_traits_bit) |
                c_flags_no_init<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_appearance_traits_bit) |
                c_flags_no_init<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_player_update_sensor_traits_bit));
        }

        if (!game_is_predicted())
        {
            s_incident_metadata metadata;

            incident_metadata_initialize(&metadata);
            incident_metadata_set_cause_data_from_player(player_index, &metadata);
            submit_incident(_string_id_incident_player_rejoined, metadata);
        }

        game_results_notify_player_indices_changed();
        game_results_statistic_set(player_absolute_index, _multiplayer_team_none, _game_results_statistic_games_played, 1);
    }

    chud_handle_global_state_change();
}

void game_engine_player_deleted(long player_index)
{
    if (current_game_engine() != NULL)
    {
        long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);

        game_engine_get_statborg()->player_deleted(player_index);

        {
            c_flags<long, unsigned __int64, 64> simulation_flags;
            simulation_flags.set_range(0, k_simulation_game_engine_player_update_flag_count - 1, true);
            simulation_action_game_engine_player_update(static_cast<short>(absolute_player_index), simulation_flags);
        }

        game_results_notify_player_indices_changed();
    }

    chud_handle_global_state_change();
}

void game_engine_player_indices_swapped(long player_absolute_index_a, long player_absolute_index_b)
{
    if (current_game_engine() != NULL)
    {
        game_engine_get_statborg()->player_indices_swapped(player_absolute_index_a, player_absolute_index_b);
    }
}

void game_engine_player_changed_indices(long player_old_index, long player_new_index)
{
    if (current_game_engine() != NULL)
    {
        long old_absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_old_index);
        long new_absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_new_index);

        game_engine_get_statborg()->player_changed_indices(player_old_index, player_new_index);
        current_game_engine()->player_changed_indices(player_old_index, player_new_index);

        {
            c_flags<long, unsigned __int64, 64> simulation_flags;
            simulation_flags.set_range(0, k_simulation_game_engine_player_update_flag_count - 1, true);
            simulation_action_game_engine_player_update(static_cast<short>(old_absolute_player_index), simulation_flags);
            simulation_action_game_engine_player_update(static_cast<short>(new_absolute_player_index), simulation_flags);
        }

        game_results_notify_player_indices_changed();
    }
}

void game_engine_player_connecting_to_game(long player_index, bool connecting)
{
}

void game_engine_player_prepare_to_change_team(long player_index, e_multiplayer_team team_index)
{
    if (current_game_engine() != NULL && game_engine_has_teams() && !game_is_predicted())
    {
        player_datum * player = player_get(player_index);
        long respawn_timer = MAX(player->m_unknown_28C, game_engine_get_player_respawn_time_seconds(player_index) * game_tick_rate());

        if (team_index != player->team.get_multiplayer_team())
        {
            if (player->unit_index != NONE)
            {
                random_seed_allow_use();
                s_damage_reporting_info damage_reporting_info;
                damage_reporting_info_build(&damage_reporting_info, _damage_reporting_type_guardians, _damage_reporting_modifier_none);
                object_kill_instantly(player->unit_index, false, true, true, NULL, damage_reporting_info);
                random_seed_disallow_use();

                if (player->unit_index != NONE)
                {
                    static volatile long x_event_category_index = -1;
                    s_event_properties properties = { _event_error, 0, x_event_category_index };
                    c_event_wrapper event_wrapper(&properties);
                    if (event_query(&properties))
                    {
                        long event_id = event_wrapper.process("killed player 0x%08X but failed to detach from unit 0x%08X %s", player_index, player->unit_index, object_describe(player->unit_index));
                        player_set_unit_index(player_index, NONE);
                        if (properties.category_index == -1)
                        {
                            event_store_category(event_id, &x_event_category_index);
                        }
                    }
                }

                player->m_unknown_28C = respawn_timer;
            }

            static_cast<e_multiplayer_team>(player->team.get_multiplayer_team());
        }
    }
}

void game_engine_player_changed_names(long player_index, wchar_t const * old_name, wchar_t const * new_name)
{
}

void game_engine_player_changed_teams(long player_index, e_multiplayer_team old_team_index, e_multiplayer_team new_team_index)
{
    if (current_game_engine() != NULL && game_engine_has_teams())
    {
        game_engine_get_statborg()->player_changed_teams(player_index, static_cast<short>(old_team_index), static_cast<short>(new_team_index));
        current_game_engine()->player_changed_teams(player_index);

        if (game_is_authoritative())
        {
            game_engine_recompute_active_teams();
            game_engine_adjust_team_score_for_composition(old_team_index);
            game_engine_adjust_team_score_for_composition(new_team_index);

            if (!player_get(player_index)->flags.test(_player_flag_3))
            {
                game_engine_set_player_fireteam_by_team(player_index, new_team_index);
            }
        }

        if (!game_is_predicted() && game_time_get() > 1)
        {
            s_incident_metadata metadata;

            incident_metadata_initialize(&metadata);
            incident_metadata_set_cause_data_from_player(player_index, &metadata);
            metadata.effect_team_index = new_team_index;
            submit_incident(_string_id_incident_player_switched_team, metadata);
        }
    }

    chud_handle_global_state_change();
}

void game_engine_player_changed_handicap_levels(long player_index, short old_handicap_level, short new_handicap_level)
{
    if (current_game_engine() != NULL && !game_is_predicted() && old_handicap_level != new_handicap_level)
    {
        if (old_handicap_level > new_handicap_level)
        {
            player_datum const * player = player_get(player_index);

            if (player->unit_index != NONE)
            {
                if (object_get_shield_stun_ticks(player->unit_index) == 0)
                {
                    object_shield_stun(player->unit_index, 1);
                }
            }
        }
        else
        {
            player_datum const * player = player_get(player_index);

            if (player->unit_index != NONE)
            {
                float new_shield_level = player->player_traits.get_const()->get_shield_vitality_traits()->get_maximum_shield_vitality_multiplier();
                float current_shield_vitality = object_get_shield_vitality(player->unit_index);

                if (current_shield_vitality >= new_shield_level)
                {
                    object_set_body_vitality(player->unit_index, new_shield_level);
                }
            }
        }
    }
}

void game_engine_user_has_new_unit_index(e_output_user_index user_index, long unit_index, bool keep_faded)
{
    if (!game_is_playback() && director_in_unit_perspective(user_index) && unit_index != NONE && !keep_faded)
    {
        if (game_engine_coop_spawning_enabled(player_mapping_get_player_by_output_user(user_index)))
        {
            // coop spawning controls its own fade
        }
        else
        {
            game_engine_fade_to_black_immediately(user_index, 0.0f);
        }
    }

    game_engine_globals->player_line_of_sight_flags[user_index].clear();
    chud_handle_global_state_change();
}

void game_engine_prepare_for_tag_reload(void)
{
    havok_can_modify_state_allow();

    if (game_engine_running())
    {
        if (game_engine_try_and_get_runtime_map_variant() != NULL)
        {
            game_engine_get_runtime_map_variant()->unregister_all_objects();
        }

        current_game_engine()->close_any_custom_ui(k_output_user_none);
    }

    havok_can_modify_state_disallow();
}

void game_engine_handle_tag_changes(void)
{
    s_game_globals * globals = scenario_get_game_globals();
    long multiplayer_globals_tag_index = globals->multiplayer_globals.index;

    havok_can_modify_state_allow();

    if (multiplayer_globals_tag_index != NONE && tag_has_changed(multiplayer_globals_tag_index))
    {
        // the multiplayer globals keep no state that has to be rebuilt
    }

    if (game_engine_running())
    {
        if (game_engine_try_and_get_runtime_map_variant() != NULL)
        {
            game_engine_get_runtime_map_variant()->create_default(static_cast<e_map_id>(NONE));
            game_engine_get_runtime_map_variant()->reregister_all_objects();
        }
    }

    havok_can_modify_state_disallow();
}

void game_engine_test_general_event(long event_index)
{
    generate_event(_event_critical, "You should be testing with incidents, not game engine events directly!");
}

void game_engine_test_flavor_event(long event_index)
{
    generate_event(_event_critical, "You should be testing with incidents, not game engine events directly!");
}

/* ---------- private code */

long game_engine_inherit_respawn_timer(long dead_player_index, long current_respawn_time, long minimum_respawn_time, bool only_if_all_teammates_dead)
{
    player_datum * dead_player = player_get(dead_player_index);
    bool all_teammates_dead = true;
    long inherited_respawn_time = NONE;
    c_player_in_game_iterator player_iterator;

    assert_tag_debug_untracked_jul_11_2011(1058, current_game_engine());

    player_iterator.begin();
    while (player_iterator.next())
    {
        if (player_iterator.get_index() != dead_player_index)
        {
            player_datum * teammate = player_iterator.get_datum();

            if (dead_player->team == teammate->team)
            {
                if (teammate->m_unknown_28C > 0)
                {
                    if (teammate->m_unknown_28C >= minimum_respawn_time && teammate->m_unknown_28C < current_respawn_time)
                    {
                        inherited_respawn_time = teammate->m_unknown_28C;
                    }
                }
                else
                {
                    all_teammates_dead = false;
                }
            }
        }
    }

    if (inherited_respawn_time != NONE)
    {
        bool should_inherit = true;

        if (only_if_all_teammates_dead && !all_teammates_dead)
        {
            should_inherit = false;
        }

        if (should_inherit)
        {
            current_respawn_time = inherited_respawn_time;
        }
    }

    return current_respawn_time;
}

short game_engine_get_next_shot_id(void)
{
    return game_engine_globals->next_shot_id++;
}
