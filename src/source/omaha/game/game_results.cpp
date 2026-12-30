#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_results.cpp"

/* ---------- headers */

#include "omaha\game\game_results.h"

#include "blamlib\player_rewards.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "networkinglib\simulation_profiler.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\cseries\language.h"
#include "omaha\game\campaign_metagame.h"
#include "omaha\game\campaign_metagame_definitions.h"
#include "omaha\game\game.h"
#include "omaha\game\challenges\challenges.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_scoring.h"
#include "omaha\game\game_engine_survival.h"
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_lsp_statistics.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_statborg.h"
#include "omaha\game\game_time.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\player_appearance.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\game_completion_rewards.h"
#include "omaha\game\player_rewards\player_cookies.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\player_rewards\player_medals.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_voice.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\interface\cui_screens\challenge_toast_screen\challenge_toast_screen.h"
#include "omaha\main\main_game.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\online\online_achievements.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\objects.h"
#include "omaha\profiler\profiler.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\simulation\simulation_encoding.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\unicode.h"
#include "omaha\units\units.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* ---------- constants */

enum
{
    k_minimum_integer_statistic = 0,
    k_maximum_integer_statistic = 32767,
};

#define GR_PLAYERS (reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(&g_current_game_results) + 0xFB08))
#define GR_TEAMS (reinterpret_cast<c_game_results::s_game_results_team_data *>(reinterpret_cast<unsigned char *>(&g_current_game_results) + 0x10F08))
#define GR_MACHINES (reinterpret_cast<s_game_results_machine_data_layout *>(reinterpret_cast<unsigned char *>(&g_current_game_results) + 0x10F48))
#define GR_PLAYER_STATS (reinterpret_cast<s_game_results_player_statistics *>(reinterpret_cast<unsigned char *>(&g_current_game_results) + 0x110C8))
#define GR_TEAM_STATS (reinterpret_cast<s_game_results_team_statistics *>(reinterpret_cast<unsigned char *>(&g_current_game_results) + 0x191C8))
#define GR_PVP (reinterpret_cast<s_integer_statistic(*)[16][2]>(reinterpret_cast<unsigned char *>(&g_current_game_results) + 0x17C48))

/* ---------- definitions */

/* ---------- prototypes */

static void game_results_initialize_statistic_definitions(long statistics_count, s_integer_statistic_definition const * statistic_definitions);
static void game_results_initialize_statistic_definitions(long statistics_count, s_real_statistic_definition const * statistic_definitions);
static void game_results_award_achievements_from_finalized_results(c_game_results const * game_results);
extern bool game_results_player_won_internal(long player_absolute_index, c_game_results const * game_results, bool allow_ties);
static bool game_results_player_exists(long player_absolute_index);
static bool game_results_team_exists(e_multiplayer_team team_index);
static void game_results_set_host(long host_machine_index);
static bool game_results_get_object_position(long object_index, real_point3d * position_out);
void build_game_engine_snapshot(s_game_results_game_engine_snapshot * snapshot);

extern void game_engine_build_snapshot_state(unsigned char * buffer, long * size_in_bytes);
extern void player_configuration_client_apply_update(s_player_configuration_from_client * dst, s_player_configuration_from_client const * src, e_player_configuration_encoding_type encoding_type, c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> update_flags);
extern void player_configuration_host_apply_update(s_player_configuration_from_host * dst, s_player_configuration_from_host const * src, e_player_configuration_encoding_type encoding_type, c_flags<e_player_configuration_from_host_update_bit, unsigned char, k_player_configuration_from_host_update_bit_count> update_flags);
extern void player_configuration_client_encode(c_bitstream * packet, s_player_configuration_from_client const * configuration, e_player_configuration_encoding_type encoding_type, c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> update_flags);
extern void player_configuration_host_encode(c_bitstream * packet, s_player_configuration_from_host const * configuration, e_player_configuration_encoding_type encoding_type, c_flags<e_player_configuration_from_host_update_bit, unsigned char, k_player_configuration_from_host_update_bit_count> update_flags);
extern bool player_configuration_client_decode(c_bitstream * packet, s_player_configuration_from_client * configuration, e_player_configuration_encoding_type encoding_type, c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> * update_flags);
extern bool player_configuration_host_decode(c_bitstream * packet, s_player_configuration_from_host * configuration, e_player_configuration_encoding_type encoding_type, c_flags<e_player_configuration_from_host_update_bit, unsigned char, k_player_configuration_from_host_update_bit_count> * update_flags);
extern c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> player_configuration_client_build_update_flags(s_player_configuration_from_client const * current, s_player_configuration_from_client const * previous);
extern c_flags<e_player_configuration_from_host_update_bit, unsigned char, k_player_configuration_from_host_update_bit_count> player_configuration_host_build_update_flags(s_player_configuration_from_host const * current, s_player_configuration_from_host const * previous);
extern void player_configuration_host_clear_for_comparison(s_player_configuration_from_host * configuration, e_player_configuration_encoding_type encoding_type, c_flags<e_player_configuration_from_host_update_bit, unsigned char, k_player_configuration_from_host_update_bit_count> update_flags);
extern bool game_results_player_won_uncontested(long player_absolute_index, c_game_results const * game_results);
extern bool game_has_map_variant(void);
extern long game_engine_get_custom_statistics_count(void);
extern long game_engine_get_custom_statistic_name_string_offset(e_language language, long statistic_index);
extern void game_results_reconcile_player_rewards(void);
extern void game_results_start_recording(void);
extern long player_find_by_player_identifier(s_player_identifier const * identifier);
extern bool simulation_get_machine_connectivity(s_machine_identifier const * machine_identifier);
extern bool simulation_get_machine_bandwidth_events(s_machine_identifier const * machine_identifier, long count, long * out_events);
extern long campaign_metagame_globals_player_get_player_index(s_player_identifier const * identifier);
extern void user_interface_interactive_session_build_session_player_index_from_absolute(long session_player_index, s_user_interface_session_player_index * out_player_index);
extern bool g_profiler_collection_enabled;
extern void game_results_clear(void);
extern void game_results_set_game_started(void);
extern long game_results_get_player_index_from_player_identifier(s_player_identifier const * identifier);
extern bool game_is_campaign(void);
extern bool game_is_survival(void);
extern bool game_is_playback(void);
extern void * tag_block_get_element_with_size(s_tag_block const * block, long index, long element_size);
extern struct scenario * global_scenario_get(void);
extern wchar_t * ustrncpy(wchar_t * dst, wchar_t const * src, long count);
extern s_transport_unique_identifier const * transport_unique_identifier_get(void);
extern bool game_engine_running(void);
extern long unit_get_active_primary_weapon(long unit_index, long * out_weapon_index);
extern bool game_engine_is_team_ever_active(e_multiplayer_team team_index);
extern long game_options_get_game_options_player_index_from_player_identifier(s_player_identifier const * player_identifier, s_machine_identifier const * machine_identifier);
extern s_game_options const * game_options_get(void);
extern bool game_engine_variant_try_and_get_team_available(c_game_variant const * game_variant, e_multiplayer_team team_index);
extern e_multiplayer_team_designator game_engine_variant_team_get_initial_designator(c_game_variant const * game_variant, e_multiplayer_team team_index);
extern e_player_character_type player_get_character_type(e_game_mode game_mode, e_multiplayer_team team_index, e_multiplayer_team_designator team_designator, e_player_model_choice model_choice, bool is_matchmade, s_game_matchmaking_options const * matchmaking_options, c_game_variant const * game_variant);
extern void game_engine_scoring_update_leaders_make_dirty(void);
extern e_damage_reporting_breakdown_type const g_damage_reporting_breakdown_types[];
extern void game_results_insert_medal_event(long player_index, long medal_index);
static long get_machine_data_index_from_identifier(s_machine_identifier const * machine_identifier);

/* ---------- globals */

static s_integer_statistic_definition g_game_results_statistic_definitions[19] =
{
    { "games-played", 0, 1 },
    { "games-completed", 0, 1 },
    { "games-won", 0, 1 },
    { "games-tied", 0, 1 },
    { "rounds-completed", 0, 1024 },
    { "rounds-won", 0, 1024 },
    { "in-round-score", 0, 1023 },
    { "in-game-total-score", 0, 1023 },
    { "kills", 0, 1023 },
    { "assists", 0, 1023 },
    { "deaths", 0, 1023 },
    { "betrayals", 0, 1023 },
    { "suicides", 0, 1023 },
    { "most-kills-in-a-row", 0, 16383 },
    { "seconds-alive", 0, 32767 },
    { "custom 1", 0, 32767 },
    { "custom 2", 0, 32767 },
    { "custom 3", 0, 32767 },
    { "custom 4", 0, 32767 },
};

static s_integer_statistic_definition g_game_results_reward_statistic_definitions[2] =
{
    { "cookies", 0, 32767 },
    { "commendation", 0, 1023 },
};

static s_integer_statistic_definition g_game_results_damage_statistic_definitions[5] =
{
    { "damage-kills", 0, 1023 },
    { "damage-deaths", 0, 1023 },
    { "damage-betrayals", 0, 1023 },
    { "damage-suicides", 0, 1023 },
    { "damage-headshots", 0, 32767 },
};

static s_real_statistic_definition g_game_results_griefing_statistic_definitions[6] =
{
    { "shield-damage", 0.0f, 50.0f, 10, false, false, { 0, 0 } },
    { "body-damage", 0.0f, 50.0f, 10, false, false, { 0, 0 } },
    { "betrayals", 0.0f, 63.0f, 6, false, false, { 0, 0 } },
    { "shield-damage-penalty", 0.0f, 50.0f, 10, false, false, { 0, 0 } },
    { "body-damage-penalty", 0.0f, 50.0f, 10, false, false, { 0, 0 } },
    { "betrayal-penalty", 0.0f, 50.0f, 10, false, false, { 0, 0 } },
};

static s_integer_statistic_definition g_game_results_player_vs_player_statistic_definitions[2] =
{
    { "player-vs-player-kills", 0, 1023 },
    { "player-vs-player-deaths", 0, 1023 },
};

static s_integer_statistic_definition g_game_results_player_vs_ai_statistic_definitions[1] =
{
    { "player-vs-ai-kills", 0, 1023 },
};

extern void game_results_award_player_rewards_from_finalized_results(c_game_results * game_results);
extern s_commendation_globals_definition const * commendation_globals_try_and_get(void);
extern long player_rewards_reconcile_cookies_from_game_results(e_controller_index controller_index, long local_count, long host_count, e_cookie_award_host_authoritative_type cookie_type);
extern bool player_rewards_commendation_progress_increment_for_controller(e_controller_index controller_index, long commendation_id);
extern e_multiplayer_team player_get_multiplayer_team(long player_index);
extern long player_index_to_contiguous_index(long player_index);
extern bool game_is_multiplayer(void);
extern long incident_get_player_kills_in_a_row(long player_index);
extern long user_interface_find_pgcr_incident(long incident_id);
extern c_game_engine const * current_game_engine(void);
extern c_game_statborg * game_engine_get_statborg(void);
extern void game_results_damage_statistic_increment(long player_absolute_index, e_game_results_damage_statistic statistic, e_damage_reporting_type damage_type, long amount);
extern void game_results_player_vs_player_statistic_increment(long player_absolute_index, long other_player_absolute_index, e_game_results_player_vs_player_statistic statistic, long amount);
extern void game_results_player_vs_ai_statistic_increment(long player_absolute_index, long contiguous_index, e_campaign_metagame_bucket_type bucket_type, e_campaign_metagame_bucket_class bucket_class, e_game_results_player_vs_ai_statistic statistic, long amount);
extern void game_results_incident_increment(long player_absolute_index, long incident_index, long amount);
extern void game_results_insert_kill_event(long killing_player_index, long dead_player_index, s_damage_reporting_info const & damage_reporting_info, long distance);
extern void game_results_insert_ai_kill_event(long killing_player_index, long dead_object_index, s_damage_reporting_info const & damage_reporting_info, long distance);
extern void game_results_insert_betrayal_event(long killing_player_index, long dead_player_index, s_damage_reporting_info const & damage_reporting_info, long distance);
extern void game_results_insert_ai_betrayal_event(long killing_player_index, long dead_object_index, s_damage_reporting_info const & damage_reporting_info, long distance);
extern void game_results_insert_ai_death_event(long dead_player_index, long killing_object_index, s_damage_reporting_info const & damage_reporting_info, long distance);
extern void game_results_award_challenges_from_finalized_results(c_game_results const * game_results);
extern void game_results_award_completion_from_finalized_results(c_game_results const * game_results);
extern int post_game_carnage_players_sort_proc(void const * a, void const * b);
extern int post_game_carnage_teams_sort_proc(void const * a, void const * b);
extern int post_game_carnage_mvp_sort_proc(void const * a, void const * b);
extern e_controller_index game_results_get_local_controller_from_player(c_game_results const * game_results, long player_absolute_index);
static bool game_results_sort_players(long player_a, long player_b, void const * context);
static bool game_results_sort_teams(long team_a, long team_b, void const * context);
static void game_results_respond_to_single_achievement_update(long game_results_absolute_player_index, e_achievement achievement);
void game_results_respond_to_achievement_update(long absolute_player_index, c_big_flags_typed_no_init<long, 256> const & achievements);

static c_game_results const * g_sort_game_results;

s_game_results_globals g_game_results_globals;
c_game_results g_current_game_results;

/* ---------- public code */

void game_results_initialize(void)
{
    memset(&g_game_results_globals, 0, sizeof(g_game_results_globals));
    memset(&g_current_game_results, 0, sizeof(g_current_game_results));
    generate_event(_event_message, "networking:game:results: game results initialized");
    game_results_initialize_statistic_definitions(19, g_game_results_statistic_definitions);
    game_results_initialize_statistic_definitions(5, g_game_results_damage_statistic_definitions);
    game_results_initialize_statistic_definitions(2, g_game_results_player_vs_player_statistic_definitions);
    game_results_initialize_statistic_definitions(6, g_game_results_griefing_statistic_definitions);
}

static void game_results_initialize_statistic_definitions(long statistics_count, s_integer_statistic_definition const * statistic_definitions)
{
    for (long index = 0; index < statistics_count; index++)
    {
        s_integer_statistic_definition const * statistic_definition = &statistic_definitions[index];
        assert_tag_debug_untracked_jul_11_2011(291, statistic_definition->minimum_value>=k_minimum_integer_statistic);
        assert_tag_debug_untracked_jul_11_2011(292, statistic_definition->maximum_value<=k_maximum_integer_statistic);
    }
}

static void game_results_initialize_statistic_definitions(long statistics_count, s_real_statistic_definition const * statistic_definitions)
{
    for (long index = 0; index < statistics_count; index++)
    {
        s_real_statistic_definition const * statistic_definition = &statistic_definitions[index];
        assert_tag_debug_untracked_jul_11_2011(307, statistic_definition->minimum_value>statistic_definition->maximum_value);
    }
}

void game_results_dispose(void)
{
    memset(&g_game_results_globals, 0, sizeof(g_game_results_globals));
    memset(&g_current_game_results, 0, sizeof(g_current_game_results));
    generate_event(_event_message, "networking:game:results: game results disposed");
}

bool game_results_get_game_finalized(void)
{
    return g_current_game_results.initialized && g_current_game_results.finalized;
}

bool game_results_get_game_started(void)
{
    c_game_results * game_results = &g_current_game_results;
    assert_tag_debug_untracked_jul_11_2011(608, game_results->initialized);
    return game_results->has_stats;
}

void game_results_clear(void)
{
    memset(&g_current_game_results, 0, sizeof(g_current_game_results));
    g_game_results_globals.next_game_event_index = 0;
    g_game_results_globals.game_event_timer = 0;
    g_game_results_globals.start_time_seconds = system_seconds_since_1970();
    g_current_game_results.matchmaking_options.hopper_identifier = -1;
    generate_event(_event_message, "networking:game:results: game results cleared");
}

void game_results_stop_recording(void)
{
    generate_event(_event_message, "networking:game:results: game results stop recording");
    assert_tag_debug_untracked_jul_11_2011(1208, game_results_get_game_recording());
    g_game_results_globals.recording = false;
}

void game_results_set_recording_pause(bool paused)
{
    assert_tag_debug_untracked_jul_11_2011(1217, game_results_get_game_recording());
    g_game_results_globals.recording_paused = paused;
    generate_event(_event_message, "networking:game:results: game results pause set=%d", paused);
}

bool game_results_get_game_recording(void)
{
    return g_game_results_globals.recording;
}

void game_results_stop_updating(void)
{
    generate_event(_event_message, "networking:game:results: game results stop updating");
    assert_tag_debug_untracked_jul_11_2011(1255, game_results_get_game_updating());
    g_game_results_globals.updating = false;
}

bool game_results_get_game_updating(void)
{
    return g_game_results_globals.updating;
}

c_game_results const * game_results_get_current_results(void)
{
    return &g_current_game_results;
}

c_game_results const * game_results_get_final_results(void)
{
    c_game_results const * results = NULL;
    if (game_results_get_game_finalized())
    {
        results = &g_current_game_results;
    }
    return results;
}

e_game_engine_type game_results_get_game_type(void)
{
    c_game_results * game_results = &g_current_game_results;
    e_game_engine_type result = _game_engine_type_none;
    if (game_results->initialized && game_results->finalized)
    {
        result = reinterpret_cast<c_game_variant *>(game_results->game_variant_data)->get_game_engine_index();
    }
    return result;
}

e_damage_reporting_type game_results_tracked_damage_type_from_damage_reporting_info(s_damage_reporting_info const & damage_reporting_info)
{
    return damage_reporting_info_get_type(damage_reporting_info);
}

e_damage_reporting_modifier game_results_tracked_damage_modifier_from_damage_reporting_info(s_damage_reporting_info const & damage_reporting_info)
{
    return damage_reporting_info_get_modifier(damage_reporting_info);
}

s_machine_identifier const * c_game_results::get_local_machine_identifier(void)
{
    return reinterpret_cast<s_machine_identifier const *>(transport_unique_identifier_get());
}

long c_game_results::get_local_machine_index(void) const
{
    s_machine_identifier const * local_machine_identifier = get_local_machine_identifier();
    return get_machine_index(local_machine_identifier);
}

long c_game_results::get_machine_index(s_machine_identifier const * machine_identifier) const
{
    long result = NONE;
    for (long machine_index = 0; machine_index < NUMBEROF(machines) && result == NONE; machine_index++)
    {
        s_game_results_machine_data const * machine = &machines[machine_index];
        if (machine->exists && memcmp(machine->identifier, machine_identifier, 6) == 0)
        {
            result = machine_index;
        }
    }
    return result;
}

long c_game_results::get_host_machine_index(void) const
{
    long result = NONE;
    for (long machine_index = 0; machine_index < NUMBEROF(machines) && result == NONE; machine_index++)
    {
        s_game_results_machine_data const * machine = &machines[machine_index];
        if (machine->exists && machine->host)
        {
            result = machine_index;
        }
    }
    return result;
}

static void game_results_award_achievements_from_finalized_results(c_game_results const * game_results)
{
    (void)game_results;
}

s_game_results_game_engine_snapshot const * game_results_get_game_engine_snapshot(void)
{
    c_game_results * game_results = &g_current_game_results;
    assert_tag_debug_untracked_jul_11_2011(6932, game_results);
    return &game_results->game_engine_snapshot;
}

void s_game_results_game_engine_snapshot::encode(c_bitstream * packet) const
{
    packet->write_integer("game_engine_data_bytes", m_data[1024], 13);
    packet->write_raw_data("game_engine_data", m_data, m_data[1024] * 8);
}

void s_game_results_game_engine_snapshot::decode(c_bitstream * packet)
{
    m_data[1024] = static_cast<long>(packet->read_integer("game_engine_data_bytes", 13));
    packet->read_raw_data("game_engine_data", m_data, m_data[1024] * 8);
}

void game_results_set_game_finished(void)
{
    c_game_results * game_results = &g_current_game_results;
    long host_machine_index = game_results->get_host_machine_index();
    assert_tag_debug_untracked_jul_11_2011(1150, game_results->initialized);
    if (!game_results->valid_for_user_interface)
    {
        game_results->valid_for_user_interface = true;
        game_results->finish_time = system_seconds_since_1970();
        if (host_machine_index == NONE)
        {
            game_results_set_host(game_results->get_local_machine_index());
        }
    }
    else
    {
        generate_event(_event_error, "networking:game:results: Calling game_results_set_game_finished after the game is already finished.  Did someone call game_won twice?");
    }
}

void game_results_start_recording(void)
{
    if (!game_is_playback())
    {
        c_game_results * game_results = &g_current_game_results;
        generate_event(_event_message, "networking:game:results: game results start recording");
        assert_tag_debug_untracked_jul_11_2011(1187, !game_results_get_game_updating());
        assert_tag_debug_untracked_jul_11_2011(1188, !game_results_get_game_recording());
        assert_tag_debug_untracked_jul_11_2011(1189, game_results->initialized);
        g_game_results_globals.recording = true;
        g_game_results_globals.recording_paused = false;
        game_results_notify_player_indices_changed();
        game_results_notify_active_teams_changed();
    }
}

void game_results_start_updating(void)
{
    c_game_results * game_results = &g_current_game_results;
    generate_event(_event_message, "networking:game:results: game results start updating");
    assert_tag_debug_untracked_jul_11_2011(1240, !game_results_get_game_updating());
    assert_tag_debug_untracked_jul_11_2011(1241, !game_results_get_game_recording());
    assert_tag_debug_untracked_jul_11_2011(1242, game_results->initialized);
    g_game_results_globals.updating = true;
}

long game_results_get_final_statistic(long player_absolute_index, e_multiplayer_team team_index, e_game_results_statistic statistic)
{
    c_game_results * game_results = &g_current_game_results;
    long result = NONE;
    if (game_results->initialized && game_results->finalized)
    {
        result = game_results_statistic_get_current(player_absolute_index, team_index, statistic);
    }
    return result;
}

bool game_results_get_final_player_alive_at_end_game(long player_absolute_index)
{
    player_datum * player = static_cast<player_datum *>(player_try_and_get_absolute(player_absolute_index));
    bool result = player ? player->unit_index != NONE : false;
    return result;
}

long game_results_get_final_team_score(e_multiplayer_team team_index)
{
    c_game_results * game_results = &g_current_game_results;
    long result = 0;
    if (game_results->initialized && game_results->finalized && team_index >= 0 && team_index < NUMBEROF(game_results->teams) && GR_TEAMS[team_index].exists)
    {
        result = GR_TEAMS[team_index].score;
    }
    return result;
}

long game_results_get_final_team_standing(e_multiplayer_team team_index)
{
    c_game_results * game_results = &g_current_game_results;
    long result = 0;
    if (game_results->initialized && game_results->finalized && team_index >= 0 && team_index < NUMBEROF(game_results->teams) && GR_TEAMS[team_index].exists)
    {
        result = GR_TEAMS[team_index].standing;
    }
    return result;
}

bool game_results_player_won(long player_absolute_index, c_game_results const * game_results)
{
    return game_results_player_won_internal(player_absolute_index, game_results, true);
}

bool game_results_player_won_uncontested(long player_absolute_index, c_game_results const * game_results)
{
    return game_results_player_won_internal(player_absolute_index, game_results, false);
}

static bool game_results_player_exists(long player_absolute_index)
{
    assert_tag_debug_untracked_jul_11_2011(5559, player_absolute_index>=0&&player_absolute_index<NUMBEROF(g_current_game_results.players));
    return GR_PLAYERS[player_absolute_index].exists;
}

static bool game_results_team_exists(e_multiplayer_team team_index)
{
    return GR_TEAMS[team_index].exists;
}

static void game_results_set_host(long host_machine_index)
{
    c_game_results * game_results = &g_current_game_results;
    for (long machine_index = 0; machine_index < 16; machine_index++)
    {
        s_game_results_machine_data * machine = &game_results->machines[machine_index];
        if (machine->exists)
        {
            machine->host = (machine_index == host_machine_index);
        }
    }
}

static bool game_results_get_object_position(long object_index, real_point3d * position_out)
{
    bool result = false;
    if (object_try_and_get(object_index))
    {
        object_get_origin(object_index, position_out);
        result = true;
    }
    return result;
}

void build_game_engine_snapshot(s_game_results_game_engine_snapshot * snapshot)
{
    memset(snapshot, 0, sizeof(*snapshot));
    snapshot->m_data[1024] = 4096;
    game_engine_build_snapshot_state(reinterpret_cast<unsigned char *>(snapshot->m_data), &snapshot->m_data[1024]);
}

void game_results_copy_current_game_variant(void)
{
    c_game_variant const * game_variant = user_interface_squad_get_game_variant();
    if (game_variant)
    {
        c_game_results * game_results = &g_current_game_results;
        reinterpret_cast<c_game_variant *>(game_results->game_variant_data)->copy_from_and_validate(game_variant);
        *(reinterpret_cast<unsigned char *>(game_results) + 0xD1) = 1;
        switch (reinterpret_cast<c_game_variant *>(game_results->game_variant_data)->get_game_engine_index())
        {
        case 3:
            game_results->game_mode = _game_mode_campaign;
            break;
        case 4:
            game_results->game_mode = _game_mode_survival;
            break;
        case 1:
        case 2:
            game_results->game_mode = _game_mode_multiplayer;
            break;
        }
    }
}

void game_results_apply_player_configuration_update(s_game_results_player_data * player_data, s_game_results_player_data_update const * player_data_update)
{
    player_configuration_client_apply_update(
        reinterpret_cast<s_player_configuration_from_client *>(player_data->configuration_data),
        reinterpret_cast<s_player_configuration_from_client const *>(player_data_update->data.configuration_data),
        static_cast<e_player_configuration_encoding_type>(0),
        player_data_update->configuration_from_client_flags);
    player_configuration_host_apply_update(
        reinterpret_cast<s_player_configuration_from_host *>(player_data->configuration_data + 0xB8),
        reinterpret_cast<s_player_configuration_from_host const *>(player_data_update->data.configuration_data + 0xB8),
        static_cast<e_player_configuration_encoding_type>(0),
        player_data_update->configuration_from_host_flags);
}

extern long game_results_statistic_get_direct(long player_absolute_index, e_multiplayer_team team_index, e_game_results_statistic statistic);

static void get_game_results_statistic_definition(s_integer_statistic_definition * out_definition, long statistic_index, void * context)
{
    (void)context;
    assert_tag_debug_untracked_jul_11_2011(3183, out_definition);
    assert_tag_debug_untracked_jul_11_2011(3185, VALID_INDEX(statistic_index, NUMBEROF(g_game_results_statistic_definitions)));
    *out_definition = g_game_results_statistic_definitions[statistic_index];
}

static void get_game_results_player_vs_player_statistic_definition(s_integer_statistic_definition * out_definition, long statistic_index, void * context)
{
    (void)context;
    assert_tag_debug_untracked_jul_11_2011(3197, out_definition);
    assert_tag_debug_untracked_jul_11_2011(3199, VALID_INDEX(statistic_index, NUMBEROF(g_game_results_player_vs_player_statistic_definitions)));
    *out_definition = g_game_results_player_vs_player_statistic_definitions[statistic_index];
}

void get_game_results_player_vs_ai_statistic_definition(s_integer_statistic_definition * out_definition, long statistic_index, void * context)
{
    (void)statistic_index;
    (void)context;
    assert_tag_debug_untracked_jul_11_2011(3211, out_definition);
    *out_definition = g_game_results_player_vs_ai_statistic_definitions[0];
}

static void get_game_results_damage_statistic_definitions(s_integer_statistic_definition * out_definition, long statistic_index, void * context)
{
    (void)context;
    assert_tag_debug_untracked_jul_11_2011(3223, out_definition);
    assert_tag_debug_untracked_jul_11_2011(3225, VALID_INDEX(statistic_index, NUMBEROF(g_game_results_damage_statistic_definitions)));
    *out_definition = g_game_results_damage_statistic_definitions[statistic_index];
}

