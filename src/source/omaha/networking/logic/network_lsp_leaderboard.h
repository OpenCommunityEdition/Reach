#ifndef __NETWORK_LSP_LEADERBOARD_H__
#define __NETWORK_LSP_LEADERBOARD_H__
#pragma once
enum e_network_file_load_status;
extern bool network_lsp_leaderboard_enabled(void);
extern e_network_file_load_status network_lsp_leaderboard_get_load_status(void);

class c_game_results;

extern bool network_lsp_leaderboard_ready(void);
extern long network_lsp_leaderboard_get_current_season(void);
extern void network_lsp_leaderboard_submit_results(c_game_results const * game_results);
extern bool network_lsp_leaderboard_submission_in_progress(void);

/* ---------- prototypes */

extern bool network_lsp_leaderboard_initialize(void);
extern void network_lsp_leaderboard_dispose(void);
extern void network_lsp_leaderboard_update(void);

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

enum
{
    k_lsp_leaderboard_maximum_hoppers_per_user = 8,
    k_lsp_leaderboard_maximum_players_per_query = 32,
    k_lsp_leaderboard_maximum_local_players = 4,
    k_lsp_leaderboard_hopper_name_length = 32,
    k_lsp_leaderboard_maximum_season = 256,
    k_lsp_leaderboard_maximum_day = 1825,
    k_lsp_leaderboard_maximum_daily_qualifying_games = 16,
    k_lsp_leaderboard_maximum_season_qualifying_days = 2000,
    k_lsp_leaderboard_maximum_tier = 5,
    k_lsp_leaderboard_minimum_tier_percentile = 1,
    k_lsp_leaderboard_maximum_tier_percentile = 100,
    k_lsp_leaderboard_maximum_day_rating = 10000,
    k_lsp_leaderboard_arena_version = 3,
};

enum e_lsp_leaderboard_flags
{
    _lsp_leaderboard_last_query_failed_bit = 0,
    k_lsp_leaderboard_flags_count = 1
};

enum e_lsp_leaderboard_global_data_flags
{
    _lsp_leaderboard_global_data_valid_bit = 0,
    k_lsp_leaderboard_global_data_flags_count = 1
};

enum e_lsp_leaderboard_user_flags
{
    _lsp_leaderboard_user_desires_current_season_stats_bit = 0,
    _lsp_leaderboard_user_desires_previous_season_stats_bit = 1,
    k_lsp_leaderboard_user_flags_count = 2
};

enum e_lsp_leaderboard_user_current_season_flags
{
    _lsp_leaderboard_user_current_season_baseline_valid_bit = 0,
    _lsp_leaderboard_user_current_season_stats_updated_bit = 1,
    k_lsp_leaderboard_user_current_season_flags_count = 2
};

enum e_lsp_leaderboard_user_previous_season_flags
{
    _lsp_leaderboard_user_previous_season_valid_bit = 0,
    k_lsp_leaderboard_user_previous_season_flags_count = 1
};

enum e_lsp_leaderboard_profile_arena_flags
{
    _lsp_leaderboard_profile_arena_displayed_arena_welcome_bit = 0,
    k_lsp_leaderboard_profile_arena_flags_count = 1
};

enum e_lsp_leaderboard_profile_arena_hopper_flags
{
    _lsp_leaderboard_profile_arena_hopper_displayed_day_rating_bit = 0,
    _lsp_leaderboard_profile_arena_hopper_displayed_tier_bit = 1,
    k_lsp_leaderboard_profile_arena_hopper_flags_count = 2
};

enum e_lsp_leaderboard_query_state
{
    _lsp_leaderboard_query_state_idle = 0,
    _lsp_leaderboard_query_state_current_season = 1,
    _lsp_leaderboard_query_state_previous_season = 2,
    k_lsp_leaderboard_query_state_count
};

