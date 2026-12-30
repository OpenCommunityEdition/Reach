#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_lsp_leaderboard.cpp"

/* ---------- headers */

#include "omaha\networking\logic\network_lsp_leaderboard.h"

#include <string.h>
#include <time.h>

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\active_roster_list_data_component.h"
#include "omaha\interface\cui\cui_arena_message.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\tools\http_stream.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\files.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\unicode.h"
#include "omaha\game\megalogamengine\string_table.h"

/* ---------- constants */

enum
{
    k_arena_message_1st_tier_string_id = 0x0002041F,
    k_arena_message_1st_day_rating_string_id = 0x00020420,
    k_arena_message_season_welcome_string_id = 0x00020421,
    k_arena_message_season_result_string_id = 0x00020422,
    k_arena_season_status_toast_string_id = 0x00020657,
    k_arena_season_status_toast_season_string_id = 0x00020658,
    k_arena_season_status_toast_day_string_id = 0x00020659,
    k_arena_season_status_toast_day_suffix_string_id = 0x0002065A,
    k_arena_season_status_toast_days_remaining_string_id = 0x0002065B,
    k_arena_season_status_toast_days_remaining_suffix_string_id = 0x0002065C,
    k_arena_season_status_toast_last_day_string_id = 0x0002065D,
};

/* ---------- definitions */

/* ---------- prototypes */

void network_lsp_leaderboard_initialize_global_and_user_data(void);
void network_lsp_leaderboard_initialize_user(c_enum<e_controller_index, short, -1, 255> controller_index);
void network_lsp_leaderboard_register_online_user_notification(void);
void network_lsp_leaderboard_unregister_online_user_notification(void);
s_network_session_matchmaking_hopper const * network_lsp_leaderboard_get_current_squad_lsp_enabled_hopper(void);
void network_lsp_leaderboard_get_current_squad_hopper_name(unsigned short hopper_identifier, c_static_wchar_string<32> * hopper_name);
void network_lsp_leaderboard_update_users(void);
bool network_lsp_leaderboard_user_get_profile_data(e_controller_index controller_index, s_lsp_leaderboard_profile_arena_data * profile_arena_data);
void network_lsp_leaderboard_user_profile_handle_arena_welcome(e_controller_index controller_index);
bool network_lsp_leaderboard_user_set_profile_data(e_controller_index controller_index, s_lsp_leaderboard_profile_arena_data const * profile_arena_data);
bool network_lsp_leaderboard_user_can_set_profile_data(e_controller_index controller_index);
void network_lsp_leaderboard_user_profile_handle_new_season(e_controller_index controller_index);
void network_lsp_leaderboard_user_profile_update_hopper(e_controller_index controller_index, s_network_session_matchmaking_hopper const * hopper);
void network_lsp_leaderboard_update_users_build_hopper_stats(s_network_session_matchmaking_hopper const * hopper, s_network_lsp_leaderboard_hopper_stats const * stats, s_queried_player_hopper_lsp_statistics * queried_stats);
s_network_lsp_leaderboard_hopper_stats_internal * network_lsp_leaderboard_user_get_current_season_hopper_stats(e_controller_index controller_index, unsigned short hopper_identifier);
void network_lsp_leaderboard_build_local_xuid_list(s_lsp_leaderboard_xuid_list * xuid_list);
bool network_lsp_leaderboard_has_previous_season(void);
long network_lsp_leaderboard_get_previous_season(void);
bool network_lsp_leaderboard_in_matchmaking_arena_pre_game_lobby(void);
void network_lsp_leaderboard_update_toasts(void);
void network_lsp_leaderboard_update_queries(void);
void network_lsp_leaderboard_initiate_query(e_lsp_leaderboard_query_state desired_query_state);
void network_lsp_leaderboard_log_local_xuid_list(e_event_level event_level, s_lsp_leaderboard_xuid_list const * xuid_list);
bool network_lsp_leaderboard_handle_stat_query_result(s_network_lsp_leaderboard_player_stat_collection_blf_chunk const * response, s_lsp_leaderboard_xuid_list const * queried_xuid_list);
bool network_lsp_leaderboard_handle_stat_collection(s_network_lsp_leaderboard_player_stat_collection const * stat_collection, s_lsp_leaderboard_xuid_list const * queried_xuid_list, bool full_collection);
c_enum<e_controller_index, short, -1, 255> network_lsp_leaderboard_get_local_user_by_xuid(unsigned __int64 xuid);
void network_lsp_leaderboard_notify_users_current_season_stats_updated(s_lsp_leaderboard_xuid_list const * xuid_list, bool full_collection);
void network_lsp_leaderboard_set_hopper_stats_for_user(c_enum<e_controller_index, short, -1, 255> controller_index, s_network_lsp_leaderboard_hopper_stats const * stats);
void network_lsp_leaderboard_set_and_scrub_hopper_stats(s_network_lsp_leaderboard_hopper_stats const * source_stats, s_network_lsp_leaderboard_hopper_stats_internal * destination_stats, bool update_old_day_rating);
bool network_lsp_leaderboard_stat_collection_valid(s_network_lsp_leaderboard_player_stat_collection const * stat_collection, bool full_collection);
bool network_lsp_leaderboard_handle_season_results_query_result(s_network_lsp_leaderboard_season_result_collection_blf_chunk const * response, s_lsp_leaderboard_xuid_list const * queried_xuid_list, long requested_season);
bool network_lsp_leaderboard_handle_season_result_collection(s_network_lsp_leaderboard_player_season_result_collection const * result_collection, s_lsp_leaderboard_xuid_list const * queried_xuid_list, long requested_season);
void network_lsp_leaderboard_notify_users_previous_season_stats_updated(s_lsp_leaderboard_xuid_list const * xuid_list, long requested_season);
void network_lsp_leaderboard_set_previous_season_results_for_user(c_enum<e_controller_index, short, -1, 255> controller_index, s_network_lsp_leaderboard_player_season_result const * season_result);
bool network_lsp_leaderboard_desires_current_season_stats(void);
bool network_lsp_leaderboard_desires_previous_season_stats(void);
void network_lsp_leaderboard_update_submissions(void);
bool network_lsp_leaderboard_handle_game_results_submission_result(s_network_lsp_leaderboard_player_stat_collection_blf_chunk const * response, s_lsp_leaderboard_xuid_list const * xuid_list);
bool network_lsp_leaderboard_can_issue_queries(void);
bool network_lsp_leaderboard_can_apply_query_results(void);
bool network_lsp_leaderboard_can_submit_game_results(void);
bool network_lsp_leaderboard_can_apply_submitted_game_results(void);
bool network_lsp_leaderboard_can_display_user_messages(e_controller_index controller_index);
bool network_lsp_leaderboard_in_arena_post_match_countdown(void);
bool network_lsp_leaderboard_user_message_active(void);
void network_lsp_leaderboard_display_user_message(e_controller_index controller_index, long screen_name, s_network_lsp_leaderboard_hopper_stats_internal const * hopper_stats, s_lsp_leaderboard_user_previous_season_results const * previous_season_results);
long network_lsp_leaderboard_get_season_days_remaining(void);
void network_lsp_leaderboard_write_to_disk(char const * filename, void const * buffer, long size);

/* ---------- globals */

static long s_last_forced_season = NONE;
static bool g_network_lsp_leaderboard_suppress_popup;
static bool g_network_lsp_leaderboard_write_blfs_to_file;
static s_network_lsp_leaderboard_globals network_lsp_leaderboard_globals;

/* ---------- public code */

bool network_lsp_leaderboard_initialize(void)
{
    network_lsp_leaderboard_register_online_user_notification();
    network_lsp_leaderboard_initialize_global_and_user_data();
    network_lsp_leaderboard_globals.query_downloader.reset();
    network_lsp_leaderboard_globals.submission_downloader.reset();
    memset(&network_lsp_leaderboard_globals.last_toast_info, 0, sizeof(network_lsp_leaderboard_globals.last_toast_info));
    network_lsp_leaderboard_globals.initialized = true;
    return true;
}

void network_lsp_leaderboard_update(void)
{
    if (network_lsp_leaderboard_globals.initialized)
    {
        network_lsp_leaderboard_update_users();
        network_lsp_leaderboard_update_queries();
        network_lsp_leaderboard_update_submissions();
        network_lsp_leaderboard_update_toasts();
    }
}

void network_lsp_leaderboard_dispose(void)
{
    network_lsp_leaderboard_unregister_online_user_notification();
}

