#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_team.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_team.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\math\color_math.h"
#include "omaha\math\random_math.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\game_interface\simulation_game_engine_globals.h"
#include "omaha\sound\game_sound.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern e_multiplayer_team game_engine_next_team_internal(e_multiplayer_team input_team_index, bool active);
extern bool game_engine_variant_team_available_internal(c_game_variant const * variant, e_multiplayer_team team, bool allow_invalid_team);
extern e_multiplayer_team game_engine_try_and_randomly_map_game_team(e_multiplayer_team multiplayer_team_index, c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> const & available_teams, bool can_map_to_same_designator);
extern void get_team_model_for_designator(c_game_variant const * variant, e_multiplayer_team team, e_multiplayer_team_designator team_designator, c_enum_no_init<e_player_model_choice, char, 0, 2> desired_model_choice, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out);

/* ---------- globals */

char const * global_multiplayer_team_names[] =
{
    "mp_team_red",
    "mp_team_blue",
    "mp_team_green",
    "mp_team_yellow",
    "mp_team_purple",
    "mp_team_orange",
    "mp_team_brown",
    "mp_team_grey",
};

/* ---------- public code */

bool game_engine_is_team_valid(e_multiplayer_team team)
{
    bool is_team_valid = VALID_INDEX(team, k_multiplayer_team_count) && game_engine_globals->valid_teams.test(team);
    return is_team_valid;
}

bool game_engine_is_team_active(e_multiplayer_team team)
{
    bool is_team_active = false;
    if (game_engine_has_teams() && VALID_INDEX(team, k_multiplayer_team_count))
    {
        is_team_active = game_engine_globals->active_teams.test(team);
        if (game_is_authoritative())
        {
            bool team_is_really_active = false;
            c_player_in_game_iterator iterator;
            iterator.begin();
            while (iterator.next())
            {
                if (iterator.get_datum()->team.get_multiplayer_team() == team)
                {
                    team_is_really_active = true;
                    break;
                }
            }
#line 92
            assert_tag_debug_untracked_jul_11_2011(92, is_team_active==team_is_really_active);
        }
    }
    return is_team_active;
}

bool game_engine_is_team_ever_active(e_multiplayer_team team)
{
    bool is_team_ever_active = game_engine_has_teams() && VALID_INDEX(team, k_multiplayer_team_count) && game_engine_globals->ever_active_teams.test(team);
    return is_team_ever_active;
}

bool game_engine_player_is_enemy(long player_index, long other_player_index)
{
    bool enemy = false;
    if (player_index != other_player_index && current_game_engine())
    {
        enemy = current_game_engine()->player_is_enemy(player_index, other_player_index);
    }
    return enemy;
}

bool game_engine_team_is_enemy(e_multiplayer_team our_team, e_multiplayer_team other_team)
{
    bool enemy = false;
    if (current_game_engine())
    {
        enemy = current_game_engine()->team_is_enemy(our_team, other_team);
    }
    return enemy;
}

bool game_engine_team_designator_is_enemy(e_multiplayer_team_designator our_team_designator, e_multiplayer_team_designator other_team_designator)
{
    bool enemy;
    if (our_team_designator == _multiplayer_team_designator_neutral || other_team_designator == _multiplayer_team_designator_neutral)
    {
        enemy = true;
    }
    else
    {
        enemy = our_team_designator != other_team_designator;
    }
    return enemy;
}

c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> game_engine_get_available_teams(void)
{
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> available_teams;
    if (current_game_engine() && game_engine_has_teams())
    {
        available_teams = game_engine_globals->valid_teams;
    }
    return available_teams;
}

bool game_engine_team_designator_is_valid(e_multiplayer_team_designator team_designator)
{
    return game_engine_globals->valid_team_designators.test(team_designator);
}

e_multiplayer_team game_engine_team_designator_to_team_index(e_multiplayer_team_designator team_designator)
{
    e_multiplayer_team result = _multiplayer_team_none;
    if (team_designator != _multiplayer_team_designator_none)
    {
        for (e_multiplayer_team team_index = _multiplayer_team_first; team_index < k_multiplayer_team_count; ++team_index)
        {
            if (game_engine_globals->team_index_to_team_designator[team_index] == team_designator)
            {
                result = team_index;
                break;
            }
        }
    }
    return result;
}

e_multiplayer_team_designator game_engine_team_index_to_team_designator(e_multiplayer_team team_index)
{
    e_multiplayer_team_designator team_designator = _multiplayer_team_designator_none;
    if (game_engine_has_teams() && team_index != _multiplayer_team_none)
    {
        if (game_engine_globals->team_index_to_team_designator.valid(team_index))
        {
            team_designator = game_engine_globals->team_index_to_team_designator[team_index];
        }
        else
        {
            static unsigned long last_warning_time = 0;
            if (system_milliseconds() > last_warning_time + 1000)
            {
                generate_event(_event_warning, "networking:game_engine: Game engine has teams, but someone asked for a team index out of the team range (FFA team index somehow?)");
                last_warning_time = system_milliseconds();
            }
        }
    }
    return team_designator;
}