enum e_lsp_leaderboard_submission_state
{
    _lsp_leaderboard_submission_state_idle = 0,
    _lsp_leaderboard_submission_state_in_progress = 1,
    k_lsp_leaderboard_submission_state_count
};

/* ---------- definitions */

struct s_lsp_leaderboard_xuid_list
{
    long count;
    s_static_array<unsigned __int64, k_lsp_leaderboard_maximum_local_players> xuids;
};

#pragma pack(push, 1)
struct s_network_lsp_leaderboard_hopper_stats
{
    unsigned short hopper_identifier;
    short day;
    short tier;
    short tier_percentile;
    long day_rating;
    long qual_today;
    long qual_season;
    unsigned char req_for_day_rating;
    unsigned char req_for_tier;
};

struct s_network_lsp_leaderboard_player_stats
{
    unsigned __int64 xuid;
    s_network_lsp_leaderboard_hopper_stats stats;
};

struct s_network_lsp_leaderboard_player_stat_collection
{
    long season;
    long day;
    unsigned __int64 season_end_timestamp;
    unsigned char req_for_day_rating;
    unsigned char req_for_tier;
    long player_stat_count;
    s_static_array<s_network_lsp_leaderboard_player_stats, k_lsp_leaderboard_maximum_players_per_query> player_stats;
};

struct s_network_lsp_leaderboard_player_stat_collection_blf_chunk
{
    enum
    {
        k_chunk_type = 'arhs',
        k_version_major = 3,
        k_version_minor = 1
    };

    s_blf_header header;
    s_network_lsp_leaderboard_player_stat_collection data;
};

struct s_network_lsp_leaderboard_player_season_result
{
    unsigned __int64 xuid;
    long season;
    unsigned short hopper_identifier;
    short tier;
    short tier_percentile;
    long final_rating;
    long days_played;
    bool qualified;
    utf8 hopper_name[k_lsp_leaderboard_hopper_name_length];
};

struct s_network_lsp_leaderboard_player_season_result_collection
{
    long count;
    s_static_array<s_network_lsp_leaderboard_player_season_result, k_lsp_leaderboard_maximum_players_per_query> results;
};

struct s_network_lsp_leaderboard_season_result_collection_blf_chunk
{
    enum
    {
        k_chunk_type = 'arsr',
        k_version_major = 4,
        k_version_minor = 1
    };

    s_blf_header header;
    s_network_lsp_leaderboard_player_season_result_collection data;
};

struct s_network_lsp_leaderboard_player_game_results
{
    unsigned __int64 xuid;
    unsigned __int64 game_instance;
    long season;
    short day;
    unsigned short hopper_identifier;
    long rating;
    float mu;
    float sigma;
    utf8 hopper_name[k_lsp_leaderboard_hopper_name_length];
    short kills;
    short deaths;
    short assists;
    bool won;
    unsigned char m_pad_4B;
};

struct s_network_lsp_leaderboard_players_game_results_blf_chunk
{
    enum
    {
        k_chunk_type = 'argr',
        k_version_major = 3,
        k_version_minor = 1
    };

    s_network_lsp_leaderboard_players_game_results_blf_chunk(void);

    s_blf_header header;
    s_static_array<s_network_lsp_leaderboard_player_game_results, k_lsp_leaderboard_maximum_local_players> player_results;
};
#pragma pack(pop)

struct s_network_lsp_leaderboard_hopper_stats_internal
{
    long old_day_rating;
    long last_seen_day_rating;
    unsigned short hopper_identifier;
    short day;
    short tier;
    short tier_percentile;
    long day_rating;
    long qual_today;
    long qual_season;
    unsigned char req_for_day_rating;
    unsigned char req_for_tier;
};

struct s_lsp_leaderboard_user_current_season
{
    c_flags<e_lsp_leaderboard_user_current_season_flags, unsigned char, k_lsp_leaderboard_user_current_season_flags_count> flags;
    long hopper_count;
    s_static_array<s_network_lsp_leaderboard_hopper_stats_internal, k_lsp_leaderboard_maximum_hoppers_per_user> hoppers;
    unsigned long last_update_time;
};