void network_lsp_leaderboard_submit_results(c_game_results const * game_results)
{
    assert_tag_debug_untracked_jul_11_2011(305, network_lsp_leaderboard_can_submit_game_results());
    assert_tag_debug_untracked_jul_11_2011(306, network_lsp_leaderboard_can_apply_submitted_game_results());
    assert_tag_debug_untracked_jul_11_2011(307, network_lsp_leaderboard_ready());

    network_lsp_leaderboard_build_local_xuid_list(&network_lsp_leaderboard_globals.submission_xuids);
    if (network_lsp_leaderboard_globals.submission_state != _lsp_leaderboard_submission_state_idle)
    {
        halt_tag_debug_untracked_jul_11_2011(315, "this should never happen");
        generate_event(_event_error, "networking:lsp_leaderboard: we need to submit game results, and a submission is already in progress!");
    }

    if (network_lsp_leaderboard_globals.submission_xuids.count == 0)
    {
        generate_event(_event_error, "networking:lsp_leaderboard: we should be submitting game results, and we have no signed in controllers");
    }
    else
    {
        network_lsp_leaderboard_globals.submission_downloader.reset();
        long submitted_player_count = 0;
        memset(&network_lsp_leaderboard_globals.submission_chunk.player_results, 0, sizeof(network_lsp_leaderboard_globals.submission_chunk.player_results));

        for (long xuid_index = 0; xuid_index < network_lsp_leaderboard_globals.submission_xuids.count; xuid_index++)
        {
            bool found_player = false;
            for (unsigned long player_index = 0; player_index < k_maximum_players; player_index++)
            {
                s_game_results_player_data const * player_data = &game_results->players[player_index];
                if (player_data->xuid == network_lsp_leaderboard_globals.submission_xuids.xuids[xuid_index]
                    && player_data->exists
                    && game_results->player_statistics[player_index].statistics[0].value == 1
                    && game_results->player_statistics[player_index].statistics[1].value == 1)
                {
                    s_network_lsp_leaderboard_player_game_results * player_results = &network_lsp_leaderboard_globals.submission_chunk.player_results[submitted_player_count];
                    player_results->xuid = network_lsp_leaderboard_globals.submission_xuids.xuids[xuid_index];
                    player_results->game_instance = game_results->game_instance;
                    player_results->hopper_identifier = game_results->matchmaking_options.hopper_identifier;
                    wchar_string_to_utf8_string(game_results->matchmaking_options.hopper_name, player_results->hopper_name, k_lsp_leaderboard_hopper_name_length, NULL);
                    player_results->mu = player_data->mu;
                    player_results->sigma = player_data->sigma;
                    player_results->season = network_lsp_leaderboard_globals.global_data.season;
                    player_results->day = static_cast<short>(network_lsp_leaderboard_globals.global_data.day);
                    player_results->rating = game_engine_get_player_rating(player_index, game_results, false);
                    player_results->kills = static_cast<short>(game_results->player_statistics[player_index].statistics[8].value);
                    player_results->deaths = static_cast<short>(game_results->player_statistics[player_index].statistics[10].value);
                    player_results->assists = static_cast<short>(game_results->player_statistics[player_index].statistics[9].value);
                    player_results->won = game_results_player_won(player_index, game_results);
                    generate_event(
                        _event_message,
                        "networking:lsp_leaderboard: submitting results for local player %d xuid %I64d game %I64d hopper %d/%s mu %f sigma %f season %d day %d rating %d kills %d deaths %d assists %d won %s",
                        submitted_player_count,
                        player_results->xuid,
                        player_results->game_instance,
                        player_results->hopper_identifier,
                        player_results->hopper_name,
                        player_results->mu,
                        player_results->sigma,
                        player_results->season,
                        player_results->day,
                        player_results->rating,
                        player_results->kills,
                        player_results->deaths,
                        player_results->assists,
                        player_results->won ? "YES" : "NO");
                    submitted_player_count++;
                    found_player = true;
                }
            }
            if (!found_player)
            {
                generate_event(_event_warning, "networking:lsp_leaderboard: couldn't find local xuid %I64d in game results", network_lsp_leaderboard_globals.submission_xuids.xuids[xuid_index]);
            }
        }

        {
            c_downloader_url url;
            online_url_make_arena_game_results(&url);
            network_lsp_leaderboard_globals.submission_downloader.set_url(&url);

            {
                c_http_post_source send_source;
                c_static_string<256> content_type;
                content_type.print("application/x-%s-arena", version_get_project_name());
                send_source.set_source_as_buffer(reinterpret_cast<char const *>(&network_lsp_leaderboard_globals.submission_chunk), sizeof(network_lsp_leaderboard_globals.submission_chunk));
                send_source.set_content_type(content_type.get_string());
                network_lsp_leaderboard_globals.submission_downloader.set_http_post_source(&send_source);
            }
        }

        if (g_network_lsp_leaderboard_write_blfs_to_file)
        {
            c_static_string<256> filename;
            filename.print("leaderboard_gr_%d.blob", network_time_get());
            network_lsp_leaderboard_write_to_disk(filename.get_string(), &network_lsp_leaderboard_globals.submission_chunk, sizeof(network_lsp_leaderboard_globals.submission_chunk));
        }

        network_lsp_leaderboard_globals.submission_state = _lsp_leaderboard_submission_state_in_progress;
    }
}

unsigned long network_time_get(void)
{
    unsigned long time;
    if (network_time_globals.clock_paused)
    {
        time = network_time_globals.time;
    }
    else
    {
        time = network_time_get_exact();
    }
    return time;
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

bool network_lsp_leaderboard_submission_in_progress(void)
{
    return network_lsp_leaderboard_globals.submission_state == _lsp_leaderboard_submission_state_in_progress;
}

e_network_file_load_status network_lsp_leaderboard_get_load_status(void)
{
    e_network_file_load_status load_status = _network_file_load_none;
    if (network_lsp_leaderboard_globals.global_data.flags.test(_lsp_leaderboard_global_data_valid_bit))
    {
        load_status = _network_files_load_complete;
    }
    else
    {
        load_status = _network_file_load_in_progress;
    }
    return load_status;
}

bool network_lsp_leaderboard_ready(void)
{
    bool ready = false;
    if (network_lsp_leaderboard_enabled())
    {
        ready = network_lsp_leaderboard_get_load_status() == _network_files_load_complete;
    }
    return ready;
}

long network_lsp_leaderboard_get_current_season(void)
{
    assert_tag_debug_untracked_jul_11_2011(480, network_lsp_leaderboard_ready());
    return network_lsp_leaderboard_globals.global_data.season;
}

bool network_lsp_leaderboard_enabled(void)
{
    bool enabled = true;
    if (get_network_configuration().sub_1AF4.m_u8_1B02)
    {
        enabled = false;
    }
    if (network_globals.net_disable_lsp_leaderboards)
    {
        enabled = false;
    }
    return enabled;
}

void network_lsp_leaderboard_force_set_season(long season)
{
    if (s_last_forced_season == season)
    {
        generate_event(_event_error, "networking:lsp_leaderboards: dupe season request");
    }
    else if (!network_lsp_leaderboard_can_apply_query_results())
    {
        generate_event(_event_error, "networking:lsp_leaderboards: can't force season right now, life cycle disallows it");
    }
    else if (season == NONE)
    {
        generate_event(_event_error, "networking:lsp_leaderboards: disabling season override");
        network_lsp_leaderboard_globals.global_data.season = 0;
        network_lsp_leaderboard_globals.global_data.flags.set(_lsp_leaderboard_global_data_valid_bit, false);
    }
    else
    {
        long clamped_season = PIN(season, 0, k_lsp_leaderboard_maximum_season);
        generate_event(_event_error, "networking:lsp_leaderboards: forcing season to %d", clamped_season);
        network_lsp_leaderboard_globals.global_data.season = clamped_season;
        network_lsp_leaderboard_globals.global_data.flags.set(_lsp_leaderboard_global_data_valid_bit, true);
    }

    s_last_forced_season = season;
}

void network_lsp_leaderboard_suppress_popup(bool suppress)
{
    g_network_lsp_leaderboard_suppress_popup = suppress;
}

void network_lsp_leaderboard_write_blfs_to_file(bool write_blfs)
{
    g_network_lsp_leaderboard_write_blfs_to_file = write_blfs;
}

void network_lsp_leaderboard_test_screen(e_controller_index controller_index, long message_type, long day_rating, long tier)
{
    if (network_lsp_leaderboard_user_message_active())
    {
        generate_event(_event_warning, "networking:lsp_leaderboards: message active, can't pop another");
    }
    else
    {
        s_network_session_matchmaking_hopper const * hopper = network_lsp_leaderboard_get_current_squad_lsp_enabled_hopper();
        if (!hopper)
        {
            generate_event(_event_warning, "networking:lsp_leaderboards: don't have a current arena hopper (are you in the matchmaking arena lobby?)");
        }
        else
        {
            s_network_lsp_leaderboard_hopper_stats_internal hopper_stats;
            memset(&hopper_stats, 0, sizeof(hopper_stats));
            hopper_stats.old_day_rating = day_rating - 1;
            hopper_stats.hopper_identifier = hopper->identifier;
            hopper_stats.day_rating = day_rating;
            hopper_stats.tier = static_cast<short>(tier);
            hopper_stats.tier_percentile = 90;
            hopper_stats.qual_today = 10;
            hopper_stats.qual_season = 20;
            hopper_stats.req_for_day_rating = 1;
            hopper_stats.req_for_tier = 1;

            switch (message_type)
            {
            case 0:
                network_lsp_leaderboard_display_user_message(controller_index, k_arena_message_season_welcome_string_id, NULL, NULL);
                break;
            case 1:
                network_lsp_leaderboard_display_user_message(controller_index, k_arena_message_1st_day_rating_string_id, &hopper_stats, NULL);
                break;
            case 2:
                network_lsp_leaderboard_display_user_message(controller_index, k_arena_message_1st_tier_string_id, &hopper_stats, NULL);
                break;
            case 3:
                break;
            case 4:
                network_lsp_leaderboard_display_user_message(controller_index, k_arena_message_season_result_string_id, NULL, NULL);
                break;
            case 5:
                {
                    s_lsp_leaderboard_user_previous_season_results previous_results;
                    memset(&previous_results, 0, sizeof(previous_results));
                    previous_results.count = 1;
                    s_network_lsp_leaderboard_player_season_result * season_result = &previous_results.results[0];
                    season_result->hopper_identifier = hopper->identifier;
                    c_static_wchar_string<32> hopper_name;
                    network_lsp_leaderboard_get_current_squad_hopper_name(hopper->identifier, &hopper_name);
                    wchar_string_to_utf8_string(hopper_name.get_string(), season_result->hopper_name, k_lsp_leaderboard_hopper_name_length, NULL);
                    season_result->days_played = 15;
                    season_result->qualified = true;
                    season_result->final_rating = 100;
                    season_result->season = (network_lsp_leaderboard_get_current_season() - 1) < 1 ? 1 : (network_lsp_leaderboard_get_current_season() - 1);
                    season_result->tier = static_cast<short>(tier);
                    season_result->tier_percentile = 80;
                    season_result->xuid = 0xDEADBEEF;
                    previous_results.flags.set(_lsp_leaderboard_user_previous_season_valid_bit, true);
                    network_lsp_leaderboard_display_user_message(controller_index, k_arena_message_season_result_string_id, NULL, &previous_results);
                }
                break;
            }
        }
    }
}

void network_lsp_leaderboard_set_stats(e_controller_index controller_index, long day_rating, long tier)
{
    s_network_session_matchmaking_hopper const * hopper;
    s_lsp_leaderboard_user * player;
    player = &network_lsp_leaderboard_globals.users[controller_index];
    hopper = network_lsp_leaderboard_get_current_squad_lsp_enabled_hopper();
    if (!hopper)
    {
        generate_event(_event_warning, "networking:lsp_leaderboards: don't have a current arena hopper (are you in the matchmaking arena lobby?)");
    }
    else
    {
        player->current_season_data.flags.set(_lsp_leaderboard_user_current_season_baseline_valid_bit, true);
        player->current_season_data.hopper_count = 1;
        s_network_lsp_leaderboard_hopper_stats_internal * hopper_stats = &player->current_season_data.hoppers[0];
        memset(hopper_stats, 0, sizeof(*hopper_stats));
        hopper_stats->old_day_rating = day_rating - 1;
        hopper_stats->last_seen_day_rating = NONE;
        hopper_stats->hopper_identifier = hopper->identifier;
        hopper_stats->day_rating = day_rating;
        hopper_stats->qual_season = 15;
        hopper_stats->day = 15;
        if (tier != NONE)
        {
            hopper_stats->tier = static_cast<short>(tier);
        }
    }
}

bool c_lsp_leaderboard_controller_monitor::controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    bool should_monitor = false;
    should_monitor = flags.test(_controller_monitor_signed_in_to_live_bit) && !flags.test(_controller_monitor_guest_bit);
    return should_monitor;
}

