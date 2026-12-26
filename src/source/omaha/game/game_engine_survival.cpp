#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_survival.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_survival.h"
#include "blamlib\game_engine_survival_traits.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\ai_traits.h"
#include "omaha\cseries\cseries.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\game\campaign_metagame.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_interface_state.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\game\game_engine_multiplayer_sounds.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_time.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\incidents\incident.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\game\survival_mode.h"
#include "omaha\hs\hs.h"
#include "omaha\hs\object_lists.h"
#include "omaha\interface\chud\chud.h"
#include "omaha\math\random_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\damage_new.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\text_group.h"
#include "omaha\units\units.h"
#include <new>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_survival_engine const internal_survival_engine;
c_game_engine * survival_engine = const_cast<c_survival_engine *>(&internal_survival_engine);

bool g_debug_survival_mode = false;
bool g_survival_performance_mode = false;

static c_game_engine_survival_variant const * survival_variant = NULL;

/* ---------- public code */

bool c_survival_engine::initialize_for_new_map(void) const
{
    assert_tag_debug_untracked_jul_11_2011(158, survival_variant==NULL);
    vassert_tag_debug_untracked_jul_11_2011(164, current_game_variant()->get_active_variant()->can_be_cast_to(_game_engine_type_survival, reinterpret_cast<void const **>(&survival_variant)), "survival game engine being initialized under non survival game variant");

    new (get_survival_globals()) s_survival_globals();
    reset_globals(true);

    return true;
}

void c_survival_engine::dispose_from_old_map(void) const
{
    survival_variant = NULL;
}

void c_survival_engine::initialize_for_new_round(void) const
{
    hs_dispose_from_old_map();
    hs_initialize_for_new_map();
    reset_globals(false);
}

void c_survival_engine::stats_reset_for_round_switch(void) const
{
}

void c_survival_engine::reset_globals(bool reset_persistent_statistics) const
{
    s_survival_persistent_statistics persistent_statistics = get_survival_globals()->persistent_statistics;

    // retail takes the size of the pointer here, so this clears only the first campaign team's lives
    memset(get_survival_globals(), 0, sizeof(get_survival_globals()));
    get_survival_globals()->set_index = NONE;
    get_survival_globals()->wave_in_set_index = NONE;
    get_survival_globals()->set_multiplier = 1.0f;
    get_survival_globals()->bonus_multiplier = 0.0f;

    for (long wave_index = 0; wave_index < NUMBEROF(get_survival_globals()->wave_squad_types); wave_index++)
    {
        get_survival_globals()->wave_squad_types[wave_index] = NONE;
    }

    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        get_survival_globals()->enemy_player_kills[player_index] = 0;
    }

    for (long plate_index = 0; plate_index < NUMBEROF(get_survival_globals()->license_plates); plate_index++)
    {
        get_survival_globals()->license_plates[plate_index].update_time = NONE;
    }

    if (!reset_persistent_statistics)
    {
        get_survival_globals()->persistent_statistics = persistent_statistics;
    }

    game_engine_reset_multiplayer_sound();
}

e_game_engine_type c_survival_engine::get_type(void) const
{
    return _game_engine_type_survival;
}

e_network_game_simulation_protocol c_survival_engine::get_simulation_protocol(void) const
{
    return _network_game_simulation_protocol_synchronous;
}

bool c_survival_engine::requires_valid_multiplayer_globals_in_scenario(void) const
{
    return false;
}

bool c_survival_engine::desires_round_based_fading(void) const
{
    return true;
}

bool c_survival_engine::competitive_game_in_progress(void) const
{
    return false;
}

void c_survival_engine::player_update(long player_index) const
{
}

void c_survival_engine::prepare_for_new_state(long new_state) const
{
}

void c_survival_engine::apply_game_engine_traits_for_player(long player_index, c_player_traits * traits) const
{
    e_player_character_type character_type = player_get_character_type(player_index);

    c_game_engine::apply_game_engine_traits_for_player(player_index, traits);

    if (player_character_type_is_spartan(character_type))
    {
        traits->set(survival_variant->get_spartan_traits(), false);

        for (long custom_skull_index = 0; custom_skull_index < k_survival_custom_skull_count; custom_skull_index++)
        {
            if (game_skull_is_active(static_cast<e_game_skulls>(_skull_red + custom_skull_index)))
            {
                traits->set(survival_variant->get_custom_skull_traits(custom_skull_index)->get_spartan_traits(), false);
            }
        }
    }
    else if (player_character_type_is_elite(character_type))
    {
        traits->set(survival_variant->get_elite_traits(), false);

        for (long custom_skull_index = 0; custom_skull_index < k_survival_custom_skull_count; custom_skull_index++)
        {
            if (game_skull_is_active(static_cast<e_game_skulls>(_skull_red + custom_skull_index)))
            {
                traits->set(survival_variant->get_custom_skull_traits(custom_skull_index)->get_elite_traits(), false);
            }
        }
    }
}

