/* ---------- headers */

#include "omaha\game\game_statborg.h"

#include <float.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\game_engine_scoring.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_time.h"
#include "omaha\game\incidents\incident.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_statborg.cpp"

/* ---------- constants */

enum
{
    k_statborg_min_score = -30000,
    k_statborg_max_score = 30000,
    k_spawn_profiler_death_threshold_seconds = 6,
    k_spawn_profiler_damage_taken_threshold_seconds = 3,
    k_spawn_profiler_damage_dealt_min_seconds = 0,
    k_spawn_profiler_damage_dealt_max_seconds = 3,
    k_spawn_profiler_kill_min_seconds = 0,
    k_spawn_profiler_kill_max_seconds = 5
};

/* ---------- definitions */

struct s_statborg_entry_to_game_results_mapping
{
    e_statborg_entry statborg_entry;
    e_game_results_statistic game_results_statistic;
    e_game_engine_type game_engine_type;
};

static s_statborg_entry_to_game_results_mapping const k_statborg_entry_to_game_results_mapping[k_statborg_entry_total_stat_count] =
{
    { _statborg_entry_round_score, _game_results_statistic_in_round_score, _game_engine_type_none },
    { _statborg_entry_total_score, _game_results_statistic_total_score, _game_engine_type_none },
    { _statborg_entry_custom_stat, _game_results_statistic_score, _game_engine_type_none }
};

/* ---------- globals */

bool game_engine_debug_statborg = false;

/* ---------- public code */

c_game_statborg::c_game_statborg(void) :
    m_player_stats(),
    m_team_stats(),
    m_stats_active(false),
    m_dirty_flags(),
    m_finalized(false)
{
    stats_initialize_for_new_map();
}

void c_game_statborg::stats_initialize_for_new_map(void)
{
    memset(m_player_stats, 0, sizeof(m_player_stats));
    memset(m_team_stats, 0, sizeof(m_team_stats));

    for (long statborg_index = 0; statborg_index < k_statborg_indices_count; statborg_index++)
    {
        m_dirty_flags[statborg_index].clear();
    }

    reset_spawn_profiler();
    m_stats_active = false;
    m_finalized = false;
}

bool c_game_statborg::finalized(void) const
{
    return m_finalized;
}

void c_game_statborg::stats_start(void)
{
    m_stats_active = true;
    if (game_is_authoritative())
    {
        for (long statborg_index = 0; statborg_index < k_statborg_indices_count; statborg_index++)
        {
            for (long statistic = 0; statistic < k_statborg_entry_total_stat_count; statistic++)
            {
                m_dirty_flags[statborg_index].set(statistic, true);
            }
        }
    }
}

void c_game_statborg::stats_pause(void)
{
    m_stats_active = false;
}

void c_game_statborg::stats_reset_for_round_switch(void)
{
    assert_tag_debug_untracked_jul_11_2011(133, !game_is_predicted());

    reset_spawn_profiler();

    e_multiplayer_team team_index;
    for (long absolute_player_index = 0; absolute_player_index < NUMBEROF(m_player_stats); absolute_player_index++)
    {
        if (m_player_stats[absolute_player_index].stats[_statborg_entry_round_score] != 0 &&
            !m_player_stats[absolute_player_index].final)
        {
            c_flags<long, unsigned __int64, 64> update_flags;
            m_player_stats[absolute_player_index].stats[_statborg_entry_total_score] +=
                m_player_stats[absolute_player_index].stats[_statborg_entry_round_score];
            update_flags.set(_statborg_entry_total_score, true);
            game_results_statistic_set(
                absolute_player_index,
                _multiplayer_team_none,
                _game_results_statistic_total_score,
                m_player_stats[absolute_player_index].stats[_statborg_entry_total_score]);

            if (game_is_finished())
            {
                m_player_stats[absolute_player_index].final = true;
                update_flags.set(_statborg_entry_final_flag_bit, true);
            }
            else
            {
                m_player_stats[absolute_player_index].stats[_statborg_entry_round_score] = 0;
                update_flags.set(_statborg_entry_round_score, true);
            }

            simulation_action_game_statborg_update(
                get_statborg_index_from_player_index(absolute_player_index),
                update_flags);
        }
    }

    for (team_index = _multiplayer_team_first;
        team_index < NUMBEROF(m_team_stats);
        team_index++)
    {
        if (m_team_stats[team_index].stats[_statborg_entry_round_score] != 0 &&
            !m_team_stats[team_index].final)
        {
            c_flags<long, unsigned __int64, 64> update_flags;
            m_team_stats[team_index].stats[_statborg_entry_total_score] +=
                m_team_stats[team_index].stats[_statborg_entry_round_score];
            update_flags.set(_statborg_entry_total_score, true);
            game_results_statistic_set(
                NONE,
                team_index,
                _game_results_statistic_total_score,
                m_team_stats[team_index].stats[_statborg_entry_total_score]);

            if (game_is_finished())
            {
                m_team_stats[team_index].final = true;
                update_flags.set(_statborg_entry_final_flag_bit, true);
            }
            else
            {
                m_team_stats[team_index].stats[_statborg_entry_round_score] = 0;
                update_flags.set(_statborg_entry_round_score, true);
            }

            simulation_action_game_statborg_update(
                get_statborg_index_from_team_index(team_index),
                update_flags);
        }
    }

    game_engine_scoring_notify_statborg_reset();
}