static void get_game_results_griefing_statistic_definition(s_real_statistic_definition * out_definition, long statistic_index, void * context)
{
    (void)context;
    assert_tag_debug_untracked_jul_11_2011(3237, out_definition);
    assert_tag_debug_untracked_jul_11_2011(3239, VALID_INDEX(statistic_index, NUMBEROF(g_game_results_griefing_statistic_definitions)));
    *out_definition = g_game_results_griefing_statistic_definitions[statistic_index];
}

static void get_game_results_reward_statistic_definition(s_integer_statistic_definition * out_definition, long statistic_index, void * context)
{
    (void)context;
    assert_tag_debug_untracked_jul_11_2011(3251, out_definition);
    if ((statistic_index >= 0 && statistic_index <= 3) || (statistic_index >= 4 && statistic_index <= 13))
    {
        *out_definition = g_game_results_reward_statistic_definitions[0];
    }
    else
    {
        *out_definition = g_game_results_reward_statistic_definitions[1];
    }
}

static void get_medal_statistic_definition(s_integer_statistic_definition * out_definition, long statistic_index, void * context)
{
    (void)statistic_index;
    (void)context;
    assert_tag_debug_untracked_jul_11_2011(3272, out_definition);
    out_definition->name = "medal";
    out_definition->minimum_value = 0;
    out_definition->maximum_value = 1023;
}

static void get_incident_statistic_definition(s_integer_statistic_definition * out_definition, long statistic_index, void * context)
{
    (void)context;
    assert_tag_debug_untracked_jul_11_2011(3292, out_definition);
    s_cui_pgcr_incident const * incident = user_interface_get_pgcr_incident(statistic_index);
    out_definition->name = "incident";
    out_definition->minimum_value = 0;
    out_definition->maximum_value = static_cast<unsigned short>(incident ? incident->maximum_stat_count : 0);
}

long game_results_get_final_player_score(long player_absolute_index)
{
    c_game_results * game_results = &g_current_game_results;
    long result = 0;
    if (game_results->initialized && game_results->finalized && player_absolute_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2155, player_absolute_index>=0 && player_absolute_index<NUMBEROF(g_current_game_results.players));
        if (GR_PLAYERS[player_absolute_index].exists)
        {
            result = GR_PLAYERS[player_absolute_index].final_score;
        }
    }
    return result;
}

wchar_t * game_results_get_final_player_name(long player_absolute_index)
{
    c_game_results * game_results = &g_current_game_results;
    wchar_t * result = L"";
    if (game_results->initialized && game_results->finalized && player_absolute_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2270, player_absolute_index>=0 && player_absolute_index<NUMBEROF(g_current_game_results.players));
        if (GR_PLAYERS[player_absolute_index].exists)
        {
            result = GR_PLAYERS[player_absolute_index].configuration.host.name;
        }
    }
    return result;
}

s_player_identifier * game_results_get_final_player_identifier(long player_absolute_index)
{
    c_game_results * game_results = &g_current_game_results;
    s_player_identifier * result = NULL;
    if (game_results->initialized && game_results->finalized && player_absolute_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2292, player_absolute_index>=0 && player_absolute_index<NUMBEROF(g_current_game_results.players));
        if (GR_PLAYERS[player_absolute_index].exists)
        {
            result = reinterpret_cast<s_player_identifier *>(GR_PLAYERS[player_absolute_index].identifier);
        }
    }
    return result;
}

long game_results_get_final_player_skill_level(long player_absolute_index)
{
    long result = NONE;
    if (game_results_get_game_finalized() && player_absolute_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2365, player_absolute_index>=0 && player_absolute_index<NUMBEROF(g_current_game_results.players));
        if (GR_PLAYERS[player_absolute_index].exists)
        {
            result = GR_PLAYERS[player_absolute_index].configuration.host.skill_level;
        }
    }
    return result;
}

long game_results_get_maximum_rounds_completed(void)
{
    long maximum_rounds_completed = 0;
    for (long player_index = 0; player_index < 16; player_index++)
    {
        if (game_results_player_exists(player_index))
        {
            long rounds_completed = game_results_statistic_get_direct(player_index, _multiplayer_team_none, static_cast<e_game_results_statistic>(4));
            maximum_rounds_completed = (maximum_rounds_completed > rounds_completed) ? maximum_rounds_completed : rounds_completed;
        }
    }
    return maximum_rounds_completed;
}

long game_results_get_final_medal_statistic(long player_absolute_index, long medal_index)
{
    c_game_results * game_results = &g_current_game_results;
    long result = NONE;
    if (game_results->initialized && game_results->finalized)
    {
        assert_tag_debug_untracked_jul_11_2011(2035, game_results_player_exists(player_absolute_index));
        assert_tag_debug_untracked_jul_11_2011(2036, medal_index>=0);
        vassert_tag_debug_untracked_jul_11_2011(2037, medal_index<128u, "medal_index<NUMBEROF(g_current_game_results.statistics.player[player_absolute_index].medals)");
        result = reinterpret_cast<s_integer_statistic const *>(reinterpret_cast<unsigned char const *>(&GR_PLAYER_STATS[player_absolute_index]) + 0x142)[medal_index].value;
    }
    return result;
}

long game_results_get_final_player_vs_player_statistic(long subject_player_absolute_index, long reference_player_absolute_index, e_game_results_player_vs_player_statistic statistic)
{
    c_game_results * game_results = &g_current_game_results;
    long result = NONE;
    if (game_results->initialized && game_results->finalized)
    {
        assert_tag_debug_untracked_jul_11_2011(2055, game_results_player_exists(subject_player_absolute_index));
        assert_tag_debug_untracked_jul_11_2011(2056, game_results_player_exists(reference_player_absolute_index));
        assert_tag_debug_untracked_jul_11_2011(2057, statistic>=0);
        vassert_tag_debug_untracked_jul_11_2011(2058, statistic<2u, "statistic< NUMBEROF(g_current_game_results.statistics.player_vs_player[subject_player_absolute_index][reference_player_absolute_index].statistics)");
        result = GR_PVP[subject_player_absolute_index][reference_player_absolute_index][statistic].value;
    }
    return result;
}

long game_results_get_final_player_standing(long player_absolute_index)
{
    c_game_results * game_results = &g_current_game_results;
    long result = NONE;
    if (game_results->initialized && game_results->finalized && player_absolute_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2197, player_absolute_index>=0 && player_absolute_index<NUMBEROF(g_current_game_results.players));
        if (GR_PLAYERS[player_absolute_index].exists)
        {
            if (game_engine_variant_has_teams(reinterpret_cast<c_game_variant const *>(g_current_game_results.game_variant_data)))
            {
                e_multiplayer_team team_index = GR_PLAYERS[player_absolute_index].configuration.host.team_index;
                if (team_index == _multiplayer_team_none)
                {
                    result = NONE;
                }
                else if (team_index >= 0 && team_index < NUMBEROF(game_results->teams))
                {
                    if (GR_TEAMS[team_index].exists)
                    {
                        result = GR_TEAMS[team_index].standing;
                    }
                    else
                    {
                        generate_event(_event_error, "networking:game:results: unable to return player [#%d] place in team game because player's team [#%d] does not exist", player_absolute_index, team_index);
                    }
                }
            }
            else
            {
                result = GR_PLAYERS[player_absolute_index].standing;
            }
        }
    }
    return result;
}

e_multiplayer_team game_results_get_final_player_team_index(long player_absolute_index)
{
    e_multiplayer_team result = _multiplayer_team_none;
    if (game_results_get_game_finalized() && player_absolute_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2313, player_absolute_index>=0 && player_absolute_index<NUMBEROF(g_current_game_results.players));
        if (GR_PLAYERS[player_absolute_index].exists)
        {
            result = ((GR_PLAYERS[player_absolute_index].configuration.host.team_index) >= 0 &&
                      (GR_PLAYERS[player_absolute_index].configuration.host.team_index) < 16)
                ? static_cast<e_multiplayer_team>(GR_PLAYERS[player_absolute_index].configuration.host.team_index)
                : _multiplayer_team_none;
        }
    }
    return result;
}

void game_results_get_final_player_appearance(long player_absolute_index, s_player_appearance * out_player_appearance)
{
    assert_tag_debug_untracked_jul_11_2011(2331, out_player_appearance);
    bool valid = false;
    if (game_results_get_game_finalized() && player_absolute_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2338, player_absolute_index>=0 && player_absolute_index<NUMBEROF(g_current_game_results.players));
        if (GR_PLAYERS[player_absolute_index].exists)
        {
            *out_player_appearance = GR_PLAYERS[player_absolute_index].configuration.client.appearance;
            valid = true;
        }
    }
    if (!valid)
    {
        player_appearance_initialize(out_player_appearance);
    }
}

long game_results_get_player_index_from_player_identifier(s_player_identifier const * player_identifier)
{
    long result_index = NONE;
    c_game_results * game_results = &g_current_game_results;
    for (long index = 0; index < 16; index++)
    {
        if (reinterpret_cast<s_game_results_player_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xFB08)[index].exists &&
            memcmp(player_identifier, reinterpret_cast<s_game_results_player_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xFB08)[index].player_identifier, 8) == 0)
        {
            result_index = index;
            break;
        }
    }
    return result_index;
}

static bool game_results_get_player_position(long player_index, real_point3d * position_out)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(5608, player_index!=k_player_index_none);
    assert_tag_debug_untracked_jul_11_2011(5609, position_out);
    long unit_index = player_get_unit_index_even_if_dead(player_index);
    if (unit_index != NONE)
    {
        result = game_results_get_object_position(unit_index, position_out);
    }
    return result;
}

void game_results_post_game_sort_player_indices_for_game_results(long * const player_index_array, long player_count, c_game_results const * game_results)
{
    assert_tag_debug_untracked_jul_11_2011(5217, player_index_array!=NULL);
    assert_tag_debug_untracked_jul_11_2011(5218, player_count>0);
    assert_tag_debug_untracked_jul_11_2011(5219, game_results!=NULL);
    g_sort_game_results = game_results;
    qsort(player_index_array, player_count, sizeof(long), post_game_carnage_players_sort_proc);
    g_sort_game_results = NULL;
}

void game_results_post_game_mvp_sort_player_indices_for_game_results(long * const player_index_array, long player_count, c_game_results const * game_results)
{
    assert_tag_debug_untracked_jul_11_2011(5233, player_index_array!=NULL);
    assert_tag_debug_untracked_jul_11_2011(5234, player_count>0);
    assert_tag_debug_untracked_jul_11_2011(5235, game_results!=NULL);
    g_sort_game_results = game_results;
    qsort(player_index_array, player_count, sizeof(long), post_game_carnage_mvp_sort_proc);
    g_sort_game_results = NULL;
}

void game_results_post_game_sort_team_indices_for_game_results(long * const team_index_array, long team_count, c_game_results const * game_results)
{
    if (team_count > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(5251, team_index_array!=NULL);
        assert_tag_debug_untracked_jul_11_2011(5252, game_results!=NULL);
        g_sort_game_results = game_results;
        qsort(team_index_array, team_count, sizeof(long), post_game_carnage_teams_sort_proc);
        g_sort_game_results = NULL;
    }
}

void game_results_get_final_sorted_players_and_teams(long * const player_indices, long * player_count, long * const team_indices, long * team_count)
{
    c_game_results * game_results = &g_current_game_results;
    assert_tag_debug_untracked_jul_11_2011(4948, player_count);
    assert_tag_debug_untracked_jul_11_2011(4949, team_count);
    if (game_results->initialized && game_results->finalized)
    {
        long player = 0;
        *player_count = 0;
        for (player = 0; player < 16; player++)
        {
            if (GR_PLAYERS[player].exists)
            {
                player_indices[(*player_count)++] = player;
            }
        }
        qsort_4byte(player_indices, *player_count, game_results_sort_players, NULL);

        long team = 0;
        *team_count = 0;
        for (team = 0; team < 16; team++)
        {
            if (GR_TEAMS[team].exists)
            {
                team_indices[(*team_count)++] = team;
            }
        }
        qsort_4byte(team_indices, *team_count, game_results_sort_teams, NULL);
    }
    else
    {
        *player_count = 0;
        *team_count = 0;
    }
}

static bool game_results_sort_players(long player_a, long player_b, void const * context)
{
    (void)context;
    long difference = 0;
    difference = GR_PLAYERS[player_a].standing - GR_PLAYERS[player_b].standing;
    if (difference == 0)
    {
        difference = GR_PLAYERS[player_b].final_score - GR_PLAYERS[player_a].final_score;
    }
    return difference > 0;
}

static bool game_results_sort_teams(long team_a, long team_b, void const * context)
{
    (void)context;
    long difference = 0;
    difference = GR_TEAMS[team_a].standing - GR_TEAMS[team_b].standing;
    if (difference == 0)
    {
        difference = GR_TEAMS[team_b].score - GR_TEAMS[team_a].score;
    }
    return difference > 0;
}

void game_results_apply_incremental_statistics_update(s_integer_statistic_update const * statistics_update, long statistics_update_count, s_integer_statistic * statistics, long statistics_count)
{
    assert_tag_debug_untracked_jul_11_2011(4666, statistics_update_count==statistics_count);
    for (long index = 0; index < statistics_update_count; index++)
    {
        if (statistics_update[index].valid)
        {
            statistics[index].value = statistics_update[index].value;
        }
    }
}

static void game_results_calculate_incremental_statistics_update(s_integer_statistic const * current_statistics, s_integer_statistic const * previous_statistics, long statistics_count, bool * statistics_update_valid, s_integer_statistic_update * statistics_update, long statistics_update_count)
{
    assert_tag_debug_untracked_jul_11_2011(4214, statistics_count==statistics_update_count);
    for (long index = 0; index < statistics_count; index++)
    {
        if (current_statistics[index].value != previous_statistics[index].value)
        {
            statistics_update[index].valid = 1;
            statistics_update[index].value = current_statistics[index].value;
            *statistics_update_valid = true;
        }
    }
}

void game_results_reconcile_player_rewards(void)
{
    c_game_results * game_results = &g_current_game_results;
    assert_tag_debug_untracked_jul_11_2011(5882, game_results->finalized);
    generate_event(_event_message, "networking:game_results: reconciling player rewards");
    game_results_award_achievements_from_finalized_results(game_results);
    game_results_award_completion_from_finalized_results(game_results);
    game_results_award_player_rewards_from_finalized_results(game_results);
    game_results_award_challenges_from_finalized_results(game_results);
    player_rewards_flush();
}

static void game_results_respond_to_single_achievement_update(long game_results_absolute_player_index, e_achievement achievement)
{
    c_game_results * game_results = &g_current_game_results;
    e_controller_index controller_index = k_no_controller;
    assert_tag_debug_untracked_jul_11_2011(5725, VALID_INDEX(game_results_absolute_player_index, NUMBEROF(g_current_game_results.players)));
    game_results_get_local_controller_from_player(game_results, game_results_absolute_player_index);
    if (controller_index >= 0 && controller_index < k_number_of_controllers)
    {
        controller_grant_achievement(controller_index, achievement);
    }
    else
    {
        generate_event(_event_warning, "game_results: achievements awarding failed, couldn't get valid local controller.");
    }
}

void game_results_respond_to_achievement_update(long absolute_player_index, c_big_flags_typed_no_init<long, 256> const & achievements)
{
    for (e_achievement achievement = _first_achievement; achievement < k_achievement_count; achievement++)
    {
        if (achievements.test(achievement))
        {
            game_results_respond_to_single_achievement_update(absolute_player_index, achievement);
        }
    }
}

void game_results_statistics_encode(c_bitstream * packet, s_integer_statistic_update const * statistics, long statistics_count, void (* get_definition)(s_integer_statistic_definition *, long, void *), void * context)
{
    bool use_blocks = statistics_count >= 16 ? true : false;
    c_big_flags<145> set_flags;
    c_flags<long, unsigned long, 32> block_flags;
    assert_tag_debug_untracked_jul_11_2011(3319, statistics_count<=k_game_results_statistics_maximum_possible_statistics_count);
    packet->push_structure("statistics-update", -1, 0);
    if (use_blocks)
    {
        for (long i = 0; i < statistics_count; i++)
        {
            set_flags.set(i, statistics[i].valid);
        }
        block_flags = bit_block_flags_build(set_flags, statistics_count, 8);
        bit_block_flags_encode(packet, block_flags, statistics_count, 8);
    }
    for (long index = 0; index < statistics_count; )
    {
        if (use_blocks && !bit_block_flags_test(index, block_flags, 8))
        {
            index += 8;
            continue;
        }
        for (long sub = 0; sub < 8 && index < statistics_count; index++, sub++)
        {
            packet->write_bool("statistic-valid", statistics[index].valid);
            if (statistics[index].valid)
            {
                s_integer_statistic_definition statistic_definition;
                get_definition(&statistic_definition, index, context);
                long value = statistics[index].value;
                assert_tag_debug_untracked_jul_11_2011(3362, value>=statistic_definition.minimum_value);
                assert_tag_debug_untracked_jul_11_2011(3363, value<=statistic_definition.maximum_value);
                value -= statistic_definition.minimum_value;
                packet->write_integer(statistic_definition.name, value, required_encoding_bits_for_count((statistic_definition.maximum_value - statistic_definition.minimum_value) + 1));
            }
        }
    }
    packet->pop_structure("statistics-update", -1);
}

bool game_results_statistics_decode(c_bitstream * packet, s_integer_statistic_update * statistics, long statistics_count, void (* get_definition)(s_integer_statistic_definition *, long, void *), void * context)
{
    bool success = true;
    bool has_block_flags = statistics_count >= 16 ? true : false;
    c_flags<long, unsigned long, 32> active_blocks;
    packet->push_structure("statistics-update", -1, 0);
    if (has_block_flags)
    {
        active_blocks = bit_block_flags_decode(packet, statistics_count, 8);
    }
    for (long index = 0; index < statistics_count; )
    {
        if (has_block_flags && !bit_block_flags_test(index, active_blocks, 8))
        {
            index += 8;
            continue;
        }
        for (long sub = 0; sub < 8 && index < statistics_count; index++, sub++)
        {
            statistics[index].valid = packet->read_bool("statistic-valid");
            if (statistics[index].valid)
            {
                s_integer_statistic_definition statistic_definition;
                get_definition(&statistic_definition, index, context);
                long value = static_cast<long>(packet->read_integer(statistic_definition.name, required_encoding_bits_for_count((statistic_definition.maximum_value - statistic_definition.minimum_value) + 1)));
                value += statistic_definition.minimum_value;
                if (value > statistic_definition.maximum_value)
                {
                    generate_event(_event_warning, "networking:game:results: statistics value %d exceeded maximum %d for statistics %s, failing message decode", value, statistic_definition.maximum_value, statistic_definition.name);
                }
                success = success && (value <= statistic_definition.maximum_value);
                statistics[index].value = static_cast<unsigned short>(value);
            }
        }
    }
    packet->pop_structure("statistics-update", -1);
    return success;
}

template<long k_statistic_count>
void game_results_statistics_encode(c_bitstream * packet, s_real_statistic_array_update<k_statistic_count> const * statistics_update, void (* get_definition)(s_real_statistic_definition *, long, void *), void * context)
{
    packet->push_structure("statistics-array-update", -1, 0);
    packet->write_flags("statistics-valid", statistics_update->flags);
    for (long index = 0; index < k_statistic_count; index++)
    {
        if (statistics_update->flags.test(static_cast<char>(index)))
        {
            s_real_statistic_definition definition;
            get_definition(&definition, index, context);
            packet->write_quantized_real(definition.name, statistics_update->values[index], definition.minimum_value, definition.maximum_value, definition.encoding_bits, definition.exact_zero, definition.exact_endpoints);
        }
    }
    packet->pop_structure("statistics-array-update", -1);
}

template<long k_statistic_count>
bool game_results_statistics_decode(c_bitstream * packet, s_real_statistic_array_update<k_statistic_count> * statistics_update, void (* get_definition)(s_real_statistic_definition *, long, void *), void * context)
{
    bool success = true;
    packet->push_structure("statistics-array-update", -1, 0);
    packet->read_flags("statistics-valid", &statistics_update->flags);
    for (long index = 0; index < k_statistic_count; index++)
    {
        if (statistics_update->flags.test(static_cast<char>(index)))
        {
            s_real_statistic_definition definition;
            get_definition(&definition, index, context);
            float value = packet->read_quantized_real(definition.name, definition.minimum_value, definition.maximum_value, definition.encoding_bits, definition.exact_zero, definition.exact_endpoints);
            statistics_update->values[index] = value;
        }
    }
    packet->pop_structure("statistics-array-update", -1);
    return success;
}

template<long k_statistic_count>
void game_results_calculate_incremental_statistics_update(s_real_statistic_array<k_statistic_count> const * current_statistics, s_real_statistic_array<k_statistic_count> const * previous_statistics, s_real_statistic_array_update<k_statistic_count> * statistics_update)
{
    for (long index = 0; index < k_statistic_count; index++)
    {
        if (fabs((float)(current_statistics->values[index]) - (float)(previous_statistics->values[index])) >= 0.0001f)
        {
            statistics_update->flags.set(static_cast<char>(index), true);
            statistics_update->values[index] = current_statistics->values[index];
        }
    }
}

template<long k_statistic_count>
void game_results_apply_incremental_statistics_update(s_real_statistic_array_update<k_statistic_count> const * statistics_update, s_real_statistic_array<k_statistic_count> * statistics)
{
    for (long index = 0; index < k_statistic_count; index++)
    {
        if (statistics_update->flags.test(static_cast<char>(index)))
        {
            statistics->values[index] = statistics_update->values[index];
        }
    }
}

long game_results_get_current_medal_statistic(long player_absolute_index, long medal_index)
{
    vassert_tag_debug_untracked_jul_11_2011(2010, VALID_INDEX(medal_index, 128u), "VALID_INDEX(medal_index, NUMBEROF(g_current_game_results.statistics.player[player_absolute_index].medals))");
    c_game_results * game_results = &g_current_game_results;
    long result = NONE;
    if (game_results->initialized && game_results_player_exists(player_absolute_index))
    {
        result = reinterpret_cast<s_game_results_player_statistics_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x110C8)[player_absolute_index].medals[medal_index].value;
    }
    return result;
}

void game_results_set_final_player_score_and_standing(long player_absolute_index, long score, long standing)
{
    assert_tag_debug_untracked_jul_11_2011(2104, standing>=0&&standing<k_maximum_players);
    if (game_results_get_game_recording() && !game_results_get_game_finalized() && player_absolute_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2110, player_absolute_index>=0 && player_absolute_index<NUMBEROF(g_current_game_results.players));
        if (GR_PLAYERS[player_absolute_index].exists)
        {
            GR_PLAYERS[player_absolute_index].final_score = static_cast<short>(score);
            GR_PLAYERS[player_absolute_index].standing = static_cast<char>(standing);
        }
    }
}

void game_results_set_final_team_score_and_standing(e_multiplayer_team team_index, long score, long standing)
{
    assert_tag_debug_untracked_jul_11_2011(2128, VALID_INDEX(standing, NUMBEROF(g_current_game_results.teams)));
    if (game_results_get_game_recording() && !game_results_get_game_finalized() && team_index >= 0 && team_index < NUMBEROF(g_current_game_results.teams) && GR_TEAMS[team_index].exists)
    {
        GR_TEAMS[team_index].score = static_cast<short>(PIN(score, -32768, 32767));
        GR_TEAMS[team_index].standing = static_cast<char>(standing);
    }
}

/* ---------- private code */

static void game_results_encode_player_data(c_bitstream * bitstream, s_game_results_player_data_update const * player_data)
{
    assert_tag_debug_untracked_jul_11_2011(5626, bitstream);
    assert_tag_debug_untracked_jul_11_2011(5627, player_data);

    bitstream->write_bool("_player_data_exists_and_standing_update_bit", player_data->flags.test(static_cast<e_player_data_update_bit>(0)));
    if (player_data->flags.test(static_cast<e_player_data_update_bit>(0)))
    {
        bitstream->write_bool("player-exists", reinterpret_cast<s_game_results_player_data_layout const *>(&player_data->data)->exists);
        bitstream->write_index<16>("player-standing", reinterpret_cast<s_game_results_player_data_layout const *>(&player_data->data)->standing);

        bitstream->write_bool("_player_data_identifier_and_machine_index_update_bit", player_data->flags.test(static_cast<e_player_data_update_bit>(1)));
        if (player_data->flags.test(static_cast<e_player_data_update_bit>(1)))
        {
            bitstream->write_raw_data("player-identifier", reinterpret_cast<s_game_results_player_data_layout const *>(&player_data->data)->player_identifier, 64);
            bitstream->write_raw_data("machine-identifier", reinterpret_cast<s_game_results_player_data_layout const *>(&player_data->data)->machine_identifier, 48);
        }

        bitstream->write_bool("_player_data_configuration_update_bit", player_data->flags.test(static_cast<e_player_data_update_bit>(2)));
        if (player_data->flags.test(static_cast<e_player_data_update_bit>(2)))
        {
            player_configuration_client_encode(
                bitstream,
                reinterpret_cast<s_player_configuration_from_client const *>(reinterpret_cast<s_game_results_player_data_layout const *>(&player_data->data)->configuration_data),
                static_cast<e_player_configuration_encoding_type>(0),
                player_data->configuration_from_client_flags);
            player_configuration_host_encode(
                bitstream,
                reinterpret_cast<s_player_configuration_from_host const *>(reinterpret_cast<s_game_results_player_data_layout const *>(&player_data->data)->configuration_data + 0xB8),
                static_cast<e_player_configuration_encoding_type>(0),
                player_data->configuration_from_host_flags);
        }

        bitstream->write_bool("_player_data_voluntary_mute_mask_update_bit", player_data->flags.test(static_cast<e_player_data_update_bit>(3)));
        if (player_data->flags.test(static_cast<e_player_data_update_bit>(3)))
        {
            bitstream->write_flags("player-score", reinterpret_cast<s_game_results_player_data_layout const *>(&player_data->data)->voluntary_mute_mask);
        }

        bitstream->write_bool("_player_data_score_update_bit", player_data->flags.test(static_cast<e_player_data_update_bit>(4)));
        if (player_data->flags.test(static_cast<e_player_data_update_bit>(4)))
        {
            bitstream->write_raw_data("player-score", &reinterpret_cast<s_game_results_player_data_layout const *>(&player_data->data)->score, 16);
        }

        bitstream->write_raw_data("ticks_played", &reinterpret_cast<s_game_results_player_data_layout const *>(&player_data->data)->ticks_played, 32);
    }
}