void c_survival_engine::apply_ai_traits(c_ai_traits * traits) const
{
    traits->set(survival_variant->get_ai_traits(), false);

    for (long custom_skull_index = 0; custom_skull_index < k_survival_custom_skull_count; custom_skull_index++)
    {
        if (game_skull_is_active(static_cast<e_game_skulls>(_skull_red + custom_skull_index)))
        {
            traits->set(survival_variant->get_custom_skull_traits(custom_skull_index)->get_ai_traits(), false);
        }
    }
}

e_game_engine_status c_survival_engine::get_player_state_index(long player_index, bool * state_is_overridable) const
{
    *state_is_overridable = false;
    return _game_engine_status_survival;
}

bool c_survival_engine::desires_garbage_collection(void) const
{
    return false;
}

bool c_survival_engine::desires_influence_based_spawning(void) const
{
    return false;
}

void c_survival_engine::get_hud_interface_state(long player_index, game_engine_interface_state * interface_state) const
{
    s_game_globals * game_globals = static_cast<s_game_globals *>(tag_get(GAME_GLOBALS_DEFINITION_TAG, global_scenario_game_globals_index_get()));

    if (game_globals)
    {
        s_survival_mode_globals_definition * survival_globals = game_globals->survival_mode_globals.index != NONE ? static_cast<s_survival_mode_globals_definition *>(tag_get(SURVIVAL_MODE_GLOBALS_DEFINITION_TAG, game_globals->survival_mode_globals.index)) : NULL;

        if (survival_globals)
        {
            e_multiplayer_team_designator designator = game_engine_team_index_to_team_designator(player_get_multiplayer_team(player_index));
            assert_tag_debug_untracked_jul_11_2011(361, designator==_multiplayer_team_designator_attacker || designator==_multiplayer_team_designator_defender);

            interface_state->objective_changed = get_survival_globals()->license_plates[designator].update_time != NONE &&
                (game_engine_round_condition_test(_game_engine_round_condition_4) || game_time_get() - get_survival_globals()->license_plates[designator].update_time < game_seconds_to_ticks_real(5.0f));
            interface_state->engine_icon_index = get_survival_globals()->license_plates[designator].primary_count;
            string_list_get_string(survival_globals->survival_mode_text.index, get_survival_globals()->license_plates[designator].primary_text, interface_state->objective_title.get_buffer(), 128, NULL);
            string_list_get_string(survival_globals->survival_mode_text.index, get_survival_globals()->license_plates[designator].title_text, interface_state->license_plate_title.get_buffer(), 128, NULL);
            interface_state->allegiance_valid = get_survival_globals()->license_plates[designator].secondary_count != NONE;
            interface_state->allegiance_icon_index = get_survival_globals()->license_plates[designator].secondary_count;
            string_list_get_string(survival_globals->survival_mode_text.index, get_survival_globals()->license_plates[designator].secondary_text, interface_state->allegiance_description.get_buffer(), 128, NULL);
        }
    }
}

void c_survival_engine::handle_incident(long incident_index, long cause_player_index, long effect_player_index, s_damage_reporting_info const & damage_reporting_info) const
{
    if (cause_player_index != NONE && effect_player_index != NONE && cause_player_index != effect_player_index && incident_index == _string_id_incident_kill)
    {
        bool killing_player_is_elite = player_is_elite(cause_player_index);
        bool dead_player_is_elite = player_is_elite(effect_player_index);
        long absolute_killing_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(cause_player_index);
        assert_tag_debug_untracked_jul_11_2011(395, VALID_INDEX(absolute_killing_player_index, NUMBEROF(get_survival_globals()->enemy_player_kills)));

        if (killing_player_is_elite)
        {
            if (dead_player_is_elite)
            {
                game_results_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(cause_player_index), k_multiplayer_team_none, _game_results_statistic_elite_kills_by_elite, 1);
            }
            else
            {
                game_results_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(cause_player_index), k_multiplayer_team_none, _game_results_statistic_spartan_kills_by_elite, 1);
                get_survival_globals()->enemy_player_kills[absolute_killing_player_index]++;
            }
        }
        else if (dead_player_is_elite)
        {
            game_results_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(cause_player_index), k_multiplayer_team_none, _game_results_statistic_elite_kills_by_spartan, 1);
            get_survival_globals()->enemy_player_kills[absolute_killing_player_index]++;
            survival_mode_increment_lives(_campaign_team_player, hs_survival_get_bonus_lives_on_elite_player_death());
        }
        else
        {
            game_results_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(cause_player_index), k_multiplayer_team_none, _game_results_statistic_spartan_kills_by_spartan, 1);
        }
    }

    if (incident_index == _string_id_incident_death && effect_player_index != NONE)
    {
        get_survival_globals()->set_statistics.players[DATUM_INDEX_TO_ABSOLUTE_INDEX(effect_player_index)].death_count++;
        get_survival_globals()->round_statistics.players[DATUM_INDEX_TO_ABSOLUTE_INDEX(effect_player_index)].death_count++;
        get_survival_globals()->wave_statistics.players[DATUM_INDEX_TO_ABSOLUTE_INDEX(effect_player_index)].death_count++;
    }

    c_game_engine::handle_incident(incident_index, cause_player_index, effect_player_index, damage_reporting_info);
}