struct s_lsp_leaderboard_user_previous_season_results
{
    c_flags<e_lsp_leaderboard_user_previous_season_flags, unsigned char, k_lsp_leaderboard_user_previous_season_flags_count> flags;
    long count;
    s_static_array<s_network_lsp_leaderboard_player_season_result, k_lsp_leaderboard_maximum_hoppers_per_user> results;
};

struct s_lsp_leaderboard_user
{
    c_flags<e_lsp_leaderboard_user_flags, unsigned char, k_lsp_leaderboard_user_flags_count> flags;
    s_lsp_leaderboard_user_current_season current_season_data;
    s_lsp_leaderboard_user_previous_season_results previous_season_results;
};

struct s_lsp_leaderboard_global
{
    c_flags<e_lsp_leaderboard_global_data_flags, unsigned char, k_lsp_leaderboard_global_data_flags_count> flags;
    long season;
    long day;
    unsigned long season_end_timestamp;
    long req_for_day_rating;
    long req_for_tier;
};

struct s_lsp_leaderboard_toast_info
{
    long season;
    long day;
    long remaining_days;
};

struct s_lsp_leaderboard_profile_arena_hopper_data
{
    c_flags<e_lsp_leaderboard_profile_arena_hopper_flags, unsigned char, k_lsp_leaderboard_profile_arena_hopper_flags_count> flags;
    unsigned short hopper_identifier;
};

struct s_lsp_leaderboard_profile_arena_data
{
    c_flags<e_lsp_leaderboard_profile_arena_flags, unsigned char, k_lsp_leaderboard_profile_arena_flags_count> flags;
    long season;
    long hopper_count;
    s_static_array<s_lsp_leaderboard_profile_arena_hopper_data, k_lsp_leaderboard_maximum_hoppers_per_user> hoppers;
};

class c_lsp_leaderboard_controller_monitor :
    public c_controller_monitor
{
public:
    c_lsp_leaderboard_controller_monitor(void);

    virtual bool controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
    virtual void handle_controller_sign_in(e_controller_index controller_index);
    virtual void handle_controller_sign_out(e_controller_index controller_index);
};

struct s_network_lsp_leaderboard_globals
{
    c_flags<e_lsp_leaderboard_flags, unsigned char, k_lsp_leaderboard_flags_count> flags;
    c_lsp_leaderboard_controller_monitor controller_monitor;
    e_lsp_leaderboard_query_state query_state;
    c_http_stored_buffer_downloader<sizeof(s_network_lsp_leaderboard_season_result_collection_blf_chunk)> query_downloader;
    unsigned long last_query_time;
    s_lsp_leaderboard_xuid_list queried_xuids;
    long queried_previous_season;
    e_lsp_leaderboard_submission_state submission_state;
    c_http_stored_buffer_downloader<sizeof(s_network_lsp_leaderboard_player_stat_collection_blf_chunk)> submission_downloader;
    s_lsp_leaderboard_xuid_list submission_xuids;
    s_network_lsp_leaderboard_players_game_results_blf_chunk submission_chunk;
    s_lsp_leaderboard_global global_data;
    s_static_array<s_lsp_leaderboard_user, k_lsp_leaderboard_maximum_local_players> users;
    s_lsp_leaderboard_toast_info last_toast_info;
    bool initialized;
};

/* ---------- extra prototypes */

extern void network_lsp_leaderboard_force_set_season(long season);
extern void network_lsp_leaderboard_suppress_popup(bool suppress);
extern void network_lsp_leaderboard_write_blfs_to_file(bool write_blfs);
extern void network_lsp_leaderboard_test_screen(e_controller_index controller_index, long message_type, long day_rating, long tier);
extern void network_lsp_leaderboard_set_stats(e_controller_index controller_index, long day_rating, long tier);

#endif // __NETWORK_LSP_LEADERBOARD_H__