void c_lsp_leaderboard_controller_monitor::handle_controller_sign_in(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:lsp_leaderboards: controller %d being tracked for leaderboards", controller_index);
    network_lsp_leaderboard_initialize_user(controller_index);
}

void c_lsp_leaderboard_controller_monitor::handle_controller_sign_out(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:lsp_leaderboards: controller %d no longer being tracked for leaderboards", controller_index);
    network_lsp_leaderboard_initialize_user(controller_index);
}

void network_lsp_leaderboard_initialize_global_and_user_data(void)
{
    memset(&network_lsp_leaderboard_globals.global_data, 0, sizeof(network_lsp_leaderboard_globals.global_data));
    for (c_enum<e_controller_index, short, -1, 255> controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        network_lsp_leaderboard_initialize_user(controller_index);
    }
}

void network_lsp_leaderboard_initialize_user(c_enum<e_controller_index, short, -1, 255> controller_index)
{
    s_lsp_leaderboard_user * user = &network_lsp_leaderboard_globals.users[controller_index];
    memset(user, 0, sizeof(*user));
}

void network_lsp_leaderboard_register_online_user_notification(void)
{
    new (&network_lsp_leaderboard_globals.controller_monitor) c_lsp_leaderboard_controller_monitor();
    controller_change_notification_register(&network_lsp_leaderboard_globals.controller_monitor);
}

c_lsp_leaderboard_controller_monitor::c_lsp_leaderboard_controller_monitor(void) :
    c_controller_monitor()
{
}

void network_lsp_leaderboard_unregister_online_user_notification(void)
{
    bool unregistration_success = controller_change_notification_unregister(&network_lsp_leaderboard_globals.controller_monitor);
    assert_tag_debug_untracked_jul_11_2011(806, unregistration_success);
}

s_network_session_matchmaking_hopper const * network_lsp_leaderboard_get_current_squad_lsp_enabled_hopper(void)
{
    s_network_session_matchmaking_hopper const * selected_hopper = NULL;
    c_network_session * squad_session = NULL;
    if (network_life_cycle_in_squad_session(&squad_session))
    {
        c_network_session_parameters * session_parameters = squad_session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper.get_allowed())
        {
            s_network_session_matchmaking_hopper const * hopper = session_parameters->m_parameters.matchmaking_hopper.get();
            if (hopper->flags.test(_network_session_matchmaking_hopper_arena_lsp_stats_bit))
            {
                selected_hopper = hopper;
            }
        }
    }
    return selected_hopper;
}

void network_lsp_leaderboard_get_current_squad_hopper_name(unsigned short hopper_identifier, c_static_wchar_string<32> * hopper_name)
{
    c_network_session * squad_session = NULL;
    hopper_name->clear();
    if (network_life_cycle_in_squad_session(&squad_session))
    {
        c_network_session_parameters * session_parameters = squad_session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper_list.get_allowed())
        {
            s_network_session_matchmaking_hopper_list const * hopper_list = session_parameters->m_parameters.matchmaking_hopper_list.get();
            for (long hopper_index = 0; hopper_index < hopper_list->count; hopper_index++)
            {
                if (hopper_list->entries[hopper_index].identifier == hopper_identifier)
                {
                    hopper_name->set_utf8(hopper_list->entries[hopper_index].name);
                    break;
                }
            }
        }
    }
}