static void game_results_decode_player_data(c_bitstream * bitstream, s_game_results_player_data_update * player_data)
{
    assert_tag_debug_untracked_jul_11_2011(5677, bitstream);
    assert_tag_debug_untracked_jul_11_2011(5678, player_data);

    if (bitstream->read_bool("_player_data_exists_and_standing_update_bit"))
    {
        player_data->flags.set(static_cast<e_player_data_update_bit>(0), true);
        reinterpret_cast<s_game_results_player_data_layout *>(&player_data->data)->exists = bitstream->read_bool("player-exists");
        reinterpret_cast<s_game_results_player_data_layout *>(&player_data->data)->standing = bitstream->read_index<16>("player-standing");

        if (bitstream->read_bool("_player_data_identifier_and_machine_index_update_bit"))
        {
            player_data->flags.set(static_cast<e_player_data_update_bit>(1), true);
            bitstream->read_raw_data("player-identifier", reinterpret_cast<s_game_results_player_data_layout *>(&player_data->data)->player_identifier, 64);
            bitstream->read_raw_data("machine-identifier", reinterpret_cast<s_game_results_player_data_layout *>(&player_data->data)->machine_identifier, 48);
        }

        if (bitstream->read_bool("_player_data_configuration_update_bit"))
        {
            player_data->flags.set(static_cast<e_player_data_update_bit>(2), true);
            player_configuration_client_decode(
                bitstream,
                reinterpret_cast<s_player_configuration_from_client *>(reinterpret_cast<s_game_results_player_data_layout *>(&player_data->data)->configuration_data),
                static_cast<e_player_configuration_encoding_type>(0),
                &player_data->configuration_from_client_flags);
            player_configuration_host_decode(
                bitstream,
                reinterpret_cast<s_player_configuration_from_host *>(reinterpret_cast<s_game_results_player_data_layout *>(&player_data->data)->configuration_data + 0xB8),
                static_cast<e_player_configuration_encoding_type>(0),
                &player_data->configuration_from_host_flags);
        }

        if (bitstream->read_bool("_player_data_voluntary_mute_mask_update_bit"))
        {
            player_data->flags.set(static_cast<e_player_data_update_bit>(3), true);
            bitstream->read_flags("player-score", &reinterpret_cast<s_game_results_player_data_layout *>(&player_data->data)->voluntary_mute_mask);
        }

        if (bitstream->read_bool("_player_data_score_update_bit"))
        {
            player_data->flags.set(static_cast<e_player_data_update_bit>(4), true);
            bitstream->read_raw_data("player-score", &reinterpret_cast<s_game_results_player_data_layout *>(&player_data->data)->score, 16);
        }

        bitstream->read_raw_data("ticks_played", &reinterpret_cast<s_game_results_player_data_layout *>(&player_data->data)->ticks_played, 32);
    }
}

void game_results_incremental_update_encode(c_bitstream * packet, s_game_results_incremental_update const * update)
{
    packet->push_structure("game-result-update", -1, 0);
    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 0);
    packet->write_bool("started", reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->started);
    if (reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->started)
    {
        packet->write_raw_data("start-time", &reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->start_time, 64);
    }
    packet->write_bool("finished", reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->finished);
    if (reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->finished)
    {
        packet->write_raw_data("finish-time", &reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->finish_time, 64);
    }
    packet->write_bool("finalized", update->finalized);

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 1);
    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        s_game_results_player_data_update const * player_update = &update->players[player_index];
        game_results_encode_player_data(packet, player_update);
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 2);
    for (e_multiplayer_team team_index = static_cast<e_multiplayer_team>(0); team_index < 16u; team_index++)
    {
        s_game_results_team_data_update const * team_update = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->teams[team_index];
        packet->write_bool("team-valid", team_update->valid);
        if (team_update->valid)
        {
            packet->write_bool("team-data-valid", team_update->data_valid);
            if (team_update->data_valid)
            {
                packet->write_raw_data("team-data", &team_update->exists, 32);
            }
            else
            {
                packet->write_bool("team-exists", team_update->exists);
                packet->write_integer("team-standing", team_update->standing + 1, 5);
                packet->write_signed_integer("team-score", team_update->score, 16);
            }
        }
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 3);
    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        s_game_results_player_statistics_update_layout const * player_stats = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->player_statistics[player_index];
        packet->write_bool("player-valid", player_stats->valid);
        if (player_stats->valid)
        {
            packet->write_bool("player-statistics-valid", player_stats->statistics_valid);
            if (player_stats->statistics_valid)
            {
                game_results_statistics_encode(packet, player_stats->statistics, 19, get_game_results_statistic_definition, NULL);
            }

            packet->write_bool("reward_statistics_valid", player_stats->reward_statistics_valid);
            if (player_stats->reward_statistics_valid)
            {
                game_results_statistics_encode(packet, player_stats->reward_statistics, 142, get_game_results_reward_statistic_definition, NULL);
            }

            packet->write_bool("player-medals-valid", player_stats->medals_valid);
            if (player_stats->medals_valid)
            {
                game_results_statistics_encode(packet, player_stats->medals, 128, get_medal_statistic_definition, NULL);
            }

            packet->write_bool("player-incidents-valid", player_stats->incidents_valid);
            if (player_stats->incidents_valid)
            {
                game_results_statistics_encode(packet, player_stats->incidents, 50, get_incident_statistic_definition, NULL);
            }

            packet->write_bool("player-achievements-valid", player_stats->achievements_valid);
            if (player_stats->achievements_valid)
            {
                c_flags<long, unsigned long, 32> block_flags = bit_block_flags_build(player_stats->achievements, 256, 8);
                bit_block_flags_encode(packet, block_flags, 256, 8);
            }

            {
                c_big_flags<82> damage_valid_flags;
                {
                    c_flags<long, unsigned long, 32> damage_block_flags;
                    for (long damage_index = 0; damage_index < 82; damage_index++)
                    {
                        damage_valid_flags.set(damage_index, player_stats->damage_statistics[damage_index].valid);
                    }
                    damage_block_flags = bit_block_flags_build(damage_valid_flags, 82, 8);
                    bit_block_flags_encode(packet, damage_block_flags, 82, 8);
                    for (long damage_index = 0; damage_index < 82; )
                    {
                        if (!bit_block_flags_test(damage_index, damage_block_flags, 8))
                        {
                            damage_index += 8;
                            continue;
                        }
                        for (long sub = 0; sub < 8 && damage_index < 82; damage_index++, sub++)
                        {
                            packet->write_bool("player-damage", player_stats->damage_statistics[damage_index].valid);
                            if (player_stats->damage_statistics[damage_index].valid)
                            {
                                game_results_statistics_encode(packet, player_stats->damage_statistics[damage_index].statistics, 5, get_game_results_damage_statistic_definitions, NULL);
                            }
                        }
                    }
                }
            }

            game_results_statistics_encode<6>(packet, &player_stats->griefing_statistics, get_game_results_griefing_statistic_definition, NULL);
        }
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 4);
    for (long subject_index = 0; subject_index < k_maximum_players; subject_index++)
    {
        bool any_valid = false;
        for (long reference_index = 0; reference_index < k_maximum_players; reference_index++)
        {
            s_game_results_player_vs_player_statistics_update const * pvp_update = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->player_vs_player[subject_index][reference_index];
            if (pvp_update->valid)
            {
                any_valid = true;
                break;
            }
        }
        packet->write_bool("player-vs-player-any-valid", any_valid);
        if (any_valid)
        {
            for (long reference_index = 0; reference_index < k_maximum_players; reference_index++)
            {
                s_game_results_player_vs_player_statistics_update const * pvp_update = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->player_vs_player[subject_index][reference_index];
                packet->write_bool("player-vs-player-valid", pvp_update->valid);
                if (pvp_update->valid)
                {
                    game_results_statistics_encode(packet, pvp_update->statistics, 2, get_game_results_player_vs_player_statistic_definition, NULL);
                }
            }
        }
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 5);
    for (long team_index = 0; team_index < 16; team_index++)
    {
        s_game_results_team_statistics_update const * team_stats = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->team_statistics[team_index];
        packet->write_bool("team-valid", team_stats->valid);
        if (team_stats->valid)
        {
            game_results_statistics_encode(packet, team_stats->statistics, 19, get_game_results_statistic_definition, NULL);
        }
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 6);
    for (long machine_index = 0; machine_index < 16; machine_index++)
    {
        s_game_results_machine_data_update_layout const * machine_update = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->machines[machine_index];
        c_flags<e_machine_data_update_bit, unsigned char, k_machine_data_update_bit_count> machine_flags = machine_update->flags;
        packet->write_bool("machine-valid", !machine_flags.is_clear());
        if (!machine_update->flags.is_clear())
        {
            packet->write_bool("_machine_data_identifier_update_bit", machine_flags.test(static_cast<e_machine_data_update_bit>(0)));
            if (machine_flags.test(static_cast<e_machine_data_update_bit>(0)))
            {
                packet->write_raw_data("machine-identifier", machine_update->data.identifier, 48);
            }

            packet->write_bool("_machine_data_flags_update_bit", machine_flags.test(static_cast<e_machine_data_update_bit>(1)));
            if (machine_flags.test(static_cast<e_machine_data_update_bit>(1)))
            {
                packet->write_bool("machine-exists", machine_update->data.exists);
                packet->write_bool("machine-connected", machine_update->data.connected);
                packet->write_bool("machine-initial-host", machine_update->data.initial_host);
                packet->write_bool("machine-host", machine_update->data.host);
                packet->write_enum("machine-leave-reason", machine_update->data.leave_reason);
            }

            for (long bandwidth_index = 0; bandwidth_index < 5; bandwidth_index++)
            {
                e_machine_data_update_bit bit = static_cast<e_machine_data_update_bit>(bandwidth_index + 2);
                packet->write_bool("bandwidth_event_update_bit", machine_flags.test(bit));
                if (machine_flags.test(bit))
                {
                    packet->write_raw_data("bandwidth event update", &machine_update->data.bandwidth_events[bandwidth_index], 8);
                }
            }
        }
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 7);
    reinterpret_cast<s_game_results_incremental_update_layout const *>(update)->game_engine_snapshot.encode(packet);
    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, 255);
    packet->pop_structure("game-result-update", -1);
}

bool game_results_incremental_update_decode(c_bitstream * packet, s_game_results_incremental_update * update)
{
    bool success = true;
    memset(update, 0, sizeof(*update));
    packet->push_structure("game-result-update", -1, 0);
    reinterpret_cast<s_game_results_incremental_update_layout *>(update)->started = packet->read_bool("started");
    if (reinterpret_cast<s_game_results_incremental_update_layout *>(update)->started)
    {
        packet->read_raw_data("start-time", &reinterpret_cast<s_game_results_incremental_update_layout *>(update)->start_time, 64);
    }
    reinterpret_cast<s_game_results_incremental_update_layout *>(update)->finished = packet->read_bool("finished");
    if (reinterpret_cast<s_game_results_incremental_update_layout *>(update)->finished)
    {
        packet->read_raw_data("finish-time", &reinterpret_cast<s_game_results_incremental_update_layout *>(update)->finish_time, 64);
    }
    update->finalized = packet->read_bool("finalized");

    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        s_game_results_player_data_update * player_update = &update->players[player_index];
        game_results_decode_player_data(packet, player_update);
    }

    for (long team_index = 0; team_index < 16; team_index++)
    {
        s_game_results_team_data_update * team_update = &reinterpret_cast<s_game_results_incremental_update_layout *>(update)->teams[team_index];
        team_update->valid = packet->read_bool("team-valid");
        if (team_update->valid)
        {
            team_update->data_valid = packet->read_bool("team-data-valid");
            if (team_update->data_valid)
            {
                packet->read_raw_data("team-data", &team_update->exists, 32);
            }
            else
            {
                team_update->exists = packet->read_bool("team-exists");
                team_update->standing = static_cast<char>(packet->read_integer("team-standing", 5) - 1);
                team_update->score = static_cast<short>(packet->read_signed_integer("team-score", 16));
            }
        }
    }

    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        s_game_results_player_statistics_update_layout * player_stats = &reinterpret_cast<s_game_results_incremental_update_layout *>(update)->player_statistics[player_index];
        player_stats->valid = packet->read_bool("player-valid");
        if (player_stats->valid)
        {
            player_stats->statistics_valid = packet->read_bool("player-statistics-valid");
            if (player_stats->statistics_valid)
            {
                success = success && game_results_statistics_decode(packet, player_stats->statistics, 19, get_game_results_statistic_definition, NULL);
            }

            player_stats->reward_statistics_valid = packet->read_bool("reward_statistics_valid");
            if (player_stats->reward_statistics_valid)
            {
                success = success && game_results_statistics_decode(packet, player_stats->reward_statistics, 142, get_game_results_reward_statistic_definition, NULL);
            }

            player_stats->medals_valid = packet->read_bool("player-medals-valid");
            if (player_stats->medals_valid)
            {
                success = success && game_results_statistics_decode(packet, player_stats->medals, 128, get_medal_statistic_definition, NULL);
            }

            player_stats->incidents_valid = packet->read_bool("player-incidents-valid");
            if (player_stats->incidents_valid)
            {
                success = success && game_results_statistics_decode(packet, player_stats->incidents, 50, get_incident_statistic_definition, NULL);
            }

            player_stats->achievements_valid = packet->read_bool("player-achievements-valid");
            if (player_stats->achievements_valid)
            {
                c_flags<long, unsigned long, 32> block_flags = bit_block_flags_decode(packet, 256, 8);
                for (long achievement_index = 0; achievement_index < 256; achievement_index++)
                {
                    player_stats->achievements.set(achievement_index, bit_block_flags_test(achievement_index, block_flags, 8));
                }
            }

            {
                c_flags<long, unsigned long, 32> damage_block_flags = bit_block_flags_decode(packet, 82, 8);
                for (long damage_index = 0; damage_index < 82; )
                {
                    if (!bit_block_flags_test(damage_index, damage_block_flags, 8))
                    {
                        damage_index += 8;
                        continue;
                    }
                    for (long sub = 0; sub < 8 && damage_index < 82; damage_index++, sub++)
                    {
                        player_stats->damage_statistics[damage_index].valid = packet->read_bool("player-damage");
                        if (player_stats->damage_statistics[damage_index].valid)
                        {
                            success = success && game_results_statistics_decode(packet, player_stats->damage_statistics[damage_index].statistics, 5, get_game_results_damage_statistic_definitions, NULL);
                        }
                    }
                }
            }

            success = success && game_results_statistics_decode<6>(packet, &player_stats->griefing_statistics, get_game_results_griefing_statistic_definition, NULL);
        }
    }

    for (long subject_index = 0; subject_index < k_maximum_players; subject_index++)
    {
        bool any_valid = packet->read_bool("player-vs-player-any-valid");
        if (any_valid)
        {
            for (long reference_index = 0; reference_index < k_maximum_players; reference_index++)
            {
                s_game_results_player_vs_player_statistics_update * pvp_update = &reinterpret_cast<s_game_results_incremental_update_layout *>(update)->player_vs_player[subject_index][reference_index];
                pvp_update->valid = packet->read_bool("player-vs-player-valid");
                if (pvp_update->valid)
                {
                    success = success && game_results_statistics_decode(packet, pvp_update->statistics, 2, get_game_results_player_vs_player_statistic_definition, NULL);
                }
            }
        }
    }

    for (long team_index = 0; team_index < 16; team_index++)
    {
        s_game_results_team_statistics_update * team_stats = &reinterpret_cast<s_game_results_incremental_update_layout *>(update)->team_statistics[team_index];
        team_stats->valid = packet->read_bool("team-valid");
        if (team_stats->valid)
        {
            success = success && game_results_statistics_decode(packet, team_stats->statistics, 19, get_game_results_statistic_definition, NULL);
        }
    }

    for (long machine_index = 0; machine_index < 16; machine_index++)
    {
        s_game_results_machine_data_update_layout * machine_update = &reinterpret_cast<s_game_results_incremental_update_layout *>(update)->machines[machine_index];
        if (packet->read_bool("machine-valid"))
        {
            if (packet->read_bool("_machine_data_identifier_update_bit"))
            {
                machine_update->flags.set(static_cast<e_machine_data_update_bit>(0), true);
                packet->read_raw_data("machine-identifier", machine_update->data.identifier, 48);
            }

            if (packet->read_bool("_machine_data_flags_update_bit"))
            {
                machine_update->flags.set(static_cast<e_machine_data_update_bit>(1), true);
                machine_update->data.exists = packet->read_bool("machine-exists");
                machine_update->data.connected = packet->read_bool("machine-connected");
                machine_update->data.initial_host = packet->read_bool("machine-initial-host");
                machine_update->data.host = packet->read_bool("machine-host");
                packet->read_enum("machine-leave-reason", &machine_update->data.leave_reason);
            }

            for (long bandwidth_index = 0; bandwidth_index < 5; bandwidth_index++)
            {
                e_machine_data_update_bit bit = static_cast<e_machine_data_update_bit>(bandwidth_index + 2);
                if (packet->read_bool("bandwidth_event_update_bit"))
                {
                    machine_update->flags.set(bit, true);
                    packet->read_raw_data("bandwidth event update", &machine_update->data.bandwidth_events[bandwidth_index], 8);
                }
            }
        }
    }

    reinterpret_cast<s_game_results_incremental_update_layout *>(update)->game_engine_snapshot.decode(packet);
    packet->pop_structure("game-result-update", -1);
    success = success && !packet->error_occurred();
    return success;
}

bool game_results_calculate_incremental_update(s_game_results_incremental const * previous_state, s_game_results_incremental_update * incremental_update)
{
    c_game_results * game_results = &g_current_game_results;
    bool has_changes = false;

    assert_tag_debug_untracked_jul_11_2011(4254, previous_state);
    assert_tag_debug_untracked_jul_11_2011(4255, incremental_update);
    assert_tag_debug_untracked_jul_11_2011(4256, struct_is_zeroed(incremental_update));

    reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->started = game_results->has_stats;
    if (reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->started)
    {
        reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->start_time = game_results->start_time;
    }
    reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->finished = game_results->valid_for_user_interface;
    if (reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->finished)
    {
        reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->finish_time = game_results->finish_time;
    }
    reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->finalized = game_results->finalized;

    if (reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->started != reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->started ||
        reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->start_time != reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->start_time ||
        reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->finished != reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->finished ||
        reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->finish_time != reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->finish_time ||
        reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->finalized != reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->finalized)
    {
        has_changes = true;
    }

    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        s_game_results_player_data_update * player_update = &reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->players[player_index];
        s_game_results_player_data_layout const * current_player = reinterpret_cast<s_game_results_player_data_layout const *>(&game_results->players[player_index]);
        s_game_results_player_data_layout const * previous_player = reinterpret_cast<s_game_results_player_data_layout const *>(&reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->players[player_index]);

        if (memcmp(current_player, previous_player, sizeof(*current_player)) != 0)
        {
            s_game_results_player_data temp_player;
            player_update->flags.set(static_cast<e_player_data_update_bit>(0), true);
            reinterpret_cast<s_game_results_player_data_layout *>(&player_update->data)->exists = current_player->exists;
            reinterpret_cast<s_game_results_player_data_layout *>(&player_update->data)->standing = current_player->standing;

            temp_player = *reinterpret_cast<s_game_results_player_data const *>(previous_player);
            reinterpret_cast<s_game_results_player_data_layout *>(&temp_player)->exists = current_player->exists;
            reinterpret_cast<s_game_results_player_data_layout *>(&temp_player)->standing = current_player->standing;

            if (memcmp(reinterpret_cast<s_game_results_player_data_layout *>(&temp_player)->player_identifier, current_player->player_identifier, 8) != 0 ||
                memcmp(reinterpret_cast<s_game_results_player_data_layout *>(&temp_player)->machine_identifier, current_player->machine_identifier, 6) != 0)
            {
                player_update->flags.set(static_cast<e_player_data_update_bit>(1), true);
            }

            if (memcmp(reinterpret_cast<s_game_results_player_data_layout *>(&temp_player)->configuration_data, current_player->configuration_data, sizeof(reinterpret_cast<s_game_results_player_data_layout *>(&temp_player)->configuration_data)) != 0)
            {
                player_update->flags.set(static_cast<e_player_data_update_bit>(2), true);
                player_update->configuration_from_client_flags = player_configuration_client_build_update_flags(
                    reinterpret_cast<s_player_configuration_from_client const *>(current_player->configuration_data),
                    reinterpret_cast<s_player_configuration_from_client const *>(reinterpret_cast<s_game_results_player_data_layout *>(&temp_player)->configuration_data));
                player_update->configuration_from_host_flags = player_configuration_host_build_update_flags(
                    &reinterpret_cast<s_player_configuration const *>(current_player->configuration_data)->host,
                    &reinterpret_cast<s_player_configuration const *>(temp_player.configuration_data)->host);
            }

            if (reinterpret_cast<s_game_results_player_data_layout *>(&temp_player)->voluntary_mute_mask != current_player->voluntary_mute_mask)
            {
                player_update->flags.set(static_cast<e_player_data_update_bit>(3), true);
            }

            if (static_cast<unsigned long>(static_cast<unsigned short>(reinterpret_cast<s_game_results_player_data_layout *>(&temp_player)->score)) != static_cast<unsigned long>(static_cast<unsigned short>(current_player->score)))
            {
                player_update->flags.set(static_cast<e_player_data_update_bit>(4), true);
            }

            reinterpret_cast<s_game_results_player_data_layout *>(&player_update->data)->ticks_played = current_player->ticks_played;

            if (player_update->flags.test_range(static_cast<e_player_data_update_bit>(1), static_cast<e_player_data_update_bit>(5)))
            {
                player_update->data = *reinterpret_cast<s_game_results_player_data const *>(current_player);
            }
            has_changes = true;
        }
    }

    for (long team_index = 0; team_index < 16; team_index++)
    {
        s_game_results_team_data_update * team_update = &reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->teams[team_index];
        c_game_results::s_game_results_team_data const * team_data = &game_results->teams[team_index];
        c_game_results::s_game_results_team_data const * previous_team_data = &reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->teams[team_index];
        if (memcmp(team_data, previous_team_data, sizeof(*team_data)) != 0)
        {
            team_update->valid = true;
            team_update->exists = team_data->exists;
            team_update->standing = team_data->standing;
            team_update->score = team_data->score;
            c_game_results::s_game_results_team_data temp_team = *previous_team_data;
            temp_team.exists = team_data->exists;
            temp_team.standing = team_data->standing;
            temp_team.score = team_data->score;
            if (memcmp(&temp_team, team_data, sizeof(temp_team)) != 0)
            {
                *reinterpret_cast<c_game_results::s_game_results_team_data *>(&team_update->exists) = *team_data;
                team_update->data_valid = true;
            }
            has_changes = true;
        }
    }

    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        bool player_changed = false;

        game_results_calculate_incremental_statistics_update(reinterpret_cast<s_game_results_player_statistics_layout const *>(&game_results->player_statistics[player_index])->statistics, reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->player_statistics[player_index].statistics, 19, &reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].statistics_valid, reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].statistics, 19);
        player_changed |= reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].statistics_valid;

        game_results_calculate_incremental_statistics_update(reinterpret_cast<s_game_results_player_statistics_layout const *>(&game_results->player_statistics[player_index])->reward_statistics.m_elements, reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->player_statistics[player_index].reward_statistics.m_elements, 142, &reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].reward_statistics_valid, reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].reward_statistics, 142);
        player_changed |= reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].reward_statistics_valid;

        game_results_calculate_incremental_statistics_update(reinterpret_cast<s_game_results_player_statistics_layout const *>(&game_results->player_statistics[player_index])->medals, reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->player_statistics[player_index].medals, 128, &reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].medals_valid, reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].medals, 128);
        player_changed |= reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].medals_valid;

        if (reinterpret_cast<s_game_results_player_statistics_layout const *>(&game_results->player_statistics[player_index])->achievements != reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->player_statistics[player_index].achievements)
        {
            reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].achievements = reinterpret_cast<s_game_results_player_statistics_layout const *>(&game_results->player_statistics[player_index])->achievements;
            reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].achievements_valid = true;
            player_changed = true;
        }

        for (long damage_index = 0; damage_index < 82; damage_index++)
        {
            vassert_tag_debug_untracked_jul_11_2011(4408, static_cast<unsigned long>(damage_index) < 82, "damage_index<NUMBEROF(game_results->statistics.player[absolute_player_index].damage)");
            vassert_tag_debug_untracked_jul_11_2011(4409, static_cast<unsigned long>(damage_index) < 82, "damage_index<NUMBEROF(incremental_update->statistics.players[absolute_player_index].damage)");
            game_results_calculate_incremental_statistics_update(
                reinterpret_cast<s_game_results_player_statistics_layout const *>(&game_results->player_statistics[player_index])->damage_statistics[damage_index].stats + 1,
                reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->player_statistics[player_index].damage_statistics[damage_index].stats + 1,
                5,
                &reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].damage_statistics[damage_index].valid,
                reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].damage_statistics[damage_index].statistics,
                5);
            player_changed |= reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].damage_statistics[damage_index].valid;
        }

        game_results_calculate_incremental_statistics_update<6>(&reinterpret_cast<s_game_results_player_statistics_layout const *>(&game_results->player_statistics[player_index])->griefing_statistics, &reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->player_statistics[player_index].griefing_statistics, &reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].griefing_statistics);
        player_changed |= !reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].griefing_statistics.flags.is_clear();

        reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_statistics[player_index].valid = player_changed;
        has_changes |= player_changed;
    }

    for (long subject_index = 0; subject_index < k_maximum_players; subject_index++)
    {
        for (long reference_index = 0; reference_index < k_maximum_players; reference_index++)
        {
            game_results_calculate_incremental_statistics_update(
                game_results->player_vs_player[subject_index][reference_index],
                reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->player_vs_player[subject_index][reference_index],
                2,
                &reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_vs_player[subject_index][reference_index].valid,
                reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_vs_player[subject_index][reference_index].statistics,
                2);
            has_changes |= reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->player_vs_player[subject_index][reference_index].valid;
        }
    }

    for (long team_index = 0; team_index < 16; team_index++)
    {
        game_results_calculate_incremental_statistics_update(
            game_results->team_statistics[team_index].statistics,
            reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->team_statistics[team_index].statistics,
            19,
            &reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->team_statistics[team_index].valid,
            reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->team_statistics[team_index].statistics,
            19);
        has_changes |= reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->team_statistics[team_index].valid;
    }

    for (long machine_index = 0; machine_index < 16; machine_index++)
    {
        s_game_results_machine_data_update_layout * machine_update = &reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->machines[machine_index];
        s_game_results_machine_data_layout const * machine_data = reinterpret_cast<s_game_results_machine_data_layout const *>(&game_results->machines[machine_index]);
        s_game_results_machine_data_layout const * previous_machine_data = &reinterpret_cast<s_game_results_incremental_layout const *>(previous_state)->machines[machine_index];

        if (memcmp(machine_data->identifier, previous_machine_data->identifier, 6) != 0)
        {
            machine_update->flags.set(static_cast<e_machine_data_update_bit>(0), true);
        }
        if (machine_data->exists != previous_machine_data->exists ||
            machine_data->connected != previous_machine_data->connected ||
            machine_data->host != previous_machine_data->host ||
            machine_data->initial_host != previous_machine_data->initial_host ||
            machine_data->leave_reason != previous_machine_data->leave_reason)
        {
            machine_update->flags.set(static_cast<e_machine_data_update_bit>(1), true);
        }
        for (long bandwidth_index = 0; bandwidth_index < 5; bandwidth_index++)
        {
            if (machine_data->bandwidth_events[bandwidth_index] != previous_machine_data->bandwidth_events[bandwidth_index])
            {
                machine_update->flags.set(static_cast<e_machine_data_update_bit>(bandwidth_index + 2), true);
            }
        }
        if (!machine_update->flags.is_clear())
        {
            machine_update->data = *machine_data;
            has_changes = true;
        }
    }

    reinterpret_cast<s_game_results_incremental_update_layout *>(incremental_update)->game_engine_snapshot = g_current_game_results.game_engine_snapshot;
    return has_changes;
}