void c_game_statborg::stats_promote_to_authority(
    s_game_statborg_game_results_snapshot const * snapshot,
    e_game_engine_restoration_type restoration_type)
{
    if (snapshot->valid)
    {
        e_game_engine_type game_engine_type = _game_engine_type_none;
        if (current_game_engine() != NULL)
        {
            game_engine_type = current_game_engine()->get_type();
        }

        for (long player_index = 0; player_index < k_maximum_multiplayer_players; player_index++)
        {
            long statborg_index = get_statborg_index_from_player_index(player_index);
            if (snapshot->player_exists.test(player_index))
            {
                s_game_statborg_game_results_player_snapshot const & player_snapshot = snapshot->players[player_index];
                bool restore_player = false;
                generate_event(_event_message, "networking:statborg: initializing player %d stats from game results on promotion", player_index);

                if (restoration_type == _game_engine_restoration_type_from_snapshot)
                {
                    restore_player = true;
                }
                else
                {
                    for (long entry_index = 0; entry_index < NUMBEROF(k_statborg_entry_to_game_results_mapping); entry_index++)
                    {
                        s_statborg_entry_to_game_results_mapping const & mapping = k_statborg_entry_to_game_results_mapping[entry_index];
                        if (!m_dirty_flags[statborg_index].test(mapping.statborg_entry))
                        {
                            restore_player = true;
                            break;
                        }
                    }
                }

                if (restore_player)
                {
                    for (long entry_index = 0; entry_index < NUMBEROF(k_statborg_entry_to_game_results_mapping); entry_index++)
                    {
                        s_statborg_entry_to_game_results_mapping const & mapping = k_statborg_entry_to_game_results_mapping[entry_index];
                        if (mapping.game_engine_type == _game_engine_type_none ||
                            mapping.game_engine_type == game_engine_type)
                        {
                            short stat_value = player_snapshot.stats[entry_index];
                            set_player_stat(player_index, mapping.statborg_entry, stat_value);
                            generate_event(_event_message, "networking:statborg: initializing player %d stats to %d/%d", player_index, mapping.statborg_entry, stat_value);
                        }
                    }
                }
            }
        }

        for (e_multiplayer_team team_index = _multiplayer_team_first;
            team_index < NUMBEROF(m_team_stats);
            team_index++)
        {
            long statborg_index = get_statborg_index_from_team_index(team_index);
            if (snapshot->team_exists.test(team_index))
            {
                s_game_statborg_game_results_team_snapshot const & team_snapshot = snapshot->teams[team_index];
                bool restore_team = false;
                generate_event(_event_message, "networking:statborg: initializing team %d stats from game results on promotion", team_index);

                if (restoration_type == _game_engine_restoration_type_from_snapshot)
                {
                    restore_team = true;
                }
                else
                {
                    for (long entry_index = 0; entry_index < NUMBEROF(k_statborg_entry_to_game_results_mapping); entry_index++)
                    {
                        s_statborg_entry_to_game_results_mapping const & mapping = k_statborg_entry_to_game_results_mapping[entry_index];
                        if (!m_dirty_flags[statborg_index].test(mapping.statborg_entry))
                        {
                            restore_team = true;
                        }
                    }
                }

                if (restore_team)
                {
                    for (long entry_index = 0; entry_index < NUMBEROF(k_statborg_entry_to_game_results_mapping); entry_index++)
                    {
                        s_statborg_entry_to_game_results_mapping const & mapping = k_statborg_entry_to_game_results_mapping[entry_index];
                        if (mapping.game_engine_type == _game_engine_type_none ||
                            mapping.game_engine_type == game_engine_type)
                        {
                            short stat_value = team_snapshot.stats[entry_index];
                            set_team_stat(team_index, mapping.statborg_entry, stat_value);
                            generate_event(_event_message, "networking:statborg: initializing team %d stats to %d/%d", team_index, mapping.statborg_entry, stat_value);
                        }
                    }
                }
            }
        }
    }

    reset_spawn_profiler();

    for (long statborg_index = 0; statborg_index < k_statborg_indices_count; statborg_index++)
    {
        c_flags<long, unsigned __int64, 64> update_flags;
        update_flags.set_range(0, _statborg_entry_final_flag_bit, true);
        simulation_action_game_statborg_update(statborg_index, update_flags);
    }
}