void network_lsp_leaderboard_update_users(void)
{
    if (network_lsp_leaderboard_can_issue_queries() && network_lsp_leaderboard_can_apply_query_results())
    {
        for (e_controller_index controller_index = first_controller();
             controller_index != k_no_controller;
             controller_index = next_controller(controller_index))
        {
            if (network_lsp_leaderboard_globals.controller_monitor.controller_being_monitored(controller_index))
            {
                s_lsp_leaderboard_user * user = &network_lsp_leaderboard_globals.users[controller_index];
                {
                c_controller_interface * controller = controller_get(controller_index);
                s_network_session_matchmaking_hopper const * hopper = network_lsp_leaderboard_get_current_squad_lsp_enabled_hopper();
                bool query_current_season = false;
                bool query_previous_season = false;

                query_current_season = !user->current_season_data.flags.test(_lsp_leaderboard_user_current_season_baseline_valid_bit);
                if (network_lsp_leaderboard_in_matchmaking_arena_pre_game_lobby()
                    && (user->current_season_data.flags.test(_lsp_leaderboard_user_current_season_baseline_valid_bit)
                        || user->current_season_data.flags.test(_lsp_leaderboard_user_current_season_stats_updated_bit))
                    && network_time_since(user->current_season_data.last_update_time) > get_network_configuration().sub_1B80.m_u32_1B88 * 1000)
                {
                    query_current_season = true;
                }

                {
                e_output_user_index output_user_index = controller->get_output_user_index();
                s_player_configuration local_user_data;
                s_player_voice_settings local_voice_settings;
                if (!network_session_interface_get_local_user_properties(output_user_index, NULL, &local_user_data, &local_voice_settings))
                {
                    generate_event(_event_warning, "networking:lsp_leaderboards: queried stats for controller %d, but was unable to get user properties?", controller_index);
                }
                else
                {
                    memset(&reinterpret_cast<s_queried_player_statistics *>(local_user_data.client.m_data_64)->hopper_lsp_statistics, 0, sizeof(s_queried_player_hopper_lsp_statistics));
                    if (hopper != NULL
                        && hopper->identifier != 0xFFFF
                        && (user->current_season_data.flags.test(_lsp_leaderboard_user_current_season_baseline_valid_bit)
                            || user->current_season_data.flags.test(_lsp_leaderboard_user_current_season_stats_updated_bit)))
                    {
                        s_network_lsp_leaderboard_hopper_stats_internal * hopper_stats = network_lsp_leaderboard_user_get_current_season_hopper_stats(controller_index, hopper->identifier);
                        if (hopper_stats != NULL)
                        {
                            network_lsp_leaderboard_update_users_build_hopper_stats(
                                hopper,
                                reinterpret_cast<s_network_lsp_leaderboard_hopper_stats const *>(&hopper_stats->hopper_identifier),
                                &reinterpret_cast<s_queried_player_statistics *>(local_user_data.client.m_data_64)->hopper_lsp_statistics);
                            reinterpret_cast<s_queried_player_statistics *>(local_user_data.client.m_data_64)->hopper_lsp_statistics.flags.set(_queried_player_hopper_lsp_statistics_available_bit, true);
                            reinterpret_cast<s_queried_player_statistics *>(local_user_data.client.m_data_64)->hopper_lsp_statistics.flags.set(_queried_player_hopper_lsp_statistics_valid_bit, true);
                        }
                        else if (user->current_season_data.flags.test(_lsp_leaderboard_user_current_season_baseline_valid_bit))
                        {
                            reinterpret_cast<s_queried_player_statistics *>(local_user_data.client.m_data_64)->hopper_lsp_statistics.hopper_identifier = hopper->identifier;
                            reinterpret_cast<s_queried_player_statistics *>(local_user_data.client.m_data_64)->hopper_lsp_statistics.flags.set(_queried_player_hopper_lsp_statistics_available_bit, false);
                            reinterpret_cast<s_queried_player_statistics *>(local_user_data.client.m_data_64)->hopper_lsp_statistics.flags.set(_queried_player_hopper_lsp_statistics_valid_bit, true);
                        }
                    }
                    network_session_interface_set_local_user_properties(output_user_index, controller_index, &local_user_data, &local_voice_settings);
                }
                }

                if (network_lsp_leaderboard_can_display_user_messages(controller_index)
                    && !network_lsp_leaderboard_user_message_active())
                {
                    c_game_tag_defense_push_scope tag_defense_scope(false);
                    if (user->current_season_data.flags.test(_lsp_leaderboard_user_current_season_baseline_valid_bit))
                    {
                        s_lsp_leaderboard_profile_arena_data profile_arena_data;
                        if (network_lsp_leaderboard_user_get_profile_data(controller_index, &profile_arena_data))
                        {
                            long current_season = network_lsp_leaderboard_get_current_season();
                            if (!profile_arena_data.flags.test(_lsp_leaderboard_profile_arena_displayed_arena_welcome_bit))
                            {
                                network_lsp_leaderboard_user_profile_handle_arena_welcome(controller_index);
                                network_lsp_leaderboard_display_user_message(controller_index, k_arena_message_season_welcome_string_id, NULL, NULL);
                            }
                            else if (current_season != profile_arena_data.season)
                            {
                                if (network_lsp_leaderboard_has_previous_season()
                                    && profile_arena_data.season == network_lsp_leaderboard_get_previous_season())
                                {
                                    if (user->previous_season_results.flags.test(_lsp_leaderboard_user_previous_season_valid_bit))
                                    {
                                        network_lsp_leaderboard_user_profile_handle_new_season(controller_index);
                                        network_lsp_leaderboard_display_user_message(controller_index, k_arena_message_season_result_string_id, NULL, &user->previous_season_results);
                                    }
                                    else
                                    {
                                        query_previous_season = true;
                                    }
                                }
                                else
                                {
                                    network_lsp_leaderboard_user_profile_handle_new_season(controller_index);
                                    network_lsp_leaderboard_display_user_message(controller_index, k_arena_message_season_result_string_id, NULL, NULL);
                                }
                            }
                            else
                            {
                                network_lsp_leaderboard_user_profile_update_hopper(controller_index, hopper);
                            }
                        }
                    }
                }

                user->flags.set(_lsp_leaderboard_user_desires_previous_season_stats_bit, query_previous_season);
                user->flags.set(_lsp_leaderboard_user_desires_current_season_stats_bit, query_current_season);
                }
            }
        }
    }
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

bool network_lsp_leaderboard_user_get_profile_data(e_controller_index controller_index, s_lsp_leaderboard_profile_arena_data * profile_arena_data)
{
    c_controller_interface * controller;
    bool success;
    success = false;
    controller = controller_get(controller_index);
    c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
    memset(profile_arena_data, 0, sizeof(*profile_arena_data));
    if (profile != NULL)
    {
        profile->get_lsp_arena_data(profile_arena_data);
        success = true;
    }
    return success;
}

void network_lsp_leaderboard_user_profile_handle_arena_welcome(e_controller_index controller_index)
{
    s_lsp_leaderboard_profile_arena_data current_profile_arena_data;
    if (network_lsp_leaderboard_user_get_profile_data(controller_index, &current_profile_arena_data))
    {
        assert_tag_debug_untracked_jul_11_2011(892, !current_profile_arena_data.flags.test(_lsp_leaderboard_profile_arena_displayed_arena_welcome_bit));
        current_profile_arena_data.flags.set(_lsp_leaderboard_profile_arena_displayed_arena_welcome_bit, true);
        generate_event(_event_message, "networking:lsp_leaderboard: ARENA WELCOME");
        bool set_success = network_lsp_leaderboard_user_set_profile_data(controller_index, &current_profile_arena_data);
        assert_tag_debug_untracked_jul_11_2011(899, set_success);
    }
}

bool network_lsp_leaderboard_user_set_profile_data(e_controller_index controller_index, s_lsp_leaderboard_profile_arena_data const * profile_arena_data)
{
    c_controller_interface * controller;
    bool success;
    success = false;
    controller = controller_get(controller_index);
    c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
    assert_tag_debug_untracked_jul_11_2011(868, network_lsp_leaderboard_user_can_set_profile_data(controller_index));
    if (profile != NULL)
    {
        profile->set_lsp_arena_data(profile_arena_data);
        success = true;
    }
    else
    {
        generate_event(_event_error, "networking:lsp_leaderboard: can't set profile data for controller %d", controller_index);
    }
    return success;
}

bool network_lsp_leaderboard_user_can_set_profile_data(e_controller_index controller_index)
{
    c_controller_interface * controller = controller_get(controller_index);
    c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
    return player_profile != NULL;
}

void network_lsp_leaderboard_user_profile_handle_new_season(e_controller_index controller_index)
{
    s_lsp_leaderboard_profile_arena_data profile_arena_data;
    if (network_lsp_leaderboard_user_get_profile_data(controller_index, &profile_arena_data))
    {
        profile_arena_data.season = network_lsp_leaderboard_get_current_season();
        generate_event(_event_message, "networking:lsp_leaderboard: ARENA SEASON %d WELCOME", profile_arena_data.season);
        profile_arena_data.hopper_count = 0;
        memset(&profile_arena_data.hoppers, 0, sizeof(profile_arena_data.hoppers));

        {
            s_lsp_leaderboard_user * user = &network_lsp_leaderboard_globals.users[controller_index];
            assert_tag_debug_untracked_jul_11_2011(924, user->current_season_data.flags.test(_lsp_leaderboard_user_current_season_baseline_valid_bit));

            for (long hopper_index = 0; hopper_index < user->current_season_data.hopper_count; hopper_index++)
            {
                s_network_lsp_leaderboard_hopper_stats_internal * source_hopper = &user->current_season_data.hoppers[hopper_index];
                {
                    s_lsp_leaderboard_profile_arena_hopper_data * destination_hopper = &profile_arena_data.hoppers[profile_arena_data.hopper_count];
                    destination_hopper->hopper_identifier = source_hopper->hopper_identifier;
                    destination_hopper->flags.clear();
                    profile_arena_data.hopper_count++;
                }
            }
        }

        bool set_success = network_lsp_leaderboard_user_set_profile_data(controller_index, &profile_arena_data);
        assert_tag_debug_untracked_jul_11_2011(941, set_success);
    }
}

void network_lsp_leaderboard_user_profile_update_hopper(e_controller_index controller_index, s_network_session_matchmaking_hopper const * hopper)
{
    s_lsp_leaderboard_user * user = &network_lsp_leaderboard_globals.users[controller_index];
    s_network_lsp_leaderboard_hopper_stats_internal * hopper_stats = network_lsp_leaderboard_user_get_current_season_hopper_stats(controller_index, hopper->identifier);
    assert_tag_debug_untracked_jul_11_2011(956, user->current_season_data.flags.test(_lsp_leaderboard_user_current_season_baseline_valid_bit));
    if (hopper_stats != NULL)
    {
        s_lsp_leaderboard_profile_arena_data profile_arena_data;
        if (network_lsp_leaderboard_user_get_profile_data(controller_index, &profile_arena_data))
        {
            long profile_hopper_index = NONE;
            for (long index = 0; index < profile_arena_data.hopper_count; index++)
            {
                s_lsp_leaderboard_profile_arena_hopper_data * profile_hopper = &profile_arena_data.hoppers[index];
                if (profile_hopper->hopper_identifier == hopper->identifier)
                {
                    profile_hopper_index = index;
                    break;
                }
            }

            if (profile_hopper_index == NONE && static_cast<unsigned long>(profile_arena_data.hopper_count) < k_lsp_leaderboard_maximum_hoppers_per_user)
            {
                s_lsp_leaderboard_profile_arena_hopper_data * profile_hopper = &profile_arena_data.hoppers[profile_arena_data.hopper_count];
                profile_hopper->hopper_identifier = hopper_stats->hopper_identifier;
                profile_hopper->flags.clear();
                profile_hopper_index = profile_arena_data.hopper_count;
                profile_arena_data.hopper_count++;
            }

            if (profile_hopper_index != NONE)
            {
                s_lsp_leaderboard_profile_arena_hopper_data * profile_hopper = &profile_arena_data.hoppers[profile_hopper_index];
                if (!profile_hopper->flags.test(_lsp_leaderboard_profile_arena_hopper_displayed_day_rating_bit)
                    && hopper_stats->qual_today >= hopper_stats->req_for_day_rating)
                {
                    generate_event(_event_message, "networking:lsp_leaderboard: controller %d DAY RATING MESSAGE", controller_index);
                    network_lsp_leaderboard_display_user_message(controller_index, k_arena_message_1st_day_rating_string_id, hopper_stats, NULL);
                    profile_hopper->flags.set(_lsp_leaderboard_profile_arena_hopper_displayed_day_rating_bit, true);
                }
                else if (!profile_hopper->flags.test(_lsp_leaderboard_profile_arena_hopper_displayed_tier_bit)
                    && hopper_stats->qual_season >= hopper_stats->req_for_tier)
                {
                    generate_event(_event_message, "networking:lsp_leaderboard: controller %d TIER MESSAGE", controller_index);
                    network_lsp_leaderboard_display_user_message(controller_index, k_arena_message_1st_tier_string_id, hopper_stats, NULL);
                    profile_hopper->flags.set(_lsp_leaderboard_profile_arena_hopper_displayed_tier_bit, true);
                }
                else if (hopper_stats->qual_today >= hopper_stats->req_for_day_rating
                    && hopper_stats->old_day_rating != NONE
                    && hopper_stats->old_day_rating != hopper_stats->last_seen_day_rating)
                {
                    if (hopper_stats->old_day_rating > hopper_stats->day_rating)
                    {
                        generate_event(_event_warning, "networking:lsp_leaderboard: controller %d - day rating went down?  wat? [%d/%d]", controller_index, hopper_stats->old_day_rating, hopper_stats->day_rating);
                    }
                    else if (hopper_stats->old_day_rating == hopper_stats->day_rating)
                    {
                        generate_event(_event_message, "networking:lsp_leaderboard: controller %d - day rating stayed the same [%d], not displaying", controller_index, hopper_stats->day_rating);
                    }
                    else
                    {
                        generate_event(_event_message, "networking:lsp_leaderboard: controller %d RATING PROGRESS [%d/%d]", controller_index, hopper_stats->old_day_rating, hopper_stats->day_rating);
                    }
                    hopper_stats->last_seen_day_rating = hopper_stats->old_day_rating;
                }
            }

            bool set_success = network_lsp_leaderboard_user_set_profile_data(controller_index, &profile_arena_data);
            assert_tag_debug_untracked_jul_11_2011(1066, set_success);
        }
    }
}

void network_lsp_leaderboard_update_users_build_hopper_stats(s_network_session_matchmaking_hopper const * hopper, s_network_lsp_leaderboard_hopper_stats const * stats, s_queried_player_hopper_lsp_statistics * queried_stats)
{
    memset(queried_stats, 0, sizeof(*queried_stats));
    queried_stats->hopper_identifier = hopper->identifier;
    queried_stats->day = stats->day;
    queried_stats->day_rating_progress = stats->qual_today;
    queried_stats->qual_season = stats->qual_season;
    queried_stats->day_rating_progress_max = stats->req_for_day_rating;
    queried_stats->req_for_tier = stats->req_for_tier;
    if (stats->qual_season >= stats->req_for_tier)
    {
        queried_stats->flags.set(_queried_player_hopper_lsp_statistics_tier_available_bit, true);
        queried_stats->tier = stats->tier;
        queried_stats->tier_percentile = stats->tier_percentile;
    }
    if (stats->qual_today >= stats->req_for_day_rating)
    {
        queried_stats->flags.set(_queried_player_hopper_lsp_statistics_day_rating_available_bit, true);
        queried_stats->day_rating = stats->day_rating;
    }
}

s_network_lsp_leaderboard_hopper_stats_internal * network_lsp_leaderboard_user_get_current_season_hopper_stats(e_controller_index controller_index, unsigned short hopper_identifier)
{
    s_lsp_leaderboard_user * user;
    s_network_lsp_leaderboard_hopper_stats_internal * lsp_hopper;
    lsp_hopper = NULL;
    user = &network_lsp_leaderboard_globals.users[controller_index];
    for (long hopper_index = 0; hopper_index < user->current_season_data.hopper_count; hopper_index++)
    {
        s_network_lsp_leaderboard_hopper_stats_internal * hopper_stats = &user->current_season_data.hoppers[hopper_index];
        if (hopper_stats->hopper_identifier == hopper_identifier)
        {
            lsp_hopper = hopper_stats;
            break;
        }
    }
    return lsp_hopper;
}

void network_lsp_leaderboard_build_local_xuid_list(s_lsp_leaderboard_xuid_list * xuid_list)
{
    memset(xuid_list, 0, sizeof(*xuid_list));
    for (e_controller_index controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        if (network_lsp_leaderboard_globals.controller_monitor.controller_being_monitored(controller_index))
        {
            xuid_list->xuids[xuid_list->count] = network_lsp_leaderboard_globals.controller_monitor.controller_get_xuid(controller_index);
            xuid_list->count++;
        }
    }
}

bool network_lsp_leaderboard_has_previous_season(void)
{
    long current_season = network_lsp_leaderboard_get_current_season();
    return current_season > 1;
}

long network_lsp_leaderboard_get_previous_season(void)
{
    long current_season = 0;
    long previous_season = 0;
    assert_tag_debug_untracked_jul_11_2011(1476, network_lsp_leaderboard_has_previous_season());
    current_season = network_lsp_leaderboard_get_current_season();
    previous_season = current_season - 1;
    assert_tag_debug_untracked_jul_11_2011(1481, previous_season > 0);
    return previous_season;
}

bool network_lsp_leaderboard_in_matchmaking_arena_pre_game_lobby(void)
{
    bool result = false;
    if (network_life_cycle_get_state() == _life_cycle_state_pre_game
        && user_interface_get_session_game_mode() == _session_game_mode_pregame
        && network_lsp_leaderboard_get_current_squad_lsp_enabled_hopper() != NULL)
    {
        result = true;
    }
    return result;
}

void network_lsp_leaderboard_update_toasts(void)
{
    if (network_lsp_leaderboard_ready())
    {
        bool can_show_toast = true;
        long monitored_controller_count = 0;
        for (e_controller_index controller_index = first_controller();
             controller_index != k_no_controller;
             controller_index = next_controller(controller_index))
        {
            if (network_lsp_leaderboard_globals.controller_monitor.controller_being_monitored(controller_index))
            {
                monitored_controller_count++;
                if (!network_lsp_leaderboard_can_display_user_messages(controller_index)
                    || network_lsp_leaderboard_user_message_active())
                {
                    can_show_toast = false;
                }
            }
        }

        if (can_show_toast && monitored_controller_count > 0)
        {
            c_game_tag_defense_push_scope tag_defense(false);
            bool toast_info_changed = false;
            if (network_lsp_leaderboard_globals.global_data.season != network_lsp_leaderboard_globals.last_toast_info.season)
            {
                toast_info_changed = true;
            }
            else if (network_lsp_leaderboard_globals.global_data.day != network_lsp_leaderboard_globals.last_toast_info.day)
            {
                toast_info_changed = true;
            }

            if (toast_info_changed)
            {
                s_lsp_leaderboard_toast_info new_toast_info;
                memset(&new_toast_info, 0, sizeof(new_toast_info));
                new_toast_info.season = network_lsp_leaderboard_globals.global_data.season;
                new_toast_info.day = network_lsp_leaderboard_globals.global_data.day;
                new_toast_info.remaining_days = network_lsp_leaderboard_get_season_days_remaining();

                {
                    c_static_wchar_string<1024> custom_message;
                    c_static_wchar_string<1024> season_title;
                    c_static_wchar_string<1024> day_string;
                    c_static_wchar_string<1024> str_day_suffix;
                    c_static_wchar_string<1024> remaining_str;
                    c_static_wchar_string<1024> days_left_suffix_str;
                    c_static_wchar_string<1024> last_day_title;

                    user_interface_global_string_get(k_arena_season_status_toast_season_string_id, &season_title);
                    user_interface_global_string_get(k_arena_season_status_toast_day_string_id, &day_string);
                    user_interface_global_string_get(k_arena_season_status_toast_day_suffix_string_id, &str_day_suffix);
                    user_interface_global_string_get(k_arena_season_status_toast_days_remaining_string_id, &remaining_str);
                    user_interface_global_string_get(k_arena_season_status_toast_days_remaining_suffix_string_id, &days_left_suffix_str);
                    user_interface_global_string_get(k_arena_season_status_toast_last_day_string_id, &last_day_title);

                    if (network_lsp_leaderboard_globals.global_data.season_end_timestamp == 0 || new_toast_info.remaining_days >= 366)
                    {
                        custom_message.print(
                            L"%s %d %s %d %s",
                            season_title.get_string(),
                            new_toast_info.season,
                            day_string.get_string(),
                            new_toast_info.day,
                            str_day_suffix.get_string());
                    }
                    else if (new_toast_info.remaining_days == 0)
                    {
                        custom_message.print(
                            L"%s %d %s",
                            season_title.get_string(),
                            new_toast_info.season,
                            last_day_title.get_string());
                    }
                    else
                    {
                        custom_message.print(
                            L"%s %d %s %d %s",
                            season_title.get_string(),
                            new_toast_info.season,
                            remaining_str.get_string(),
                            new_toast_info.remaining_days,
                            days_left_suffix_str.get_string());
                    }

                    user_interface_error_manager_get()->post_toast_with_custom_message(k_arena_season_status_toast_string_id, NULL, custom_message.get_string());
                    network_lsp_leaderboard_globals.last_toast_info = new_toast_info;
                }
            }
        }
    }
}

void network_lsp_leaderboard_update_queries(void)
{
    if (network_lsp_leaderboard_globals.query_state == _lsp_leaderboard_query_state_idle
        && network_lsp_leaderboard_can_issue_queries())
    {
        bool should_query = false;
        if (network_lsp_leaderboard_globals.flags.test(_lsp_leaderboard_last_query_failed_bit))
        {
            if (network_time_since(network_lsp_leaderboard_globals.last_query_time) >= get_network_configuration().sub_1B80.m_u32_1B84 * 1000)
            {
                should_query = true;
            }
        }
        else
        {
            if (network_time_since(network_lsp_leaderboard_globals.last_query_time) >= get_network_configuration().sub_1B80.m_u32_1B80 * 1000)
            {
                should_query = true;
            }
        }

        if (should_query)
        {
            if (network_lsp_leaderboard_desires_current_season_stats())
            {
                network_lsp_leaderboard_initiate_query(_lsp_leaderboard_query_state_current_season);
            }
            else if (network_lsp_leaderboard_desires_previous_season_stats())
            {
                network_lsp_leaderboard_initiate_query(_lsp_leaderboard_query_state_previous_season);
            }
        }
    }

    if (network_lsp_leaderboard_globals.query_state != _lsp_leaderboard_query_state_idle)
    {
        e_download_status state = _http_download_status_none;
        char const * buffer = NULL;
        long size = 0;
        state = network_lsp_leaderboard_globals.query_downloader.get_data(&buffer, &size);
        if (network_lsp_leaderboard_can_apply_query_results())
        {
            if (state == _http_download_status_pending)
            {
                return;
            }
            {
            bool query_failed = true;
            if (state == _http_download_status_succeeded)
            {
                char const * response = NULL;
                long chunk_size = 0;
                long pos = 0;
                short minor_version = 0;
                bool eof_found = false;
                bool found_chunk = false;
                long chunk_type = NONE;
                short major_version = NONE;

                if (network_lsp_leaderboard_globals.query_state == _lsp_leaderboard_query_state_current_season)
                {
                    chunk_type = s_network_lsp_leaderboard_player_stat_collection_blf_chunk::k_chunk_type;
                    major_version = s_network_lsp_leaderboard_player_stat_collection_blf_chunk::k_version_major;
                }
                else if (network_lsp_leaderboard_globals.query_state == _lsp_leaderboard_query_state_previous_season)
                {
                    chunk_type = s_network_lsp_leaderboard_season_result_collection_blf_chunk::k_chunk_type;
                    major_version = s_network_lsp_leaderboard_season_result_collection_blf_chunk::k_version_major;
                }
                else
                {
                    halt_tag_debug_untracked_jul_11_2011(2261, "unexpected query state");
                }

                found_chunk = network_blf_find_chunk(buffer, size, false, chunk_type, major_version, &chunk_size, &response, &pos, &minor_version, &eof_found);
                if (found_chunk)
                {
                    assert_tag_debug_untracked_jul_11_2011(2278, response);
                    if (network_lsp_leaderboard_globals.query_state == _lsp_leaderboard_query_state_current_season)
                    {
                        generate_event(_event_message, "networking:lsp_leaderboard: received result for current standings");
                        found_chunk = network_lsp_leaderboard_handle_stat_query_result(
                            reinterpret_cast<s_network_lsp_leaderboard_player_stat_collection_blf_chunk const *>(response - sizeof(s_blf_header)),
                            &network_lsp_leaderboard_globals.queried_xuids);
                    }
                    else if (network_lsp_leaderboard_globals.query_state == _lsp_leaderboard_query_state_previous_season)
                    {
                        generate_event(_event_message, "networking:lsp_leaderboard: received result for previous season");
                        found_chunk = network_lsp_leaderboard_handle_season_results_query_result(
                            reinterpret_cast<s_network_lsp_leaderboard_season_result_collection_blf_chunk const *>(response - sizeof(s_blf_header)),
                            &network_lsp_leaderboard_globals.queried_xuids,
                            network_lsp_leaderboard_globals.queried_previous_season);
                    }
                    else
                    {
                        halt_tag_debug_untracked_jul_11_2011(2299, "unexpected query state");
                    }

                    if (found_chunk)
                    {
                        network_lsp_leaderboard_globals.flags.set(_lsp_leaderboard_last_query_failed_bit, false);
                        query_failed = false;
                    }
                    else
                    {
                        generate_event(_event_warning, "networking:lsp_leaderboard: query [type %d] failed to handle result", network_lsp_leaderboard_globals.query_state);
                    }
                }
                else
                {
                    generate_event(_event_warning, "networking:lsp_leaderboard: query [type %d] failed in network_blf_find_chunk", network_lsp_leaderboard_globals.query_state);
                }
            }
            else
            {
                generate_event(_event_warning, "networking:lsp_leaderboard: query [type %d] failed in get_data() -> %d", network_lsp_leaderboard_globals.query_state, state);
            }

            if (query_failed)
            {
                generate_event(_event_warning, "networking:lsp_leaderboard: query failed [type %d]", network_lsp_leaderboard_globals.query_state);
                if (network_lsp_leaderboard_globals.query_state == _lsp_leaderboard_query_state_current_season)
                {
                    network_lsp_leaderboard_initialize_global_and_user_data();
                }
                network_lsp_leaderboard_globals.flags.set(_lsp_leaderboard_last_query_failed_bit, true);
            }

            network_lsp_leaderboard_globals.query_state = _lsp_leaderboard_query_state_idle;
            }
        }
    }
}

void network_lsp_leaderboard_initiate_query(e_lsp_leaderboard_query_state desired_query_state)
{
    assert_tag_debug_untracked_jul_11_2011(1655, network_lsp_leaderboard_globals.query_state == _lsp_leaderboard_query_state_idle);
    assert_tag_debug_untracked_jul_11_2011(1656, desired_query_state != _lsp_leaderboard_query_state_idle);

    network_lsp_leaderboard_globals.query_downloader.reset();
    c_downloader_url url;
    network_lsp_leaderboard_build_local_xuid_list(&network_lsp_leaderboard_globals.queried_xuids);
    assert_tag_debug_untracked_jul_11_2011(1666, network_lsp_leaderboard_globals.queried_xuids.count > 0);

    if (desired_query_state == _lsp_leaderboard_query_state_current_season)
    {
        generate_event(_event_message, "networking:lsp_leaderboard: initiating current season query");
        network_lsp_leaderboard_log_local_xuid_list(_event_message, &network_lsp_leaderboard_globals.queried_xuids);
        online_url_make_arena_current_season_statistics(
            &url,
            network_lsp_leaderboard_globals.queried_xuids.count,
            network_lsp_leaderboard_globals.queried_xuids.xuids.get_elements(),
            k_lsp_leaderboard_arena_version);
    }
    else if (desired_query_state == _lsp_leaderboard_query_state_previous_season)
    {
        network_lsp_leaderboard_globals.queried_previous_season = network_lsp_leaderboard_get_previous_season();
        generate_event(_event_message, "networking:lsp_leaderboard: initiating previous season [%d] query", network_lsp_leaderboard_globals.queried_previous_season);
        network_lsp_leaderboard_log_local_xuid_list(_event_message, &network_lsp_leaderboard_globals.queried_xuids);
        online_url_make_arena_previous_season_statistics(
            &url,
            network_lsp_leaderboard_globals.queried_xuids.count,
            network_lsp_leaderboard_globals.queried_xuids.xuids.get_elements(),
            network_lsp_leaderboard_globals.queried_previous_season);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(1695, "unexpected query state");
    }

    network_lsp_leaderboard_globals.query_downloader.set_url(&url);
    network_lsp_leaderboard_globals.query_state = desired_query_state;
    network_lsp_leaderboard_globals.last_query_time = network_time_get();
}

void network_lsp_leaderboard_log_local_xuid_list(e_event_level event_level, s_lsp_leaderboard_xuid_list const * xuid_list)
{
    generate_event(
        event_level,
        "networking:lsp_presence: %d XUIDS -> %I64d %I64d %I64d %I64d",
        xuid_list->count,
        xuid_list->count == 1 ? xuid_list->xuids[0] : 0,
        xuid_list->count == 2 ? xuid_list->xuids[1] : 0,
        xuid_list->count == 3 ? xuid_list->xuids[2] : 0,
        xuid_list->count == 4 ? xuid_list->xuids[3] : 0);
}

bool network_lsp_leaderboard_handle_stat_query_result(s_network_lsp_leaderboard_player_stat_collection_blf_chunk const * response, s_lsp_leaderboard_xuid_list const * queried_xuid_list)
{
    bool result = network_lsp_leaderboard_handle_stat_collection(&response->data, queried_xuid_list, true);
    return result;
}

bool network_lsp_leaderboard_handle_stat_collection(s_network_lsp_leaderboard_player_stat_collection const * stat_collection, s_lsp_leaderboard_xuid_list const * queried_xuid_list, bool full_collection)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1816, queried_xuid_list->count > 0);

    if (!network_lsp_leaderboard_stat_collection_valid(stat_collection, full_collection))
    {
        generate_event(_event_warning, "networking:lsp_leaderboard: received an invalid stat collection, nuking all stats");
        network_lsp_leaderboard_initialize_global_and_user_data();
    }
    else
    {
        generate_event(
            _event_message,
            "networking:lsp_leaderboard: processing stat collection [season curr %d/%d/%d/%d/%d] [collection %d/%d/%d/%d/%d -> %s] [%d stats returned]",
            network_lsp_leaderboard_globals.global_data.season,
            network_lsp_leaderboard_globals.global_data.day,
            network_lsp_leaderboard_globals.global_data.season_end_timestamp,
            network_lsp_leaderboard_globals.global_data.req_for_day_rating,
            network_lsp_leaderboard_globals.global_data.req_for_tier,
            stat_collection->season,
            stat_collection->day,
            stat_collection->season_end_timestamp,
            stat_collection->req_for_day_rating,
            stat_collection->req_for_tier,
            full_collection ? "FULL" : "PARTIAL",
            stat_collection->player_stat_count);

        network_lsp_leaderboard_log_local_xuid_list(_event_message, queried_xuid_list);

        if (full_collection)
        {
            for (e_controller_index controller_index = first_controller();
                 controller_index != k_no_controller;
                 controller_index = next_controller(controller_index))
            {
                if (network_lsp_leaderboard_globals.controller_monitor.controller_being_monitored(controller_index))
                {
                    network_lsp_leaderboard_initialize_user(controller_index);
                }
            }
        }

        assert_tag_debug_untracked_jul_11_2011(1859, stat_collection->season > 0);

        if (network_lsp_leaderboard_ready() && stat_collection->season != network_lsp_leaderboard_globals.global_data.season)
        {
            generate_event(_event_message, "networking:lsp_leaderboard: new season starting! [%d->%d]", network_lsp_leaderboard_globals.global_data.season, stat_collection->season);
            network_lsp_leaderboard_initialize_global_and_user_data();
        }

        network_lsp_leaderboard_globals.global_data.season = PIN(stat_collection->season, 0, k_lsp_leaderboard_maximum_season);
        network_lsp_leaderboard_globals.global_data.day = PIN(stat_collection->day, 0, k_lsp_leaderboard_maximum_day);
        network_lsp_leaderboard_globals.global_data.season_end_timestamp = static_cast<unsigned long>(stat_collection->season_end_timestamp);
        network_lsp_leaderboard_globals.global_data.req_for_day_rating = PIN(stat_collection->req_for_day_rating, 0, k_lsp_leaderboard_maximum_daily_qualifying_games);
        network_lsp_leaderboard_globals.global_data.req_for_tier = PIN(stat_collection->req_for_tier, 0, k_lsp_leaderboard_maximum_season_qualifying_days);
        network_lsp_leaderboard_globals.global_data.flags.set(_lsp_leaderboard_global_data_valid_bit, true);

        for (long stat_index = 0; stat_index < stat_collection->player_stat_count; stat_index++)
        {
            s_network_lsp_leaderboard_player_stats const * player_stats = &stat_collection->player_stats[stat_index];
            c_enum<e_controller_index, short, -1, 255> controller_index = network_lsp_leaderboard_get_local_user_by_xuid(player_stats->xuid);
            if (controller_index != k_no_controller)
            {
                network_lsp_leaderboard_set_hopper_stats_for_user(controller_index, &player_stats->stats);
            }
            else
            {
                generate_event(_event_message, "networking:lsp_leaderboard: unable to apply stat result %d for xuid %I64d", stat_index, player_stats->xuid);
            }
        }

        network_lsp_leaderboard_notify_users_current_season_stats_updated(queried_xuid_list, full_collection);
        success = true;
    }
    return success;
}