void game_engine_build_valid_team_mapping(void)
{
#line 230
    assert_tag_debug_untracked_jul_11_2011(230, current_game_engine());
    assert_tag_debug_untracked_jul_11_2011(231, game_engine_has_teams());
    assert_tag_debug_untracked_jul_11_2011(232, game_is_authoritative());
    current_game_engine()->build_valid_team_mapping(
        &game_engine_globals->valid_team_designators,
        &game_engine_globals->valid_teams,
        &game_engine_globals->active_team_designators,
        &game_engine_globals->team_index_to_team_designator);
    game_engine_recompute_active_teams();
    game_engine_handle_new_team_mapping();
    simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_team_mapping_bit));
}

void game_engine_build_teams(void)
{
    if (game_is_authoritative() && current_game_engine() && game_engine_has_teams())
    {
        if (game_engine_globals->initial_teams.is_clear())
        {
            game_engine_build_initial_teams();
        }
        game_engine_build_valid_team_mapping();
    }
}

void game_engine_handle_new_team_mapping(void)
{
    generate_event(_event_message, "networking:game_engine:players: team mapping changed, updating all player teams");
    players_validate_configuration();
}

bool game_engine_is_team_designator_valid(e_multiplayer_team_designator team_designator)
{
    bool is_team_designator_valid = false;
    if (VALID_INDEX(team_designator, k_multiplayer_team_designator_count))
    {
        is_team_designator_valid = game_engine_globals->valid_team_designators.test(team_designator);
    }
    return is_team_designator_valid;
}

e_multiplayer_team game_engine_next_active_team(e_multiplayer_team team_index)
{
    return game_engine_next_team_internal(team_index, true);
}

e_multiplayer_team game_engine_next_team_internal(e_multiplayer_team input_team_index, bool active)
{
    e_multiplayer_team next_team = _multiplayer_team_none;
    for (input_team_index = static_cast<e_multiplayer_team>(input_team_index + 1);
        input_team_index < k_multiplayer_team_count;
        input_team_index = static_cast<e_multiplayer_team>(input_team_index + 1))
    {
        if (game_engine_globals->active_teams.test(input_team_index) == active)
        {
            next_team = input_team_index;
            break;
        }
    }
    return next_team;
}

e_multiplayer_team game_engine_next_inactive_team(e_multiplayer_team team_index)
{
    return game_engine_next_team_internal(team_index, false);
}

void game_engine_recompute_active_teams(void)
{
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> previous_active_teams = game_engine_globals->active_teams;
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> previous_ever_active_teams = game_engine_globals->ever_active_teams;
    c_flags<e_multiplayer_team_designator, unsigned short, k_multiplayer_team_designator_count> previous_active_designators = game_engine_globals->active_team_designators;
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> current_active_teams;
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> ever_active_teams;
    c_flags<e_multiplayer_team_designator, unsigned short, k_multiplayer_team_designator_count> current_active_designators;
#line 353
    assert_tag_debug_untracked_jul_11_2011(353, game_is_authoritative());
    assert_tag_debug_untracked_jul_11_2011(354, game_engine_has_teams());

    c_data_iterator<player_datum> player_iterator;
    player_iterator.begin(player_data);
    while (player_iterator.next())
    {
        e_multiplayer_team team_index = player_iterator.get_datum()->team.get_multiplayer_team();
        if (team_index != _multiplayer_team_none)
        {
            ever_active_teams.set(team_index, true);
            if (!player_iterator.get_datum()->flags.test(_player_left_game_bit))
            {
                current_active_teams.set(team_index, true);
                e_multiplayer_team_designator team_designator = game_engine_team_index_to_team_designator(team_index);
                if (team_designator != _multiplayer_team_designator_none)
                {
                    current_active_designators.set(team_designator, true);
                }
            }
        }
    }

    if (current_active_teams != previous_active_teams ||
        ever_active_teams != previous_ever_active_teams ||
        current_active_designators != previous_active_designators)
    {
        c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> new_active_teams = current_active_teams;
        new_active_teams.and_not(&game_engine_globals->active_teams);
        game_engine_globals->active_teams = current_active_teams;
        game_engine_globals->ever_active_teams |= ever_active_teams;
        game_engine_globals->active_team_designators = current_active_designators;
        simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_team_mapping_bit));
        game_results_notify_active_teams_changed();
        for (e_multiplayer_team new_team_index = _multiplayer_team_first; new_team_index < k_multiplayer_team_count; new_team_index++)
        {
            if (new_active_teams.test(new_team_index))
            {
                game_results_statistic_set(NONE, new_team_index, _game_results_statistic_games_played, 1);
            }
        }
    }
}