void game_results_apply_incremental_update(s_game_results_incremental * incremental_raw, s_game_results_incremental_update const * update_raw)
{

    reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->started = reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->started;
    if (reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->started)
    {
        reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->start_time = reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->start_time;
    }
    reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->finished = reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->finished;
    if (reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->finished)
    {
        reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->finish_time = reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->finish_time;
    }
    reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->finalized = reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->finalized;

    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        s_game_results_player_data_update const * player_update = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->players[player_index];
        s_game_results_player_data_layout * current_player = reinterpret_cast<s_game_results_player_data_layout *>(&reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->players[player_index]);
        if (player_update->flags.test(static_cast<e_player_data_update_bit>(0)))
        {
            current_player->exists = reinterpret_cast<s_game_results_player_data_layout const *>(&player_update->data)->exists;
            current_player->standing = reinterpret_cast<s_game_results_player_data_layout const *>(&player_update->data)->standing;
            if (player_update->flags.test(static_cast<e_player_data_update_bit>(1)))
            {
                *reinterpret_cast<s_player_identifier *>(current_player->player_identifier) = *reinterpret_cast<s_player_identifier const *>(reinterpret_cast<s_game_results_player_data_layout const *>(&player_update->data)->player_identifier);
                *reinterpret_cast<s_machine_identifier *>(current_player->machine_identifier) = *reinterpret_cast<s_machine_identifier const *>(reinterpret_cast<s_game_results_player_data_layout const *>(&player_update->data)->machine_identifier);
            }
            if (player_update->flags.test(static_cast<e_player_data_update_bit>(2)))
            {
                game_results_apply_player_configuration_update(reinterpret_cast<s_game_results_player_data *>(current_player), player_update);
            }
            if (player_update->flags.test(static_cast<e_player_data_update_bit>(3)))
            {
                current_player->voluntary_mute_mask = reinterpret_cast<s_game_results_player_data_layout const *>(&player_update->data)->voluntary_mute_mask;
            }
            if (player_update->flags.test(static_cast<e_player_data_update_bit>(4)))
            {
                current_player->score = reinterpret_cast<s_game_results_player_data_layout const *>(&player_update->data)->score;
            }
            current_player->ticks_played = reinterpret_cast<s_game_results_player_data_layout const *>(&player_update->data)->ticks_played;
        }
    }

    for (long team_index = 0; team_index < 16; team_index++)
    {
        s_game_results_team_data_update const * team_update = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->teams[team_index];
        c_game_results::s_game_results_team_data * team_data = &reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->teams[team_index];
        if (team_update->valid)
        {
            team_data->exists = team_update->exists;
            team_data->standing = team_update->standing;
            team_data->score = team_update->score;
            if (team_update->data_valid)
            {
                *team_data = *reinterpret_cast<c_game_results::s_game_results_team_data const *>(&team_update->exists);
            }
        }
    }

    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        s_game_results_player_statistics_update_layout const * player_update = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->player_statistics[player_index];
        if (player_update->valid)
        {
            if (player_update->statistics_valid)
            {
                game_results_apply_incremental_statistics_update(player_update->statistics, 19, reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->player_statistics[player_index].statistics, 19);
            }
            if (player_update->reward_statistics_valid)
            {
                game_results_apply_incremental_statistics_update(player_update->reward_statistics, 142, reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->player_statistics[player_index].reward_statistics.m_elements, 142);
            }
            if (player_update->medals_valid)
            {
                game_results_apply_incremental_statistics_update(player_update->medals, 128, reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->player_statistics[player_index].medals, 128);
            }
            if (player_update->achievements_valid)
            {
                reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->player_statistics[player_index].achievements = player_update->achievements;
                game_results_respond_to_achievement_update(player_index, player_update->achievements);
            }
            for (long damage_index = 0; damage_index < 82; damage_index++)
            {
                if (player_update->damage_statistics[damage_index].valid)
                {
                    game_results_apply_incremental_statistics_update(player_update->damage_statistics[damage_index].statistics, 5, reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->player_statistics[player_index].damage_statistics[damage_index].stats + 1, 5);
                }
            }
            game_results_apply_incremental_statistics_update<6>(&player_update->griefing_statistics, &reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->player_statistics[player_index].griefing_statistics);
        }
    }

    for (long subject_index = 0; subject_index < k_maximum_players; subject_index++)
    {
        for (long reference_index = 0; reference_index < k_maximum_players; reference_index++)
        {
            s_game_results_player_vs_player_statistics_update const * pvp_update = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->player_vs_player[subject_index][reference_index];
            if (pvp_update->valid)
            {
                for (long statistic_index = 0; statistic_index < k_game_results_player_vs_player_statistic_count; statistic_index++)
                {
                    game_results_apply_incremental_statistics_update(pvp_update->statistics, 2, reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->player_vs_player[subject_index][reference_index], 2);
                }
            }
        }
    }

    for (long team_index = 0; team_index < 16; team_index++)
    {
        s_game_results_team_statistics_update const * team_update = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->team_statistics[team_index];
        if (team_update->valid)
        {
            game_results_apply_incremental_statistics_update(team_update->statistics, 19, reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->team_statistics[team_index].statistics, 19);
        }
    }

    for (long machine_index = 0; machine_index < 16; machine_index++)
    {
        s_game_results_machine_data_update_layout const * machine_update = &reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->machines[machine_index];
        s_game_results_machine_data_layout * machine_data = &reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->machines[machine_index];
        if (!machine_update->flags.is_clear())
        {
            if (machine_update->flags.test(static_cast<e_machine_data_update_bit>(0)))
            {
                *reinterpret_cast<s_machine_identifier *>(machine_data->identifier) = *reinterpret_cast<s_machine_identifier const *>(machine_update->data.identifier);
            }
            if (machine_update->flags.test(static_cast<e_machine_data_update_bit>(1)))
            {
                machine_data->exists = machine_update->data.exists;
                machine_data->connected = machine_update->data.connected;
                machine_data->initial_host = machine_update->data.initial_host;
                machine_data->host = machine_update->data.host;
                machine_data->leave_reason = machine_update->data.leave_reason;
            }
            for (long bandwidth_index = 0; bandwidth_index < 5; bandwidth_index++)
            {
                e_machine_data_update_bit update_bit = static_cast<e_machine_data_update_bit>(bandwidth_index + 2);
                if (machine_update->flags.test(update_bit))
                {
                    machine_data->bandwidth_events[bandwidth_index] = machine_update->data.bandwidth_events[bandwidth_index];
                }
            }
        }
    }

    reinterpret_cast<s_game_results_incremental_layout *>(incremental_raw)->game_engine_snapshot = reinterpret_cast<s_game_results_incremental_update_layout const *>(update_raw)->game_engine_snapshot;
}

void game_results_get_incremental(s_game_results_incremental * incremental_state)
{
    c_game_results const * game_results = &g_current_game_results;
    reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->started = game_results->has_stats;
    reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->start_time = game_results->start_time;
    reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->finished = game_results->valid_for_user_interface;
    reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->finish_time = game_results->finish_time;
    reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->finalized = game_results->finalized;
    memcpy(reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->players, reinterpret_cast<unsigned char const *>(game_results) + 0xFB08, sizeof(reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->players));
    *reinterpret_cast<s_game_results_statistics_copy_block *>(reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->player_statistics) = *reinterpret_cast<s_game_results_statistics_copy_block const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x110C8);
    memcpy(reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->teams, reinterpret_cast<unsigned char const *>(game_results) + 0x10F08, sizeof(reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->teams));
    memcpy(reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->machines, reinterpret_cast<unsigned char const *>(game_results) + 0x10F48, sizeof(reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->machines));
    reinterpret_cast<s_game_results_incremental_layout *>(incremental_state)->game_engine_snapshot = *reinterpret_cast<s_game_results_game_engine_snapshot const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x368E8);
}

void game_results_set_incremental(s_game_results_incremental const * incremental_state)
{
    c_game_results * game_results = &g_current_game_results;
    assert_tag_debug_untracked_jul_11_2011(3148, game_results_get_game_updating());
    if (!game_results->finalized)
    {
        game_results->has_stats = reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->started;
        game_results->start_time = reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->start_time;
        game_results->valid_for_user_interface = reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->finished;
        game_results->finish_time = reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->finish_time;
        memcpy(reinterpret_cast<unsigned char *>(game_results) + 0xFB08, reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->players, sizeof(reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->players));
        *reinterpret_cast<s_game_results_statistics_copy_block *>(reinterpret_cast<unsigned char *>(game_results) + 0x110C8) = *reinterpret_cast<s_game_results_statistics_copy_block const *>(reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->player_statistics);
        memcpy(reinterpret_cast<unsigned char *>(game_results) + 0x10F08, reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->teams, sizeof(reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->teams));
        memcpy(reinterpret_cast<unsigned char *>(game_results) + 0x10F48, reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->machines, sizeof(reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->machines));
        *reinterpret_cast<s_game_results_game_engine_snapshot *>(reinterpret_cast<unsigned char *>(game_results) + 0x368E8) = reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->game_engine_snapshot;
        if (reinterpret_cast<s_game_results_incremental_layout const *>(incremental_state)->finalized)
        {
            generate_event(_event_message, "networking:game:results: game_results_set_incremental(): called with the finalized results, finalizing game results");
            game_results_finalize();
        }
    }
    else
    {
        generate_event(_event_message, "networking:game:results: game_results_set_incremental(): called to set incremental when results are already finalized, ignoring incremental");
    }
}

bool c_game_results::validate(void) const
{
    bool valid = true;
    valid = valid && initialized;
    for (long player_index = 0; player_index < NUMBEROF(players); player_index++)
    {
        s_game_results_player_data_layout const * player_data = reinterpret_cast<s_game_results_player_data_layout const *>(&players[player_index]);
        if (player_data->exists)
        {
            long machine_index = get_machine_index(reinterpret_cast<s_machine_identifier const *>(player_data->machine_identifier));
            if (machine_index != NONE)
            {
                valid = valid && machines[machine_index].exists;
            }
        }
    }
    {
        long host_count = 0;
        for (long machine_index = 0; machine_index < NUMBEROF(machines); machine_index++)
        {
            s_game_results_machine_data_layout const * machine_data = reinterpret_cast<s_game_results_machine_data_layout const *>(&machines[machine_index]);
            if (machine_data->exists && machine_data->host)
            {
                host_count++;
            }
        }
        valid = valid && (host_count <= 1);
    }
    return valid;
}

long c_game_results::get_first_unreferenced_machine_index(void)
{
    long result = NONE;
    unsigned long referenced_mask = 0;
    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        s_game_results_player_data_layout const * result_player_data = reinterpret_cast<s_game_results_player_data_layout const *>(&players[player_index]);
        player_datum const * player = static_cast<player_datum const *>(player_try_and_get_absolute(player_index));
        if (player)
        {
            long machine_index = NONE;
            assert_tag_debug_untracked_jul_11_2011(5013, result_player_data->exists);
            assert_tag_debug_untracked_jul_11_2011(5014, memcmp(&result_player_data->player_identifier, &player->player_identifier, sizeof(result_player_data->player_identifier))==0);
            machine_index = get_machine_index(reinterpret_cast<s_machine_identifier const *>(result_player_data->machine_identifier));
            if (machine_index != NONE)
            {
                SET_FLAG(referenced_mask, machine_index, true);
            }
        }
    }
    for (long machine_index = 0; machine_index < NUMBEROF(machines); machine_index++)
    {
        if ((referenced_mask & (1 << machine_index)) == 0)
        {
            result = machine_index;
            break;
        }
    }
    return result;
}

long c_game_results::add_machine(s_machine_identifier const * machine_identifier)
{
    long machine_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(5042, get_machine_index(machine_identifier)==NONE);
    for (long test_machine_index = 0; test_machine_index < NUMBEROF(machines); test_machine_index++)
    {
        if (!machines[test_machine_index].exists)
        {
            machine_index = test_machine_index;
            break;
        }
    }
    if (machine_index == NONE)
    {
        machine_index = get_first_unreferenced_machine_index();
    }
    if (machine_index != NONE)
    {
        memset(&machines[machine_index], 0, sizeof(machines[machine_index]));
        machines[machine_index].exists = true;
        *reinterpret_cast<s_machine_identifier *>(machines[machine_index].identifier) = *machine_identifier;
    }
    assert_tag_debug_untracked_jul_11_2011(5068, machine_index != NONE);
    return machine_index;
}

void game_results_notify_active_teams_changed(void)
{
    if (game_results_get_game_recording() && !game_results_get_game_finalized())
    {
        c_game_results * game_results = &g_current_game_results;
        assert_tag_debug_untracked_jul_11_2011(1745, game_results->validate());
        for (e_multiplayer_team team_index = static_cast<e_multiplayer_team>(0); team_index < 16; team_index++)
        {
            c_game_results::s_game_results_team_data * team = &GR_TEAMS[team_index];
            bool active = game_engine_is_team_ever_active(team_index);
            if (active && !team->exists)
            {
                team->exists = true;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(1764, game_results->validate());
    }
}

static long get_machine_data_index_from_identifier(s_machine_identifier const * machine_identifier)
{
    c_game_results * game_results = &g_current_game_results;
    long data_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(5355, game_results_get_game_recording());
    assert_tag_debug_untracked_jul_11_2011(5356, game_results->initialized);
    assert_tag_debug_untracked_jul_11_2011(5357, game_results->validate());
    for (long index = 0; index < 16; index++)
    {
        s_game_results_machine_data_layout const * machine = &reinterpret_cast<s_game_results_machine_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x10F48)[index];
        if (machine->exists && memcmp(machine_identifier, machine->identifier, 6) == 0)
        {
            data_index = index;
            break;
        }
    }
    return data_index;
}

void game_results_notify_only_machine_with_full_connectivity(s_machine_identifier const * machine_identifier)
{
    c_game_results * game_results = &g_current_game_results;
    if (game_results_get_game_recording())
    {
        assert_tag_debug_untracked_jul_11_2011(5418, game_results->initialized);
        assert_tag_debug_untracked_jul_11_2011(5419, game_results->validate());
        if (!game_results->finalized)
        {
            long machine_index = get_machine_data_index_from_identifier(machine_identifier);
            if (machine_index != NONE)
            {
                s_game_results_machine_data_layout * machine = &reinterpret_cast<s_game_results_machine_data_layout *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F48)[machine_index];
                generate_event(_event_message, "networking:game:results: marking machine %d as only host", machine_index);
                machine->only_host = true;
            }
        }
    }
}

void game_results_notify_machine_on_only_team_with_full_connectivity(s_machine_identifier const * machine_identifier)
{
    c_game_results * game_results = &g_current_game_results;
    if (game_results_get_game_recording())
    {
        assert_tag_debug_untracked_jul_11_2011(5445, game_results->initialized);
        assert_tag_debug_untracked_jul_11_2011(5446, game_results->validate());
        if (!game_results->finalized)
        {
            long machine_index = get_machine_data_index_from_identifier(machine_identifier);
            if (machine_index != NONE)
            {
                s_game_results_machine_data_layout * machine = &reinterpret_cast<s_game_results_machine_data_layout *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F48)[machine_index];
                generate_event(_event_message, "networking:game:results: marking machine %d as only host", machine_index);
                machine->only_team_with_full_connectivity = true;
            }
        }
    }
}

void game_results_get_visible_model_and_team(
    c_game_results const * game_results,
    e_multiplayer_team team,
    c_enum_no_init<e_player_model_choice, char, 0, k_player_model_choice_count> model,
    e_multiplayer_team * visible_team,
    c_enum_no_init<e_player_model_choice, char, 0, k_player_model_choice_count> * visible_model)
{
    assert_tag_debug_untracked_jul_11_2011(6970, game_results);
    c_game_variant const * game_variant = reinterpret_cast<c_game_variant const *>(game_results->game_variant_data);
    if (visible_team)
    {
        bool team_valid = game_variant && team != _multiplayer_team_none && game_engine_variant_has_teams(game_variant) && game_engine_variant_try_and_get_team_available(game_variant, team);
        *visible_team = team_valid ? team : _multiplayer_team_none;
    }
    if (visible_model)
    {
        e_multiplayer_team_designator designator = game_engine_variant_team_get_initial_designator(game_variant, team);
        e_player_character_type character_type = player_get_character_type(
            static_cast<e_game_mode>(game_results->game_mode),
            team,
            designator,
            model,
            game_results->is_matchmade_game,
            &game_results->matchmaking_options,
            game_variant);
        c_enum_no_init<e_player_model_choice, char, 0, k_player_model_choice_count> model_choice;
        switch (character_type)
        {
        case 0:
            model_choice = static_cast<e_player_model_choice>(0);
            break;
        case 1:
            model_choice = static_cast<e_player_model_choice>(1);
            break;
        default:
            model_choice = static_cast<e_player_model_choice>(0);
            vassert_tag_debug_untracked_jul_11_2011(7010, false, "unexpected");
            break;
        }
        *visible_model = model_choice;
    }
}

void game_results_notify_game_end_reason(e_game_results_game_end_reason reason)
{
    assert_tag_debug_untracked_jul_11_2011(7021, reason>_game_results_game_end_reason_none && reason<k_game_results_game_end_reason_count);
    if (game_results_get_game_recording())
    {
        c_game_results * game_results = &g_current_game_results;
        if (game_results->game_end_reason == _game_results_game_end_reason_none || reason < game_results->game_end_reason)
        {
            generate_event(_event_message, "networking:game:results: recorded end reason #%d", reason);
            game_results->end_reason = reason;
        }
        else if (reason > game_results->game_end_reason)
        {
            generate_event(_event_message, "networking:game:results: notified of low-priority end reason #%d less important than existing reason #%d", reason, *reinterpret_cast<unsigned char const *>(&game_results->game_end_reason));
        }
    }
    else
    {
        generate_event(_event_message, "networking:game:results: discarding end reason #%d (not recording)", reason);
    }
}

void game_results_statistic_increment(long player_absolute_index, e_multiplayer_team team_index, e_game_results_statistic statistic, long amount)
{
    vassert_tag_debug_untracked_jul_11_2011(1778, statistic>=0 && statistic<19, "statistic>=0 && statistic<k_game_results_statistic_count");
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        long minimum_value = g_game_results_statistic_definitions[statistic].minimum_value;
        long maximum_value = g_game_results_statistic_definitions[statistic].maximum_value;
        if (player_absolute_index != NONE && game_results_player_exists(player_absolute_index))
        {
            vassert_tag_debug_untracked_jul_11_2011(1789, VALID_INDEX(player_absolute_index, 16u), "VALID_INDEX(player_absolute_index, NUMBEROF(g_current_game_results.statistics.player))");
            vassert_tag_debug_untracked_jul_11_2011(1790, VALID_INDEX(statistic, 19u), "VALID_INDEX(statistic, NUMBEROF(g_current_game_results.statistics.player[player_absolute_index].statistics))");
            s_integer_statistic * integer_statistic = &GR_PLAYER_STATS[player_absolute_index].statistics[statistic];
            long new_value = PIN(integer_statistic->value + amount, minimum_value, maximum_value);
            if (integer_statistic->value != new_value)
            {
                integer_statistic->value = static_cast<unsigned short>(new_value);
                if (statistic >= _game_results_statistic_custom_first && statistic <= _game_results_statistic_custom_last)
                {
                    game_engine_scoring_update_leaders_make_dirty();
                }
            }
        }
        if (team_index >= 0 && team_index < 16u && game_results_team_exists(team_index))
        {
            vassert_tag_debug_untracked_jul_11_2011(1813, VALID_INDEX(statistic, 19u), "VALID_INDEX(statistic, NUMBEROF(g_current_game_results.statistics.team[team_index].statistics))");
            s_integer_statistic * integer_statistic = &GR_TEAM_STATS[team_index].statistics[statistic];
            long new_value = PIN(integer_statistic->value + amount, minimum_value, maximum_value);
            if (integer_statistic->value != new_value)
            {
                integer_statistic->value = static_cast<unsigned short>(new_value);
                if (statistic >= _game_results_statistic_custom_first && statistic <= _game_results_statistic_custom_last)
                {
                    game_engine_scoring_update_leaders_make_dirty();
                }
            }
        }
    }
}

void game_results_statistic_set(long player_absolute_index, e_multiplayer_team team_index, e_game_results_statistic statistic, long value)
{
    vassert_tag_debug_untracked_jul_11_2011(1842, statistic>=0 && statistic<19, "statistic>=0 && statistic<k_game_results_statistic_count");
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        long min_value = g_game_results_statistic_definitions[statistic].minimum_value;
        long max_val = g_game_results_statistic_definitions[statistic].maximum_value;
        long new_value = PIN(value, min_value, max_val);
        if (player_absolute_index != NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(1851, game_results_player_exists(player_absolute_index));
            vassert_tag_debug_untracked_jul_11_2011(1852, statistic>=0&&statistic<19u, "statistic>=0&&statistic<NUMBEROF(g_current_game_results.statistics.player[player_absolute_index].statistics)");
            vassert_tag_debug_untracked_jul_11_2011(1853, player_absolute_index>=0&&player_absolute_index<16u, "player_absolute_index>=0&&player_absolute_index<NUMBEROF(g_current_game_results.statistics.player)");
            s_integer_statistic * statistic_value = &GR_PLAYER_STATS[player_absolute_index].statistics[statistic];
            if (statistic_value->value != new_value)
            {
                statistic_value->value = static_cast<unsigned short>(new_value);
                if (statistic != 14)
                {
                    game_engine_scoring_update_leaders_make_dirty();
                }
            }
        }
        if (team_index >= 0 && team_index < 16u && game_results_team_exists(team_index))
        {
            vassert_tag_debug_untracked_jul_11_2011(1874, VALID_INDEX(statistic, 19u), "VALID_INDEX(statistic, NUMBEROF(g_current_game_results.statistics.team[team_index].statistics))");
            s_integer_statistic * statistic_value = &GR_TEAM_STATS[team_index].statistics[statistic];
            if (statistic_value->value != new_value)
            {
                statistic_value->value = static_cast<unsigned short>(new_value);
                if (statistic != 14)
                {
                    game_engine_scoring_update_leaders_make_dirty();
                }
            }
        }
    }
}

long game_results_statistic_get_direct(long player_absolute_index, e_multiplayer_team team_index, e_game_results_statistic statistic)
{
    c_game_results * game_results = &g_current_game_results;
    long result = NONE;
    assert_tag_debug_untracked_jul_11_2011(1904, game_results->initialized);
    vassert_tag_debug_untracked_jul_11_2011(1906, statistic>=0 && statistic<19, "statistic>=0 && statistic<k_game_results_statistic_count");
    vassert_tag_debug_untracked_jul_11_2011(1909, player_absolute_index==NONE || team_index==_multiplayer_team_none, "player_absolute_index==NONE || team_index==k_multiplayer_team_none");
    if (player_absolute_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(1913, game_results_player_exists(player_absolute_index));
        vassert_tag_debug_untracked_jul_11_2011(1914, statistic>=0&&statistic<19u, "statistic>=0&&statistic<NUMBEROF(game_results->statistics.player[player_absolute_index].statistics)");
        vassert_tag_debug_untracked_jul_11_2011(1915, player_absolute_index>=0&&player_absolute_index<16u, "player_absolute_index>=0&&player_absolute_index<NUMBEROF(game_results->statistics.player)");
        result = reinterpret_cast<s_game_results_player_statistics_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x110C8)[player_absolute_index].statistics[statistic].value;
    }
    if (team_index != _multiplayer_team_none)
    {
        assert_tag_debug_untracked_jul_11_2011(1922, game_results_team_exists(team_index));
        vassert_tag_debug_untracked_jul_11_2011(1923, VALID_INDEX(statistic, 19u), "VALID_INDEX(statistic, NUMBEROF(game_results->statistics.team[team_index].statistics))");
        result = reinterpret_cast<s_game_results_team_statistics const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x191C8)[team_index].statistics[statistic].value;
    }
    return result;
}

long game_results_statistic_get_current(long player_absolute_index, e_multiplayer_team team_index, e_game_results_statistic statistic)
{
    c_game_results * game_results = &g_current_game_results;
    long result = NONE;
    if (game_results->initialized)
    {
        if (player_absolute_index != NONE && !game_results_player_exists(player_absolute_index))
        {
        }
        else if (team_index != _multiplayer_team_none && !game_results_team_exists(team_index))
        {
        }
        else
        {
            result = game_results_statistic_get_direct(player_absolute_index, team_index, statistic);
        }
    }
    return result;
}

long game_results_get_final_damage_statistic(long player_absolute_index, e_game_results_damage_statistic statistic, e_damage_reporting_type damage_type)
{
    c_game_results * game_results = &g_current_game_results;
    long result = NONE;
    assert_tag_debug_untracked_jul_11_2011(1984, statistic>=0 && statistic<k_game_results_damage_statistic_count);
    vassert_tag_debug_untracked_jul_11_2011(1985, damage_type>=0 && damage_type<82, "damage_type>=0 && damage_type<k_damage_reporting_type_count");
    if (game_results->initialized && game_results->finalized)
    {
        assert_tag_debug_untracked_jul_11_2011(1989, game_results_player_exists(player_absolute_index));
        result = reinterpret_cast<s_integer_statistic const *>(reinterpret_cast<unsigned char const *>(&reinterpret_cast<s_game_results_player_statistics_layout const *>(GR_PLAYER_STATS)[player_absolute_index].damage_statistics[damage_type]) + 2)[statistic].value;
    }
    return result;
}

long game_results_count_damage_statistic(long player_absolute_index, e_game_results_damage_statistic damage_statistic, e_damage_reporting_breakdown_type breakdown_type)
{
    long count = 0;
    c_game_results const * game_results = game_results_get_final_results();
    if (game_results)
    {
        s_game_results_player_statistics_layout const * player_statistics = &reinterpret_cast<s_game_results_player_statistics_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x110C8)[player_absolute_index];
        vassert_tag_debug_untracked_jul_11_2011(5179, VALID_INDEX(damage_statistic, 5u), "VALID_INDEX(damage_statistic, NUMBEROF(player_statistics->damage[0].statistics))");
        for (long damage_type = 0; damage_type < 82; damage_type++)
        {
            if (breakdown_type == 1 || g_damage_reporting_breakdown_types[damage_type] == breakdown_type)
            {
                count += reinterpret_cast<s_integer_statistic const *>(reinterpret_cast<unsigned char const *>(&player_statistics->damage_statistics[damage_type]) + 2)[damage_statistic].value;
            }
        }
    }
    return count;
}

void game_results_player_vs_player_statistic_increment(long subject_player_absolute_index, long reference_player_absolute_index, e_game_results_player_vs_player_statistic statistic, long amount)
{
    assert_tag_debug_untracked_jul_11_2011(2383, statistic>=0 && statistic<k_game_results_player_vs_player_statistic_count);
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        assert_tag_debug_untracked_jul_11_2011(2386, game_results_player_exists(subject_player_absolute_index));
        assert_tag_debug_untracked_jul_11_2011(2387, game_results_player_exists(reference_player_absolute_index));
        s_integer_statistic * integer_statistic = &GR_PVP[subject_player_absolute_index][reference_player_absolute_index][statistic];
        long minimum = g_game_results_player_vs_player_statistic_definitions[statistic].minimum_value;
        long maximum = g_game_results_player_vs_player_statistic_definitions[statistic].maximum_value;
        integer_statistic->value = static_cast<unsigned short>(PIN(integer_statistic->value + amount, minimum, maximum));
    }
}

void game_results_damage_statistic_increment(long player_absolute_index, e_game_results_damage_statistic statistic, e_damage_reporting_type damage_type, long amount)
{
    assert_tag_debug_untracked_jul_11_2011(2428, VALID_INDEX(statistic, k_game_results_damage_statistic_count));
    vassert_tag_debug_untracked_jul_11_2011(2429, VALID_INDEX(damage_type, 82), "VALID_INDEX(damage_type, k_damage_reporting_type_count)");
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        assert_tag_debug_untracked_jul_11_2011(2433, game_results_player_exists(player_absolute_index));
        s_integer_statistic * integer_statistic = &reinterpret_cast<s_integer_statistic *>(reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_statistics_layout *>(GR_PLAYER_STATS)[player_absolute_index].damage_statistics[damage_type]) + 2)[statistic];
        long minimum = g_game_results_damage_statistic_definitions[statistic].minimum_value;
        long maximum = g_game_results_damage_statistic_definitions[statistic].maximum_value;
        *reinterpret_cast<bool *>(&reinterpret_cast<s_game_results_player_statistics_layout *>(GR_PLAYER_STATS)[player_absolute_index].damage_statistics[damage_type]) = true;
        integer_statistic->value = static_cast<unsigned short>(PIN(integer_statistic->value + amount, minimum, maximum));
    }
}