c_enum<e_controller_index, short, -1, 255> network_lsp_leaderboard_get_local_user_by_xuid(unsigned __int64 xuid)
{
    c_enum<e_controller_index, short, -1, 255> result = k_no_controller;
    for (e_controller_index controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        if (network_lsp_leaderboard_globals.controller_monitor.controller_being_monitored(controller_index)
            && network_lsp_leaderboard_globals.controller_monitor.controller_get_xuid(controller_index) == xuid)
        {
            result = controller_index;
            break;
        }
    }
    return result;
}

void network_lsp_leaderboard_notify_users_current_season_stats_updated(s_lsp_leaderboard_xuid_list const * xuid_list, bool full_collection)
{
    for (long xuid_index = 0; xuid_index < xuid_list->count; xuid_index++)
    {
        e_controller_index controller_index = network_lsp_leaderboard_get_local_user_by_xuid(xuid_list->xuids[xuid_index]);
        if (controller_index != k_no_controller)
        {
            s_lsp_leaderboard_user * user = &network_lsp_leaderboard_globals.users[controller_index];
            if (full_collection)
            {
                user->current_season_data.flags.set(_lsp_leaderboard_user_current_season_baseline_valid_bit, true);
            }
            else
            {
                user->current_season_data.flags.set(_lsp_leaderboard_user_current_season_stats_updated_bit, true);
            }
            user->current_season_data.last_update_time = network_time_get();
        }
    }
    network_lsp_leaderboard_update_users();
}