e_multiplayer_team_designator c_survival_engine::get_player_team_designator(long player_index) const
{
    return player_get(player_index)->team.get_campaign_team() == _campaign_team_player ? _multiplayer_team_designator_defender : _multiplayer_team_designator_attacker;
}

void survival_mode_sudden_death(bool enabled)
{
    if (enabled)
    {
        game_engine_globals->sudden_death_timer.set_ticks_left(game_seconds_integer_to_ticks(current_game_variant()->get_active_variant()->get_miscellaneous_options()->get_sudden_death_time_limit_option()->get_value()));
        game_engine_globals->sudden_death_timer.set_rate(_game_engine_timer_rate_100_percent);
        game_engine_globals->round_timer.set_rate(_game_engine_timer_rate_stopped);
    }
    else
    {
        game_engine_globals->sudden_death_timer.set_rate(_game_engine_timer_rate_stopped);
        game_engine_globals->round_timer.set_ticks_left(game_seconds_integer_to_ticks(current_game_variant()->get_active_variant()->get_miscellaneous_options()->get_grace_period_time_limit_option()->get_value()));
        game_engine_globals->round_timer.set_rate(_game_engine_timer_rate_100_percent);
    }
}

short hs_survival_get_time_limit(void)
{
    return survival_variant ? survival_variant->get_miscellaneous_options()->get_round_time_limit_minutes() : 0;
}

unsigned char hs_survival_get_set_count(void)
{
    return survival_variant ? survival_variant->get_set_count() : 0;
}

char hs_survival_get_bonus_lives_awarded(void)
{
    return survival_variant ? survival_variant->get_bonus_lives_awarded() : 0;
}

short hs_survival_get_bonus_lives_on_elite_player_death(void)
{
    return survival_variant ? survival_variant->get_bonus_lives_on_elite_player_death() : 0;
}

short hs_survival_get_bonus_target(void)
{
    return survival_variant ? survival_variant->get_bonus_target() : 0;
}

short hs_survival_get_shared_team_life_count(void)
{
    return survival_variant ? survival_variant->get_shared_team_life_count() : 0;
}

short hs_survival_get_elite_life_count(void)
{
    return survival_variant ? survival_variant->get_elite_life_count() : 0;
}

short hs_survival_get_max_lives(void)
{
    return survival_variant ? survival_variant->get_maximum_lives() : 0;
}

short hs_survival_get_generator_count(void)
{
    return survival_variant ? survival_variant->get_generator_count() : 0;
}

bool hs_survival_get_enable_scenario_hazards(void)
{
    return survival_variant ? survival_variant->get_enable_scenario_hazards() : false;
}

bool hs_survival_get_enable_weapon_drops(void)
{
    return survival_variant ? survival_variant->get_enable_weapon_drops() : false;
}

bool hs_survival_get_enable_ammo_crates(void)
{
    return survival_variant ? survival_variant->get_enable_ammo_crates() : false;
}

bool hs_survival_get_generator_defend_all(void)
{
    return survival_variant ? survival_variant->get_generator_defend_all() : false;
}

bool hs_survival_get_generator_random_spawn(void)
{
    return survival_variant ? survival_variant->get_generator_random_spawn() : false;
}

long hs_survival_get_respawn_time_seconds(e_multiplayer_team team)
{
    return survival_variant ? static_cast<c_game_engine_base_variant const *>(survival_variant)->get_team_respawn_options(team)->get_respawn_time_seconds_setting() : 0;
}

bool hs_survival_get_team_respawns_on_wave(e_campaign_team campaign_team)
{
    return survival_variant ? survival_variant->get_team_respawn_options(campaign_team)->get_respawn_only_on_wave_complete() : false;
}

bool survival_current_wave_is_bonus(void)
{
    return survival_wave_is_bonus(get_survival_globals()->wave_in_set_index);
}

bool survival_current_wave_is_initial(void)
{
    return survival_wave_is_initial(get_survival_globals()->wave_in_set_index);
}

bool survival_current_wave_is_boss(void)
{
    return survival_wave_is_boss(get_survival_globals()->wave_in_set_index);
}

bool survival_current_wave_is_last_in_set(void)
{
    return get_survival_globals()->wave_in_set_index + 1 == k_survival_waves_per_set;
}