void game_results_griefing_statistic_increment(long player_absolute_index, e_game_results_player_griefing_statistic statistic, float amount)
{
    vassert_tag_debug_untracked_jul_11_2011(2451, VALID_INDEX(statistic, k_game_results_griefing_statistic_count), "VALID_INDEX(statistic, k_game_results_player_griefing_statistic_count)");
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        assert_tag_debug_untracked_jul_11_2011(2455, game_results_player_exists(player_absolute_index));
        float * real_statistic = &reinterpret_cast<s_game_results_player_statistics_layout *>(GR_PLAYER_STATS)[player_absolute_index].griefing_statistics.values[statistic];
        long minimum = static_cast<long>(g_game_results_griefing_statistic_definitions[statistic].minimum_value);
        long maximum = static_cast<long>(g_game_results_griefing_statistic_definitions[statistic].maximum_value);
        *real_statistic = PIN(*real_statistic + amount, minimum, maximum);
    }
}

void game_results_medal_increment(long player_index, long medal_index, long count)
{
    vassert_tag_debug_untracked_jul_11_2011(2484, VALID_INDEX(medal_index, game_medal_definition_get_count()), "VALID_INDEX(medal_index, game_medal_definition_get_count())");
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        assert_tag_debug_untracked_jul_11_2011(2488, game_results_player_exists(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index)));
        s_integer_statistic * integer_statistic = &reinterpret_cast<s_game_results_player_statistics_layout *>(GR_PLAYER_STATS)[DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index)].medals[medal_index];
        long minimum = 0;
        long maximum = game_medal_definition_get(medal_index)->maximum_stat_count;
        integer_statistic->value = static_cast<unsigned short>(PIN(integer_statistic->value + count, minimum, maximum));
        game_results_insert_medal_event(player_index, medal_index);
    }
}

void game_results_incident_increment(long player_absolute_index, long incident_index, long count)
{
    vassert_tag_debug_untracked_jul_11_2011(2508, VALID_INDEX(incident_index, 50u), "VALID_INDEX(incident_index, NUMBEROF(g_current_game_results.statistics.player[player_absolute_index].incidents))");
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        assert_tag_debug_untracked_jul_11_2011(2512, game_results_player_exists(player_absolute_index));
        s_integer_statistic * integer_statistic = &reinterpret_cast<s_game_results_player_statistics_layout *>(GR_PLAYER_STATS)[player_absolute_index].incidents[incident_index];
        long minimum = 0;
        long maximum = 1024;
        integer_statistic->value = static_cast<unsigned short>(PIN(integer_statistic->value + count, minimum, maximum));
    }
}

void game_results_award_achievement(long player_absolute_index, e_achievement achievement)
{
    vassert_tag_debug_untracked_jul_11_2011(2529, VALID_INDEX(achievement, 79), "VALID_INDEX(achievement, k_achievement_count)");
    if (game_is_authoritative())
    {
        if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
        {
            if (game_results_player_exists(player_absolute_index))
            {
                reinterpret_cast<s_game_results_player_statistics_layout *>(GR_PLAYER_STATS)[player_absolute_index].achievements.set(achievement, true);
                game_results_respond_to_single_achievement_update(player_absolute_index, achievement);
            }
            else
            {
                generate_event(_event_warning, "game_results: game results player #%ld doesn't exist, unable to award achievement!", player_absolute_index);
            }
        }
        else
        {
            generate_event(_event_warning, "game_results: game results not recording, unable to award achievement!");
        }
    }
    else
    {
        generate_event(_event_error, "game_results: only the simulation authority can award achievements through the game results system!");
    }
}

void game_results_cookies_add(long player_absolute_index, long cookie_count, e_cookie_award_host_authoritative_type cookie_award_type)
{
    vassert_tag_debug_untracked_jul_11_2011(2563, VALID_INDEX(cookie_award_type, 4), "VALID_INDEX(cookie_award_type, k_cookie_award_host_authoritative_type_count)");
    if (game_is_authoritative())
    {
        if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
        {
            if (game_results_player_exists(player_absolute_index))
            {
                s_game_results_player_statistics_layout * player_statistics = &reinterpret_cast<s_game_results_player_statistics_layout *>(GR_PLAYER_STATS)[player_absolute_index];
                s_integer_statistic * statistic_value = &reinterpret_cast<s_integer_statistic *>(reinterpret_cast<unsigned char *>(player_statistics) + 0x26)[cookie_award_type];
                statistic_value->value = static_cast<unsigned short>(statistic_value->value + cookie_count);
            }
            else
            {
                generate_event(_event_warning, "game_results: game results player #%ld doesn't exist, unable to award cookies!", player_absolute_index);
            }
        }
        else
        {
            generate_event(_event_warning, "game_results: game results not recording, unable to award cookies!");
        }
    }
    else
    {
        generate_event(_event_error, "game_results: only the simulation authority can award cookies through the game results system!");
    }
}

void game_results_commendation_increment(long player_absolute_index, long commendation_absolute_index)
{
    assert_tag_debug_untracked_jul_11_2011(2601, commendation_absolute_index != NONE);
    if (game_is_authoritative())
    {
        if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
        {
            if (game_results_player_exists(player_absolute_index))
            {
                e_game_results_player_rewards_statistic statistic = static_cast<e_game_results_player_rewards_statistic>(commendation_absolute_index + 14);
                s_game_results_player_statistics_layout * player_statistics = &reinterpret_cast<s_game_results_player_statistics_layout *>(GR_PLAYER_STATS)[player_absolute_index];
                s_integer_statistic * integer_statistic = &reinterpret_cast<s_integer_statistic *>(reinterpret_cast<unsigned char *>(player_statistics) + 0x26)[statistic];
                s_integer_statistic_definition definition;
                get_game_results_reward_statistic_definition(&definition, statistic, NULL);
                vassert_tag_debug_untracked_jul_11_2011(2624, IN_RANGE_INCLUSIVE(statistic, 14, 141), "IN_RANGE_INCLUSIVE( statistic, _game_results_player_reward_statistic_commendations_earned_first, _game_results_player_reward_statistic_commendations_earned_last)");
                integer_statistic->value = static_cast<unsigned short>((integer_statistic->value + 1) > definition.maximum_value ? definition.maximum_value : (integer_statistic->value + 1));
            }
            else
            {
                generate_event(_event_warning, "game_results: game results player #%ld doesn't exist, unable to award commendation!", player_absolute_index);
            }
        }
        else
        {
            generate_event(_event_warning, "game_results: game results not recording, unable to award commendation!");
        }
    }
    else
    {
        generate_event(_event_error, "game_results: only the simulation authority can award commendation through the game results system!");
    }
}

void game_results_local_cookies_add(e_controller_index controller_index, long cookie_count, e_cookie_award_client_authoritative_type cookie_award_type)
{
    vassert_tag_debug_untracked_jul_11_2011(2652, VALID_INDEX(cookie_award_type, 10), "VALID_INDEX(cookie_award_type, k_cookie_award_client_authoritative_type_count)");
    vassert_tag_debug_untracked_jul_11_2011(2653, VALID_CONTROLLER(controller_index), "VALID_CONTROLLER(controller_index)");
    s_game_results_local_player_rewards_cache_per_controller & cache = g_game_results_globals.local_player_rewards_cache[controller_index];
    {
        e_game_results_player_rewards_statistic statistic = static_cast<e_game_results_player_rewards_statistic>(cookie_award_type + 4);
        s_integer_statistic_definition definition;
        get_game_results_reward_statistic_definition(&definition, statistic, NULL);
        cache.reward_statistics[statistic].value = static_cast<unsigned short>(
            cache.reward_statistics[statistic].value + cookie_count > definition.maximum_value ?
                definition.maximum_value : cache.reward_statistics[statistic].value + cookie_count);
    }
}

void game_results_local_commendation_increment(e_controller_index controller_index, long commendation_absolute_index)
{
    s_game_results_local_player_rewards_cache_per_controller & cache = g_game_results_globals.local_player_rewards_cache[controller_index];
    {
        e_game_results_player_rewards_statistic statistic = static_cast<e_game_results_player_rewards_statistic>(commendation_absolute_index + 14);
        s_integer_statistic_definition definition;
        get_game_results_reward_statistic_definition(&definition, statistic, NULL);
        vassert_tag_debug_untracked_jul_11_2011(2678, VALID_CONTROLLER(controller_index), "VALID_CONTROLLER(controller_index)");
        vassert_tag_debug_untracked_jul_11_2011(2683, IN_RANGE_INCLUSIVE(statistic, 14, 141), "IN_RANGE_INCLUSIVE( statistic, _game_results_player_reward_statistic_commendations_earned_first, _game_results_player_reward_statistic_commendations_earned_last)");
        cache.reward_statistics[statistic].value = static_cast<unsigned short>(
            cache.reward_statistics[statistic].value + 1 > definition.maximum_value ?
                definition.maximum_value : cache.reward_statistics[statistic].value + 1);
    }
}

void game_results_dispose_from_old_map(void)
{
    generate_event(_event_status, "networking:game:results: game results disposed from old map");
    if (game_engine_running())
    {
        c_game_results * game_results = &g_current_game_results;
        assert_tag_debug_untracked_jul_11_2011(562, game_results->initialized);
        assert_tag_debug_untracked_jul_11_2011(566, !game_results_get_game_updating());
        if (game_results_get_game_recording())
        {
            game_results_stop_recording();
        }
        if (!game_results->finalized)
        {
            *reinterpret_cast<bool *>(reinterpret_cast<unsigned char *>(game_results) + 2) = true;
            generate_event(_event_warning, "networking:game:results: game_results_dispose_from_old_map() found game results were not finalized, finalizing them");
            player_rewards_notify_local_box_quit();
            player_rewards_game_ended();
            game_results_finalize();
        }
    }
}

void game_results_player_vs_ai_statistic_increment(
    long subject_player_absolute_index,
    long reference_player_absolute_index,
    e_campaign_metagame_bucket_type bucket_type,
    e_campaign_metagame_bucket_class bucket_class,
    e_game_results_player_vs_ai_statistic statistic,
    long amount)
{
    assert_tag_debug_untracked_jul_11_2011(2407, statistic>=0 && statistic<k_game_results_player_vs_ai_statistic_count);
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        assert_tag_debug_untracked_jul_11_2011(2410, game_results_player_exists(subject_player_absolute_index));
        s_integer_statistic * integer_statistic = &reinterpret_cast<s_integer_statistic(*)[35][8][2]>(reinterpret_cast<unsigned char *>(&g_current_game_results) + 0x18048)[reference_player_absolute_index][bucket_type][bucket_class][statistic];
        long minimum = g_game_results_player_vs_ai_statistic_definitions[statistic].minimum_value;
        long maximum = g_game_results_player_vs_ai_statistic_definitions[statistic].maximum_value;
        integer_statistic->value = static_cast<unsigned short>(PIN(integer_statistic->value + amount, minimum, maximum));
    }
}

void game_results_notify_machine_leave_reason(s_machine_identifier const * machine_identifier, e_game_results_leave_reason reason)
{
    c_game_results * game_results = &g_current_game_results;
    if (game_results_get_game_recording())
    {
        assert_tag_debug_untracked_jul_11_2011(5381, game_results->initialized);
        assert_tag_debug_untracked_jul_11_2011(5382, game_results->validate());
        if (!game_results->finalized)
        {
            long machine_index = get_machine_data_index_from_identifier(machine_identifier);
            if (machine_index != NONE)
            {
                s_game_results_machine_data_layout * machine = &reinterpret_cast<s_game_results_machine_data_layout *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F48)[machine_index];
                if (machine->leave_reason == _game_results_leave_reason_none || reason < machine->leave_reason)
                {
                    generate_event(_event_message, "networking:game:results: recorded machine #%d leave reason #%d", machine_index, reason);
                    machine->leave_reason = reason;
                }
                else if (reason > machine->leave_reason)
                {
                    generate_event(_event_message, "networking:game:results: notified machine #%d low-priority leave reason #%d less important than existing reason #%d", machine_index, reason, *reinterpret_cast<unsigned char const *>(&game_results->game_end_reason));
                }
            }
        }
    }
}

void game_results_set_game_started(void)
{
    c_game_results * game_results = &g_current_game_results;
    long host_machine_index = game_results->get_host_machine_index();
    assert_tag_debug_untracked_jul_11_2011(5475, game_results->initialized);
    vassert_tag_debug_untracked_jul_11_2011(5476, !game_results->has_stats, "!game_results->started");
    game_results->has_stats = true;
    game_results->start_time = system_seconds_since_1970();
    if (host_machine_index != NONE)
    {
        reinterpret_cast<s_game_results_machine_data_layout *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F48)[host_machine_index].initial_host = true;
    }
    else
    {
        generate_event(_event_error, "networking:game:results: game_results_set_game_started() failed to get host machine index");
    }
}

void game_results_insert_event(s_game_results_event const * event)
{
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        long event_index = g_game_results_globals.next_game_event_index;
        if (static_cast<unsigned long>(event_index) < 2000)
        {
            assert_tag_debug_untracked_jul_11_2011(2700, event);
            vassert_tag_debug_untracked_jul_11_2011(2701, event_index>=0 && event_index<2000u, "event_index>=0&&event_index<NUMBEROF(g_current_game_results.events.events)");
            vassert_tag_debug_untracked_jul_11_2011(2702, event->type>_game_results_event_type_none && event->type<k_game_results_event_type_count, "event->type>_game_results_event_type_none&&event->type<k_game_results_event_type_count");
            reinterpret_cast<s_game_results_event *>(reinterpret_cast<unsigned char *>(&g_current_game_results) + 0x19428)[event_index] = *event;
            g_game_results_globals.next_game_event_index++;
        }
    }
}

void game_results_insert_event(s_game_results_medal_event const * medal_event)
{
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        long medal_event_index = g_game_results_globals.game_event_timer;
        if (static_cast<unsigned long>(medal_event_index) < 2000)
        {
            assert_tag_debug_untracked_jul_11_2011(2722, medal_event);
            vassert_tag_debug_untracked_jul_11_2011(2723, medal_event_index>=0 && medal_event_index<2000u, "medal_event_index>=0&&medal_event_index<NUMBEROF(g_current_game_results.events.medal_events)");
            reinterpret_cast<s_game_results_medal_event *>(reinterpret_cast<unsigned char *>(&g_current_game_results) + 0x2AD68)[medal_event_index] = *medal_event;
            g_game_results_globals.game_event_timer++;
        }
    }
}

e_damage_reporting_type game_results_get_dead_unit_weapon(long dead_unit_index)
{
    e_damage_reporting_type result = static_cast<e_damage_reporting_type>(0);
    assert_tag_debug_untracked_jul_11_2011(2737, dead_unit_index!=NONE);
    void * unit = object_try_and_get_and_verify_type(dead_unit_index, 0x1003);
    if (unit)
    {
        long weapon_index = unit_get_active_primary_weapon(dead_unit_index, NULL);
        if (weapon_index != NONE)
        {
            void * weapon_object = object_get_and_verify_type(weapon_index, 4);
            unsigned char * weapon = static_cast<unsigned char *>(tag_get('weap', *static_cast<long *>(weapon_object)));
            if (reinterpret_cast<s_tag_block const *>(weapon + 0x44C)->count > 0)
            {
                unsigned char * barrel = static_cast<unsigned char *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(weapon + 0x44C), 0, 388));
                if (*reinterpret_cast<long *>(barrel + 0x110) != NONE)
                {
                    unsigned char * projectile_definition = static_cast<unsigned char *>(tag_get('proj', *reinterpret_cast<long *>(barrel + 0x110)));
                    result = *reinterpret_cast<c_enum_no_init<e_damage_reporting_type, unsigned char, 0, 82> *>(projectile_definition + 0x238);
                }
                else if (*reinterpret_cast<long *>(barrel + 0x130) != NONE)
                {
                    result = *reinterpret_cast<c_enum_no_init<e_damage_reporting_type, unsigned char, 0, 82> *>(barrel + 0x100);
                }
            }
            if (result == 0)
            {
                result = *reinterpret_cast<c_enum_no_init<e_damage_reporting_type, unsigned char, 0, 82> *>(weapon + 0x2FC);
            }
        }
    }
    return result;
}

void game_results_insert_kill_event(long killing_player_index, long dead_player_index, s_damage_reporting_info const & damage_reporting_info, long distance)
{
    assert_tag_debug_untracked_jul_11_2011(2784, killing_player_index!=k_player_index_none);
    assert_tag_debug_untracked_jul_11_2011(2785, dead_player_index!=k_player_index_none);
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        bool valid = true;
        e_damage_reporting_type damage_type = game_results_tracked_damage_type_from_damage_reporting_info(damage_reporting_info);
        s_game_results_event event;
        event.type = _game_results_event_type_kill;
        event.player_index = static_cast<char>(DATUM_INDEX_TO_ABSOLUTE_INDEX(killing_player_index));
        event.other_index = static_cast<char>(DATUM_INDEX_TO_ABSOLUTE_INDEX(dead_player_index));
        event.bucket_class = 0;
        event.time = static_cast<unsigned long>(system_seconds_since_1970() - g_current_game_results.start_time);
        event.distance = static_cast<short>(distance);
        event.damage_reporting_type = damage_type;
        event.dead_unit_weapon = game_results_get_dead_unit_weapon(player_get_unit_index_even_if_dead(dead_player_index));
        valid = valid && game_results_get_player_position(killing_player_index, &event.player_position);
        valid = valid && game_results_get_player_position(dead_player_index, &event.other_position);
        if (valid)
        {
            game_results_insert_event(&event);
        }
    }
}

void game_results_insert_ai_kill_event(long killing_player_index, long dead_object_index, s_damage_reporting_info const & damage_reporting_info, long distance)
{
    assert_tag_debug_untracked_jul_11_2011(2822, killing_player_index!=k_player_index_none);
    assert_tag_debug_untracked_jul_11_2011(2823, dead_object_index!=NONE);
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        bool valid = true;
        e_damage_reporting_type damage_type = game_results_tracked_damage_type_from_damage_reporting_info(damage_reporting_info);
        bool has_bucket;
        {
            s_game_results_event event;
            event.type = _game_results_event_type_ai_kill;
            event.player_index = static_cast<char>(DATUM_INDEX_TO_ABSOLUTE_INDEX(killing_player_index));
            event.time = static_cast<unsigned long>(system_seconds_since_1970() - g_current_game_results.start_time);
            event.distance = static_cast<short>(distance);
            event.damage_reporting_type = damage_type;
            valid = valid && game_results_get_player_position(killing_player_index, &event.player_position);
            valid = valid && game_results_get_object_position(dead_object_index, &event.other_position);
            has_bucket = false;
            if (object_try_and_get_and_verify_type(dead_object_index, NONE))
            {
                s_campaign_metagame_bucket const * bucket = campaign_metagame_object_bucket_get(dead_object_index);
                if (bucket)
                {
                    event.bucket_class = static_cast<char>(static_cast<e_campaign_metagame_bucket_class>(bucket->bucket_class));
                    event.other_index = static_cast<char>(static_cast<e_campaign_metagame_bucket_type>(bucket->type));
                    has_bucket = true;
                }
                if (FLAG(object_get_type(dead_object_index)) & _object_type_mask_unit)
                {
                    event.dead_unit_weapon = game_results_get_dead_unit_weapon(dead_object_index);
                }
            }
            valid = valid && has_bucket;
            if (valid)
            {
                game_results_insert_event(&event);
            }
        }
    }
}

void game_results_insert_betrayal_event(long killing_player_index, long dead_player_index, s_damage_reporting_info const & damage_reporting_info, long distance)
{
    assert_tag_debug_untracked_jul_11_2011(2879, killing_player_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(2880, dead_player_index != NONE);
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        bool valid = true;
        e_damage_reporting_type damage_type = game_results_tracked_damage_type_from_damage_reporting_info(damage_reporting_info);
        s_game_results_event event;
        event.type = _game_results_event_type_betrayal;
        event.player_index = static_cast<char>(DATUM_INDEX_TO_ABSOLUTE_INDEX(killing_player_index));
        event.other_index = static_cast<char>(DATUM_INDEX_TO_ABSOLUTE_INDEX(dead_player_index));
        event.bucket_class = 0;
        event.time = static_cast<unsigned long>(system_seconds_since_1970() - g_current_game_results.start_time);
        event.distance = static_cast<short>(distance);
        event.damage_reporting_type = damage_type;
        event.dead_unit_weapon = game_results_get_dead_unit_weapon(player_get_unit_index_even_if_dead(dead_player_index));
        valid = valid && game_results_get_player_position(killing_player_index, &event.player_position);
        valid = valid && game_results_get_player_position(dead_player_index, &event.other_position);
        if (valid)
        {
            game_results_insert_event(&event);
        }
    }
}

void game_results_insert_ai_betrayal_event(long killing_player_index, long dead_object_index, s_damage_reporting_info const & damage_reporting_info, long distance)
{
    assert_tag_debug_untracked_jul_11_2011(2917, killing_player_index!=k_player_index_none);
    assert_tag_debug_untracked_jul_11_2011(2918, dead_object_index!=NONE);
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        bool valid = true;
        e_damage_reporting_type damage_type = game_results_tracked_damage_type_from_damage_reporting_info(damage_reporting_info);
        bool has_bucket;
        {
            s_game_results_event event;
            event.type = _game_results_event_type_ai_betrayal;
            event.player_index = static_cast<char>(DATUM_INDEX_TO_ABSOLUTE_INDEX(killing_player_index));
            event.time = static_cast<unsigned long>(system_seconds_since_1970() - g_current_game_results.start_time);
            event.distance = static_cast<short>(distance);
            event.damage_reporting_type = damage_type;
            valid = valid && game_results_get_player_position(killing_player_index, &event.player_position);
            valid = valid && game_results_get_object_position(dead_object_index, &event.other_position);
            has_bucket = false;
            if (object_try_and_get_and_verify_type(dead_object_index, NONE))
            {
                s_campaign_metagame_bucket const * bucket = campaign_metagame_object_bucket_get(dead_object_index);
                if (bucket)
                {
                    event.bucket_class = static_cast<char>(static_cast<e_campaign_metagame_bucket_class>(bucket->bucket_class));
                    event.other_index = static_cast<char>(static_cast<e_campaign_metagame_bucket_type>(bucket->type));
                    has_bucket = true;
                }
                if (FLAG(object_get_type(dead_object_index)) & _object_type_mask_unit)
                {
                    event.dead_unit_weapon = game_results_get_dead_unit_weapon(dead_object_index);
                }
            }
            valid = valid && has_bucket;
            if (valid)
            {
                game_results_insert_event(&event);
            }
        }
    }
}

void game_results_insert_ai_death_event(long killing_object_index, long dead_player_index, s_damage_reporting_info const & damage_reporting_info, long distance)
{
    assert_tag_debug_untracked_jul_11_2011(2974, dead_player_index!=k_player_index_none);
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        bool valid = true;
        e_damage_reporting_type damage_type = game_results_tracked_damage_type_from_damage_reporting_info(damage_reporting_info);
        bool has_bucket;
        {
            s_game_results_event event;
            event.type = _game_results_event_type_ai_death;
            event.player_index = static_cast<char>(DATUM_INDEX_TO_ABSOLUTE_INDEX(dead_player_index));
            event.time = static_cast<unsigned long>(system_seconds_since_1970() - g_current_game_results.start_time);
            event.distance = static_cast<short>(distance);
            event.damage_reporting_type = damage_type;
            event.dead_unit_weapon = game_results_get_dead_unit_weapon(player_get_unit_index_even_if_dead(dead_player_index));
            if (killing_object_index != NONE)
            {
                valid = valid && game_results_get_object_position(killing_object_index, &event.player_position);
            }
            valid = valid && game_results_get_player_position(dead_player_index, &event.other_position);
            has_bucket = false;
            if (object_try_and_get_and_verify_type(killing_object_index, NONE))
            {
                s_campaign_metagame_bucket const * bucket = campaign_metagame_object_bucket_get(killing_object_index);
                if (bucket)
                {
                    event.bucket_class = static_cast<char>(static_cast<e_campaign_metagame_bucket_class>(bucket->bucket_class));
                    event.other_index = static_cast<char>(static_cast<e_campaign_metagame_bucket_type>(bucket->type));
                    has_bucket = true;
                }
            }
            valid = valid && has_bucket;
            if (valid)
            {
                game_results_insert_event(&event);
            }
        }
    }
}

void game_results_insert_score_event(long player_index, e_game_results_event_score_type score_type, long value)
{
    assert_tag_debug_untracked_jul_11_2011(3030, player_index != NONE);
    vassert_tag_debug_untracked_jul_11_2011(3031, IN_RANGE_INCLUSIVE(score_type, _game_results_event_score_type_none+1, k_game_results_event_score_type_count-1), "IN_RANGE_INCLUSIVE(score_type, _game_results_event_score_type_none+1, k_game_results_event_score_type_count-1)");
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        bool valid = false;
        s_game_results_event event;
        event.type = _game_results_event_type_score;
        event.player_index = static_cast<char>(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));
        event.time = static_cast<unsigned long>(system_seconds_since_1970() - g_current_game_results.start_time);
        event.score_type = score_type;
        event.value = value;
        valid = game_results_get_player_position(player_index, &event.player_position);
        if (valid)
        {
            game_results_insert_event(&event);
        }
    }
}

void game_results_insert_carry_event(long player_index, e_game_results_event_carry_type carry_type, long value)
{
    assert_tag_debug_untracked_jul_11_2011(3061, player_index != NONE);
    vassert_tag_debug_untracked_jul_11_2011(3062, IN_RANGE_INCLUSIVE(carry_type, _game_results_event_carry_type_none+1, k_game_results_event_carry_type_count-1), "IN_RANGE_INCLUSIVE(carry_type, _game_results_event_carry_type_none+1, k_game_results_event_carry_type_count-1)");
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        __int64 current_time = system_seconds_since_1970();
        if (current_time - g_game_results_globals.start_time_seconds > 1)
        {
            bool valid = true;
            s_game_results_event event;
            event.type = _game_results_event_type_carry;
            event.player_index = static_cast<char>(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));
            event.time = static_cast<unsigned long>(system_seconds_since_1970() - g_current_game_results.start_time);
            event.carry_type = carry_type;
            event.carry_value = value;
            valid = game_results_get_player_position(player_index, &event.player_position);
            if (valid)
            {
                game_results_insert_event(&event);
            }
            g_game_results_globals.start_time_seconds = current_time;
        }
    }
}

void game_results_insert_medal_event(long player_index, long medal_index)
{
    assert_tag_debug_untracked_jul_11_2011(3097, player_index!=k_player_index_none);
    vassert_tag_debug_untracked_jul_11_2011(3098, VALID_INDEX(medal_index, game_medal_definition_get_count()), "VALID_INDEX(medal_index, game_medal_definition_get_count())");
    if (game_results_get_game_recording() && !g_game_results_globals.recording_paused)
    {
        bool valid = true;
        {
            s_game_results_medal_event medal_event;
            medal_event.type = _game_results_event_type_medal;
            medal_event.player_index = static_cast<char>(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));
            medal_event.reserved[1] = 0;
            medal_event.reserved[0] = 0;
            medal_event.time = static_cast<unsigned long>(system_seconds_since_1970() - g_current_game_results.start_time);
            medal_event.medal_index = medal_index;
            valid = game_results_get_player_position(player_index, &medal_event.position);
            if (valid)
            {
                game_results_insert_event(&medal_event);
            }
        }
    }
}