void network_lsp_leaderboard_set_hopper_stats_for_user(c_enum<e_controller_index, short, -1, 255> controller_index, s_network_lsp_leaderboard_hopper_stats const * stats)
{
    s_lsp_leaderboard_user * user = &network_lsp_leaderboard_globals.users[controller_index];
    s_network_lsp_leaderboard_hopper_stats_internal * existing_stats = network_lsp_leaderboard_user_get_current_season_hopper_stats(controller_index, stats->hopper_identifier);

    generate_event(
        _event_message,
        "networking:lsp_leaderboard: setting hopper stats for controller %d [hopper %d day %d qual_today %d qual_season %d rating %d tier %d tier_pct %d req_for_day_rating %d req_for_tier %d]",
        controller_index,
        stats->hopper_identifier,
        stats->day,
        stats->qual_today,
        stats->qual_season,
        stats->day_rating,
        stats->tier,
        stats->tier_percentile,
        stats->req_for_day_rating,
        stats->req_for_tier);

    if (existing_stats != NULL)
    {
        network_lsp_leaderboard_set_and_scrub_hopper_stats(stats, existing_stats, true);
    }
    else if (static_cast<unsigned long>(user->current_season_data.hopper_count) >= k_lsp_leaderboard_maximum_hoppers_per_user)
    {
        generate_event(_event_warning, "networking:lsp_leaderboard: can't apply hopper stats for user %I64d (no more hoppers)", network_lsp_leaderboard_globals.controller_monitor.controller_get_xuid(controller_index));
    }
    else
    {
        s_network_lsp_leaderboard_hopper_stats_internal * new_stats = &user->current_season_data.hoppers[user->current_season_data.hopper_count];
        network_lsp_leaderboard_set_and_scrub_hopper_stats(stats, new_stats, false);
        user->current_season_data.hopper_count++;
    }
}