long game_engine_get_any_player_from_team(e_multiplayer_team team)
{
    long player_index = NONE;
    if (game_engine_has_teams() && game_engine_is_team_valid(team))
    {
        c_player_in_game_iterator player_iterator;
        player_iterator.begin();
        while (player_iterator.next())
        {
            if (player_iterator.get_datum()->team.get_multiplayer_team() == team)
            {
                player_index = player_iterator.get_index();
                break;
            }
        }
    }
    return player_index;
}

bool game_engine_team_is_out_of_lives(e_multiplayer_team team)
{
    bool out_of_lives = false;
    if (game_engine_has_teams() && game_engine_limited_lives_active(team))
    {
        long available_lives = 0;
        c_player_in_game_iterator player_iterator;
        player_iterator.begin();
        while (player_iterator.next())
        {
            if (player_iterator.get_datum()->team.get_multiplayer_team() == team)
            {
                available_lives += player_iterator.get_datum()->remaining_lives;
            }
        }
        out_of_lives = available_lives <= 0;
    }
    return out_of_lives;
}

long game_engine_team_get_number_of_shared_lives(e_multiplayer_team team)
{
#line 458
    assert_tag_debug_untracked_jul_11_2011(458, current_game_variant());
    long number_of_shared_lives = current_game_variant()->get_active_variant()->get_team_respawn_options(team)->get_team_lives_per_round();
    return number_of_shared_lives;
}

bool game_engine_teams_use_one_shared_life(e_multiplayer_team team)
{
#line 468
    assert_tag_debug_untracked_jul_11_2011(468, game_is_authoritative());
    assert_tag_debug_untracked_jul_11_2011(469, game_engine_has_teams());
    bool shared_life_available = false;
    if (game_engine_is_team_active(team) && game_engine_globals->shared_team_lives[team] > 0)
    {
        shared_life_available = true;
        game_engine_globals->shared_team_lives[team] -= 1;
        simulation_action_game_engine_globals_update(c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_team_shared_lives_bit));
    }
    return shared_life_available;
}

long game_engine_teams_get_number_of_players(e_multiplayer_team team)
{
    long number_of_players = 0;
    if (game_engine_has_teams() && game_engine_is_team_valid(team))
    {
        c_player_in_game_iterator player_iterator;
        player_iterator.begin();
        while (player_iterator.next())
        {
            if (player_iterator.get_datum()->team.get_multiplayer_team() == team)
            {
                number_of_players++;
            }
        }
    }
    return number_of_players;
}

long game_engine_teams_get_number_of_players_alive(e_multiplayer_team team)
{
    long number_of_players_alive = 0;
    if (game_engine_has_teams() && game_engine_is_team_valid(team))
    {
        c_player_in_game_iterator player_iterator;
        player_iterator.begin();
        while (player_iterator.next())
        {
            if (player_iterator.get_datum()->team.get_multiplayer_team() == team && player_iterator.get_datum()->unit_index != NONE)
            {
                number_of_players_alive++;
            }
        }
    }
    return number_of_players_alive;
}

bool game_engine_teams_player_can_change_teams(long player_index)
{
    c_game_variant const * variant = network_squad_session_get_game_variant();
    player_datum const * player = static_cast<player_datum const *>(datum_try_and_get(player_data, player_index));
    bool can_change_teams = false;
    if (player && variant && game_engine_variant_has_teams(variant) &&
        variant->get_active_variant()->get_social_options()->get_team_changing_setting() != _team_changing_none)
    {
        can_change_teams = true;
        if (variant->get_active_variant()->get_social_options()->get_team_changing_setting() == _team_changing_balancing_only)
        {
            can_change_teams = false;
            long team_player_count[k_multiplayer_team_count + 1];
            c_player_in_game_iterator player_iterator;
            if (VALID_INDEX(player->team.get_multiplayer_team(), static_cast<long>(NUMBEROF(team_player_count))))
            {
                long most_members_in_team = 0;
                e_multiplayer_team team_index;
                memset(team_player_count, 0, sizeof(team_player_count));
                player_iterator.begin();
                while (player_iterator.next())
                {
                    team_index = player_iterator.get_datum()->team.get_multiplayer_team();
                    if (VALID_INDEX(team_index, static_cast<long>(NUMBEROF(team_player_count))))
                    {
                        team_player_count[team_index]++;
                        if (team_player_count[team_index] > most_members_in_team)
                        {
                            most_members_in_team = team_player_count[team_index];
                        }
                    }
                }
                for (team_index = _multiplayer_team_first; team_index < k_multiplayer_team_count; team_index++)
                {
                    if (game_engine_globals->valid_teams.test(team_index) && team_player_count[team_index] < most_members_in_team - 1)
                    {
                        can_change_teams = true;
                    }
                }
            }
        }
    }
    return can_change_teams;
}

bool game_engine_variant_has_teams(c_game_variant const * variant)
{
    bool has_teams = false;
#line 618
    assert_tag_debug_untracked_jul_11_2011(618, variant!=NULL);
    has_teams = variant->get_active_variant()->get_miscellaneous_options()->get_teams_enabled();
    return has_teams;
}