bool game_results_player_won_internal(long player_absolute_index, c_game_results const * game_results, bool allow_ties)
{
    bool player_won = false;
    if (game_results->players[player_absolute_index].exists && game_results->player_statistics[player_absolute_index].statistics[1].value == 1)
    {
        if (game_results->has_teams)
        {
            e_multiplayer_team team_index = reinterpret_cast<s_player_configuration const *>(game_results->players[player_absolute_index].configuration_data)->host.team_index;
            if (game_results->teams[team_index].exists && game_results->teams[team_index].standing == 0)
            {
                player_won = true;
                if (!allow_ties)
                {
                    for (long other_team_index = 0; other_team_index < NUMBEROF(game_results->teams); other_team_index++)
                    {
                        if (other_team_index != team_index && game_results->teams[other_team_index].exists && game_results->teams[other_team_index].standing == 0)
                        {
                            player_won = false;
                        }
                    }
                }
            }
        }
        else if (game_results->players[player_absolute_index].exists && reinterpret_cast<s_game_results_player_data_layout const *>(&game_results->players[player_absolute_index])->standing == 0)
        {
            player_won = true;
            if (!allow_ties)
            {
                for (long other_player_index = 0; other_player_index < NUMBEROF(game_results->players); other_player_index++)
                {
                    if (other_player_index != player_absolute_index && game_results->players[other_player_index].exists && reinterpret_cast<s_game_results_player_data_layout const *>(&game_results->players[other_player_index])->standing == 0)
                    {
                        player_won = false;
                    }
                }
            }
        }
        if (allow_ties && player_won != (game_results->player_statistics[player_absolute_index].statistics[2].value == 1))
        {
            generate_event(_event_warning, "networking:game:results: game_results_player_won: returning %s for player %i based on standing, but statistic value disagrees.", player_won ? "true" : "false", player_absolute_index);
        }
    }
    return player_won;
}

e_controller_index game_results_get_local_controller_from_player(c_game_results const * game_results, long game_results_player_absolute_index)
{
    e_controller_index controller_index = k_no_controller;
    s_game_results_player_data_layout const * player = &reinterpret_cast<s_game_results_player_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xFB08)[game_results_player_absolute_index];
    vassert_tag_debug_untracked_jul_11_2011(5502, VALID_INDEX(game_results_player_absolute_index, 16u), "VALID_INDEX(game_results_player_absolute_index, NUMBEROF(game_results->players))");
    if (player->exists)
    {
        long options_player_index = game_options_get_game_options_player_index_from_player_identifier(
            reinterpret_cast<s_player_identifier const *>(player->player_identifier),
            reinterpret_cast<s_machine_identifier const *>(player->machine_identifier));
        s_game_options const * game_options = game_options_get();
        if (VALID_INDEX(options_player_index, 16u))
        {
            game_player_options const * options_player = &game_options->players[options_player_index];
            if (options_player->valid && VALID_CONTROLLER(options_player->controller_index))
            {
                void const * local_machine_id = transport_unique_identifier_get();
                if (memcmp(&options_player->machine_identifier, local_machine_id, sizeof(options_player->machine_identifier)) == 0)
                {
                    controller_index = options_player->controller_index;
                }
                else
                {
                    generate_event(_event_warning, "game_results: player's game options machine identifier does not match the local machine identifier");
                }
            }
            else
            {
                generate_event(_event_warning, "game_results: invalid game_options player!?");
            }
        }
        else
        {
            generate_event(_event_warning, "game_results: invalid game_options_player_absolute_index!?");
        }
    }
    else
    {
        generate_event(_event_warning, "game_results: player does not exist");
    }
    return controller_index;
}

int post_game_carnage_players_sort_proc(void const * a, void const * b)
{
    assert_tag_debug_untracked_jul_11_2011(6202, a!=NULL && b!=NULL);
    c_game_results const * game_results = g_sort_game_results;
    assert_tag_debug_untracked_jul_11_2011(6204, game_results!=NULL);
    vassert_tag_debug_untracked_jul_11_2011(6205, VALID_INDEX(*((long*)a), 16u), "VALID_INDEX(*((long*)a), NUMBEROF(game_results->players))");
    vassert_tag_debug_untracked_jul_11_2011(6206, VALID_INDEX(*((long*)b), 16u), "VALID_INDEX(*((long*)b), NUMBEROF(game_results->players))");
    s_game_results_player_data_layout const * player_a = reinterpret_cast<s_game_results_player_data_layout const *>(&game_results->players[*static_cast<long const *>(a)]);
    s_game_results_player_data_layout const * player_b = reinterpret_cast<s_game_results_player_data_layout const *>(&game_results->players[*static_cast<long const *>(b)]);
    int result = 0;
    if (game_results->has_teams)
    {
        vassert_tag_debug_untracked_jul_11_2011(6218, VALID_INDEX(reinterpret_cast<s_player_configuration const *>(player_a->configuration_data)->host.team_index, NUMBEROF(game_results->teams)), "VALID_INDEX(player_a->configuration.host.multiplayer_team, NUMBEROF(game_results->teams))");
        vassert_tag_debug_untracked_jul_11_2011(6219, VALID_INDEX(reinterpret_cast<s_player_configuration const *>(player_b->configuration_data)->host.team_index, NUMBEROF(game_results->teams)), "VALID_INDEX(player_b->configuration.host.multiplayer_team, NUMBEROF(game_results->teams))");
        if (game_results->teams[reinterpret_cast<s_player_configuration const *>(player_a->configuration_data)->host.team_index].standing < game_results->teams[reinterpret_cast<s_player_configuration const *>(player_b->configuration_data)->host.team_index].standing)
        {
            result = -1;
        }
        else if (game_results->teams[reinterpret_cast<s_player_configuration const *>(player_a->configuration_data)->host.team_index].standing > game_results->teams[reinterpret_cast<s_player_configuration const *>(player_b->configuration_data)->host.team_index].standing)
        {
            result = 1;
        }
        else if (reinterpret_cast<s_player_configuration const *>(player_a->configuration_data)->host.team_index < reinterpret_cast<s_player_configuration const *>(player_b->configuration_data)->host.team_index)
        {
            result = -1;
        }
        else if (reinterpret_cast<s_player_configuration const *>(player_a->configuration_data)->host.team_index > reinterpret_cast<s_player_configuration const *>(player_b->configuration_data)->host.team_index)
        {
            result = 1;
        }
    }
    if (result == 0)
    {
        if (player_a->standing < player_b->standing)
        {
            result = -1;
        }
        else if (player_a->standing > player_b->standing)
        {
            result = 1;
        }
        else if (reinterpret_cast<long>(a) < reinterpret_cast<long>(b))
        {
            result = -1;
        }
        else if (reinterpret_cast<long>(a) > reinterpret_cast<long>(b))
        {
            result = 1;
        }
    }
    return result;
}

int post_game_carnage_teams_sort_proc(void const * a, void const * b)
{
    assert_tag_debug_untracked_jul_11_2011(6265, a!=NULL && b!=NULL);
    c_game_results const * game_results = g_sort_game_results;
    assert_tag_debug_untracked_jul_11_2011(6267, game_results!=NULL);
    assert_tag_debug_untracked_jul_11_2011(6268, VALID_INDEX(*((long*)a), NUMBEROF(game_results->teams)));
    assert_tag_debug_untracked_jul_11_2011(6269, VALID_INDEX(*((long*)b), NUMBEROF(game_results->teams)));
    c_game_results::s_game_results_team_data const * team_a = &game_results->teams[*static_cast<long const *>(a)];
    c_game_results::s_game_results_team_data const * team_b = &game_results->teams[*static_cast<long const *>(b)];
    int result = 0;
    if (team_a->standing < team_b->standing)
    {
        result = -1;
    }
    else if (team_a->standing > team_b->standing)
    {
        result = 1;
    }
    return result;
}

int post_game_carnage_mvp_sort_proc(void const * a, void const * b)
{
    assert_tag_debug_untracked_jul_11_2011(6290, a!=NULL && b!=NULL);
    c_game_results const * game_results = g_sort_game_results;
    assert_tag_debug_untracked_jul_11_2011(6292, game_results!=NULL);
    int result = 0;
    return result;
}

void game_results_award_challenges_from_finalized_results(c_game_results const * game_results)
{
    if (game_results->is_matchmade_game &&
        reinterpret_cast<c_game_variant const *>(game_results->game_variant_data)->get_game_engine_index() != 3 &&
        reinterpret_cast<c_game_variant const *>(game_results->game_variant_data)->get_game_engine_index() != 4)
    {
        user_interface_challenge_toast_queue_suppress_challenge_toasts(true);
        generate_event(_event_message, "networking:game_results: multiplayer matchmaking game completed, considering challenges.");
        for (long player_index = 0; player_index < 16u; player_index++)
        {
            if (reinterpret_cast<s_game_results_player_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xFB08)[player_index].exists)
            {
                e_controller_index controller_index = game_results_get_local_controller_from_player(game_results, player_index);
                if (controller_index >= 0 && controller_index < 4)
                {
                    bool player_won = game_results_player_won_uncontested(player_index, game_results);
                    if (player_won)
                    {
                        generate_event(_event_message, "networking:game_results: trying to grant matchmaking mp game won to controller %d.", controller_index);
                        challenge_handle_progress_flag_warn_on_failure(controller_index, static_cast<e_challenge_progress_flag>(0));
                    }
                    {
                        bool game_completed = reinterpret_cast<s_game_results_player_statistics_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x110C8)[player_index].statistics[1].value == 1;
                        if (game_completed)
                        {
                            generate_event(_event_message, "networking:game_results: trying to grant matchmaking mp game completed to controller %d.", controller_index);
                            challenge_handle_progress_flag_warn_on_failure(controller_index, static_cast<e_challenge_progress_flag>(2));
                        }
                    }
                }
            }
        }
    }
    challenges_notify_game_completed();
}


void game_results_randomize_completely(s_game_results * game_results)
{
    assert_tag_debug_untracked_jul_11_2011(6427, game_results);
    for (unsigned long offset = 0; offset < 0x378F0u; offset++)
    {
        *reinterpret_cast<unsigned char *>(game_results) = static_cast<unsigned char>(_random_range(get_random_seed_address(), "game-results-randomize-completely", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6431, 0, 255));
    }
    ustrnzcpy(reinterpret_cast<wchar_t *>(reinterpret_cast<unsigned char *>(game_results) + 0x22), L"game results randomize completely", 32);
}

void game_results_randomize_edge_cases(s_game_results * game_results)
{
    assert_tag_debug_untracked_jul_11_2011(6447, game_results);
    memset(game_results, 0xB4, 0x378F0);
    ustrnzcpy(reinterpret_cast<wchar_t *>(reinterpret_cast<unsigned char *>(game_results) + 0x22), L"game results randomize", 32);
}

e_map_id random_map_id(e_game_mode game_mode)
{
    e_map_id map_id = static_cast<e_map_id>(NONE);
    switch (game_mode)
    {
    case 1:
        {
            e_map_id map_ids[11] = {
                static_cast<e_map_id>(5005), static_cast<e_map_id>(5010), static_cast<e_map_id>(5020), static_cast<e_map_id>(5030),
                static_cast<e_map_id>(5035), static_cast<e_map_id>(5045), static_cast<e_map_id>(5050), static_cast<e_map_id>(5052),
                static_cast<e_map_id>(5060), static_cast<e_map_id>(5070), static_cast<e_map_id>(5080)
            };
            map_id = map_ids[_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6484, 0, 11)];
        }
        break;
    case 2:
        {
            e_map_id map_ids[14] = {
                static_cast<e_map_id>(7000), static_cast<e_map_id>(7010), static_cast<e_map_id>(7020), static_cast<e_map_id>(7030),
                static_cast<e_map_id>(7040), static_cast<e_map_id>(7050), static_cast<e_map_id>(7060), static_cast<e_map_id>(7070),
                static_cast<e_map_id>(7080), static_cast<e_map_id>(7090), static_cast<e_map_id>(7100), static_cast<e_map_id>(7110),
                static_cast<e_map_id>(7120), static_cast<e_map_id>(7130)
            };
            map_id = map_ids[_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6508, 0, 14)];
        }
        break;
    case 3:
        {
            e_map_id map_ids[13] = {
                static_cast<e_map_id>(340), static_cast<e_map_id>(1040), static_cast<e_map_id>(1070), static_cast<e_map_id>(1080),
                static_cast<e_map_id>(1055), static_cast<e_map_id>(1035), static_cast<e_map_id>(1020), static_cast<e_map_id>(1060),
                static_cast<e_map_id>(1000), static_cast<e_map_id>(999), static_cast<e_map_id>(1046), static_cast<e_map_id>(1150),
                static_cast<e_map_id>(3006)
            };
            map_id = map_ids[_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6531, 0, 13)];
        }
        break;
    }
    return map_id;
}

void game_results_statistics_randomize(
    s_integer_statistic * statistics,
    long statistics_count,
    void (* get_definition)(s_integer_statistic_definition *, long, void *),
    void * context)
{
    for (long index = 0; index < statistics_count; index++)
    {
        s_integer_statistic_definition definition;
        get_definition(&definition, index, context);
        statistics[index].value = static_cast<unsigned short>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6550, definition.minimum_value, definition.maximum_value));
    }
}

template<long k_statistic_count>
void game_results_statistics_randomize(
    s_real_statistic_array<k_statistic_count> * statistics,
    void (* get_definition)(s_real_statistic_definition *, long, void *),
    void * context)
{
    for (long index = 0; index < k_statistic_count; index++)
    {
        s_real_statistic_definition definition;
        get_definition(&definition, index, context);
        statistics->values[index] = _real_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6567, definition.minimum_value, definition.maximum_value);
    }
}

void game_results_award_player_rewards_from_finalized_results(c_game_results * game_results)
{
    s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
    if (commendation_globals)
    {
        for (long player_index = 0; player_index < 16u; player_index++)
        {
            if (reinterpret_cast<s_game_results_player_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xFB08)[player_index].exists &&
                game_results->get_machine_index(reinterpret_cast<s_machine_identifier const *>(reinterpret_cast<s_game_results_player_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xFB08)[player_index].machine_identifier)) == game_results->get_local_machine_index())
            {
                e_controller_index controller_index = game_results_get_local_controller_from_player(game_results, player_index);
                if (controller_index >= 0 && controller_index < 4)
                {
                    s_game_results_local_player_rewards_cache_per_controller * rewards_cache = &g_game_results_globals.local_player_rewards_cache[controller_index];
                    s_game_results_player_statistics_layout * player_stats = &reinterpret_cast<s_game_results_player_statistics_layout *>(reinterpret_cast<unsigned char *>(game_results) + 0x110C8)[player_index];
                    for (long statistic = 0; statistic < 142; statistic++)
                    {
                        long delta = static_cast<long>(reinterpret_cast<s_integer_statistic *>(reinterpret_cast<unsigned char *>(player_stats) + 0x26)[statistic].value) - static_cast<long>(rewards_cache->reward_statistics[statistic].value);
                        if (delta < 0 && (statistic < 4 || statistic > 13))
                        {
                            generate_event(_event_warning, "game_results: Player had more of reward %d in the local cache than in game results. Duplicate events are getting sent by the host, or there's a code bug. (%d cache / %d results)", statistic, static_cast<long>(rewards_cache->reward_statistics[statistic].value), static_cast<long>(reinterpret_cast<s_integer_statistic *>(reinterpret_cast<unsigned char *>(player_stats) + 0x26)[statistic].value));
                            reinterpret_cast<s_integer_statistic *>(reinterpret_cast<unsigned char *>(player_stats) + 0x26)[statistic].value = rewards_cache->reward_statistics[statistic].value;
                        }
                        if (statistic >= 0 && statistic <= 3)
                        {
                            long adjustment = player_rewards_reconcile_cookies_from_game_results(controller_index, rewards_cache->reward_statistics[statistic].value, reinterpret_cast<s_integer_statistic *>(reinterpret_cast<unsigned char *>(player_stats) + 0x26)[statistic].value, static_cast<e_cookie_award_host_authoritative_type>(statistic));
                            rewards_cache->reward_statistics[statistic].value += adjustment;
                            reinterpret_cast<s_integer_statistic *>(reinterpret_cast<unsigned char *>(player_stats) + 0x26)[statistic].value = rewards_cache->reward_statistics[statistic].value;
                        }
                        else if (statistic >= 4 && statistic <= 13)
                        {
                            reinterpret_cast<s_integer_statistic *>(reinterpret_cast<unsigned char *>(player_stats) + 0x26)[statistic].value = rewards_cache->reward_statistics[statistic].value;
                        }
                        else if (statistic >= 14 && statistic <= 141)
                        {
                            for (long count = 0; count < delta; count++)
                            {
                                long entry_index = statistic - 14;
                                long commendation_id = *static_cast<long const *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(commendation_globals) + 0xB8), entry_index, 52));
                                player_rewards_commendation_progress_increment_for_controller(controller_index, commendation_id);
                            }
                        }
                        else
                        {
                            halt_tag_debug_untracked_jul_11_2011(5861, "unreachable");
                        }
                    }
                }
            }
        }
    }
    else
    {
        generate_event(_event_error, "networking:game_results: commendation tags unavailable, cannot reconcile commendations with host!");
    }
}

void game_results_handle_incident(long incident_id, long source_player_index, long killing_object_index, long target_player_index, long dead_object_index, s_damage_reporting_info const & damage_reporting_info)
{
    if (incident_id == 0x1E0004 && source_player_index != NONE)
    {
        game_results_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), player_get_multiplayer_team(source_player_index), static_cast<e_game_results_statistic>(11), 1);
        game_results_damage_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), static_cast<e_game_results_damage_statistic>(2), *reinterpret_cast<c_enum_no_init<e_damage_reporting_type, unsigned char, 0, 82> const *>(&damage_reporting_info), 1);
        if (target_player_index != NONE)
        {
            game_results_player_vs_player_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), DATUM_INDEX_TO_ABSOLUTE_INDEX(target_player_index), static_cast<e_game_results_player_vs_player_statistic>(0), 1);
            if (game_is_multiplayer())
            {
                game_results_insert_betrayal_event(source_player_index, target_player_index, damage_reporting_info, 0);
            }
        }
        else if (dead_object_index != NONE)
        {
            s_campaign_metagame_bucket const * bucket = campaign_metagame_object_bucket_get(dead_object_index);
            if (bucket)
            {
                game_results_player_vs_ai_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), player_index_to_contiguous_index(source_player_index), bucket->type, bucket->bucket_class, static_cast<e_game_results_player_vs_ai_statistic>(1), 1);
                if (game_is_multiplayer())
                {
                    game_results_insert_ai_betrayal_event(source_player_index, dead_object_index, damage_reporting_info, 0);
                }
            }
        }
    }
    if ((incident_id == 0x1E0000 || incident_id == 0x1E0007) && source_player_index != NONE)
    {
        game_results_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), player_get_multiplayer_team(source_player_index), static_cast<e_game_results_statistic>(8), 1);
        game_results_damage_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), static_cast<e_game_results_damage_statistic>(0), *reinterpret_cast<c_enum_no_init<e_damage_reporting_type, unsigned char, 0, 82> const *>(&damage_reporting_info), 1);
        if (incident_id == 0x1E0000)
        {
            long kills_in_a_row = incident_get_player_kills_in_a_row(source_player_index) + 1;
            if (kills_in_a_row > game_results_statistic_get_current(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), _multiplayer_team_none, static_cast<e_game_results_statistic>(13)))
            {
                game_results_statistic_set(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), _multiplayer_team_none, static_cast<e_game_results_statistic>(13), kills_in_a_row);
            }
            if (g_current_game_results.has_teams &&
                kills_in_a_row > game_results_statistic_get_current(NONE, player_get_multiplayer_team(source_player_index), static_cast<e_game_results_statistic>(13)))
            {
                game_results_statistic_set(NONE, player_get_multiplayer_team(source_player_index), static_cast<e_game_results_statistic>(13), kills_in_a_row);
            }
        }
        if (target_player_index != NONE)
        {
            game_results_player_vs_player_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), DATUM_INDEX_TO_ABSOLUTE_INDEX(target_player_index), static_cast<e_game_results_player_vs_player_statistic>(0), 1);
            if (game_is_multiplayer())
            {
                game_results_insert_kill_event(source_player_index, target_player_index, damage_reporting_info, 0);
            }
        }
        else if (dead_object_index != NONE)
        {
            s_campaign_metagame_bucket const * ai_bucket = campaign_metagame_object_bucket_get(dead_object_index);
            if (ai_bucket)
            {
                game_results_player_vs_ai_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), player_index_to_contiguous_index(source_player_index), ai_bucket->type, ai_bucket->bucket_class, static_cast<e_game_results_player_vs_ai_statistic>(0), 1);
                if (game_is_multiplayer())
                {
                    game_results_insert_ai_kill_event(source_player_index, dead_object_index, damage_reporting_info, 0);
                }
            }
        }
    }
    if (incident_id == 0x1E0002 && target_player_index != NONE)
    {
        game_results_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(target_player_index), player_get_multiplayer_team(target_player_index), static_cast<e_game_results_statistic>(10), 1);
        game_results_damage_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(target_player_index), static_cast<e_game_results_damage_statistic>(1), *reinterpret_cast<c_enum_no_init<e_damage_reporting_type, unsigned char, 0, 82> const *>(&damage_reporting_info), 1);
        if (source_player_index != NONE)
        {
            game_results_player_vs_player_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(target_player_index), DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), static_cast<e_game_results_player_vs_player_statistic>(1), 1);
        }
        else if (killing_object_index != NONE && game_is_multiplayer())
        {
            game_results_insert_ai_death_event(target_player_index, killing_object_index, damage_reporting_info, 0);
        }
    }
    if ((incident_id == 0x1E0001 || incident_id == 0x1E000F) && source_player_index != NONE)
    {
        game_results_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), player_get_multiplayer_team(source_player_index), static_cast<e_game_results_statistic>(9), 1);
    }
    if (incident_id == 0x1E0003 && source_player_index != NONE)
    {
        game_results_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), player_get_multiplayer_team(source_player_index), static_cast<e_game_results_statistic>(12), 1);
        game_results_player_vs_player_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), static_cast<e_game_results_player_vs_player_statistic>(0), 1);
        game_results_damage_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), static_cast<e_game_results_damage_statistic>(3), *reinterpret_cast<c_enum_no_init<e_damage_reporting_type, unsigned char, 0, 82> const *>(&damage_reporting_info), 1);
        if (game_is_multiplayer())
        {
            game_results_insert_betrayal_event(source_player_index, source_player_index, damage_reporting_info, 0);
        }
    }
    {
        long incident_index = user_interface_find_pgcr_incident(incident_id);
        if (incident_index != NONE && source_player_index != NONE)
        {
            game_results_incident_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), incident_index, 1);
        }
    }
    if (incident_id == 0x1E0019)
    {
        game_results_damage_statistic_increment(DATUM_INDEX_TO_ABSOLUTE_INDEX(source_player_index), static_cast<e_game_results_damage_statistic>(4), *reinterpret_cast<c_enum_no_init<e_damage_reporting_type, unsigned char, 0, 82> const *>(&damage_reporting_info), 1);
    }
    if (current_game_engine())
    {
        game_engine_get_statborg()->handle_incident(incident_id, source_player_index, target_player_index);
    }
}

bool game_results_incremental_update_clear_for_comparison(s_game_results_incremental_update * update_a, s_game_results_incremental_update * update_b)
{
    bool equal = true;
    reinterpret_cast<s_game_results_incremental_update_layout *>(update_a)->cleared_for_comparison = true;
    reinterpret_cast<s_game_results_incremental_update_layout *>(update_b)->cleared_for_comparison = true;

    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        s_game_results_player_data_update * player_a = &reinterpret_cast<s_game_results_incremental_update_layout *>(update_a)->players[player_index];
        s_game_results_player_data_update * player_b = &reinterpret_cast<s_game_results_incremental_update_layout *>(update_b)->players[player_index];
        s_game_results_player_data_update * player_data_updates[2] = { player_a, player_b };
        equal = equal && (player_a->flags == player_b->flags);
        equal = equal && (player_a->configuration_from_client_flags == player_b->configuration_from_client_flags);
        equal = equal && (player_a->configuration_from_host_flags == player_b->configuration_from_host_flags);
        if (equal)
        {
            if (!player_a->flags.test(static_cast<e_player_data_update_bit>(0)))
            {
                for (unsigned long index = 0; index < 2; index++)
                {
                    reinterpret_cast<unsigned char *>(player_data_updates[index])[0x10] = 0;
                    reinterpret_cast<unsigned char *>(player_data_updates[index])[0x108] = 0;
                }
            }
            if (!player_a->flags.test(static_cast<e_player_data_update_bit>(1)))
            {
                for (unsigned long index = 0; index < 2; index++)
                {
                    memset(reinterpret_cast<unsigned char *>(player_data_updates[index]) + 0x17, 0, 8);
                    memset(reinterpret_cast<unsigned char *>(player_data_updates[index]) + 0x11, 0, 6);
                }
            }
            if (!player_a->flags.test(static_cast<e_player_data_update_bit>(2)))
            {
                for (unsigned long index = 0; index < 2; index++)
                {
                    memset(reinterpret_cast<unsigned char *>(player_data_updates[index]) + 0x20, 0, 0xE8);
                }
            }
            if (!player_a->flags.test(static_cast<e_player_data_update_bit>(3)))
            {
                for (unsigned long index = 0; index < 2; index++)
                {
                    reinterpret_cast<c_flags_no_init<long, unsigned long, 16> *>(reinterpret_cast<unsigned char *>(player_data_updates[index]) + 0x12C)->clear();
                }
            }
            if (!player_a->flags.test(static_cast<e_player_data_update_bit>(4)))
            {
                for (unsigned long index = 0; index < 2; index++)
                {
                    *reinterpret_cast<unsigned short *>(reinterpret_cast<unsigned char *>(player_data_updates[index]) + 0x132) = 0;
                }
            }
            for (unsigned long index = 0; index < 2; index++)
            {
                reinterpret_cast<c_big_flags_typed_no_init<long, 256> *>(reinterpret_cast<unsigned char *>(player_data_updates[index]) + 0x10C)->clear();
                reinterpret_cast<c_flags_no_init<long, unsigned long, 16> *>(reinterpret_cast<unsigned char *>(player_data_updates[index]) + 0x12C)->clear();
            }
            if (player_a->flags.test(static_cast<e_player_data_update_bit>(2)))
            {
                player_configuration_client_clear_for_comparison(reinterpret_cast<s_player_configuration_from_client *>(reinterpret_cast<unsigned char *>(player_a) + 0x20), static_cast<e_player_configuration_encoding_type>(0), player_a->configuration_from_client_flags);
                player_configuration_client_clear_for_comparison(reinterpret_cast<s_player_configuration_from_client *>(reinterpret_cast<unsigned char *>(player_b) + 0x20), static_cast<e_player_configuration_encoding_type>(0), player_b->configuration_from_client_flags);
                player_configuration_host_clear_for_comparison(reinterpret_cast<s_player_configuration_from_host *>(reinterpret_cast<unsigned char *>(player_a) + 0xD8), static_cast<e_player_configuration_encoding_type>(0), player_a->configuration_from_host_flags);
                player_configuration_host_clear_for_comparison(reinterpret_cast<s_player_configuration_from_host *>(reinterpret_cast<unsigned char *>(player_b) + 0xD8), static_cast<e_player_configuration_encoding_type>(0), player_b->configuration_from_host_flags);
            }
        }
    }

    for (long machine_index = 0; machine_index < 16; machine_index++)
    {
        s_game_results_machine_data_update_layout * machine_updates[2] =
        {
            &reinterpret_cast<s_game_results_incremental_update_layout *>(update_a)->machines[machine_index],
            &reinterpret_cast<s_game_results_incremental_update_layout *>(update_b)->machines[machine_index],
        };
        equal = equal && (machine_updates[0]->flags == machine_updates[1]->flags);
        if (equal)
        {
            for (unsigned long index = 0; index < 2; index++)
            {
                if (!machine_updates[index]->flags.test(static_cast<e_machine_data_update_bit>(0)))
                {
                    memset(machine_updates[index]->data.identifier, 0, 6);
                }
                if (!machine_updates[index]->flags.test(static_cast<e_machine_data_update_bit>(1)))
                {
                    machine_updates[index]->data.exists = false;
                    machine_updates[index]->data.connected = false;
                    machine_updates[index]->data.initial_host = false;
                    machine_updates[index]->data.host = false;
                    machine_updates[index]->data.leave_reason = _game_results_leave_reason_none;
                }
                for (long bandwidth_index = 0; bandwidth_index < 5; bandwidth_index++)
                {
                    e_machine_data_update_bit bit = static_cast<e_machine_data_update_bit>(bandwidth_index + 2);
                    if (!machine_updates[index]->flags.test(bit))
                    {
                        machine_updates[index]->data.bandwidth_events[bandwidth_index] = 0;
                    }
                }
            }
        }
    }

    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        s_real_statistic_array_update<6> * first_griefing_update = &reinterpret_cast<s_game_results_incremental_update_layout *>(update_a)->player_statistics[player_index].griefing_statistics;
        s_real_statistic_array_update<6> * second_griefing_update = &reinterpret_cast<s_game_results_incremental_update_layout *>(update_b)->player_statistics[player_index].griefing_statistics;
        equal = equal && (first_griefing_update->flags == second_griefing_update->flags);
        if (equal)
        {
            for (long statistic_index = 0; statistic_index < 6; statistic_index++)
            {
                if (first_griefing_update->flags.test(static_cast<char>(statistic_index)))
                {
                    equal = equal && c_bitstream::compare_quantized_reals(
                        first_griefing_update->values[statistic_index],
                        second_griefing_update->values[statistic_index],
                        g_game_results_griefing_statistic_definitions[statistic_index].minimum_value,
                        g_game_results_griefing_statistic_definitions[statistic_index].maximum_value,
                        g_game_results_griefing_statistic_definitions[statistic_index].encoding_bits,
                        g_game_results_griefing_statistic_definitions[statistic_index].exact_zero,
                        g_game_results_griefing_statistic_definitions[statistic_index].exact_endpoints,
                        false);
                    if (equal)
                    {
                        first_griefing_update->values[statistic_index] = 0.0f;
                        second_griefing_update->values[statistic_index] = 0.0f;
                    }
                }
            }
        }
        first_griefing_update->flags.clear();
        second_griefing_update->flags.clear();
    }

    return equal;
}