void survival_mode_update_skulls(void)
{
    vassert_tag_debug_untracked_jul_11_2011(627, survival_variant, "You are not in a firefight game.  Add \"game_survival\" to your init.txt");

    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> round_skulls;

    if (survival_mode_get_wave_index() >= 0 && survival_mode_get_wave_index() < k_survival_waves_per_set)
    {
        if (survival_current_wave_is_bonus())
        {
            round_skulls |= survival_variant->get_bonus_round_skulls();
        }
        else
        {
            round_skulls |= survival_variant->get_round_skulls(survival_mode_get_round_index());
        }
    }

    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> new_skulls;
    new_skulls.set_unsafe(round_skulls.get_unsafe() & ~game_get_active_skulls().get_unsafe());

    bool iron_is_new = new_skulls.test(_skull_iron);
    bool secondary_skull_added = new_skulls.test_range(_skull_assassin, _skull_daddy);
    bool custom_skulls_added = new_skulls.test_range(_skull_red, _skull_blue);
    long skull_count = new_skulls.count_set();

    if (iron_is_new)
    {
        skull_count--;
    }

    if (skull_count > 3)
    {
        submit_incident(_string_id_incident_survival_skulls_multiple);
    }
    else if (secondary_skull_added || custom_skulls_added)
    {
        if (skull_count > 1)
        {
            submit_incident(_string_id_incident_survival_skulls_multiple);
        }
        else if (skull_count == 1)
        {
            submit_incident(_string_id_incident_survival_skull_single);
        }
    }
    else if (skull_count > 0)
    {
        long skull_incidents[k_game_skulls_count] =
        {
            _string_id_incident_survival_skull_iron,
            _string_id_incident_survival_skull_black_eye,
            _string_id_incident_survival_skull_tough_luck,
            _string_id_incident_survival_skull_catch,
            _string_id_incident_survival_skull_fog,
            _string_id_incident_survival_skull_famine,
            _string_id_incident_survival_skull_thunderstorm,
            _string_id_incident_survival_skull_tilt,
            _string_id_incident_survival_skull_mythic,
            _string_id_incident_survival_skull_assassin,
            _string_id_incident_survival_skull_blind,
            _string_id_incident_survival_skull_superman,
            _string_id_incident_survival_skull_grunt_birthday_party,
            _string_id_incident_survival_skull_iwhbyd,
            _string_id_incident_survival_skull_red,
            _string_id_incident_survival_skull_blue,
            _string_id_incident_survival_skull_yellow,
        };

        for (long skull_index = _skull_black_eye; skull_index < k_game_skulls_count; skull_index++)
        {
            if (new_skulls.test(static_cast<e_game_skulls>(skull_index)))
            {
                submit_incident(skull_incidents[skull_index]);
            }
        }

        submit_incident(_string_id_incident_survival_skull_activation_finished);
    }

    if (iron_is_new)
    {
        submit_incident(_string_id_incident_survival_skull_iron);
        submit_incident(_string_id_incident_survival_skull_activation_finished);
    }

    game_set_active_skulls(round_skulls);
    damage_notify_skull_change(round_skulls);

    if (campaign_metagame_scenario_skull_multiplier_get(round_skulls) > campaign_metagame_scenario_skull_multiplier_get(get_survival_globals()->persistent_statistics.highest_skull_combo))
    {
        get_survival_globals()->persistent_statistics.highest_skull_combo = round_skulls;
    }
}

void survival_accumulator_reset(s_survival_accumulator_statistics * statistics)
{
    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        statistics->players[player_index].death_count = 0;
    }
}

void survival_accumulator_submit_deathless_incidents(long incident_name, long deathless_incident_name, s_survival_accumulator_statistics const & statistics)
{
    for (long absolute_player_index = 0; absolute_player_index < k_maximum_players; absolute_player_index++)
    {
        if (player_try_and_get_absolute(absolute_player_index))
        {
            long player_index = player_index_from_absolute_player_index(absolute_player_index);
            submit_incident_with_cause_player(incident_name, player_index);

            if (statistics.players[absolute_player_index].death_count == 0)
            {
                submit_incident_with_cause_player(deathless_incident_name, player_index);
            }
        }
    }
}

void submit_wave_incidents(void)
{
    if (get_survival_globals()->wave_in_set_index >= 0)
    {
        survival_accumulator_submit_deathless_incidents(_string_id_incident_survival_wave_completed, _string_id_incident_survival_wave_completed_deathless, get_survival_globals()->wave_statistics);

        if (get_survival_globals()->wave_in_set_index == _survival_wave_round_1_boss ||
            get_survival_globals()->wave_in_set_index == _survival_wave_round_2_boss ||
            get_survival_globals()->wave_in_set_index == _survival_wave_round_3_boss)
        {
            survival_accumulator_submit_deathless_incidents(_string_id_incident_survival_full_round_completed, _string_id_incident_survival_full_round_completed_deathless, get_survival_globals()->round_statistics);
        }
    }
}