long game_engine_variant_get_maximum_team_count(c_game_variant const * variant, e_map_id multiplayer_map_id)
{
    long maximum_team_count = 0;
#line 631
    assert_tag_debug_untracked_jul_11_2011(631, variant);
    assert_tag_debug_untracked_jul_11_2011(632, multiplayer_map_id != _map_id_none);
    if (game_engine_variant_has_teams(variant))
    {
        maximum_team_count = game_engine_variant_get_available_team_count(variant);
    }
    return maximum_team_count;
}

bool game_engine_variant_is_observer_allowed(c_game_variant const * variant)
{
#line 647
    assert_tag_debug_untracked_jul_11_2011(647, variant!=NULL);
    return variant->get_active_variant()->get_social_options()->get_observers_enabled();
}

void game_engine_variant_get_model_override_type(c_game_variant const * variant, c_enum<e_game_engine_team_options_model_override_type, unsigned char, 0, 5> * type_out)
{
#line 655
    assert_tag_debug_untracked_jul_11_2011(655, variant);
    assert_tag_debug_untracked_jul_11_2011(656, type_out);
    *type_out = variant->get_active_variant()->get_team_options()->m_model_override;
}

void game_engine_variant_get_designator_switch_type(c_game_variant const * variant, c_enum<e_game_engine_team_options_designator_switch_type, unsigned char, 0, 3> * type_out)
{
#line 667
    assert_tag_debug_untracked_jul_11_2011(667, variant);
    assert_tag_debug_untracked_jul_11_2011(668, type_out);
    *type_out = variant->get_active_variant()->get_team_options()->m_designator_switch_type;
}

void game_engine_variant_get_team_model_choice(c_game_variant const * variant, e_multiplayer_team team, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out)
{
#line 680
    assert_tag_debug_untracked_jul_11_2011(680, variant);
    assert_tag_debug_untracked_jul_11_2011(681, game_engine_variant_team_available(variant, team));
    assert_tag_debug_untracked_jul_11_2011(682, model_choice_out);
    c_enum<e_game_engine_team_options_model_override_type, unsigned char, 0, 5> team_model_override_type;
    game_engine_variant_get_model_override_type(variant, &team_model_override_type);
#line 690
    assert_tag_debug_untracked_jul_11_2011(690, team_model_override_type == _game_engine_team_options_model_override_set_by_team);
    *model_choice_out = variant->get_active_variant()->get_team_options()->m_teams[team].m_model_override;
}

void game_engine_variant_get_team_initial_designator(c_game_variant const * variant, e_multiplayer_team team, c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> * team_designator_out)
{
#line 704
    assert_tag_debug_untracked_jul_11_2011(704, variant);
    assert_tag_debug_untracked_jul_11_2011(705, game_engine_variant_team_available(variant, team));
    assert_tag_debug_untracked_jul_11_2011(706, team_designator_out);
    *team_designator_out = variant->get_active_variant()->get_team_options()->m_teams[team].m_initial_designator;
}

bool game_engine_variant_uses_fireteams(c_game_variant const * variant)
{
    bool uses_fireteams = false;
    for (e_multiplayer_team team_index = _multiplayer_team_first; team_index < k_multiplayer_team_count; team_index++)
    {
        if (game_engine_variant_team_available(variant, team_index) && game_engine_variant_get_team_fireteam_count(variant, team_index) > 1)
        {
            uses_fireteams = true;
            break;
        }
    }
    return uses_fireteams;
}

long game_engine_variant_get_team_fireteam_count(c_game_variant const * variant, e_multiplayer_team team)
{
#line 735
    assert_tag_debug_untracked_jul_11_2011(735, variant);
    assert_tag_debug_untracked_jul_11_2011(736, game_engine_variant_team_available(variant, team));
    return variant->get_active_variant()->get_team_options()->m_teams[team].m_fireteam_count;
}

long game_engine_variant_get_available_team_count(c_game_variant const * variant)
{
    long available_team_count = 0;
    for (e_multiplayer_team team_index = _multiplayer_team_first; team_index < k_multiplayer_team_count; team_index++)
    {
        if (game_engine_variant_team_available(variant, team_index))
        {
            available_team_count++;
        }
    }
    return available_team_count;
}

bool game_engine_variant_team_available(c_game_variant const * variant, e_multiplayer_team team)
{
    return game_engine_variant_team_available_internal(variant, team, false);
}

bool game_engine_variant_team_available_internal(c_game_variant const * variant, e_multiplayer_team team, bool allow_invalid_team)
{
    bool team_available = false;
#line 764
    assert_tag_debug_untracked_jul_11_2011(764, variant);
    assert_tag_debug_untracked_jul_11_2011(765, team != k_multiplayer_team_none);
    if (game_engine_variant_has_teams(variant))
    {
        if (allow_invalid_team && !VALID_INDEX(team, k_multiplayer_team_count))
        {
            // the caller tolerates teams outside of the variant's team options, they are never available
        }
        else
        {
            team_available = variant->get_active_variant()->get_team_options()->m_teams[team].m_flags.test(_game_engine_team_options_team_enabled_bit);
        }
    }
    return team_available;
}