void game_results_award_completion_from_finalized_results(c_game_results const * game_results)
{
    long player_count = 0;
    long team_count = 0;
    for (unsigned long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        if (reinterpret_cast<s_game_results_player_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xFB08)[player_index].exists)
        {
            player_count++;
        }
    }
    if (reinterpret_cast<unsigned char const *>(game_results)[0xD0])
    {
        for (unsigned long team_index = 0; team_index < 16; team_index++)
        {
            if (reinterpret_cast<c_game_results::s_game_results_team_data const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x10F08)[team_index].exists)
            {
                team_count++;
            }
        }
    }

    s_game_completion_overrides completion_overrides;
    memset(&completion_overrides, 0, sizeof(completion_overrides));
    if (game_results->is_matchmade_game)
    {
        if (reinterpret_cast<s_game_set_replicated_data const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xAC)->flags.test(static_cast<e_game_set_replicated_data_flags>(0)))
        {
            s_game_set_replicated_data const * replicated_data = reinterpret_cast<s_game_set_replicated_data const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xAC);
            completion_overrides.cookie_earn_scaling_factor = replicated_data->cookie_earn_scaling_factor;
            completion_overrides.cookie_winner_bonus_scaling_factor = replicated_data->cookie_winner_bonus_scaling_factor;
            completion_overrides.cookie_performance_scaling_factor = replicated_data->cookie_performance_scaling_factor;
            completion_overrides.valid = true;
        }
    }

    for (unsigned long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        if (reinterpret_cast<s_game_results_player_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xFB08)[player_index].exists)
        {
            e_controller_index controller_index = game_results_get_local_controller_from_player(game_results, player_index);
            if (controller_index >= 0 && controller_index < k_number_of_controllers)
            {
                s_game_completion_results completion_results;
                memset(&completion_results, 0, sizeof(completion_results));
                switch (*reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xD4))
                {
                case 1:
                    if (game_results->is_matchmade_game)
                    {
                        completion_results.category = 0;
                        completion_results.difficulty_level = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xDC);
                    }
                    else
                    {
                        completion_results.category = 2;
                        completion_results.difficulty_level = 3;
                    }
                    break;
                case 2:
                    if (game_results->is_matchmade_game)
                    {
                        completion_results.category = 1;
                        completion_results.difficulty_level = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xDC);
                    }
                    else
                    {
                        completion_results.category = 2;
                        completion_results.difficulty_level = 3;
                    }
                    break;
                case 3:
                    completion_results.category = 2;
                    if (game_results->is_matchmade_game)
                    {
                        switch (static_cast<e_hopper_player_investment_category>(*reinterpret_cast<c_enum_no_init<e_hopper_player_investment_category, unsigned char, static_cast<e_hopper_player_investment_category>(0), static_cast<e_hopper_player_investment_category>(3)> const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x70)))
                        {
                        case 0:
                            completion_results.multiplayer_mode = 0;
                            break;
                        case 1:
                            completion_results.multiplayer_mode = 2;
                            break;
                        case 2:
                            completion_results.multiplayer_mode = 1;
                            break;
                        default:
                            halt_tag_debug_untracked_jul_11_2011(6065, "bad investment category");
                            break;
                        }
                    }
                    else
                    {
                        completion_results.multiplayer_mode = 3;
                    }
                    break;
                default:
                    halt_tag_debug_untracked_jul_11_2011(6076, "bad game mode");
                    break;
                }

                if (!player_rewards_reward_state_ever_online(controller_index))
                {
                    completion_results.category = 3;
                    completion_results.multiplayer_mode = 0;
                }

                completion_results.game_duration_seconds = game_ticks_to_seconds_ceil(reinterpret_cast<s_game_results_player_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xFB08)[player_index].ticks_played);
                completion_results.winner = game_results_player_won_uncontested(player_index, game_results);
                if (reinterpret_cast<unsigned char const *>(game_results)[0xD0])
                {
                    assert_tag_debug_untracked_jul_11_2011(6096, team_count >= 1);
                    completion_results.performance_bonus = reinterpret_cast<c_game_results::s_game_results_team_data const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x10F08)[*reinterpret_cast<c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, static_cast<char>(16)> const *>(reinterpret_cast<unsigned char const *>(&reinterpret_cast<s_game_results_player_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xFB08)[player_index]) + 0xE8)].standing < ((team_count + 1) / 2);
                }
                else
                {
                    assert_tag_debug_untracked_jul_11_2011(6104, player_count >= 1);
                    completion_results.performance_bonus = reinterpret_cast<s_game_results_player_data_layout const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xFB08)[player_index].standing < ((player_count + 1) / 2);
                }

                generate_event(_event_message, "networking:game_results:completion: fetching cookie award for controller %d with category %d subcategory %d length %d won %s placed %s",
                    controller_index,
                    completion_results.category,
                    completion_results.multiplayer_mode,
                    completion_results.game_duration_seconds,
                    completion_results.winner ? "YES" : "NO",
                    completion_results.performance_bonus ? "YES" : "NO");

                if (completion_overrides.valid)
                {
                    generate_event(_event_message, "networking:game_results:completion: OVERRIDE scalars: earn %f win %f perf %f",
                        completion_overrides.cookie_earn_scaling_factor,
                        completion_overrides.cookie_winner_bonus_scaling_factor,
                        completion_overrides.cookie_performance_scaling_factor);
                }

                s_game_completion_cookie_result award;
                if (!game_completion_rewards_get_cookie_award(controller_index, &completion_results, &completion_overrides, &award))
                {
                    generate_event(_event_critical, "networking:game_results: failed to get end game completion cookie award!");
                }
                else
                {
                    generate_event(_event_message, "networking:game_results:completion: cookies - time %d winning %d",
                        award.time_spent_cookies,
                        award.time_spent_and_performance_cookies);
                    player_rewards_add_cookies_to_controller(controller_index, award.time_spent_cookies, _cookie_award_client_authoritative_type_time_spent);
                    {
                        long winning_cookies = (award.time_spent_and_performance_cookies - award.time_spent_cookies < 0) ? 0 : (award.time_spent_and_performance_cookies - award.time_spent_cookies);
                        player_rewards_add_cookies_to_controller(controller_index, winning_cookies, _cookie_award_client_authoritative_type_winning);
                    }
                }

                if (game_results->is_matchmade_game)
                {
                    if (completion_results.game_duration_seconds < *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x7C))
                    {
                        generate_event(_event_message, "networking:game_results:completion: jackpot [%d] not being awarded due to time played [%d/%d]",
                            *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x78),
                            *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x7C),
                            completion_results.game_duration_seconds);
                    }
                    else
                    {
                        generate_event(_event_message, "networking:game_results:completion: jackpot - %d", *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x78));
                        player_rewards_add_cookies_to_controller(controller_index, *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(game_results) + 0x78), _cookie_award_client_authoritative_type_slot_machine);
                    }
                }
            }
        }
    }
}

void game_results_notify_player_indices_changed(void)
{
    long previous_player_indices[k_maximum_players];
    long old_to_new[k_maximum_players];
    if (game_results_get_game_recording() && !game_results_get_game_finalized())
    {
        c_game_results * game_results = &g_current_game_results;
        assert_tag_debug_untracked_jul_11_2011(1550, game_results->validate());

        for (long index = 0; index < k_maximum_players; index++)
        {
            previous_player_indices[index] = NONE;
            old_to_new[index] = NONE;
        }

        for (long player_index = 0; player_index < k_maximum_players; player_index++)
        {
            player_datum const * player = static_cast<player_datum const *>(player_try_and_get_absolute(player_index));
            if (player)
            {
                long old_player_index = game_results_get_player_index_from_player_identifier(&player->player_identifier);
                if (old_player_index != NONE)
                {
                    if (old_to_new[old_player_index] == NONE)
                    {
                        old_to_new[old_player_index] = player_index;
                        previous_player_indices[player_index] = old_player_index;
                    }
                    else
                    {
                        generate_event(_event_error, "networking:game:results: two players found to have same player identifiers [#%d], [#%d]", player_index, old_to_new[old_player_index]);
                    }
                }
            }
        }

        {
            s_game_results_player_data old_players[k_maximum_players];
            memcpy(old_players, game_results->players, sizeof(old_players));
            for (long player_index = 0; player_index < k_maximum_players; player_index++)
            {
                player_datum const * player = static_cast<player_datum const *>(player_try_and_get_absolute(player_index));
                long old_player_index = previous_player_indices[player_index];
                if (player)
                {
                    if (old_player_index == NONE)
                    {
                        game_results->players[player_index].exists = true;
                        game_results->players[player_index].player_identifier = player->player_identifier;
                        game_results->players[player_index].machine_identifier = player->machine_identifier;
                        if (game_results->get_machine_index(&game_results->players[player_index].machine_identifier) == NONE)
                        {
                            game_results->add_machine(&game_results->players[player_index].machine_identifier);
                        }
                        game_results->players[player_index].configuration = *reinterpret_cast<s_player_configuration const *>(reinterpret_cast<unsigned char const *>(player) + 0xB0);
                        reinterpret_cast<s_game_results_player_data_layout *>(&game_results->players[player_index])->standing = static_cast<char>(NONE);
                        *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&game_results->players[player_index]) + 0x138) = 0;
                    }
                    else
                    {
                        game_results->players[player_index] = old_players[old_player_index];
                        vassert_tag_debug_untracked_jul_11_2011(1627, game_results->get_machine_index(&game_results->players[player_index].machine_identifier) != NONE, "game_results->get_machine_index(&game_results->players[player_index].machine_identifier) != NONE");
                    }
                }
            }
        }
        {
            s_game_results_player_statistics old_player_statistics[k_maximum_players];
            memcpy(old_player_statistics, game_results->player_statistics, sizeof(old_player_statistics));
            for (long player_index = 0; player_index < k_maximum_players; player_index++)
            {
                long old_player_index = previous_player_indices[player_index];
                if (old_player_index == NONE)
                {
                    memset(&game_results->player_statistics[player_index], 0, sizeof(s_game_results_player_statistics));
                }
                else
                {
                    game_results->player_statistics[player_index] = old_player_statistics[old_player_index];
                }
            }
        }
        {
            s_integer_statistic old_pvp[k_maximum_players][k_maximum_players][2];
            memcpy(old_pvp, game_results->player_vs_player, sizeof(old_pvp));
            for (long subject_index = 0; subject_index < k_maximum_players; subject_index++)
            {
                for (long reference_index = 0; reference_index < k_maximum_players; reference_index++)
                {
                    long old_opponent_index = previous_player_indices[reference_index];
                    long old_player_index = previous_player_indices[subject_index];
                    if (old_opponent_index != NONE && old_player_index != NONE)
                    {
                        memcpy(&game_results->player_vs_player[subject_index][reference_index], &old_pvp[old_player_index][old_opponent_index], sizeof(old_pvp[0][0]));
                    }
                    else
                    {
                        memset(&game_results->player_vs_player[subject_index][reference_index], 0, sizeof(old_pvp[0][0]));
                    }
                }
            }
        }
        bool const remap_other_player[9] = { false, true, false, true, false, false, false, false, false };
        for (unsigned long event_index = 0; event_index < 2000; event_index++)
        {
            s_game_results_event * event = &game_results->events.events[event_index];
            {
                long player_index = static_cast<long>(event->player_index);
                if (player_index >= 0 && player_index < k_maximum_players)
                {
                    event->player_index = static_cast<char>(old_to_new[player_index]);
                }
                else
                {
                    event->player_index = static_cast<char>(NONE);
                }
            }
            if (remap_other_player[event->type])
            {
                long other_player_index = static_cast<long>(event->other_index);
                if (other_player_index >= 0 && other_player_index < k_maximum_players)
                {
                    event->other_index = static_cast<char>(old_to_new[other_player_index]);
                }
                else
                {
                    event->other_index = static_cast<char>(NONE);
                }
            }
        }

        assert_tag_debug_untracked_jul_11_2011(1732, game_results->validate());
    }
}


void game_results_initialize_for_new_map(void)
{
    generate_event(_event_status, "networking:game:results: game results initialized for new map");
    if (g_game_results_globals.player_rewards_reconciliation_pending)
    {
        if (g_current_game_results.finalized)
        {
            game_results_reconcile_player_rewards();
        }
        else
        {
            generate_event(_event_error, "networking:game:results: player_rewards_reconciliation_pending, but game results not finalized, how did this happen?");
        }
    }

    if (game_engine_running())
    {
        s_game_options const * options = game_options_get();
        c_game_results * game_results = &g_current_game_results;

        game_results_clear();
        assert_tag_debug_untracked_jul_11_2011(355, !game_results->initialized);

        *reinterpret_cast<unsigned __int64 *>(reinterpret_cast<unsigned char *>(game_results) + 0xC8) = *reinterpret_cast<unsigned __int64 const *>(reinterpret_cast<unsigned char const *>(options) + 0x10);
        if (reinterpret_cast<unsigned char const *>(options)[0xFA50])
        {
            game_results->is_matchmade_game = true;
            game_results->matchmaking_options = options->matchmaking_options;
            vassert_tag_debug_untracked_jul_11_2011(365, game_results->matchmaking_options.hopper_identifier != 0xFFFF, "game_results->matchmaking_options.hopper_identifier != _hopper_id_none");
            generate_event(_event_message, "networking:game:results: hopper %S [%d] ranked %d team based %d",
                game_results->matchmaking_options.hopper_name,
                game_results->matchmaking_options.hopper_identifier,
                game_results->matchmaking_options.flags.test(static_cast<e_game_matchmaking_options_flags>(1)),
                game_results->matchmaking_options.flags.test(static_cast<e_game_matchmaking_options_flags>(0)));
        }

        *reinterpret_cast<e_game_mode *>(reinterpret_cast<unsigned char *>(game_results) + 0xD4) = options->game_mode;
        *reinterpret_cast<unsigned __int64 *>(reinterpret_cast<unsigned char *>(game_results) + 0xC8) = *reinterpret_cast<unsigned __int64 const *>(reinterpret_cast<unsigned char const *>(options) + 0x10);
        reinterpret_cast<c_game_variant *>(reinterpret_cast<unsigned char *>(game_results) + 0x160)->copy_from_and_validate(reinterpret_cast<c_game_variant const *>(reinterpret_cast<unsigned char const *>(options) + 0x28));
        game_results->game_options.primary_skulls = options->active_skulls;
        *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_results) + 0xDC) = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(options) + 0xF9CC);
        reinterpret_cast<unsigned char *>(game_results)[0xD1] = reinterpret_cast<unsigned char const *>(options)[0xF9D8];
        csstrnzcpy(reinterpret_cast<char *>(reinterpret_cast<unsigned char *>(game_results) + 0xE0), reinterpret_cast<char const *>(reinterpret_cast<unsigned char const *>(options) + 0xF938), 0x80);
        ustrncpy(reinterpret_cast<wchar_t *>(reinterpret_cast<unsigned char *>(game_results) + 0xF9A0), reinterpret_cast<c_opaque_data<c_map_variant, 0xD9B0, 4> const *>(reinterpret_cast<unsigned char const *>(options) + 0xFAF8)->get_const()->get_name(), 32);
        if (game_has_map_variant())
        {
            *reinterpret_cast<unsigned __int64 *>(reinterpret_cast<unsigned char *>(game_results) + 0xF998) = reinterpret_cast<c_opaque_data<c_map_variant, 0xD9B0, 4> const *>(reinterpret_cast<unsigned char const *>(options) + 0xFAF8)->get_const()->get_unique_id();
        }
        *reinterpret_cast<unsigned __int64 *>(reinterpret_cast<unsigned char *>(game_results) + 0xF968) = reinterpret_cast<c_game_variant const *>(reinterpret_cast<unsigned char const *>(options) + 0x28)->get_unique_id();
        *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_results) + 0xF990) = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(options) + 0xF830);
        memcpy(reinterpret_cast<unsigned char *>(game_results) + 0xF9E0, reinterpret_cast<unsigned char const *>(options) + 0xF834, 0x104);
        *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_results) + 0xF970) = game_engine_get_round_time_limit_seconds();
        *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_results) + 0xF974) = game_engine_get_score_to_win_round();
        *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_results) + 0xF978) = game_engine_get_number_of_rounds();
        *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_results) + 0xF97C) = game_engine_get_custom_statistics_count();
        for (long statistic_index = 0; statistic_index < *reinterpret_cast<long const *>(reinterpret_cast<unsigned char *>(game_results) + 0xF97C); statistic_index++)
        {
            reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_results) + 0xF980)[statistic_index] = game_engine_get_custom_statistic_name_string_offset(get_current_language(), statistic_index);
        }

        for (long player_index = 0; player_index < NUMBEROF(game_results->players); player_index++)
        {
            unsigned char const * po_raw = reinterpret_cast<unsigned char const *>(&(*reinterpret_cast<s_static_array<game_player_options, 16> const *>(reinterpret_cast<unsigned char const *>(options) + 0x1D518))[player_index]);
            unsigned char * result_player = reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]);
            result_player[0] = po_raw[0];
            if (result_player[0])
            {
                memcpy(result_player + 0x07, po_raw + 0x16, 8);
                *reinterpret_cast<s_player_configuration *>(result_player + 0x10) = *reinterpret_cast<s_player_configuration const *>(po_raw + 0x20);
                *reinterpret_cast<s_machine_identifier *>(result_player + 0x01) = *reinterpret_cast<s_machine_identifier const *>(po_raw + 0x10);
                if (game_results->get_machine_index(reinterpret_cast<s_machine_identifier const *>(result_player + 0x01)) == NONE)
                {
                    game_results->add_machine(reinterpret_cast<s_machine_identifier const *>(result_player + 0x01));
                }
                if (!online_xuid_is_guest_account(*reinterpret_cast<unsigned __int64 const *>(result_player + 0x30)) && reinterpret_cast<unsigned char const *>(options)[0xFA50])
                {
                    vassert_tag_debug_untracked_jul_11_2011(432, result_player[0x7C], "result_player->configuration.client.queried_stats.hopper_statistics.valid");
                    vassert_tag_debug_untracked_jul_11_2011(433, result_player[0xEC], "result_player->configuration.host.calculated_stats.hopper_statistics.valid");
                }
                generate_event(_event_message, "networking:game:results: player #%d id %s team %d exp skill %d/%d hopper %d",
                    player_index,
                    player_identifier_get_string(reinterpret_cast<s_player_identifier const *>(result_player + 0x07)),
                    reinterpret_cast<s_game_results_player_data *>(result_player)->configuration.host.team_index,
                    *reinterpret_cast<long const *>(result_player + 0xF0),
                    *reinterpret_cast<long const *>(result_player + 0xF4),
                    *reinterpret_cast<unsigned short const *>(result_player + 0x7E));
            }
        }

        reinterpret_cast<unsigned char *>(game_results)[0xD0] = game_engine_variant_has_teams(reinterpret_cast<c_game_variant const *>(reinterpret_cast<unsigned char *>(game_results) + 0x160));
        if (reinterpret_cast<unsigned char const *>(options)[0xFA50] && game_results->has_teams != game_results->matchmaking_options.flags.test(static_cast<e_game_matchmaking_options_flags>(0)))
        {
            generate_event(_event_error, "networking:game:game_results: game variant/matchmaking team options mismatch! [GAME_RESULTS %s != HOPPER %s]",
                reinterpret_cast<unsigned char *>(game_results)[0xD0] ? "YES" : "NO",
                game_results->matchmaking_options.flags.test(static_cast<e_game_matchmaking_options_flags>(0)) ? "YES" : "NO");
        }

        if (reinterpret_cast<unsigned char *>(game_results)[0xD0])
        {
            for (unsigned long player_index = 0; player_index < NUMBEROF(game_results->players); player_index++)
            {
                unsigned char * result_player = reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]);
                if (result_player[0])
                {
                    e_multiplayer_team team_index = *reinterpret_cast<c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, static_cast<char>(16)> const *>(result_player + 0xE8);
                    if (team_index >= 0 && static_cast<unsigned long>(team_index) < 16)
                    {
                        if (!reinterpret_cast<c_game_results::s_game_results_team_data *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F08)[team_index].exists)
                        {
                            reinterpret_cast<c_game_results::s_game_results_team_data *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F08)[team_index].exists = true;
                            reinterpret_cast<c_game_results::s_game_results_team_data *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F08)[team_index].standing = static_cast<char>(NONE);
                            reinterpret_cast<c_game_results::s_game_results_team_data *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F08)[team_index].score = 0;
                        }
                    }
                }
            }
        }

        for (unsigned long machine_index = 0; machine_index < 16; machine_index++)
        {
            s_game_results_machine_data_layout * machine = &reinterpret_cast<s_game_results_machine_data_layout *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F48)[machine_index];
            if (machine->exists)
            {
                machine->host = false;
                machine->initial_host = false;
            }
        }

        if (current_game_variant())
        {
            s_content_item_metadata const * metadata = current_game_variant()->get_active_variant()->get_metadata();
            game_results->session.gui_game_mode = network_squad_session_get_ui_game_mode();
            game_results->session.game_engine_type = game_engine_get_type();
            reinterpret_cast<unsigned char *>(game_results)[0xC4] = reinterpret_cast<unsigned char const *>(metadata)[0x30];
        }

        build_game_engine_snapshot(reinterpret_cast<s_game_results_game_engine_snapshot *>(reinterpret_cast<unsigned char *>(game_results) + 0x368E8));
        game_results->initialized = true;
        assert_tag_debug_untracked_jul_11_2011(516, game_results->validate());
        generate_event(_event_status, "networking:game:results: game results initialized from game options");
        if (game_is_authoritative())
        {
            game_results_start_recording();
        }
        memset(&g_game_results_globals.local_player_rewards_cache, 0, sizeof(g_game_results_globals.local_player_rewards_cache));
        g_game_results_globals.player_rewards_reconciliation_pending = false;
        online_dump_machine_info(*reinterpret_cast<unsigned __int64 const *>(reinterpret_cast<unsigned char const *>(options) + 0x10));
        if (!game_results->is_matchmade_game)
        {
            c_network_session * session = NULL;
            network_session_interface_get_interactive_session(&session);
            game_lsp_capture_machine_session_info(session);
        }
    }
}