void c_game_statborg::stats_finalize_for_game_end(void)
{
    m_finalized = true;
}

void c_game_statborg::build_statborg_baseline(long statborg_index, long state_data_size, void * state_data)
{
    s_game_statborg_common_stats * baseline_stats = static_cast<s_game_statborg_common_stats *>(state_data);
    memset(baseline_stats, 0, sizeof(s_game_statborg_common_stats));
}

void c_game_statborg::build_statborg_update(
    long statborg_index,
    c_flags<long, unsigned __int64, 64> * update_mask,
    long state_data_size,
    void * state_data)
{
    s_game_statborg_common_stats * state_stats = static_cast<s_game_statborg_common_stats *>(state_data);
    c_flags<long, unsigned __int64, 64> actual_update_mask;
    s_game_statborg_common_stats * common_stats = get_common_stats(statborg_index);

    for (long statistic = 0; statistic < k_statborg_entry_total_stat_count; statistic++)
    {
        if (update_mask->test(statistic))
        {
            if (bool changed = (common_stats->stats[statistic] != state_stats->stats[statistic]))
            {
                state_stats->stats[statistic] = common_stats->stats[statistic];
                actual_update_mask.set(statistic, true);
            }
        }
    }

    if (bool final_changed = (common_stats->final != state_stats->final))
    {
        state_stats->final = common_stats->final;
        actual_update_mask.set(_statborg_entry_final_flag_bit, true);
    }

    *update_mask = actual_update_mask;
}

bool c_game_statborg::apply_statborg_update(
    long statborg_index,
    c_flags<long, unsigned __int64, 64> update_mask,
    long state_data_size,
    void const * state_data)
{
    s_game_statborg_common_stats const * state_stats = static_cast<s_game_statborg_common_stats const *>(state_data);
    s_game_statborg_common_stats * common_stats = get_common_stats(statborg_index);

    for (long statistic = 0; statistic < k_statborg_entry_total_stat_count; statistic++)
    {
        if (update_mask.test(statistic))
        {
            common_stats->stats[statistic] = state_stats->stats[statistic];
        }
    }

    if (update_mask.test(_statborg_entry_final_flag_bit))
    {
        common_stats->final = state_stats->final;
    }

    if (!game_is_authoritative())
    {
        m_dirty_flags[statborg_index].set_range(0, k_statborg_entry_total_stat_count - 1, true);
    }

    return true;
}

void c_game_statborg::reset_player_stat(long player_index, e_statborg_entry statistic)
{
    long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    assert_tag_debug_untracked_jul_11_2011(455, VALID_INDEX(absolute_player_index, k_maximum_multiplayer_players));
    assert_tag_debug_untracked_jul_11_2011(456, VALID_INDEX(statistic, k_statborg_entry_total_stat_count));

    m_player_stats[absolute_player_index].stats[statistic] = 0;
    simulation_action_game_statborg_update(
        get_statborg_index_from_player_index(player_index),
        c_flags<long, unsigned __int64, 64>::make_flag(statistic));
}