bool game_engine_variant_try_and_get_team_available(c_game_variant const * variant, e_multiplayer_team team)
{
    return game_engine_variant_team_available_internal(variant, team, true);
}

bool game_engine_variant_get_first_available_team(c_game_variant const * variant, e_multiplayer_team * team_out)
{
    bool found_team = false;
    e_multiplayer_team first_team = _multiplayer_team_none;
#line 806
    assert_tag_debug_untracked_jul_11_2011(806, variant);
    assert_tag_debug_untracked_jul_11_2011(807, team_out);
    for (e_multiplayer_team team_index = _multiplayer_team_first; team_index != _multiplayer_team_last; team_index++)
    {
        if (game_engine_variant_team_available(variant, team_index))
        {
            first_team = team_index;
            break;
        }
    }
    if (first_team != _multiplayer_team_none)
    {
        *team_out = first_team;
        found_team = true;
    }
    return found_team;
}

bool game_engine_variant_get_next_available_team(c_game_variant const * variant, e_multiplayer_team current_team, e_multiplayer_team * team_out)
{
    bool found_team = false;
    e_multiplayer_team next_team = _multiplayer_team_none;
#line 835
    assert_tag_debug_untracked_jul_11_2011(835, variant);
    assert_tag_debug_untracked_jul_11_2011(836, game_engine_variant_team_available(variant, current_team));
    for (e_multiplayer_team team_index = current_team++; team_index != _multiplayer_team_last; team_index++)
    {
        if (game_engine_variant_team_available(variant, team_index))
        {
            next_team = team_index;
            break;
        }
    }
    return found_team;
}

bool game_engine_variant_team_get_description(c_game_variant const * variant, e_multiplayer_team team, c_static_wchar_string<256> * description)
{
#line 855
    assert_tag_debug_untracked_jul_11_2011(855, variant);
    assert_tag_debug_untracked_jul_11_2011(856, game_engine_variant_team_available(variant, team));
    bool has_description = false;
    if (variant->get_active_variant()->get_team_options()->m_teams[team].m_name.count() > 0)
    {
        description->set_utf8(variant->get_active_variant()->get_team_options()->m_teams[team].m_name.get(_language_english, 0));
        if (description->is_empty())
        {
            game_engine_get_default_team_name(team, description);
        }
        has_description = true;
    }
    return has_description;
}

e_multiplayer_team_designator game_engine_team_get_designator(e_multiplayer_team team)
{
    return game_engine_globals->team_index_to_team_designator[team];
}

void game_engine_variant_team_get_model(c_game_variant const * variant, e_multiplayer_team team, c_enum_no_init<e_player_model_choice, char, 0, 2> desired_model_choice, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out)
{
#line 893
    assert_tag_debug_untracked_jul_11_2011(893, variant);
    assert_tag_debug_untracked_jul_11_2011(894, model_choice_out);
    e_multiplayer_team_designator team_designator = game_engine_globals->team_index_to_team_designator[team];
    get_team_model_for_designator(variant, team, team_designator, desired_model_choice, model_choice_out);
}

void game_engine_variant_team_get_model(c_game_variant const * variant, e_multiplayer_team team, e_multiplayer_team_designator team_designator, c_enum_no_init<e_player_model_choice, char, 0, 2> desired_model_choice, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out)
{
#line 911
    assert_tag_debug_untracked_jul_11_2011(911, variant);
    assert_tag_debug_untracked_jul_11_2011(912, model_choice_out);
    get_team_model_for_designator(variant, team, team_designator, desired_model_choice, model_choice_out);
}

void game_engine_variant_team_get_model_for_initial_designator(c_game_variant const * variant, e_multiplayer_team team, c_enum_no_init<e_player_model_choice, char, 0, 2> desired_model_choice, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out)
{
#line 925
    assert_tag_debug_untracked_jul_11_2011(925, variant);
    assert_tag_debug_untracked_jul_11_2011(926, model_choice_out);
    e_multiplayer_team_designator initial_designator = game_engine_variant_team_get_initial_designator(variant, team);
    get_team_model_for_designator(variant, team, initial_designator, desired_model_choice, model_choice_out);
}

void game_engine_variant_team_get_visible_model_and_team(c_game_variant const * variant, e_multiplayer_team team, c_enum_no_init<e_player_model_choice, char, 0, 2> desired_model_choice, e_multiplayer_team * team_out, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out)
{
#line 942
    assert_tag_debug_untracked_jul_11_2011(942, variant);
    if (team_out)
    {
        bool team_visible = variant && team != _multiplayer_team_none && game_engine_variant_has_teams(variant) && game_engine_variant_try_and_get_team_available(variant, team);
        *team_out = team_visible ? team : _multiplayer_team_none;
    }
    if (model_choice_out)
    {
        *model_choice_out = desired_model_choice;
        if (variant)
        {
            bool model_visible = true;
            if (game_engine_variant_has_teams(variant) && !game_engine_variant_try_and_get_team_available(variant, team))
            {
                model_visible = false;
            }
            if (model_visible)
            {
                game_engine_variant_team_get_model_for_initial_designator(variant, team, desired_model_choice, model_choice_out);
            }
        }
    }
}