void network_lsp_leaderboard_set_and_scrub_hopper_stats(s_network_lsp_leaderboard_hopper_stats const * source_stats, s_network_lsp_leaderboard_hopper_stats_internal * destination_stats, bool update_old_day_rating)
{
    destination_stats->old_day_rating = NONE;
    if (update_old_day_rating && destination_stats->qual_today >= destination_stats->req_for_day_rating)
    {
        destination_stats->old_day_rating = destination_stats->day_rating;
    }
    destination_stats->hopper_identifier = source_stats->hopper_identifier;
    destination_stats->day = static_cast<short>(PIN(source_stats->day, 0, k_lsp_leaderboard_maximum_day));
    destination_stats->qual_today = PIN(source_stats->qual_today, 0, k_lsp_leaderboard_maximum_daily_qualifying_games);
    destination_stats->qual_season = PIN(source_stats->qual_season, 0, k_lsp_leaderboard_maximum_season_qualifying_days);
    destination_stats->req_for_day_rating = static_cast<unsigned char>(PIN(source_stats->req_for_day_rating, 0, k_lsp_leaderboard_maximum_daily_qualifying_games));
    destination_stats->req_for_tier = static_cast<unsigned char>(PIN(source_stats->req_for_tier, 0, k_lsp_leaderboard_maximum_season_qualifying_days));
    destination_stats->tier = static_cast<short>(PIN(source_stats->tier, 0, k_lsp_leaderboard_maximum_tier));
    destination_stats->tier_percentile = static_cast<short>(PIN(source_stats->tier_percentile, k_lsp_leaderboard_minimum_tier_percentile, k_lsp_leaderboard_maximum_tier_percentile));
    destination_stats->day_rating = PIN(source_stats->day_rating, 0, k_lsp_leaderboard_maximum_day_rating);
}

bool network_lsp_leaderboard_stat_collection_valid(s_network_lsp_leaderboard_player_stat_collection const * stat_collection, bool full_collection)
{
    bool valid = false;
    if (stat_collection->season <= 0)
    {
        generate_event(_event_warning, "networking:lsp_leaderboard: invalid stat collection - bad season [%d]", network_lsp_leaderboard_globals.global_data.season);
    }
    else if (stat_collection->player_stat_count < 0 || static_cast<unsigned long>(stat_collection->player_stat_count) > k_lsp_leaderboard_maximum_players_per_query)
    {
        generate_event(_event_warning, "networking:lsp_leaderboard: invalid stat collection - bad player stat count [%d]", stat_collection->player_stat_count);
    }
    else
    {
        valid = true;
    }
    return valid;
}

bool network_lsp_leaderboard_handle_season_results_query_result(s_network_lsp_leaderboard_season_result_collection_blf_chunk const * response, s_lsp_leaderboard_xuid_list const * queried_xuid_list, long requested_season)
{
    bool result = network_lsp_leaderboard_handle_season_result_collection(&response->data, queried_xuid_list, requested_season);
    return result;
}

bool network_lsp_leaderboard_handle_season_result_collection(s_network_lsp_leaderboard_player_season_result_collection const * result_collection, s_lsp_leaderboard_xuid_list const * queried_xuid_list, long requested_season)
{
    bool valid = false;
    generate_event(_event_message, "networking:lsp_leaderboard: handling %d previous season results [requested season %d/%d users]", result_collection->count, requested_season, queried_xuid_list->count);
    network_lsp_leaderboard_log_local_xuid_list(_event_message, queried_xuid_list);

    for (e_controller_index controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        if (network_lsp_leaderboard_globals.controller_monitor.controller_being_monitored(controller_index))
        {
            s_lsp_leaderboard_user * user = &network_lsp_leaderboard_globals.users[controller_index];
            memset(&user->previous_season_results, 0, sizeof(user->previous_season_results));
        }
    }

    if (!network_lsp_leaderboard_ready())
    {
        generate_event(_event_warning, "networking:lsp_leaderboard: not applying previous season results %d [not ready]", requested_season);
    }
    else if (!network_lsp_leaderboard_has_previous_season())
    {
        generate_event(_event_warning, "networking:lsp_leaderboard: not applying previous season results %d [no previous season]", requested_season);
    }
    else if (requested_season != network_lsp_leaderboard_get_previous_season())
    {
        generate_event(_event_warning, "networking:lsp_leaderboard: not applying previous season results %d [not needed previous season %d]", requested_season, network_lsp_leaderboard_get_previous_season());
    }
    else
    {
        valid = true;
        for (long result_index = 0; result_index < result_collection->count; result_index++)
        {
            s_network_lsp_leaderboard_player_season_result const * season_result = &result_collection->results[result_index];
            if (season_result->season != requested_season)
            {
                generate_event(_event_error, "networking:lsp_leaderboard: returned season result is not for season we requested [%d != %d]", requested_season);
                valid = false;
            }
        }
    }

    if (valid)
    {
        for (long result_index = 0; result_index < result_collection->count; result_index++)
        {
            s_network_lsp_leaderboard_player_season_result const * season_result = &result_collection->results[result_index];
            if (season_result->season != requested_season)
            {
                generate_event(_event_error, "networking:lsp_leaderboard: returned season result is not for season we requested [%d != %d]", requested_season);
            }
            else
            {
                e_controller_index controller_index = network_lsp_leaderboard_get_local_user_by_xuid(season_result->xuid);
                if (controller_index != k_no_controller)
                {
                    network_lsp_leaderboard_set_previous_season_results_for_user(controller_index, season_result);
                }
                else
                {
                    generate_event(_event_warning, "networking:lsp_leaderboard: unknwon user %I64d, can't apply previous season results", season_result->xuid);
                }
            }
        }

        network_lsp_leaderboard_notify_users_previous_season_stats_updated(queried_xuid_list, requested_season);
    }
    return true;
}

void network_lsp_leaderboard_notify_users_previous_season_stats_updated(s_lsp_leaderboard_xuid_list const * xuid_list, long requested_season)
{
    for (long xuid_index = 0; xuid_index < xuid_list->count; xuid_index++)
    {
        e_controller_index controller_index = network_lsp_leaderboard_get_local_user_by_xuid(xuid_list->xuids[xuid_index]);
        if (controller_index != k_no_controller)
        {
            s_lsp_leaderboard_user * user = &network_lsp_leaderboard_globals.users[controller_index];
            user->previous_season_results.flags.set(_lsp_leaderboard_user_previous_season_valid_bit, true);
        }
    }
    network_lsp_leaderboard_update_users();
}

void network_lsp_leaderboard_set_previous_season_results_for_user(c_enum<e_controller_index, short, -1, 255> controller_index, s_network_lsp_leaderboard_player_season_result const * season_result)
{
    bool found_existing;
    s_lsp_leaderboard_user * user;
    user = &network_lsp_leaderboard_globals.users[controller_index];
    found_existing = false;
    assert_tag_debug_untracked_jul_11_2011(1942, !user->previous_season_results.flags.test(_lsp_leaderboard_user_previous_season_valid_bit));

    for (long result_index = 0; result_index < user->previous_season_results.count; result_index++)
    {
        s_network_lsp_leaderboard_player_season_result * existing_result = &user->previous_season_results.results[result_index];
        if (existing_result->hopper_identifier == season_result->hopper_identifier)
        {
            generate_event(_event_error, "networking:lsp_leaderboard: wtf? multiple season hopper results for %I64d hopper %d", network_lsp_leaderboard_globals.controller_monitor.controller_get_xuid(controller_index), season_result->hopper_identifier);
            *existing_result = *season_result;
            found_existing = true;
        }
    }

    if (!found_existing)
    {
        if (static_cast<unsigned long>(user->previous_season_results.count) >= k_lsp_leaderboard_maximum_hoppers_per_user)
        {
            generate_event(_event_error, "networking:lsp_leaderboard: ran out of hoppers for results %I64d hopper %d", network_lsp_leaderboard_globals.controller_monitor.controller_get_xuid(controller_index), season_result->hopper_identifier);
        }
        else
        {
            s_network_lsp_leaderboard_player_season_result * new_result = &user->previous_season_results.results[user->previous_season_results.count];
            *new_result = *season_result;
            user->previous_season_results.count++;
        }
    }
}

bool network_lsp_leaderboard_desires_current_season_stats(void)
{
    bool desires = false;
    s_lsp_leaderboard_xuid_list xuids;
    network_lsp_leaderboard_build_local_xuid_list(&xuids);
    if (xuids.count > 0)
    {
        for (e_controller_index controller_index = first_controller();
             controller_index != k_no_controller;
             controller_index = next_controller(controller_index))
        {
            if (network_lsp_leaderboard_globals.controller_monitor.controller_being_monitored(controller_index))
            {
                s_lsp_leaderboard_user * user = &network_lsp_leaderboard_globals.users[controller_index];
                if (user->flags.test(_lsp_leaderboard_user_desires_current_season_stats_bit))
                {
                    desires = true;
                    break;
                }
            }
        }
    }
    return desires;
}

bool network_lsp_leaderboard_desires_previous_season_stats(void)
{
    bool desires = false;
    s_lsp_leaderboard_xuid_list xuids;
    network_lsp_leaderboard_build_local_xuid_list(&xuids);
    if (xuids.count > 0)
    {
        for (e_controller_index controller_index = first_controller();
             controller_index != k_no_controller;
             controller_index = next_controller(controller_index))
        {
            if (network_lsp_leaderboard_globals.controller_monitor.controller_being_monitored(controller_index))
            {
                s_lsp_leaderboard_user * user = &network_lsp_leaderboard_globals.users[controller_index];
                if (user->flags.test(_lsp_leaderboard_user_desires_previous_season_stats_bit))
                {
                    desires = true;
                    break;
                }
            }
        }
    }
    if (desires)
    {
        assert_tag_debug_untracked_jul_11_2011(2174, network_lsp_leaderboard_ready());
        assert_tag_debug_untracked_jul_11_2011(2175, network_lsp_leaderboard_has_previous_season());
    }
    return desires;
}