void c_game_statborg::player_stat_max_candidate(
    long player_index,
    e_statborg_entry statistic,
    short candidate,
    bool propagate_to_teams)
{
    long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    assert_tag_debug_untracked_jul_11_2011(472, VALID_INDEX(absolute_player_index, k_maximum_multiplayer_players));
    assert_tag_debug_untracked_jul_11_2011(473, VALID_INDEX(statistic, k_statborg_entry_total_stat_count));

    candidate = static_cast<short>(PIN(candidate, k_statborg_min_score, k_statborg_max_score));

    if (m_player_stats[absolute_player_index].stats[statistic] < candidate)
    {
        m_player_stats[absolute_player_index].stats[statistic] = candidate;
        simulation_action_game_statborg_update(
            get_statborg_index_from_player_index(player_index),
            c_flags<long, unsigned __int64, 64>::make_flag(statistic));
    }

    if (propagate_to_teams && current_game_engine() != NULL && game_engine_has_teams())
    {
        player_datum * player = static_cast<player_datum *>(
            datum_try_and_get_absolute(player_data, absolute_player_index));
        if (player != NULL &&
            player->team.get_multiplayer_team() >= _multiplayer_team_first &&
            player->team.get_multiplayer_team() < k_multiplayer_team_game_team_count)
        {
            team_stat_max_candidate(player->team.get_multiplayer_team(), statistic, candidate);
        }
    }
}

void c_game_statborg::adjust_player_stat(
    long player_index,
    e_statborg_entry statistic,
    short adjustment,
    long game_results_statistic,
    bool propagate_to_teams)
{
    long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    assert_tag_debug_untracked_jul_11_2011(508, VALID_INDEX(absolute_player_index, k_maximum_multiplayer_players));
    assert_tag_debug_untracked_jul_11_2011(509, VALID_INDEX(statistic, k_statborg_entry_total_stat_count));

    m_player_stats[absolute_player_index].stats[statistic] = static_cast<short>(
        PIN(m_player_stats[absolute_player_index].stats[statistic] + adjustment, k_statborg_min_score, k_statborg_max_score));

    simulation_action_game_statborg_update(
        get_statborg_index_from_player_index(player_index),
        c_flags<long, unsigned __int64, 64>::make_flag(statistic));

    if (game_results_statistic != NONE)
    {
        game_results_statistic_set(
            absolute_player_index,
            _multiplayer_team_none,
            static_cast<e_game_results_statistic>(game_results_statistic),
            m_player_stats[absolute_player_index].stats[statistic]);
    }

    if (propagate_to_teams && current_game_engine() != NULL && game_engine_has_teams())
    {
        player_datum * player = static_cast<player_datum *>(
            datum_try_and_get_absolute(player_data, absolute_player_index));
        if (player != NULL &&
            player->team.get_multiplayer_team() >= _multiplayer_team_first &&
            player->team.get_multiplayer_team() < k_multiplayer_team_game_team_count)
        {
            adjust_team_stat(player->team.get_multiplayer_team(), statistic, adjustment, game_results_statistic);
        }
    }
}

short c_game_statborg::get_player_stat(long player_index, e_statborg_entry statistic)
{
    long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    assert_tag_debug_untracked_jul_11_2011(541, VALID_INDEX(absolute_player_index, k_maximum_multiplayer_players));
    assert_tag_debug_untracked_jul_11_2011(542, VALID_INDEX(statistic, k_statborg_entry_total_stat_count));

    return m_player_stats[absolute_player_index].stats[statistic];
}

void c_game_statborg::set_player_stat(long player_index, e_statborg_entry statistic, short value)
{
    long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    assert_tag_debug_untracked_jul_11_2011(554, VALID_INDEX(absolute_player_index, k_maximum_multiplayer_players));
    assert_tag_debug_untracked_jul_11_2011(555, VALID_INDEX(statistic, k_statborg_entry_total_stat_count));

    m_player_stats[absolute_player_index].stats[statistic] = value;
}

void c_game_statborg::reset_team_stat(e_multiplayer_team team_index, e_statborg_entry statistic)
{
    assert_tag_debug_untracked_jul_11_2011(566, VALID_INDEX(team_index, k_multiplayer_team_game_team_count));
    assert_tag_debug_untracked_jul_11_2011(567, VALID_INDEX(statistic, k_statborg_entry_total_stat_count));

    m_team_stats[team_index].stats[statistic] = 0;
    simulation_action_game_statborg_update(
        get_statborg_index_from_team_index(team_index),
        c_flags<long, unsigned __int64, 64>::make_flag(statistic));
}

void c_game_statborg::team_stat_max_candidate(
    e_multiplayer_team team_index,
    e_statborg_entry statistic,
    short candidate)
{
    assert_tag_debug_untracked_jul_11_2011(580, VALID_INDEX(team_index, k_multiplayer_team_game_team_count));
    assert_tag_debug_untracked_jul_11_2011(581, VALID_INDEX(statistic, k_statborg_entry_total_stat_count));

    candidate = static_cast<short>(PIN(candidate, k_statborg_min_score, k_statborg_max_score));

    if (m_team_stats[team_index].stats[statistic] < candidate)
    {
        m_team_stats[team_index].stats[statistic] = candidate;
        simulation_action_game_statborg_update(
            get_statborg_index_from_team_index(team_index),
            c_flags<long, unsigned __int64, 64>::make_flag(statistic));
    }
}