bool game_engine_variant_team_get_color_override(c_game_variant const * variant, e_multiplayer_team team, rgb_color * out_color)
{
#line 990
    assert_tag_debug_untracked_jul_11_2011(990, out_color);
    bool color_overridden = false;
    if (variant && game_engine_variant_try_and_get_team_available(variant, team))
    {
        c_game_engine_team_options_team const * team_parameters = &variant->get_active_variant()->get_team_options()->m_teams[team];
        if (team_parameters->m_flags.test(_game_engine_team_options_team_override_color_bit))
        {
            pixel32_to_real_rgb_color(team_parameters->m_color_override, out_color);
            color_overridden = true;
        }
    }
    return color_overridden;
}

bool game_engine_variant_team_get_ui_text_tint_color_override(c_game_variant const * variant, e_multiplayer_team team, bool allow_invalid_team, argb_color * out_color)
{
#line 1016
    assert_tag_debug_untracked_jul_11_2011(1016, out_color);
    bool color_overridden = false;
    if (variant)
    {
        bool team_available = false;
        if (allow_invalid_team)
        {
            team_available = game_engine_variant_try_and_get_team_available(variant, team);
        }
        else
        {
            team_available = game_engine_variant_team_available(variant, team);
        }
        if (team_available)
        {
            c_game_engine_team_options_team const * team_parameters = &variant->get_active_variant()->get_team_options()->m_teams[team];
            if (team_parameters->m_flags.test(_game_engine_team_options_team_override_ui_text_tint_color_bit))
            {
                pixel32_to_real_argb_color(team_parameters->m_ui_text_tint_color_override, out_color);
                color_overridden = true;
            }
            else if (team_parameters->m_flags.test(_game_engine_team_options_team_override_color_bit))
            {
                pixel32_to_real_argb_color(team_parameters->m_color_override, out_color);
                out_color->alpha = 1.0f;
                color_overridden = true;
            }
        }
    }
    return color_overridden;
}

bool game_engine_variant_team_get_ui_bitmap_tint_color_override(c_game_variant const * variant, e_multiplayer_team team, bool allow_invalid_team, argb_color * out_color)
{
#line 1061
    assert_tag_debug_untracked_jul_11_2011(1061, out_color);
    bool color_overridden = false;
    if (variant)
    {
        bool team_available = false;
        if (allow_invalid_team)
        {
            team_available = game_engine_variant_try_and_get_team_available(variant, team);
        }
        else
        {
            team_available = game_engine_variant_team_available(variant, team);
        }
        if (team_available)
        {
            c_game_engine_team_options_team const * team_parameters = &variant->get_active_variant()->get_team_options()->m_teams[team];
            if (team_parameters->m_flags.test(_game_engine_team_options_team_override_ui_bitmap_tint_color_bit))
            {
                pixel32_to_real_argb_color(team_parameters->m_ui_bitmap_tint_color_override, out_color);
                color_overridden = true;
            }
            else if (team_parameters->m_flags.test(_game_engine_team_options_team_override_color_bit))
            {
                pixel32_to_real_argb_color(team_parameters->m_color_override, out_color);
                out_color->alpha = 1.0f;
                color_overridden = true;
            }
        }
    }
    return color_overridden;
}

e_multiplayer_team_designator game_engine_variant_team_get_initial_designator(c_game_variant const * variant, e_multiplayer_team multiplayer_team_index)
{
#line 1104
    assert_tag_debug_untracked_jul_11_2011(1104, variant);
    assert_tag_debug_untracked_jul_11_2011(1105, multiplayer_team_index != k_multiplayer_team_none);
    e_multiplayer_team_designator initial_designator = _multiplayer_team_designator_none;
    if (game_engine_variant_has_teams(variant))
    {
        c_game_engine_team_options_team const * team_parameters = &variant->get_active_variant()->get_team_options()->m_teams[multiplayer_team_index];
        if (!team_parameters->m_flags.test(_game_engine_team_options_team_enabled_bit))
        {
#line 1115
            assert_tag_debug_untracked_jul_11_2011(1115, team_parameters->m_initial_designator==_multiplayer_team_designator_none);
        }
        initial_designator = team_parameters->m_initial_designator;
    }
    return initial_designator;
}