void survival_mode_begin_new_set(void)
{
    get_survival_globals()->set_index++;
    get_survival_globals()->wave_in_set_index = NONE;
    survival_accumulator_reset(&get_survival_globals()->set_statistics);
}

void survival_mode_end_set(void)
{
    survival_accumulator_submit_deathless_incidents(_string_id_incident_survival_set_completed, _string_id_incident_survival_set_completed_deathless, get_survival_globals()->set_statistics);
    get_survival_globals()->persistent_statistics.sets_completed++;
}

void survival_mode_begin_new_wave(void)
{
    get_survival_globals()->wave_in_set_index++;
    assert_tag_debug_untracked_jul_11_2011(820, VALID_INDEX(get_survival_globals()->wave_in_set_index, k_survival_waves_per_set));

    random_seed_allow_use();

    switch (current_game_variant()->get_survival_variant()->get_wave_squad_advance_type(get_survival_globals()->wave_in_set_index))
    {
    case _wave_squad_advance_type_random:
        {
            c_weighted_randomizer<long, k_maximum_survival_possible_wave_squads> randomizer;
            long squad_type_count = survival_variant->get_wave_squad_type_count(get_survival_globals()->wave_in_set_index);

            for (long squad_type_index = 0; squad_type_index < squad_type_count; squad_type_index++)
            {
                randomizer.set_entry(squad_type_index, 1.0f);
            }

            // do not repeat the squads of the earlier primary waves in this round
            switch (get_survival_globals()->wave_in_set_index)
            {
            case 3:
                randomizer.set_entry(get_survival_globals()->wave_squad_types[2], 0.0f);
            case 2:
                randomizer.set_entry(get_survival_globals()->wave_squad_types[1], 0.0f);
                break;
            case 8:
                randomizer.set_entry(get_survival_globals()->wave_squad_types[7], 0.0f);
            case 7:
                randomizer.set_entry(get_survival_globals()->wave_squad_types[6], 0.0f);
                break;
            case 13:
                randomizer.set_entry(get_survival_globals()->wave_squad_types[12], 0.0f);
            case 12:
                randomizer.set_entry(get_survival_globals()->wave_squad_types[11], 0.0f);
                break;
            }

            if (randomizer.get_total_weight() > 0.0f)
            {
                get_survival_globals()->wave_squad_types[get_survival_globals()->wave_in_set_index] = randomizer.get_random_entry("wave-squad-type-index");
            }
            else
            {
                generate_event(_event_error, "game:survival:not enough waves for random main wave.");
            }
        }
        break;
    case _wave_squad_advance_type_sequential:
        {
            long wave_in_set_index = get_survival_globals()->wave_in_set_index;
            long squad_type_index = get_survival_globals()->wave_squad_types[wave_in_set_index] + 1;

            switch (get_survival_globals()->wave_in_set_index)
            {
            case 3:
                squad_type_index = get_survival_globals()->wave_squad_types[2] + 1;
                break;
            case 2:
                squad_type_index = get_survival_globals()->wave_squad_types[1] + 1;
                break;
            case 8:
                squad_type_index = get_survival_globals()->wave_squad_types[7] + 1;
                break;
            case 7:
                squad_type_index = get_survival_globals()->wave_squad_types[6] + 1;
                break;
            case 13:
                squad_type_index = get_survival_globals()->wave_squad_types[12] + 1;
                break;
            case 12:
                squad_type_index = get_survival_globals()->wave_squad_types[11] + 1;
                break;
            }

            if (squad_type_index >= survival_variant->get_wave_squad_type_count(get_survival_globals()->wave_in_set_index))
            {
                squad_type_index = 0;
            }

            get_survival_globals()->wave_squad_types[wave_in_set_index] = squad_type_index;
        }
        break;
    }

    random_seed_disallow_use();

    survival_mode_update_skulls();
    survival_accumulator_reset(&get_survival_globals()->wave_statistics);

    if (get_survival_globals()->wave_in_set_index == _survival_wave_round_1_initial ||
        get_survival_globals()->wave_in_set_index == _survival_wave_round_2_initial ||
        get_survival_globals()->wave_in_set_index == _survival_wave_round_3_initial)
    {
        survival_accumulator_reset(&get_survival_globals()->round_statistics);
    }

    c_datamine datamine(0, "new_wave", 2, "game", "firefight");
    datamine.add_long("set index", survival_mode_get_set_index());
    datamine.add_long("round index", survival_mode_get_round_index());
    datamine.add_long("wave index", survival_mode_get_wave_index());
    datamine.add_long("wave template index", survival_mode_get_wave_squad_type());
    datamine.add_long("human lives", get_survival_globals()->lives[_campaign_team_player]);
    datamine.add_long("elite lives", get_survival_globals()->lives[_campaign_team_covenant_player]);
}