void c_game_statborg::adjust_team_stat(
    e_multiplayer_team team_index,
    e_statborg_entry statistic,
    short adjustment,
    long game_results_statistic)
{
    assert_tag_debug_untracked_jul_11_2011(600, VALID_INDEX(team_index, k_multiplayer_team_game_team_count));
    assert_tag_debug_untracked_jul_11_2011(601, VALID_INDEX(statistic, k_statborg_entry_total_stat_count));

    m_team_stats[team_index].stats[statistic] = static_cast<short>(
        PIN(m_team_stats[team_index].stats[statistic] + adjustment, k_statborg_min_score, k_statborg_max_score));

    simulation_action_game_statborg_update(
        get_statborg_index_from_team_index(team_index),
        c_flags<long, unsigned __int64, 64>::make_flag(statistic));

    if (game_results_statistic != NONE)
    {
        game_results_statistic_set(
            NONE,
            team_index,
            static_cast<e_game_results_statistic>(game_results_statistic),
            m_team_stats[team_index].stats[statistic]);
    }
}

short c_game_statborg::get_team_stat(e_multiplayer_team team_index, e_statborg_entry statistic)
{
    assert_tag_debug_untracked_jul_11_2011(619, VALID_INDEX(team_index, k_multiplayer_team_game_team_count));
    assert_tag_debug_untracked_jul_11_2011(620, VALID_INDEX(statistic, k_statborg_entry_total_stat_count));

    return m_team_stats[team_index].stats[statistic];
}

void c_game_statborg::set_team_stat(long team_index, e_statborg_entry statistic, short value)
{
    assert_tag_debug_untracked_jul_11_2011(630, VALID_INDEX(team_index, k_multiplayer_team_game_team_count));
    assert_tag_debug_untracked_jul_11_2011(631, VALID_INDEX(statistic, k_statborg_entry_total_stat_count));

    m_team_stats[team_index].stats[statistic] = value;
}

s_game_statborg_common_stats * c_game_statborg::get_common_stats(long statborg_index)
{
    assert_tag_debug_untracked_jul_11_2011(643, VALID_INDEX(statborg_index, k_statborg_indices_count));

    s_game_statborg_common_stats * common_stats;
    if (statborg_index < k_maximum_multiplayer_players)
    {
        common_stats = reinterpret_cast<s_game_statborg_common_stats *>(&m_player_stats[statborg_index]);
    }
    else if (statborg_index < k_statborg_indices_count)
    {
        common_stats = reinterpret_cast<s_game_statborg_common_stats *>(&m_team_stats[statborg_index - k_maximum_multiplayer_players]);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(655, "unreachable");
    }

    return common_stats;
}

long c_game_statborg::get_statborg_index_from_player_index(long player_index)
{
    long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    assert_tag_debug_untracked_jul_11_2011(667, absolute_player_index>=0 && absolute_player_index<k_maximum_multiplayer_players);

    long statborg_index = absolute_player_index;
    return statborg_index;
}

long c_game_statborg::get_statborg_index_from_team_index(long team_index)
{
    assert_tag_debug_untracked_jul_11_2011(679, team_index>=0 && team_index<k_multiplayer_team_game_team_count);

    long statborg_index = team_index + k_maximum_multiplayer_players;
    return statborg_index;
}

long c_game_statborg::get_absolute_player_index_from_statborg_index(long statborg_index)
{
    assert_tag_debug_untracked_jul_11_2011(689, is_player_index(statborg_index));

    return statborg_index;
}

long c_game_statborg::get_team_index_from_statborg_index(long statborg_index)
{
    assert_tag_debug_untracked_jul_11_2011(697, is_team_index(statborg_index));

    return statborg_index - k_maximum_multiplayer_players;
}

bool c_game_statborg::is_player_index(long statborg_index)
{
    bool result = (statborg_index < k_maximum_multiplayer_players);
    return result;
}

bool c_game_statborg::is_team_index(long statborg_index)
{
    return !is_player_index(statborg_index);
}