void game_results_update(void)
{
    static unsigned long profile_initialized = 0;
    static long profile_definition_index = 0;
    if (!(profile_initialized & 1))
    {
        profile_initialized |= 1;
        profile_definition_index = profiler_add_new_definition("game_results_update", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 616);
    }
    c_profile_instance profile(profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    c_game_results * game_results = &g_current_game_results;
    {
        bool in_game = game_engine_running();
        bool should_be_recording = in_game && game_is_authoritative() && !game_is_playback();
        vassert_tag_debug_untracked_jul_11_2011(628, game_results_get_game_recording() == should_be_recording, "game_results_get_game_recording()==should_be_recording");
        if (game_results_get_game_recording())
        {
            assert_tag_debug_untracked_jul_11_2011(631, !game_results_get_game_updating());
        }
        if (game_results_get_game_updating())
        {
            assert_tag_debug_untracked_jul_11_2011(637, !game_results_get_game_recording());
            assert_tag_debug_untracked_jul_11_2011(638, !game_is_authoritative());
        }

        if (game_results_get_game_recording())
        {
            assert_tag_debug_untracked_jul_11_2011(646, game_results->initialized);
            assert_tag_debug_untracked_jul_11_2011(647, game_results->validate());
            if (!game_results->finalized)
            {
                for (e_multiplayer_team team_index = static_cast<e_multiplayer_team>(0); team_index < 16; team_index++)
                {
                    if (game_engine_is_team_ever_active(team_index))
                    {
                        c_game_results::s_game_results_team_data * result_team_data = &GR_TEAMS[team_index];
                        assert_tag_debug_untracked_jul_11_2011(658, result_team_data->exists);
                    }
                }

                for (long player_index = 0; player_index < k_maximum_players; player_index++)
                {
                    unsigned char * result_player_data = reinterpret_cast<unsigned char *>(&GR_PLAYERS[player_index]);
                    unsigned char const * player = reinterpret_cast<unsigned char const *>(player_try_and_get_absolute(player_index));
                    if (player)
                    {
                        vassert_tag_debug_untracked_jul_11_2011(673, result_player_data[0], "result_player_data->exists");
                        vassert_tag_debug_untracked_jul_11_2011(678, memcmp(result_player_data + 0x07, player + 0x08, 8) == 0, "memcmp( &result_player_data->player_identifier, &player->player_identifier, sizeof(result_player_data->player_identifier))==0");
                        if (!g_current_game_results.is_matchmade_game)
                        {
                            *reinterpret_cast<s_player_configuration_copy_block *>(result_player_data + 0x10) = *reinterpret_cast<s_player_configuration_copy_block const *>(player + 0xB0);
                        }
                        if (reinterpret_cast<unsigned char const *>(game_results)[0xD0])
                        {
                            e_multiplayer_team team_index = *reinterpret_cast<c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, static_cast<char>(16)> const *>(result_player_data + 0xE8);
                            if (team_index >= 0 && static_cast<unsigned long>(team_index) < 16)
                            {
                                c_game_results::s_game_results_team_data * result_team_data = &GR_TEAMS[team_index];
                                assert_tag_debug_untracked_jul_11_2011(695, result_team_data->exists);
                            }
                        }
                        GR_PLAYER_STATS[player_index].statistics[0].value = 1;
                        if (!reinterpret_cast<c_flags_no_init<e_player_flags, unsigned long, k_player_flag_count> const *>(player + 0x04)->test(static_cast<e_player_flags>(1)))
                        {
                            *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&GR_PLAYERS[player_index]) + 0x138) += 1;
                        }
                        {
                            s_user_interface_session_player_index session_player_index;
                            if (user_interface_interactive_session_get_player_index(reinterpret_cast<s_player_identifier const *>(result_player_data + 0x07), &session_player_index))
                            {
                                c_flags<long, unsigned long, 16> interactive_session_mute_mask(0);
                                c_flags_no_init<long, unsigned long, 16> voluntary_mute_mask;
                                voluntary_mute_mask.clear();
                                if (user_interface_voice_get_voluntary_mute_mask(&session_player_index, &interactive_session_mute_mask))
                                {
                                    for (long other_session_index = 0; other_session_index < 16; other_session_index++)
                                    {
                                        if (interactive_session_mute_mask.test(other_session_index))
                                        {
                                            s_user_interface_session_player_index other_player_index;
                                            user_interface_interactive_session_build_session_player_index_from_absolute(other_session_index, &other_player_index);
                                            s_player_identifier const * other_identifier = user_interface_interactive_session_get_player_identifier(&other_player_index);
                                            if (other_identifier)
                                            {
                                                long other_result_index = game_results_get_player_index_from_player_identifier(other_identifier);
                                                voluntary_mute_mask.set(other_result_index, true);
                                            }
                                            else
                                            {
                                                generate_event(_event_warning, "networking:game_results: Failed to find player in game results who matches player in interactive session (game_results_update()).");
                                            }
                                        }
                                    }
                                    *reinterpret_cast<c_flags_no_init<long, unsigned long, 16> *>(result_player_data + 0x11C) = voluntary_mute_mask;
                                }
                            }
                        }

                    }
                    else if (result_player_data[0])
                    {
                        static long missing_player_warning_count = 0;
                        if (missing_player_warning_count++ < 1)
                        {
                            generate_event(_event_warning, "game_results: found a player [%d] who does not exist in the world but exists in game results (probably happened due to joins in progress or migration)", player_index);
                        }
                    }
                }

                if (game_engine_scoring_update_leaders_is_dirty())
                {
                    s_game_engine_score_list score_list;
                    game_engine_scoring_build_score_list(&score_list, true, false);
                    for (long index = 0; index < score_list.team_count; index++)
                    {
                        e_multiplayer_team team_index = score_list.team_indices[index];
                        c_game_results::s_game_results_team_data * result_team_data = &GR_TEAMS[team_index];
                        long standing = score_list.team_compound_ranks[index] / 2;
                        vassert_tag_debug_untracked_jul_11_2011(800, standing>=0 && standing<16, "standing>=0 && standing<k_multiplayer_max_team_game_and_ffa_game_team_count");
                        result_team_data->standing = static_cast<char>(standing);
                        static long const k_maximum_team_score = 32767;
                        result_team_data->score = static_cast<short>(int_pin<long, long, long>(game_engine_get_team_score(team_index), 0, k_maximum_team_score));
                    }

                    vassert_tag_debug_untracked_jul_11_2011(806, VALID_COUNT(score_list.player_count, 16u), "VALID_COUNT(score_list.player_count, NUMBEROF(score_list.player_indices))");
                    vassert_tag_debug_untracked_jul_11_2011(807, VALID_COUNT(score_list.player_count, 16u), "VALID_COUNT(score_list.player_count, NUMBEROF(score_list.player_compound_ranks))");
                    for (long index = 0; index < score_list.player_count; index++)
                    {
                        long player_datum_index = score_list.player_indices[index];
                        long player_absolute_index = player_datum_index & 0xFFFF;
                        s_game_results_player_data_layout * player_results = reinterpret_cast<s_game_results_player_data_layout *>(&GR_PLAYERS[player_absolute_index]);
                        long standing = score_list.player_compound_ranks[index] / 2;
                        vassert_tag_debug_untracked_jul_11_2011(816, standing>=0 && standing<16, "standing>=0 && standing<k_maximum_players");
                        player_results->standing = static_cast<char>(standing);
                    }
                }

                {
                    s_transport_unique_identifier const * local_machine_identifier = transport_unique_identifier_get();
                    for (long machine_index = 0; machine_index < 16; machine_index++)
                    {
                        s_game_results_machine_data_layout * machine = &reinterpret_cast<s_game_results_machine_data_layout *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F48)[machine_index];
                        if (machine->exists)
                        {
                            if (memcmp(local_machine_identifier, machine->identifier, 6) == 0)
                            {
                                machine->host = true;
                                machine->connected = true;
                            }
                            else
                            {
                                machine->host = false;
                                machine->connected = simulation_get_machine_connectivity(reinterpret_cast<s_machine_identifier const *>(machine->identifier));
                                unsigned long event_index;
                                long bandwidth_events[5];
                                if (simulation_get_machine_bandwidth_events(reinterpret_cast<s_machine_identifier const *>(machine->identifier), 5, bandwidth_events))
                                {
                                    for (event_index = 0; event_index < 5; event_index++)
                                    {
                                        machine->bandwidth_events[event_index] = static_cast<unsigned char>(PIN(bandwidth_events[event_index], 0, 255));
                                    }
                                }
                            }
                        }
                    }
                }

                build_game_engine_snapshot(reinterpret_cast<s_game_results_game_engine_snapshot *>(reinterpret_cast<unsigned char *>(game_results) + 0x368E8));
                if (!game_results->has_stats)
                {
                    game_results_set_game_started();
                }
            }
            assert_tag_debug_untracked_jul_11_2011(871, game_results->validate());
        }
    }
}

void game_results_finalize(void)
{
    c_game_results * game_results = &g_current_game_results;
    assert_tag_debug_untracked_jul_11_2011(897, game_results->initialized);
    assert_tag_debug_untracked_jul_11_2011(898, !game_results->finalized);

    if (!game_in_progress())
    {
        generate_event(_event_warning, "networking:game:results: finalizing game options without game_options being availabe");
    }
    else
    {
        s_game_options const * game_options = game_options_get();
        if (game_results->matchmaking_options.hopper_identifier != *reinterpret_cast<unsigned short const *>(reinterpret_cast<unsigned char const *>(game_options) + 0xFA56))
        {
            generate_event(_event_warning, "networking:game:results: game results hopper (%d) does not match game options hopper (%d)",
                game_results->matchmaking_options.hopper_identifier,
                *reinterpret_cast<unsigned short const *>(reinterpret_cast<unsigned char const *>(game_options) + 0xFA56));
        }
        if (*reinterpret_cast<unsigned __int64 const *>(reinterpret_cast<unsigned char *>(game_results) + 0xC8) != *reinterpret_cast<unsigned __int64 const *>(reinterpret_cast<unsigned char const *>(game_options) + 0x10))
        {
            generate_event(_event_warning, "networking:game:results: game results game instance (%I64d) does not match game options game instance (%I64d)",
                *reinterpret_cast<unsigned __int64 const *>(reinterpret_cast<unsigned char *>(game_results) + 0xC8),
                *reinterpret_cast<unsigned __int64 const *>(reinterpret_cast<unsigned char const *>(game_options) + 0x10));
        }
        if (memcmp(reinterpret_cast<unsigned char *>(game_results) + 0x160, reinterpret_cast<unsigned char const *>(game_options) + 0x28, 0xF804) != 0)
        {
            generate_event(_event_warning, "networking:game:results: game results game variant does not match game options game variant");
        }
        if (*reinterpret_cast<long const *>(reinterpret_cast<unsigned char *>(game_results) + 0xF990) != *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(game_options) + 0xF830))
        {
            generate_event(_event_warning, "networking:game:results: game results map id (%d) does not match game options map id (%d)",
                *reinterpret_cast<long const *>(reinterpret_cast<unsigned char *>(game_results) + 0xF990),
                *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(game_options) + 0xF830));
        }
    }

    if (campaign_metagame_enabled())
    {
        s_campaign_metagame_runtime_globals const * campaign_metagame_globals = campaign_metagame_runtime_globals_get();
        s_campaign_metagame_runtime_globals_secondary const * campaign_metagame_globals_secondary = campaign_metagame_runtime_globals_secondary_get();
        vassert_tag_debug_untracked_jul_11_2011(949, (reinterpret_cast<c_flags_no_init<s_campaign_metagame_runtime_globals::e_metagame_flags, unsigned char, 5> const *>(reinterpret_cast<unsigned char const *>(campaign_metagame_globals) + 0xEE)->test(static_cast<s_campaign_metagame_runtime_globals::e_metagame_flags>(1))), "campaign_metagame_globals->flags.test(s_campaign_metagame_runtime_globals::_finalized_bit)");
        *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(game_results) + 0xFAE8) = *reinterpret_cast<float const *>(reinterpret_cast<unsigned char const *>(campaign_metagame_globals) + 0xF4);
        *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(game_results) + 0xFAF0) = (reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(global_scenario_get()) + 0x7CC)->count > 0) ? *reinterpret_cast<float const *>(tag_block_get_element_with_size(reinterpret_cast<s_tag_block const *>(reinterpret_cast<unsigned char const *>(global_scenario_get()) + 0x7CC), 0, 16)) : 0.0f;
        *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(game_results) + 0xFAEC) = static_cast<float>(*reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(campaign_metagame_globals) + 0xF8));
        *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_results) + 0xFAE4) = *reinterpret_cast<long const *>(campaign_metagame_globals_secondary);

        for (unsigned long player_index = 0; player_index < k_maximum_players; player_index++)
        {
            long metagame_player_index = campaign_metagame_globals_player_get_player_index(reinterpret_cast<s_player_identifier const *>(reinterpret_cast<unsigned char const *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]) + 0x07));
            if (metagame_player_index != NONE)
            {
                *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]) + 0x124) = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(&campaign_metagame_globals->stats[metagame_player_index]) + 0x28);
                *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]) + 0x128) = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(&campaign_metagame_globals->stats[metagame_player_index]) + 0x18);
                *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]) + 0x12C) = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(&campaign_metagame_globals->stats[metagame_player_index]) + 0x1C);
                *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]) + 0x130) = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(&campaign_metagame_globals->stats[metagame_player_index]) + 0x20);
                *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]) + 0x134) = *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(&campaign_metagame_globals->stats[metagame_player_index]) + 0x14);
            }
            else
            {
                *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]) + 0x124) = 0;
                *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]) + 0x128) = NONE;
                *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]) + 0x12C) = NONE;
                *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]) + 0x130) = NONE;
                *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]) + 0x134) = 0;
            }
        }

        if (game_is_survival())
        {
            *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_results) + 0xFAF8) = survival_mode_get_sets_completed();
            *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_results) + 0xFAFC) = survival_mode_get_full_rounds_completed();
            *reinterpret_cast<long *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB00) = survival_mode_get_waves_completed();
            *reinterpret_cast<c_flags<e_game_skulls, unsigned long, k_game_skulls_count> *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB04) = survival_mode_get_highest_skull_combo();
        }
    }

    game_results->finalized = true;
    generate_event(_event_message, "networking:game:results: game results finalized");
    {
        s_game_options const * game_options = game_options_get();

        for (unsigned long player_index = 0; player_index < k_maximum_players; player_index++)
        {
            unsigned char * result_player_data = reinterpret_cast<unsigned char *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]);
            if (result_player_data[0])
            {
                long runtime_player_index = player_find_by_player_identifier(reinterpret_cast<s_player_identifier const *>(result_player_data + 0x07));
                if (runtime_player_index != NONE)
                {
                    if (!g_current_game_results.is_matchmade_game)
                    {
                        s_player_appearance appearance = *reinterpret_cast<s_player_appearance const *>(result_player_data + 0x38);
                        memcpy(result_player_data + 0x10, reinterpret_cast<unsigned char const *>(player_get(runtime_player_index)) + 0xB0, 0xE8);
                        if (game_is_campaign() && !game_is_or_was_cooperative() && player_appearance_valid(&appearance))
                        {
                            *reinterpret_cast<s_player_appearance *>(result_player_data + 0x38) = appearance;
                        }
                    }
                    else
                    {
                        s_player_configuration const * config = reinterpret_cast<s_player_configuration const *>(reinterpret_cast<unsigned char const *>(player_get(runtime_player_index)) + 0xB0);
                        reinterpret_cast<s_game_results_player_data *>(result_player_data)->configuration.client.flags = config->client.flags;
                        reinterpret_cast<s_game_results_player_data *>(result_player_data)->configuration.client.cheat_flags = config->client.cheat_flags;
                        reinterpret_cast<s_game_results_player_data *>(result_player_data)->configuration.client.ban_flags = config->client.ban_flags;
                        *reinterpret_cast<s_player_challenge_state_copy_block *>(result_player_data + 0xB0) = *reinterpret_cast<s_player_challenge_state_copy_block const *>(config->client.challenge_state);
                    }
                }
            }
        }
    }

    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        unsigned char const * result_player_data = reinterpret_cast<unsigned char const *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]);
        if (result_player_data[0])
        {
            if (!online_xuid_is_guest_account(*reinterpret_cast<unsigned __int64 const *>(result_player_data + 0x30)))
            {
                if (game_results->is_matchmade_game)
                {
                    vassert_tag_debug_untracked_jul_11_2011(1047, result_player_data[0x7C], "result_player_data->configuration.client.queried_stats.hopper_statistics.valid");
                    vassert_tag_debug_untracked_jul_11_2011(1048, result_player_data[0xEC], "result_player_data->configuration.host.calculated_stats.hopper_statistics.valid");
                }
                generate_event(_event_message, "networking:game:results: player %d: id %s: name %ls: status p/c/w %d/%d/%d: standing %d: kills %d: rating %d: skill (%f/%f)/%d/%d hopper %d",
                    player_index,
                    player_identifier_get_string(reinterpret_cast<s_player_identifier const *>(result_player_data + 0x07)),
                    reinterpret_cast<wchar_t const *>(result_player_data + 0xC8),
                    reinterpret_cast<s_game_results_player_statistics *>(reinterpret_cast<unsigned char *>(game_results) + 0x110C8)[player_index].statistics[0].value,
                    reinterpret_cast<s_game_results_player_statistics *>(reinterpret_cast<unsigned char *>(game_results) + 0x110C8)[player_index].statistics[1].value,
                    reinterpret_cast<s_game_results_player_statistics *>(reinterpret_cast<unsigned char *>(game_results) + 0x110C8)[player_index].statistics[2].value,
                    static_cast<long>(static_cast<signed char>(result_player_data[0xF8])),
                    reinterpret_cast<s_game_results_player_statistics *>(reinterpret_cast<unsigned char *>(game_results) + 0x110C8)[player_index].statistics[8].value,
                    game_engine_get_player_rating(player_index, game_results, false),
                    *reinterpret_cast<float const *>(result_player_data + 0x80),
                    *reinterpret_cast<float const *>(result_player_data + 0x84),
                    *reinterpret_cast<long const *>(result_player_data + 0xF0),
                    *reinterpret_cast<long const *>(result_player_data + 0xF4),
                    *reinterpret_cast<unsigned short const *>(result_player_data + 0x7E));
            }
            else
            {
                generate_event(_event_message, "networking:game:results: player %d: id %s: standing %d: kills %d: (guest)",
                    player_index,
                    player_identifier_get_string(reinterpret_cast<s_player_identifier const *>(result_player_data + 0x07)),
                    static_cast<long>(static_cast<signed char>(result_player_data[0xF8])),
                    game_results->player_statistics[player_index].statistics[8]);
            }
        }
    }

    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        unsigned char const * result_player_data = reinterpret_cast<unsigned char const *>(&reinterpret_cast<s_game_results_player_data *>(reinterpret_cast<unsigned char *>(game_results) + 0xFB08)[player_index]);
        if (result_player_data[0])
        {
            long machine_index = game_results->get_machine_index(reinterpret_cast<s_machine_identifier const *>(result_player_data + 0x01));
            if (machine_index != NONE)
            {
                s_game_results_machine_data_layout const * machine = &reinterpret_cast<s_game_results_machine_data_layout *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F48)[machine_index];
                if (machine->exists)
                {
                    generate_event(_event_message, "networking:game:results: player %d: id %s: machine #%d '%s': bandwidth events n/d/i/c/l %d/%d/%d/%d/%d",
                        player_index,
                        player_identifier_get_string(reinterpret_cast<s_player_identifier const *>(result_player_data + 0x07)),
                        machine_index,
                        transport_unique_identifier_get_string(reinterpret_cast<s_transport_unique_identifier const *>(machine->identifier)),
                        machine->bandwidth_events[0],
                        machine->bandwidth_events[1],
                        machine->bandwidth_events[2],
                        machine->bandwidth_events[3],
                        machine->bandwidth_events[4]);
                }
            }
        }
    }

    if (reinterpret_cast<unsigned char *>(game_results)[0xD0])
    {
        for (unsigned long team_index = 0; team_index < 16; team_index++)
        {
            c_game_results::s_game_results_team_data const * team_data = &reinterpret_cast<c_game_results::s_game_results_team_data *>(reinterpret_cast<unsigned char *>(game_results) + 0x10F08)[team_index];
            if (team_data->exists)
            {
                generate_event(_event_message, "networking:game:results: team #%d standing %d score %d",
                    team_index,
                    team_data->standing,
                    team_data->score);
            }
        }
    }

    if (main_game_loaded_map())
    {
        c_game_tag_defense_push_scope scope(false);
        game_results_reconcile_player_rewards();
    }
    else
    {
        g_game_results_globals.player_rewards_reconciliation_pending = true;
    }
}

void game_results_randomize_realistic(long seed)
{
    c_game_results * game_results = &g_current_game_results;
    assert_tag_debug_untracked_jul_11_2011(6590, game_results);

    s_game_results_machine_data machines[k_game_results_maximum_machines];
    memcpy(machines, game_results->machines, sizeof(machines));
    memset(game_results, seed, sizeof(*game_results));
    ustrnzcpy(game_results->matchmaking_options.hopper_name, L"game results randomize", 32);

    game_results->initialized = true;
    game_results->finalized = true;
    game_results->unreliable = false;
    game_results->has_stats = true;
    game_results->valid_for_user_interface = true;
    game_results->end_reason = _game_results_game_end_reason_none;
    game_results->start_time = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6609, 0, 32767);
    game_results->finish_time = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6610, static_cast<short>(game_results->start_time), 32767);
    game_results->is_matchmade_game = _random_boolean(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6611);

    bool has_teams = _random_boolean(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6613);
    long team_count = has_teams ? _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6615, 1, 8) : 0;
    long player_count = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6617, static_cast<short>(team_count), k_maximum_players);
    long game_time = (_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6618, 0, 32767) << 16) | _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6618, 0, 32767);

    _random_flags(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6622, &game_results->matchmaking_options.matchmaking_flags);
    game_results->matchmaking_options.flags.set(_game_matchmaking_options_flag_0, has_teams);
    if (has_teams)
    {
        game_results->matchmaking_options.team_flags.clear();
        game_results->matchmaking_options.team_flags.set_range(static_cast<e_multiplayer_team>(0), static_cast<e_multiplayer_team>(team_count), true);
    }
    game_results->has_teams = has_teams;
    game_results->game_description.metagame_enabled = _random_boolean(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6645);
    game_results->game_description.game_mode = static_cast<e_game_mode>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6646, 1, 4));
    _random_flags(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6647, &game_results->game_options.primary_skulls);
    game_results->difficulty = static_cast<e_campaign_difficulty_level>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6648, 0, 4));
    game_results->map_id_enum = random_map_id(game_results->game_description.game_mode);

    memcpy(game_results->machines, machines, sizeof(machines));
    for (long player_index = 0; player_index < k_maximum_players; player_index++)
    {
        s_game_results_player_data * player = &game_results->players[player_index];
        player->exists = player_index < player_count;
        _random_flags(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6663, &player->achievements);
        _random_flags(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6664, &player->voluntary_mute_mask);
        player->final_score = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6667, 0, static_cast<short>(player_count));
        player->score = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6668, 0, 32767);
        if (_random_boolean(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6670))
            player->metagame_standing = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6672, 0, static_cast<short>(player_count));
        else
            player->metagame_standing = NONE;
        player->best_kill_bucket_type = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6678, 0, 35);
        player->best_kill_bucket_class = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6679, 0, 8);
        player->best_kill_kills = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6680, 0, 32767);
        player->ticks_played = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6681, 0, 32767);

        long first_machine_index = NONE;
        for (long machine_index = 0; machine_index < 16u; machine_index++)
        {
            if (game_results->machines[machine_index].exists)
                first_machine_index = machine_index;
        }
        assert_tag_debug_untracked_jul_11_2011(6693, first_machine_index!=NONE);
        assert_tag_debug_untracked_jul_11_2011(6694, game_results->machines[first_machine_index].exists);
        memcpy(player->machine_identifier.data, game_results->machines[first_machine_index].identifier, sizeof(player->machine_identifier));
    }
    for (long team_index = 0; team_index < k_game_results_maximum_teams; team_index++)
    {
        s_game_results::s_game_results_team_data * team = &game_results->teams[team_index];
        team->exists = team_index < team_count;
        team->score = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6705, 0, 32767);
        team->standing = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6706, 0, static_cast<short>(team_count)));
    }

    for (long player_index = 0; player_index < player_count; player_index++)
    {
        s_game_results_player_statistics_layout * statistics = reinterpret_cast<s_game_results_player_statistics_layout *>(&game_results->player_statistics[player_index]);
        game_results_statistics_randomize(statistics->statistics, 19, get_game_results_statistic_definition, NULL);
        game_results_statistics_randomize(reinterpret_cast<s_integer_statistic *>(&statistics->reward_statistics), k_game_results_player_rewards_statistic_count, get_game_results_reward_statistic_definition, NULL);
        game_results_statistics_randomize(statistics->medals, game_medal_definition_get_count(), get_medal_statistic_definition, NULL);
        game_results_statistics_randomize(statistics->incidents, 50, get_incident_statistic_definition, NULL);
        _random_flags(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6745, &statistics->achievements);
        for (long damage_index = 0; damage_index < 82; damage_index++)
        {
            game_results_statistics_randomize(&statistics->damage_statistics[damage_index].stats[1], 5, get_game_results_damage_statistic_definitions, NULL);
        }
        game_results_statistics_randomize(&statistics->griefing_statistics, get_game_results_griefing_statistic_definition, NULL);
    }
    for (long subject_index = 0; subject_index < player_count; subject_index++)
    {
        for (long reference_index = 0; reference_index < player_count; reference_index++)
        {
            s_integer_statistic * statistics = game_results->player_vs_player[subject_index][reference_index];
            game_results_statistics_randomize(statistics, 2, get_game_results_player_vs_player_statistic_definition, NULL);
        }
    }
    // This debug routine writes at least four AI records. Additional records overlap the team and event data below.
    for (long player_index = 0; player_index < (player_count > 4 ? player_count : 4); player_index++)
    {
        for (long bucket_type = 0; bucket_type < 35; bucket_type++)
        {
            for (long bucket_class = 0; bucket_class < 8; bucket_class++)
            {
                s_integer_statistic * statistics = reinterpret_cast<s_integer_statistic (*)[35][8][2]>(reinterpret_cast<unsigned char *>(game_results) + 0x18048)[player_index][bucket_type][bucket_class];
                game_results_statistics_randomize(statistics, 2, get_game_results_player_vs_ai_statistic_definition, NULL);
            }
        }
    }
    for (long team_index = 0; team_index < team_count; team_index++)
    {
        s_game_results_team_statistics * statistics = &game_results->team_statistics[team_index];
        game_results_statistics_randomize(statistics->statistics, 19, get_game_results_statistic_definition, NULL);
    }

    {
        long medal_event_time;
        long medal_event_count;
        long event_time = 0;
        long event_count = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6815, 0, 2000);
        for (long event_index = 0; event_index < event_count; event_index++)
        {
            event_time = int_max<long>(game_time, event_time + _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6818, 0, 255));
            s_game_results_event * event = &game_results->events.events[event_index];
            event->type = static_cast<e_game_results_event_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6821, 0, k_game_results_event_type_count));
            event->time = event_time;
            switch (event->type)
            {
            case _game_results_event_type_kill:
                event->player_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6828, 0, static_cast<short>(player_count)));
                event->other_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6829, 0, static_cast<short>(player_count)));
                event->damage_reporting_type = static_cast<e_damage_reporting_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6830, 0, 82));
                event->dead_unit_weapon = static_cast<e_damage_reporting_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6831, 0, 82));
                set_real_point3d(&event->player_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6833), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6833), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6833));
                set_real_point3d(&event->other_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6834), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6834), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6834));
                break;

            case _game_results_event_type_ai_kill:
                event->player_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6840, 0, static_cast<short>(player_count)));
                event->bucket_class = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6841, 0, 8));
                event->other_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6842, 0, 35));
                event->damage_reporting_type = static_cast<e_damage_reporting_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6843, 0, 82));
                event->dead_unit_weapon = static_cast<e_damage_reporting_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6844, 0, 82));
                set_real_point3d(&event->player_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6846), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6846), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6846));
                set_real_point3d(&event->other_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6847), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6847), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6847));
                break;

            case _game_results_event_type_betrayal:
                event->player_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6853, 0, static_cast<short>(player_count)));
                event->other_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6854, 0, static_cast<short>(player_count)));
                event->damage_reporting_type = static_cast<e_damage_reporting_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6855, 0, 82));
                event->dead_unit_weapon = static_cast<e_damage_reporting_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6856, 0, 82));
                set_real_point3d(&event->player_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6858), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6858), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6858));
                set_real_point3d(&event->other_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6859), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6859), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6859));
                break;

            case _game_results_event_type_ai_betrayal:
                event->player_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6865, 0, static_cast<short>(player_count)));
                event->bucket_class = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6866, 0, 8));
                event->other_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6867, 0, 35));
                event->damage_reporting_type = static_cast<e_damage_reporting_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6868, 0, 82));
                event->dead_unit_weapon = static_cast<e_damage_reporting_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6869, 0, 82));
                set_real_point3d(&event->player_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6871), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6871), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6871));
                set_real_point3d(&event->other_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6872), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6872), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6872));
                break;

            case _game_results_event_type_ai_death:
                event->player_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6878, 0, static_cast<short>(player_count)));
                event->bucket_class = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6879, 0, 8));
                event->other_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6880, 0, 35));
                event->damage_reporting_type = static_cast<e_damage_reporting_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6881, 0, 82));
                event->dead_unit_weapon = static_cast<e_damage_reporting_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6882, 0, 82));
                set_real_point3d(&event->player_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6884), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6884), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6884));
                set_real_point3d(&event->other_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6885), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6885), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6885));
                break;

            case _game_results_event_type_carry:
                event->player_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6891, 0, static_cast<short>(player_count)));
                event->carry_type = static_cast<e_game_results_event_carry_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6892, 0, k_game_results_event_carry_type_count));
                set_real_point3d(&event->player_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6893), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6893), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6893));
                break;

            case _game_results_event_type_score:
                event->player_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6899, 0, static_cast<short>(player_count)));
                event->score_type = static_cast<e_game_results_event_score_type>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6900, 0, k_game_results_event_score_type_count));
                set_real_point3d(&event->player_position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6901), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6901), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6901));
                break;
            }
        }
        medal_event_time = 0;
        medal_event_count = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6910, 0, 2000);
        for (long event_index = 0; event_index < medal_event_count; event_index++)
        {
            medal_event_time = int_max<long>(game_time, medal_event_time + _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6913, 0, 255));
            s_game_results_medal_event * event = &game_results->events.medal_events[event_index];
            event->type = _game_results_event_type_medal;
            event->time = medal_event_time;
            event->player_index = static_cast<char>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6919, 0, static_cast<short>(player_count)));
            event->medal_index = _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6920, 0, static_cast<short>(game_medal_definition_get_count()));
            set_real_point3d(&event->position, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6921), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6921), _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 6921));
        }
    }
}