void survival_mode_end_wave(void)
{
    submit_wave_incidents();
    get_survival_globals()->persistent_statistics.waves_completed++;

    if (get_survival_globals()->wave_in_set_index == _survival_wave_round_1_boss ||
        get_survival_globals()->wave_in_set_index == _survival_wave_round_2_boss ||
        get_survival_globals()->wave_in_set_index == _survival_wave_round_3_boss)
    {
        get_survival_globals()->persistent_statistics.full_rounds_completed++;
    }

    if (get_survival_globals()->wave_in_set_index == _survival_wave_bonus)
    {
        get_survival_globals()->wave_in_set_index = NONE;
    }
}

void survival_mode_award_hero_medal(void)
{
    for (e_campaign_team campaign_team = _campaign_team_first; campaign_team < k_campaign_team_count; ++campaign_team)
    {
        c_player_in_game_iterator player_iterator;
        long team_player_count = 0;
        long alive_player_count = 0;
        long hero_player_index = NONE;

        player_iterator.begin();
        while (player_iterator.next())
        {
            long player_index = player_iterator.get_index();
            player_datum * player = player_get(player_index);

            if (player->team.get_campaign_team() == campaign_team)
            {
                if (player->unit_index != NONE)
                {
                    alive_player_count++;
                    hero_player_index = player_index;
                }
                team_player_count++;
            }
        }

        if (alive_player_count == 1 && team_player_count > 1 && survival_mode_disables_respawning(campaign_team) && !survival_current_wave_is_bonus())
        {
            submit_incident_with_cause_player(_string_id_incident_hero, hero_player_index);
        }
    }
}

void survival_mode_respawn_dead_players(void)
{
    c_data_iterator<player_datum> iterator;

    iterator.begin(player_data);
    while (iterator.next())
    {
        long player_index = iterator.get_index();
        player_datum * player = player_get(player_index);

        if (player->unit_index == NONE)
        {
            player->flags.set(_player_flag_15, true);
            player->single_player_respawn_timer = game_seconds_integer_to_ticks(game_engine_get_player_respawn_time_seconds(player_index));
            player->m_unknown_28C = player->single_player_respawn_timer;
        }
    }
}

void survival_mode_send_event(s_game_engine_event_data * event_data)
{
}

void survival_mode_incident_new(long incident_name)
{
    submit_incident(incident_name);
}

void survival_mode_debug_render(void)
{
}

bool survival_mode_disables_respawning(e_campaign_team campaign_team)
{
    return !survival_mode_has_lives(campaign_team) || game_skull_is_active(_skull_iron) || hs_survival_get_team_respawns_on_wave(campaign_team);
}

bool survival_mode_has_infinite_lives(e_campaign_team campaign_team)
{
    return survival_mode_get_lives(campaign_team) == k_survival_infinite_lives;
}

bool survival_mode_has_lives(e_campaign_team campaign_team)
{
    return survival_mode_get_lives(campaign_team) > 0 || survival_mode_has_infinite_lives(campaign_team);
}

long survival_mode_get_lives(e_campaign_team campaign_team)
{
    return VALID_INDEX(campaign_team, k_campaign_team_count) ? get_survival_globals()->lives[campaign_team] : 0;
}

void survival_mode_increment_lives(e_campaign_team campaign_team, long life_count)
{
    if (!survival_mode_has_infinite_lives(campaign_team))
    {
        survival_mode_set_lives(campaign_team, CEILING(hs_survival_get_max_lives(), survival_mode_get_lives(campaign_team) + life_count));
    }
}

void survival_mode_decrement_lives(e_campaign_team campaign_team, long life_count)
{
    if (!survival_mode_has_infinite_lives(campaign_team))
    {
        survival_mode_set_lives(campaign_team, FLOOR(survival_mode_get_lives(campaign_team) - life_count, 0));
    }
}

void survival_mode_set_lives(e_campaign_team campaign_team, long life_count)
{
    if (VALID_INDEX(campaign_team, k_campaign_team_count))
    {
        long lives_gained = life_count - get_survival_globals()->lives[campaign_team];

        if (lives_gained > 0)
        {
            chud_picked_up_survival_mode_lives(campaign_team, lives_gained);
        }

        get_survival_globals()->lives[campaign_team] = life_count;
    }
}

short survival_mode_get_set_index(void)
{
    return static_cast<short>(get_survival_globals()->set_index);
}

short survival_mode_get_round_index(void)
{
    return static_cast<short>(get_survival_globals()->wave_in_set_index / k_survival_waves_per_round);
}

short survival_mode_get_wave_index(void)
{
    return static_cast<short>(get_survival_globals()->wave_in_set_index % k_survival_waves_per_round);
}