short c_game_statborg::get_player_final_score(long player_index)
{
    long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    assert_tag_debug_untracked_jul_11_2011(721, VALID_INDEX(absolute_player_index, k_maximum_multiplayer_players));

    return static_cast<short>(
        m_player_stats[absolute_player_index].final
            ? get_player_stat(player_index, _statborg_entry_total_score)
            : get_player_stat(player_index, _statborg_entry_total_score) +
                get_player_stat(player_index, _statborg_entry_round_score));
}

short c_game_statborg::get_team_final_score(e_multiplayer_team team_index)
{
    assert_tag_debug_untracked_jul_11_2011(731, VALID_INDEX(team_index, k_multiplayer_team_game_team_count));

    return static_cast<short>(
        m_team_stats[team_index].final
            ? get_team_stat(team_index, _statborg_entry_total_score)
            : get_team_stat(team_index, _statborg_entry_total_score) +
                get_team_stat(team_index, _statborg_entry_round_score));
}

void c_game_statborg::player_added(long player_index)
{
    if (!game_is_predicted())
    {
        clear_player_stats(player_index);
    }
}

void c_game_statborg::player_left(long player_index)
{
}

void c_game_statborg::player_rejoined(long player_index)
{
}

void c_game_statborg::player_deleted(long player_index)
{
}

void c_game_statborg::player_changed_indices(long player_old_index, long player_new_index)
{
}

void c_game_statborg::player_indices_swapped(long player_absolute_index_a, long player_absolute_index_b)
{
    if (!game_is_predicted())
    {
        s_game_statborg_player_stats temp_stats;
        long absolute_index_a = player_absolute_index_a;
        long absolute_index_b = player_absolute_index_b;
        assert_tag_debug_untracked_jul_11_2011(786, absolute_index_a>=0 && absolute_index_a<k_maximum_multiplayer_players);
        assert_tag_debug_untracked_jul_11_2011(787, absolute_index_b>=0 && absolute_index_b<k_maximum_multiplayer_players);

        memcpy(&temp_stats, &m_player_stats[absolute_index_a], sizeof(temp_stats));
        memcpy(&m_player_stats[absolute_index_a], &m_player_stats[absolute_index_b], sizeof(m_player_stats[absolute_index_a]));
        memcpy(&m_player_stats[absolute_index_b], &temp_stats, sizeof(m_player_stats[absolute_index_b]));

        {
            c_flags<long, unsigned __int64, 64> update_flags;
            update_flags.set_range(0, _statborg_entry_final_flag_bit, true);
            simulation_action_game_statborg_update(
                get_statborg_index_from_player_index(absolute_index_a),
                update_flags);
            simulation_action_game_statborg_update(
                get_statborg_index_from_player_index(absolute_index_b),
                update_flags);
        }
    }
}

void c_game_statborg::player_changed_teams(long player_index, short old_team_index, short new_team_index)
{
    if (!game_is_predicted())
    {
        reset_player_stat(player_index, _statborg_entry_round_score);
    }
}

void c_game_statborg::clear_player_stats(long player_index)
{
    long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    c_flags<long, unsigned __int64, 64> update_flags;
    update_flags.set_range(0, _statborg_entry_final_flag_bit, true);
    assert_tag_debug_untracked_jul_11_2011(827, absolute_player_index>=0 && absolute_player_index<k_maximum_multiplayer_players);

    memset(&m_player_stats[absolute_player_index], 0, sizeof(s_game_statborg_player_stats));
    simulation_action_game_statborg_update(
        get_statborg_index_from_player_index(absolute_player_index),
        update_flags);
}

void c_game_statborg::handle_incident(long incident_name, long cause_player_index, long effect_player_index)
{
    if (incident_name == _string_id_incident_kill)
    {
        record_player_kill(cause_player_index);
    }
    else if (incident_name == _string_id_incident_death)
    {
        record_player_death(effect_player_index);
    }
    else if (incident_name == _string_id_incident_assist ||
        incident_name == _string_id_incident_driver_assist_gunner)
    {
        record_player_assist(cause_player_index);
    }
}

void c_game_statborg::record_damage(
    long unit_index,
    float damage_amount,
    long attacker_player_index,
    long defender_player_index,
    e_multiplayer_team attacker_team)
{
    if (m_stats_active && damage_amount > 0.0001f)
    {
        long damaged_player_index = player_index_from_unit_index(unit_index);
        if (damaged_player_index != NONE)
        {
            long attacker_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(attacker_player_index);
            {
                long defender_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(damaged_player_index);
                if (VALID_INDEX(defender_absolute_index, NUMBEROF(m_player_stats)))
                {
                    if (VALID_INDEX(attacker_absolute_index, NUMBEROF(m_player_stats)) &&
                        m_player_stats[attacker_absolute_index].first_damage_dealt_time <=
                        m_player_stats[attacker_absolute_index].spawn_time)
                    {
                        m_player_stats[attacker_absolute_index].first_damage_dealt_time = game_time_get();
                    }

                    if (m_player_stats[defender_absolute_index].first_damage_taken_time <=
                        m_player_stats[defender_absolute_index].spawn_time)
                    {
                        m_player_stats[defender_absolute_index].first_damage_taken_time = game_time_get();
                    }
                }
            }
        }
    }
}