void game_engine_build_random_team_mapping(void)
{
    c_game_variant const * variant = current_game_variant();
    char unique_designator_count = 0;
    char maximum_designator_team_count = -1;
    char fewest_teams_per_designator = 127;
    s_static_array<char, k_multiplayer_team_designator_count> teams_per_designator;
    teams_per_designator.set_all(0);
    for (e_multiplayer_team team_index = _multiplayer_team_first; team_index < k_multiplayer_team_count; ++team_index)
    {
        if (game_engine_globals->initial_teams.test(team_index))
        {
            e_multiplayer_team_designator team_designator = game_engine_variant_team_get_initial_designator(variant, team_index);
            if (team_designator != _multiplayer_team_designator_none)
            {
                teams_per_designator[team_designator]++;
            }
        }
        game_engine_globals->team_mapping[team_index] = _multiplayer_team_none;
    }
    for (e_multiplayer_team_designator designator_index = _multiplayer_team_designator_0; designator_index < k_multiplayer_team_designator_count; ++designator_index)
    {
        if (teams_per_designator[designator_index] > 0)
        {
            maximum_designator_team_count = MAX(maximum_designator_team_count, teams_per_designator[designator_index]);
            fewest_teams_per_designator = CEILING(fewest_teams_per_designator, teams_per_designator[designator_index]);
            unique_designator_count++;
        }
    }

    long const k_mapping_attempt_count = 4;
    bool successfully_mapped_all_teams = false;
    for (long attempt_index = 0; attempt_index < k_mapping_attempt_count && !successfully_mapped_all_teams; attempt_index++)
    {
        c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> unassigned_teams = game_engine_globals->active_teams;
        e_multiplayer_team multiplayer_team_index = game_engine_globals->initial_teams.get_lowest_bit_set();
        unassigned_teams.set(multiplayer_team_index, false);

        c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> initial_teams = game_engine_globals->initial_teams;
        c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> common_teams = game_engine_globals->active_teams & game_engine_globals->initial_teams;
        e_multiplayer_team lowest_team = common_teams.get_lowest_bit_set();
        while (lowest_team != _multiplayer_team_none)
        {
            e_multiplayer_team highest_team = initial_teams.get_highest_bit_set();
            game_engine_globals->team_mapping[lowest_team] = highest_team;
            initial_teams.set(highest_team, false);
            common_teams.set(lowest_team, false);
            lowest_team = common_teams.get_lowest_bit_set();
        }

        for (long mapping_index = 0; mapping_index < game_engine_globals->active_teams.count_set(); mapping_index++)
        {
#line 1290
            assert_tag_debug_untracked_jul_11_2011(1290, !successfully_mapped_all_teams);
            if (unassigned_teams.is_clear())
            {
                game_engine_globals->team_mapping[multiplayer_team_index] = game_engine_globals->initial_teams.get_lowest_bit_set();
                successfully_mapped_all_teams = true;
            }
            else
            {
                e_multiplayer_team_designator initial_designator = game_engine_variant_team_get_initial_designator(variant, multiplayer_team_index);
                bool can_map_to_same_designator = unique_designator_count < 2;
                if (initial_designator != _multiplayer_team_designator_none)
                {
                    can_map_to_same_designator = can_map_to_same_designator ||
                        (teams_per_designator[initial_designator] == maximum_designator_team_count && maximum_designator_team_count != fewest_teams_per_designator);
                }
                e_multiplayer_team mapped_team = game_engine_try_and_randomly_map_game_team(multiplayer_team_index, unassigned_teams, can_map_to_same_designator);
                if (mapped_team != _multiplayer_team_none)
                {
                    unassigned_teams.set(mapped_team, false);
                    multiplayer_team_index = mapped_team;
                }
            }
        }
    }

    for (e_multiplayer_team inactive_team = game_engine_next_inactive_team(_multiplayer_team_none);
        inactive_team != _multiplayer_team_none;
        inactive_team = game_engine_next_inactive_team(inactive_team))
    {
        game_engine_globals->team_mapping[inactive_team] = inactive_team;
    }
#line 1339
    assert_tag_debug_untracked_jul_11_2011(1339, successfully_mapped_all_teams);
}

e_multiplayer_team_designator & operator++(e_multiplayer_team_designator & team_designator)
{
    team_designator = static_cast<e_multiplayer_team_designator>(team_designator + 1);
    return team_designator;
}