float survival_mode_get_set_multiplier(void)
{
    return get_survival_globals()->set_multiplier;
}

void survival_mode_set_set_multiplier(float multiplier)
{
    get_survival_globals()->set_multiplier = multiplier;
}

float survival_mode_get_bonus_multiplier(void)
{
    return get_survival_globals()->bonus_multiplier;
}

void survival_mode_set_bonus_multiplier(float multiplier)
{
    get_survival_globals()->bonus_multiplier = multiplier;
}

short survival_mode_get_waves_per_round(void)
{
    return k_survival_waves_per_round;
}

bool survival_mode_get_bonus_round_active(void)
{
    return survival_current_wave_is_bonus();
}

short survival_mode_get_rounds_per_set(void)
{
    return k_survival_rounds_per_set;
}

long survival_mode_get_wave_squad_type(void)
{
    long squad_type = NONE;

    if (game_is_survival())
    {
        squad_type = survival_variant->get_wave_squad_type(get_survival_globals()->wave_in_set_index, get_survival_globals()->wave_squad_types[get_survival_globals()->wave_in_set_index]);
    }

    return squad_type;
}

bool survival_mode_current_wave_uses_dropship(void)
{
    bool uses_dropship = false;

    if (game_is_survival())
    {
        uses_dropship = survival_variant->get_wave_uses_dropship(get_survival_globals()->wave_in_set_index);
    }

    return uses_dropship;
}

short survival_mode_get_current_wave_time_limit(void)
{
    short time_limit = 0;

    if (game_is_survival() && survival_current_wave_is_bonus())
    {
        time_limit = survival_variant->get_bonus_round_duration();
    }

    return time_limit;
}

void survival_mode_increment_human_score(long player_index)
{
    game_engine_adjust_player_score(player_index, 1);
}

void survival_mode_increment_elite_score(long player_index)
{
    game_engine_adjust_player_score(player_index, 1);
}

long survival_mode_find_wave_template_definition_by_name(long name)
{
    s_game_globals * game_globals;
    long wave_template_index = NONE;

    game_globals = scenario_get_game_globals();
    if (game_globals)
    {
        s_survival_mode_globals_definition * survival_globals = game_globals->survival_mode_globals.index != NONE ? static_cast<s_survival_mode_globals_definition *>(tag_get(SURVIVAL_MODE_GLOBALS_DEFINITION_TAG, game_globals->survival_mode_globals.index)) : NULL;

        if (survival_globals)
        {
            for (long index = 0; index < survival_globals->wave_templates.count; index++)
            {
                s_survival_mode_wave_template_definition const * wave_template = static_cast<s_survival_mode_wave_template_definition const *>(tag_block_get_element_with_size(&survival_globals->wave_templates, index, sizeof(s_survival_mode_wave_template_definition)));

                if (wave_template->name == name)
                {
                    wave_template_index = index;
                }
            }
        }
    }

    return wave_template_index;
}

s_survival_mode_wave_template_definition const * survival_mode_get_wave_template_definition(long wave_template_index)
{
    s_game_globals * game_globals;
    s_survival_mode_wave_template_definition const * wave_template = NULL;

    game_globals = scenario_get_game_globals();
    if (game_globals)
    {
        s_survival_mode_globals_definition * survival_globals = game_globals->survival_mode_globals.index != NONE ? static_cast<s_survival_mode_globals_definition *>(tag_get(SURVIVAL_MODE_GLOBALS_DEFINITION_TAG, game_globals->survival_mode_globals.index)) : NULL;

        if (survival_globals && VALID_INDEX(wave_template_index, survival_globals->wave_templates.count))
        {
            wave_template = static_cast<s_survival_mode_wave_template_definition const *>(tag_block_get_element_with_size(&survival_globals->wave_templates, wave_template_index, sizeof(s_survival_mode_wave_template_definition)));
        }
    }

    return wave_template;
}

long survival_mode_get_wave_template_definition_name(long wave_template_index)
{
    s_game_globals * game_globals;
    long wave_template_name = NONE;

    game_globals = scenario_get_game_globals();
    if (game_globals)
    {
        s_survival_mode_globals_definition * survival_globals = game_globals->survival_mode_globals.index != NONE ? static_cast<s_survival_mode_globals_definition *>(tag_get(SURVIVAL_MODE_GLOBALS_DEFINITION_TAG, game_globals->survival_mode_globals.index)) : NULL;

        if (survival_globals && VALID_INDEX(wave_template_index, survival_globals->wave_templates.count))
        {
            wave_template_name = static_cast<s_survival_mode_wave_template_definition const *>(tag_block_get_element_with_size(&survival_globals->wave_templates, wave_template_index, sizeof(s_survival_mode_wave_template_definition)))->name;
        }
    }

    return wave_template_name;
}