void c_game_statborg::record_player_kill(long player_index)
{
    if (game_is_server() && player_index != NONE)
    {
        long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        if (m_player_stats[absolute_player_index].first_kill_time <=
            m_player_stats[absolute_player_index].spawn_time)
        {
            m_player_stats[absolute_player_index].first_kill_time = game_time_get();
        }
    }

    game_engine_scoring_update_leaders_make_dirty();
}

void c_game_statborg::record_player_death(long player_index)
{
    game_engine_scoring_update_leaders_make_dirty();

    if (game_is_server() && game_in_progress() && !game_is_playback() && player_index != NONE)
    {
        long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        {
            long spawn_time = m_player_stats[absolute_player_index].spawn_time;
            if (spawn_time != NONE)
            {
                char player_name[16];
                {
                    long life_time = game_time_get() - spawn_time;
                    long hurt_delay_ticks = m_player_stats[absolute_player_index].first_damage_taken_time - spawn_time;
                    long attack_delay_ticks = m_player_stats[absolute_player_index].first_damage_dealt_time - spawn_time;
                    long ticks_until_first_kill = m_player_stats[absolute_player_index].first_kill_time - spawn_time;

                    long death_sec = game_ticks_to_seconds_ceil(life_time);
                    long first_hit_seconds = game_ticks_to_seconds_ceil(hurt_delay_ticks);
                    long seconds_until_hit = game_ticks_to_seconds_ceil(attack_delay_ticks);
                    long seconds_before_kill = game_ticks_to_seconds_ceil(ticks_until_first_kill);

                    float spawn_value = m_player_stats[absolute_player_index].spawn_score;
                    {
                        real_point3d spawn_position = m_player_stats[absolute_player_index].spawn_position;

                        wchar_string_to_ascii_string(
                            player_get(player_index)->current_configuration.host.name,
                            player_name,
                            NUMBEROF(player_get(player_index)->current_configuration.host.name),
                            NULL);

                        if (death_sec <= k_spawn_profiler_death_threshold_seconds ||
                            first_hit_seconds <= k_spawn_profiler_damage_taken_threshold_seconds ||
                            (seconds_until_hit > k_spawn_profiler_damage_dealt_min_seconds &&
                                seconds_until_hit <= k_spawn_profiler_damage_dealt_max_seconds) ||
                            (seconds_before_kill > k_spawn_profiler_kill_min_seconds &&
                                seconds_before_kill <= k_spawn_profiler_kill_max_seconds))
                        {
                            c_static_string<256> marker_text;
                            marker_text.print("bad spawn [%4.1f]: %s", spawn_value, player_name);
                            saved_film_manager_insert_marker(
                                m_player_stats[absolute_player_index].spawn_time - game_time_get(),
                                &marker_text);
                        }

                        if (spawn_value > -FLT_MAX)
                        {
                            c_datamine datamine(0, "spawn_quality", 2, "players", "spawning");
                            datamine.add_long("dead player index", player_index);
                            datamine.add_float("spawn score", spawn_value);
                            datamine.add_float("x position", spawn_position.x);
                            datamine.add_float("y position", spawn_position.y);
                            datamine.add_float("z position", spawn_position.z);
                            datamine.add_long("ticks until damaged", hurt_delay_ticks);
                            datamine.add_long("ticks until death", life_time);
                            datamine.add_long("ticks until did damage", attack_delay_ticks);
                            datamine.add_long("ticks until first kill", ticks_until_first_kill);
                        }
                    }
                }
            }
        }
    }
}

void c_game_statborg::record_player_assist(long player_index)
{
    game_engine_scoring_update_leaders_make_dirty();

    if (game_is_server() && player_index != NONE && game_engine_debug_statborg)
    {
        player_datum * player = player_get(player_index);
        char player_name[80];
        player_name[0] = '\0';
        wchar_string_to_ascii_string(
            player->current_configuration.host.name,
            player_name,
            sizeof(player_name),
            NULL);
        generate_event(_event_status, "player [%s] scored an assist", player_name);
    }
}