e_multiplayer_team game_engine_try_and_randomly_map_game_team(e_multiplayer_team multiplayer_team_index, c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> const & available_teams, bool can_map_to_same_designator)
{
    c_game_variant const * variant = current_game_variant();
    e_multiplayer_team return_mapped_team_index = _multiplayer_team_none;
    e_multiplayer_team_designator multiplayer_team_designator = game_engine_variant_team_get_initial_designator(variant, multiplayer_team_index);
    long remaining_skips = _random_range(get_random_seed_address(), "team-designator-random-mapping", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1143, 0, static_cast<short>(available_teams.count_set()));
    e_multiplayer_team different_designator_team = _multiplayer_team_none;
    e_multiplayer_team same_designator_team_index = _multiplayer_team_none;
    for (e_multiplayer_team team_mapping_index = _multiplayer_team_first; team_mapping_index < k_multiplayer_team_count; ++team_mapping_index)
    {
        if (available_teams.test(team_mapping_index))
        {
#line 1155
            assert_tag_debug_untracked_jul_11_2011(1155, multiplayer_team_index!=team_mapping_index);
            e_multiplayer_team_designator mapping_designator = game_engine_variant_team_get_initial_designator(variant, team_mapping_index);
            if (mapping_designator != multiplayer_team_designator)
            {
                if (remaining_skips == 0)
                {
                    game_engine_globals->team_mapping[multiplayer_team_index] = team_mapping_index;
                    return_mapped_team_index = team_mapping_index;
                }
                else
                {
                    different_designator_team = team_mapping_index;
                }
            }
            else if (can_map_to_same_designator)
            {
                same_designator_team_index = team_mapping_index;
            }
            remaining_skips--;
        }
    }
    if (return_mapped_team_index == NONE)
    {
        if (different_designator_team != NONE)
        {
            game_engine_globals->team_mapping[different_designator_team] = return_mapped_team_index;
            return_mapped_team_index = different_designator_team;
        }
        else if (same_designator_team_index != NONE)
        {
#line 1192
            assert_tag_debug_untracked_jul_11_2011(1192, can_map_to_same_designator);
            game_engine_globals->team_mapping[same_designator_team_index] = return_mapped_team_index;
            return_mapped_team_index = same_designator_team_index;
        }
    }
#line 1199
    assert_tag_debug_untracked_jul_11_2011(1199, return_mapped_team_index!=NONE);
    return return_mapped_team_index;
}

void game_engine_build_initial_teams(void)
{
    c_game_variant const * game_variant = current_game_variant();
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> initial_teams;
    c_flags<e_multiplayer_team_designator, unsigned short, k_multiplayer_team_designator_count> initial_designators;
    long initial_team_count = 0;
#line 1352
    assert_tag_debug_untracked_jul_11_2011(1352, current_game_engine());
    assert_tag_debug_untracked_jul_11_2011(1353, game_engine_has_teams());
    assert_tag_debug_untracked_jul_11_2011(1354, game_is_authoritative());

    s_game_options const * game_options = game_options_get();
    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        if (game_options->players[player_index].valid)
        {
            e_multiplayer_team team_index = game_options->players[player_index].configuration.host.team_index;
            if (team_index != _multiplayer_team_none)
            {
#line 1373
                assert_tag_debug_untracked_jul_11_2011(1373, VALID_INDEX(team_index, k_multiplayer_team_game_team_count));
                if (!initial_teams.test(team_index))
                {
                    initial_teams.set(team_index, true);
                    initial_team_count++;
                    e_multiplayer_team_designator initial_designator = game_engine_variant_team_get_initial_designator(game_variant, team_index);
#line 1381
                    assert_tag_debug_untracked_jul_11_2011(1381, initial_designator!=_multiplayer_team_designator_none);
                    initial_designators.set(initial_designator, true);
                }
            }
        }
    }
    game_engine_globals->initial_teams = initial_teams;
    game_engine_globals->initial_team_designators = initial_designators;

    for (e_multiplayer_team team = _multiplayer_team_first; team <= _multiplayer_team_last; ++team)
    {
        game_engine_globals->team_index_to_team_designator[team] = game_engine_variant_team_get_initial_designator(game_variant, team);
        game_engine_globals->shared_team_lives[team] = current_game_variant()->get_active_variant()->get_team_respawn_options(team)->get_team_lives_per_round();
    }
    simulation_action_game_engine_globals_update(
        c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_team_mapping_bit) |
        c_flags<long, unsigned __int64, 64>::make_flag(_simulation_game_engine_globals_update_team_shared_lives_bit));
}

void get_team_model_for_designator(c_game_variant const * variant, e_multiplayer_team team, e_multiplayer_team_designator team_designator, c_enum_no_init<e_player_model_choice, char, 0, 2> desired_model_choice, c_enum_no_init<e_player_model_choice, char, 0, 2> * model_choice_out)
{
    c_enum<e_game_engine_team_options_model_override_type, unsigned char, 0, 5> model_override_type;
    c_enum_no_init<e_player_model_choice, char, 0, 2> model_choice = desired_model_choice;
    game_engine_variant_get_model_override_type(variant, &model_override_type);
    switch (model_override_type)
    {
    case _game_engine_team_options_model_override_none:
        model_choice = desired_model_choice;
        break;
    case _game_engine_team_options_model_override_force_spartan:
        model_choice = _player_model_choice_spartan;
        break;
    case _game_engine_team_options_model_override_force_elite:
        model_choice = _player_model_choice_elite;
        break;
    case _game_engine_team_options_model_override_set_by_team:
        if (game_engine_variant_has_teams(variant))
        {
            game_engine_variant_get_team_model_choice(variant, team, &model_choice);
        }
        else
        {
            model_choice = desired_model_choice;
        }
        break;
    case _game_engine_team_options_model_override_set_by_designator:
        model_choice = static_cast<e_player_model_choice>(team_designator == _multiplayer_team_designator_1);
        break;
    }
    *model_choice_out = model_choice;
}

/* ---------- private code */