bool survival_mode_in_range(short minimum_round, short maximum_round, short minimum_set, short maximum_set)
{
    bool result = true;
    short current_round = survival_mode_get_round_index() + 1;
    short current_set = survival_mode_get_set_index() + 1;

    assert_tag_debug_untracked_jul_11_2011(1368, game_is_survival());

    result = result && ((minimum_round <= 0 && maximum_round <= 0) || (current_round >= minimum_round && current_round <= maximum_round));
    result = result && ((minimum_set == 0 && maximum_set == 0) || (current_set >= minimum_set && current_set <= maximum_set));

    return result;
}

long survival_mode_player_count_by_team(e_campaign_team campaign_team)
{
    long player_count = 0;

    if (VALID_INDEX(campaign_team, k_campaign_team_count))
    {
        c_player_in_game_iterator iterator;

        iterator.begin();
        while (iterator.next())
        {
            if (game_get_player_team(iterator.get_index()).get_campaign_team() == campaign_team)
            {
                player_count++;
            }
        }
    }
    else
    {
        generate_event(_event_warning, "invalid team index #%ld passed to survival_mode_player_count_by_team", campaign_team);
    }

    return player_count;
}

long survival_players_by_team(e_campaign_team campaign_team)
{
    long object_list_index = NONE;

    if (VALID_INDEX(campaign_team, k_campaign_team_count))
    {
        object_list_index = object_list_new();

        if (object_list_index != NONE)
        {
            for (long player_index = data_next_index(player_data, NONE); player_index != NONE; player_index = data_next_index(player_data, player_index))
            {
                player_datum * player = player_get(player_index);

                if (player->unit_index != NONE && player->team.get_campaign_team() == campaign_team)
                {
                    object_list_add(object_list_index, player->unit_index);
                }
            }
        }
    }
    else
    {
        generate_event(_event_warning, "invalid team index #%ld passed to survival_players_by_team", campaign_team);
    }

    return object_list_index;
}

long survival_mode_get_enemy_player_kills(long player_index)
{
    long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);

    return get_survival_globals()->enemy_player_kills[absolute_player_index];
}

c_ai_traits const * survival_mode_get_ai_traits(void)
{
    assert_tag_debug_untracked_jul_11_2011(1449, survival_variant);

    return survival_variant->get_ai_traits();
}

void survival_mode_set_spartan_license_plate(long primary_count, long secondary_count, long title_text, long primary_text, long secondary_text)
{
    get_survival_globals()->license_plates[_multiplayer_team_designator_defender].update_time = game_time_get();
    get_survival_globals()->license_plates[_multiplayer_team_designator_defender].primary_count = static_cast<char>(primary_count);
    get_survival_globals()->license_plates[_multiplayer_team_designator_defender].secondary_count = static_cast<char>(secondary_count);
    get_survival_globals()->license_plates[_multiplayer_team_designator_defender].title_text = title_text;
    get_survival_globals()->license_plates[_multiplayer_team_designator_defender].primary_text = primary_text;
    get_survival_globals()->license_plates[_multiplayer_team_designator_defender].secondary_text = secondary_text;
}

void survival_mode_set_elite_license_plate(long primary_count, long secondary_count, long title_text, long primary_text, long secondary_text)
{
    get_survival_globals()->license_plates[_multiplayer_team_designator_attacker].update_time = game_time_get();
    get_survival_globals()->license_plates[_multiplayer_team_designator_attacker].primary_count = static_cast<char>(primary_count);
    get_survival_globals()->license_plates[_multiplayer_team_designator_attacker].secondary_count = static_cast<char>(secondary_count);
    // retail writes the elite title to the spartan plate
    get_survival_globals()->license_plates[_multiplayer_team_designator_defender].title_text = title_text;
    get_survival_globals()->license_plates[_multiplayer_team_designator_attacker].primary_text = primary_text;
    get_survival_globals()->license_plates[_multiplayer_team_designator_attacker].secondary_text = secondary_text;
}

c_flags<e_game_skulls, unsigned long, k_game_skulls_count> survival_mode_get_highest_skull_combo(void)
{
    return get_survival_globals()->persistent_statistics.highest_skull_combo;
}

long survival_mode_get_waves_completed(void)
{
    return get_survival_globals()->persistent_statistics.waves_completed;
}

long survival_mode_get_full_rounds_completed(void)
{
    return get_survival_globals()->persistent_statistics.full_rounds_completed;
}

long survival_mode_get_sets_completed(void)
{
    return get_survival_globals()->persistent_statistics.sets_completed;
}

s_survival_globals * get_survival_globals(void)
{
    assert_tag_debug_untracked_jul_11_2011(1517, game_is_survival());

    return reinterpret_cast<s_survival_globals *>(game_engine_globals->engine_specific_globals);
}

/* ---------- private code */