void c_game_statborg::record_player_spawn(long player_index, long unit_index, float spawn_score)
{
    if (game_is_server())
    {
        long player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
        assert_tag_debug_untracked_jul_11_2011(1027, VALID_INDEX(player_absolute_index, NUMBEROF(m_player_stats)));

        m_player_stats[player_absolute_index].spawn_time = game_time_get();
        m_player_stats[player_absolute_index].spawn_score = spawn_score;
        m_player_stats[player_absolute_index].first_damage_dealt_time = NONE;
        m_player_stats[player_absolute_index].first_damage_taken_time = NONE;
        m_player_stats[player_absolute_index].first_kill_time = NONE;

        if (unit_index != NONE)
        {
            object_datum * unit = static_cast<object_datum *>(object_get(unit_index));
            m_player_stats[player_absolute_index].spawn_position = unit->object.relative_position;
        }
        else
        {
            memset(&m_player_stats[player_absolute_index].spawn_position, 0, sizeof(real_point3d));
            m_player_stats[player_absolute_index].spawn_score = -FLT_MAX;
        }
    }
}

void c_game_statborg::reset_spawn_profiler(void)
{
    for (unsigned long player_index = 0; player_index < NUMBEROF(m_player_stats); player_index++)
    {
        memset(&m_player_stats[player_index].spawn_position, 0, sizeof(real_point3d));
        m_player_stats[player_index].spawn_score = -FLT_MAX;
        m_player_stats[player_index].spawn_time = NONE;
        m_player_stats[player_index].first_damage_taken_time = 0;
        m_player_stats[player_index].first_damage_dealt_time = 0;
        m_player_stats[player_index].first_kill_time = 0;
    }
}

void c_game_statborg::build_game_results_snapshot(s_game_statborg_game_results_snapshot * snapshot) const
{
    c_game_results const * results = game_results_get_current_results();
    memset(snapshot, 0, sizeof(s_game_statborg_game_results_snapshot));
    snapshot->valid = results->has_stats;

    for (unsigned long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        snapshot->player_exists.set(player_index, results->players[player_index].exists);
    }

    for (unsigned long team_index = 0; team_index < k_maximum_players; team_index++)
    {
        snapshot->team_exists.set(team_index, results->teams[team_index].exists);
    }

    {
        e_game_engine_type game_engine_type = _game_engine_type_none;
        if (current_game_engine() != NULL)
        {
            game_engine_type = current_game_engine()->get_type();
        }

        for (long player_index = 0; player_index < k_maximum_players; player_index++)
        {
            if (snapshot->player_exists.test(player_index))
            {
                s_game_results_player_statistics const & player_statistics = results->player_statistics[player_index];
                s_game_statborg_game_results_player_snapshot & player_snapshot = snapshot->players[player_index];
                for (long entry_index = 0; entry_index < NUMBEROF(k_statborg_entry_to_game_results_mapping); entry_index++)
                {
                    s_statborg_entry_to_game_results_mapping const & mapping = k_statborg_entry_to_game_results_mapping[entry_index];
                    if (mapping.game_engine_type == _game_engine_type_none ||
                        mapping.game_engine_type == game_engine_type)
                    {
                        player_snapshot.stats[entry_index] = static_cast<short>(
                            player_statistics.statistics[mapping.game_results_statistic].value);
                    }
                }
            }
        }

        for (e_multiplayer_team team_index = _multiplayer_team_first;
            team_index < NUMBEROF(m_team_stats);
            team_index++)
        {
            if (snapshot->team_exists.test(team_index))
            {
                s_game_results_team_statistics const & team_statistics = results->team_statistics[team_index];
                {
                    s_game_statborg_game_results_team_snapshot & team_snapshot = snapshot->teams[team_index];
                    for (long entry_index = 0; entry_index < NUMBEROF(k_statborg_entry_to_game_results_mapping); entry_index++)
                    {
                        s_statborg_entry_to_game_results_mapping const & mapping = k_statborg_entry_to_game_results_mapping[entry_index];
                        if (mapping.game_engine_type == _game_engine_type_none ||
                            mapping.game_engine_type == game_engine_type)
                        {
                            team_snapshot.stats[entry_index] = static_cast<short>(
                                team_statistics.statistics[mapping.game_results_statistic].value);
                        }
                    }
                }
            }
        }
    }
}