void network_lsp_leaderboard_update_submissions(void)
{
    if (network_lsp_leaderboard_globals.submission_state == _lsp_leaderboard_submission_state_in_progress)
    {
        e_download_status state = _http_download_status_none;
        char const * buffer = NULL;
        long size = 0;
        state = network_lsp_leaderboard_globals.submission_downloader.get_data(&buffer, &size);
        if (network_lsp_leaderboard_can_apply_submitted_game_results())
        {
            if (state == _http_download_status_pending)
            {
                return;
            }
            {
            if (state == _http_download_status_succeeded)
            {
                char const * response = NULL;
                long chunk_size = 0;
                long pos = 0;
                short minor_version = 0;
                bool eof_found = false;
                bool found_chunk = false;

                found_chunk = network_blf_find_chunk(
                    buffer,
                    size,
                    false,
                    s_network_lsp_leaderboard_player_stat_collection_blf_chunk::k_chunk_type,
                    s_network_lsp_leaderboard_player_stat_collection_blf_chunk::k_version_major,
                    &chunk_size,
                    &response,
                    &pos,
                    &minor_version,
                    &eof_found);
                if (found_chunk)
                {
                    generate_event(_event_message, "networking:lsp_leaderboard: handling stats from game result submission");
                    assert_tag_debug_untracked_jul_11_2011(2395, response);
                    found_chunk = network_lsp_leaderboard_handle_game_results_submission_result(
                        reinterpret_cast<s_network_lsp_leaderboard_player_stat_collection_blf_chunk const *>(response - sizeof(s_blf_header)),
                        &network_lsp_leaderboard_globals.submission_xuids);
                    if (!found_chunk)
                    {
                        generate_event(_event_warning, "networking:lsp_leaderboard: failed to handle game results stat response");
                    }
                }
                else
                {
                    generate_event(_event_warning, "networking:lsp_leaderboard: failed to get game results stat response from response");
                }
            }
            else
            {
                generate_event(_event_warning, "networking:lsp_leaderboard: game results submmission failed [status %d]", state);
                network_banhammer_notify_machine_upload_failure(_network_banhammer_upload_failure_type_3);
            }

            network_lsp_leaderboard_globals.submission_state = _lsp_leaderboard_submission_state_idle;
            }
        }
    }
}

bool network_lsp_leaderboard_handle_game_results_submission_result(s_network_lsp_leaderboard_player_stat_collection_blf_chunk const * response, s_lsp_leaderboard_xuid_list const * xuid_list)
{
    bool result = network_lsp_leaderboard_handle_stat_collection(&response->data, xuid_list, false);
    return result;
}

bool network_lsp_leaderboard_can_issue_queries(void)
{
    bool can_issue = true;
    if (!network_lsp_leaderboard_enabled())
    {
        can_issue = false;
    }
    else if (!network_life_cycle_can_change_network_files())
    {
        can_issue = false;
    }
    else
    {
        switch (network_life_cycle_get_state())
        {
        case _life_cycle_state_in_match:
        case _life_cycle_state_end_match_write_stats:
            can_issue = false;
            break;
        }
    }
    return can_issue;
}

bool network_lsp_leaderboard_can_apply_query_results(void)
{
    return network_lsp_leaderboard_can_issue_queries();
}

bool network_lsp_leaderboard_can_submit_game_results(void)
{
    bool can_submit = true;
    if (!network_lsp_leaderboard_enabled())
    {
        can_submit = false;
    }
    else if (!network_life_cycle_can_change_network_files())
    {
        can_submit = false;
    }
    return can_submit;
}

bool network_lsp_leaderboard_can_apply_submitted_game_results(void)
{
    return network_lsp_leaderboard_can_submit_game_results();
}

bool network_lsp_leaderboard_can_display_user_messages(e_controller_index controller_index)
{
    bool can_display = false;
    if (game_in_progress()
        && game_is_ui_shell()
        && cui_screen_manager_available()
        && network_lsp_leaderboard_user_can_set_profile_data(controller_index)
        && (network_lsp_leaderboard_in_matchmaking_arena_pre_game_lobby()
            || network_lsp_leaderboard_in_arena_post_match_countdown()))
    {
        can_display = true;
    }
    return can_display;
}

bool network_lsp_leaderboard_in_arena_post_match_countdown(void)
{
    bool in_countdown = false;
    s_life_cycle_matchmaking_progress progress;
    network_life_cycle_get_matchmaking_progress(&progress);
    if (network_lsp_leaderboard_get_current_squad_lsp_enabled_hopper() != NULL
        && progress.progress_type == _life_cycle_matchmaking_progress_post_match
        && progress.post_match.progress.countdown_running
        && progress.post_match.progress.countdown_timer <= get_network_configuration().sub_0470_group.sub_0494.m_u32_04D8)
    {
        in_countdown = true;
    }
    return in_countdown;
}

s_life_cycle_matchmaking_progress::s_life_cycle_matchmaking_progress(void)
{
}

bool network_lsp_leaderboard_user_message_active(void)
{
    c_cui_arena_message_screen_reference * screen_reference = user_interface_networking_get_arena_message_screen_reference();
    return screen_reference != NULL && screen_reference->is_valid();
}

void network_lsp_leaderboard_display_user_message(e_controller_index controller_index, long screen_name, s_network_lsp_leaderboard_hopper_stats_internal const * hopper_stats, s_lsp_leaderboard_user_previous_season_results const * previous_season_results)
{
    c_cui_screen_parameters screen_parameters(static_cast<e_window_index>(4), controller_index);
    c_cui_arena_message_parameters arena_message_parameters;

    assert_tag_debug_untracked_jul_11_2011(2529, network_lsp_leaderboard_get_current_season() >= 1);
    assert_tag_debug_untracked_jul_11_2011(2530, !network_lsp_leaderboard_user_message_active());

    memset(&arena_message_parameters, 0, sizeof(s_cui_arena_message_parameters));
    arena_message_parameters.m_controller_index = controller_index;
    arena_message_parameters.m_season_hopper_stats_count = 0;
    arena_message_parameters.m_season_index = network_lsp_leaderboard_globals.global_data.season;
    arena_message_parameters.m_season_day = network_lsp_leaderboard_globals.global_data.day;
    arena_message_parameters.m_season_end_timestamp = network_lsp_leaderboard_globals.global_data.season_end_timestamp;
    arena_message_parameters.m_season_has_end = network_lsp_leaderboard_globals.global_data.season_end_timestamp != 0;
    arena_message_parameters.m_season_remaining_days = network_lsp_leaderboard_get_season_days_remaining();
    arena_message_parameters.m_required_qualifying_daily_games_for_day_rating = network_lsp_leaderboard_globals.global_data.req_for_day_rating;
    arena_message_parameters.m_required_qualifying_days_for_tier = network_lsp_leaderboard_globals.global_data.req_for_tier;

    if (hopper_stats != NULL)
    {
        arena_message_parameters.m_remaining_qualifying_daily_games_for_day_rating = MAX(0, hopper_stats->req_for_day_rating - hopper_stats->qual_today);
        arena_message_parameters.m_remaining_qualifying_days_for_tier = MAX(0, hopper_stats->req_for_tier - hopper_stats->qual_season);
        network_lsp_leaderboard_get_current_squad_hopper_name(hopper_stats->hopper_identifier, reinterpret_cast<c_static_wchar_string<32> *>(reinterpret_cast<unsigned char *>(&arena_message_parameters) - (-0x28)));
        arena_message_parameters.m_current_hopper_old_day_rating = hopper_stats->old_day_rating;
        arena_message_parameters.m_current_hopper_new_day_rating = hopper_stats->day_rating;
        arena_message_parameters.m_current_hopper_tier = hopper_stats->tier;
        arena_message_parameters.m_current_hopper_tier_percentile = hopper_stats->tier_percentile;
    }

    if (previous_season_results != NULL && previous_season_results->flags.test(_lsp_leaderboard_user_previous_season_valid_bit))
    {
        for (long hopper_index = 0; hopper_index < previous_season_results->count; hopper_index++)
        {
            if (arena_message_parameters.m_season_hopper_stats_count >= 0
                && static_cast<unsigned long>(arena_message_parameters.m_season_hopper_stats_count) < k_cui_arena_message_maximum_season_hopper_stats)
            {
                *reinterpret_cast<s_network_lsp_leaderboard_player_season_result *>(
                    reinterpret_cast<s_cui_arena_message_parameters::s_season_hopper_stats *>(reinterpret_cast<unsigned char *>(&arena_message_parameters) - (-0x78))[arena_message_parameters.m_season_hopper_stats_count].m_data) =
                    previous_season_results->results[hopper_index];
                reinterpret_cast<s_cui_arena_message_parameters::s_season_hopper_stats *>(reinterpret_cast<unsigned char *>(&arena_message_parameters) - (-0x78))[arena_message_parameters.m_season_hopper_stats_count].m_hopper_name.set_utf8(
                    previous_season_results->results[hopper_index].hopper_name);
                arena_message_parameters.m_season_hopper_stats_count++;
            }
        }
    }

    c_cui_arena_message_screen_reference * arena_message_screen_reference = user_interface_networking_get_arena_message_screen_reference();
    assert_tag_debug_untracked_jul_11_2011(2598, arena_message_screen_reference && "tried to access arena message screen reference between maps");

    {
        bool display_message = true;
        if (g_network_lsp_leaderboard_suppress_popup)
        {
            display_message = false;
        }
        if (display_message)
        {
            arena_message_screen_reference->create_by_name(cui_screen_manager_get(), screen_name, &screen_parameters, &arena_message_parameters);
        }
    }
}

long network_lsp_leaderboard_get_season_days_remaining(void)
{
    double remaining_seconds = difftime(network_lsp_leaderboard_globals.global_data.season_end_timestamp, time(NULL));
    return static_cast<long>(remaining_seconds / 86400.0);
}

void network_lsp_leaderboard_write_to_disk(char const * filename, void const * buffer, long size)
{
    c_debug_output_path path;
    unsigned long error_code = 0;
    s_file_reference file_reference;

    file_reference_create_from_path(&file_reference, path.get_path(filename), false);
    if (file_exists(&file_reference))
    {
        file_delete(&file_reference);
    }
    if (file_create(&file_reference) && file_open(&file_reference, 2, &error_code))
    {
        file_write(&file_reference, size, buffer);
    }
    file_close(&file_reference);
}

s_network_lsp_leaderboard_players_game_results_blf_chunk::s_network_lsp_leaderboard_players_game_results_blf_chunk(void)
{
    header.setup(k_chunk_type, sizeof(*this), k_version_major, k_version_minor);
}
