#pragma once
#ifndef __GAME_RESULTS_H__
#define __GAME_RESULTS_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_cookies.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\damage_reporting.h"

/* ---------- constants */

enum e_game_results_player_griefing_statistic
{
    _game_results_player_griefing_statistic_betrayals = 0,
    _game_results_player_griefing_statistic_shield_damage = 1,
    _game_results_player_griefing_statistic_body_damage = 2,
    _game_results_player_griefing_statistic_betrayal_penalty = 3,
    _game_results_player_griefing_statistic_shield_damage_penalty = 4,
    _game_results_player_griefing_statistic_body_damage_penalty = 5,
};

enum e_game_results_damage_statistic
{
    _game_results_damage_statistic_kills = 0,
    _game_results_damage_statistic_deaths = 1,
    _game_results_damage_statistic_betrayals = 2,
    _game_results_damage_statistic_suicides = 3,
    _game_results_damage_statistic_headshots = 4,
};

enum e_game_results_event_type
{
    k_game_results_event_type_count = 9,
};

enum e_game_results_game_end_reason
{
    _game_results_game_end_reason_none = 0,
    _game_results_game_end_simulation_first_reason = 5,
    k_game_results_game_end_reason_count = 15
};

enum e_player_data_update_bit
{
    k_player_data_update_bit_count = 6
};

enum e_machine_data_update_bit
{
    k_machine_data_update_bit_count = 7
};

enum e_game_results_statistic
{
    _game_results_statistic_games_played = 0,
    _game_results_statistic_score = 5,
    _game_results_statistic_in_round_score = 6,
    _game_results_statistic_total_score = 7,
    _game_results_statistic_deaths = 10,
    _game_results_statistic_custom_first = 15,
    _game_results_statistic_custom_last = 18,
    _game_results_statistic_spartan_kills_by_spartan = 15,
    _game_results_statistic_elite_kills_by_spartan = 16,
    _game_results_statistic_spartan_kills_by_elite = 17,
    _game_results_statistic_elite_kills_by_elite = 18
};

/* ---------- definitions */

struct s_game_results_game_description
{
    unsigned char m_pad_00[9];
    bool metagame_enabled;
    e_game_mode game_mode;
    c_flags_no_init<e_game_skulls, unsigned long, k_game_skulls_count> active_skulls;
};

class c_bitstream;
struct s_machine_identifier;
struct s_player_identifier;
enum e_campaign_difficulty_level;
enum e_map_id;

struct s_game_results_game_engine_snapshot
{
    long m_data[4100 / 4];
};

struct s_integer_statistic
{
    unsigned short value : 15;
    unsigned short unused : 1;
};

struct s_game_results_damage_statistic
{
    s_integer_statistic stats[6]; // 0x00
}; // 0x0C

struct s_game_results_player_data
{
    s_game_results_player_data(void);

    union
    {
        struct
        {
    bool exists; // 0x0
    unsigned char m_pad_001[0x30 - 0x01];
    unsigned __int64 xuid; // 0x30
    unsigned char m_pad_038[0x140 - 0x38];
        };
        struct
        {
            unsigned char m_pad_before_configuration[0x10];
            unsigned char configuration_data[sizeof(s_player_configuration)];
        };
        struct
        {
            unsigned char m_pad_before_skill[0x80];
            float mu;
            float sigma;
        };
        struct
        {
            unsigned char m_pad_before_id[0x07];
            unsigned char identifier[8]; // 0x07
            unsigned char m_pad_before_score[0x124 - 0x0F];
            long score; // 0x124
            unsigned char m_pad_128[0x12C - 0x128];
            long best_kill_bucket_type; // 0x12C
            long best_kill_bucket_class; // 0x130
            long best_kill_kills; // 0x134
        };
    };
}; // 0x140

struct s_game_results_player_statistics
{
    s_integer_statistic statistics[0x6B8 / 2]; // 0x0
}; // 0x6B8

struct s_game_results_team_statistics
{
    s_integer_statistic statistics[0x26 / 2]; // 0x0
}; // 0x26

struct s_game_results_enemy_statistics
{
    s_integer_statistic buckets[35][8][2]; // 0x460
}; // 0x460

struct s_game_results_machine_data
{
    s_game_results_machine_data(void);

    unsigned char m_data[24];
}; // 0x18

struct s_game_results_player_data_update
{
    c_flags<e_player_data_update_bit, unsigned char, k_player_data_update_bit_count> flags; // 0x0
    c_flags<e_player_configuration_from_client_update_bit, unsigned long, k_player_configuration_from_client_update_bit_count> configuration_from_client_flags; // 0x4
    c_flags<e_player_configuration_from_host_update_bit, unsigned char, k_player_configuration_from_host_update_bit_count> configuration_from_host_flags; // 0x8
    s_game_results_player_data data; // 0x10
}; // 0x150

template<long k_statistic_count>
struct s_real_statistic_array_update
{
    c_flags<char, unsigned char, k_statistic_count> flags; // 0x0
    float values[k_statistic_count]; // 0x4
};

struct s_game_results_player_statistics_update
{
    unsigned char m_pad_000[0x6A8];
    s_real_statistic_array_update<6> real_statistics; // 0x6A8
}; // 0x6C4

struct s_game_results_statistics_update
{
    s_game_results_player_statistics_update players[k_maximum_players]; // 0x0
    unsigned char m_pad_6C40[0x74C0 - 0x6C40];
}; // 0x74C0

struct s_game_results_machine_data_update
{
    c_flags<e_machine_data_update_bit, unsigned char, k_machine_data_update_bit_count> flags; // 0x0
    s_game_results_machine_data data; // 0x1
}; // 0x19

struct s_game_results_incremental
{
    bool finalized; // 0x0
    unsigned char m_pad_0001[0x08 - 0x01];
    unsigned __int64 m_pad_0008[(0xA940 - 0x08) / 8];
}; // 0xA940

struct s_game_results_incremental_update
{
    unsigned char m_pad_0000[0x20];
    bool finalized; // 0x20
    unsigned char m_pad_0021[0x28 - 0x21];
    s_game_results_player_data_update players[k_maximum_players]; // 0x28
    unsigned char m_pad_1528[0x1588 - 0x1528];
    s_game_results_statistics_update statistics; // 0x1588
    s_game_results_machine_data_update machines[16]; // 0x8A48
    unsigned char m_pad_8BD8[0x9BE0 - 0x8BD8]; // game engine snapshot
}; // 0x9BE0

struct s_game_results_session
{
    c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count> gui_game_mode; // 0x00
    c_enum<e_game_engine_type, unsigned char, 0, k_game_engine_type_count, s_game_engine_type_string_resolver> game_engine_type; // 0x01
    unsigned char m_data_02[0x06];
};

struct s_game_results_game_options
{
    unsigned char m_data_00[0x10];
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> primary_skulls; // 0x10
    unsigned char m_data_14[0x84];
    c_game_variant game_variant; // 0x98
    unsigned char m_map_data[0xFA3C - 0x98 - sizeof(c_game_variant)];
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> secondary_skulls; // 0xFA3C
};

struct s_game_results_event
{
    c_enum<e_game_results_event_type, char, 0, k_game_results_event_type_count> type; // 0x00
    unsigned char m_data[0x23];
};

struct s_game_results_medal_event
{
    c_enum<e_game_results_event_type, char, 0, k_game_results_event_type_count> type; // 0x00
    unsigned char m_data[0x17];
};

struct s_game_results_events
{
    s_game_results_event events[2000]; // 0x00000
    s_game_results_medal_event medal_events[2000]; // 0x11940
    unsigned char m_data_1D4C0[0x1008];
};

struct s_game_results
{
public:
    bool initialized; // 0x0
    bool finalized; // 0x1
    bool unreliable; // 0x2
    union
    {
    unsigned char m_pad_00003[0x05 - 0x03];
        struct
        {
            unsigned char m_pad_03;
            bool valid_for_user_interface; // 0x4
        };
        struct
        {
            bool has_stats; // 0x3
        };
    };
    union
    {
        struct
        {
            c_enum<e_game_results_game_end_reason, unsigned char, _game_results_game_end_reason_none, k_game_results_game_end_reason_count> end_reason;
        };
    c_enum_no_init<e_game_results_game_end_reason, unsigned char, _game_results_game_end_reason_none, k_game_results_game_end_reason_count> game_end_reason; // 0x5
    };
    unsigned char m_pad_00006[0x18 - 0x06];
    bool is_matchmade_game; // 0x18
    s_game_matchmaking_options matchmaking_options; // 0x1C
    union
    {
        struct
        {
            s_game_results_session session;
            s_game_results_game_options game_options;
        };
    unsigned char m_pad_after_matchmaking_options[0xFB08 - 0x1C - sizeof(s_game_matchmaking_options)];
        struct
        {
            unsigned char m_pad_before_description[0xC8 - 0x1C - sizeof(s_game_matchmaking_options)];
            s_game_results_game_description game_description;
            unsigned char m_pad_before_variant[0x160 - 0xC8 - sizeof(s_game_results_game_description)];
            unsigned char game_variant_data[sizeof(c_game_variant)];
            unsigned char m_pad_before_map_id[0xF990 - 0x160 - sizeof(c_game_variant)];
            long map_id; // 0xF990
            unsigned char m_pad_F994[0xF9A0 - 0xF994];
            wchar_t map_variant_name[128]; // 0xF9A0
        };
        struct
        {
            unsigned char m_pad_before_game_instance[0xC8 - 0x1C - sizeof(s_game_matchmaking_options)];
            unsigned __int64 game_instance;
        };
        struct
        {
            unsigned char m_pad_before_time_info[0xD0 - 0x1C - sizeof(s_game_matchmaking_options)];
            bool has_teams; // 0xD0
            unsigned char m_pad_d1[3];
            long game_mode; // 0xD4
            unsigned long campaign_skulls; // 0xD8
            e_campaign_difficulty_level difficulty; // 0xDC
            unsigned char m_pad_e0[0xF990 - 0xE0];
            e_map_id map_id_enum; // 0xF990
            unsigned char m_pad_f994[0xFAE8 - 0xF994];
            float stat_fae8; // 0xFAE8
            float stat_faec; // 0xFAEC
            float stat_faf0; // 0xFAF0
            unsigned char m_pad_faf4[4];
            long stat_faf8; // 0xFAF8
            long stat_fafc; // 0xFAFC
            long stat_fb00; // 0xFB00
            unsigned long survival_skulls; // 0xFB04
        };
    };
    s_game_results_player_data players[k_maximum_players]; // 0xFB08
    struct s_game_results_team_data
    {
        bool exists;
        char standing;
        short score;
    };
    union
    {
    unsigned char m_pad_10F08[0x110C8 - 0x10F08];
        s_game_results_team_data teams[16];
        struct
        {
            unsigned char m_team_data[sizeof(s_game_results_team_data) * k_maximum_players];
            s_game_results_machine_data machines[16];
        };
    };
    s_game_results_player_statistics player_statistics[k_maximum_players]; // 0x110C8
    unsigned char m_pad_17C48[0x191C8 - 0x17C48];
    s_game_results_team_statistics team_statistics[k_maximum_players]; // 0x191C8
    union
    {
        struct
        {
            s_game_results_events events;
        };
    unsigned char m_remaining_results[0x378F0 - 0x191C8 - sizeof(s_game_results_team_statistics) * k_maximum_players]; // 0x19428
    };
};

class c_game_results : public s_game_results
{
};

struct s_damage_reporting_info;

/* ---------- prototypes */

extern void game_results_get_visible_model_and_team(
    c_game_results const * results,
    e_multiplayer_team team,
    c_enum_no_init<e_player_model_choice, char, 0, k_player_model_choice_count> model,
    e_multiplayer_team * visible_team,
    c_enum_no_init<e_player_model_choice, char, 0, k_player_model_choice_count> * visible_model);

extern void game_results_notify_player_indices_changed(void);
extern void game_results_post_game_sort_team_indices_for_game_results(long * const team_indices, long team_count, c_game_results const * game_results);
extern void game_results_statistic_set(long player_absolute_index, e_multiplayer_team team_index, e_game_results_statistic statistic, long value);

extern bool game_results_player_won(long player_index, c_game_results const * game_results);
extern c_game_results const * game_results_get_final_results(void);
extern void game_results_statistic_set(long player_index, e_multiplayer_team team_index, e_game_results_statistic statistic, long value);
extern void game_results_griefing_statistic_increment(long player_index, e_game_results_player_griefing_statistic statistic, float amount);
extern void game_results_notify_only_machine_with_full_connectivity(s_machine_identifier const * machine_identifier);
extern void game_results_notify_machine_on_only_team_with_full_connectivity(s_machine_identifier const * machine_identifier);
extern void game_results_incremental_update_encode(c_bitstream * packet, s_game_results_incremental_update const * update);
extern bool game_results_incremental_update_decode(c_bitstream * packet, s_game_results_incremental_update * update);
extern bool game_results_incremental_update_clear_for_comparison(s_game_results_incremental_update * update_a, s_game_results_incremental_update * update_b);
extern bool game_results_get_game_finalized(void);
extern bool game_results_get_game_recording(void);
extern bool game_results_get_game_updating(void);
extern void game_results_start_updating(void);
extern void game_results_stop_updating(void);
extern bool game_results_calculate_incremental_update(s_game_results_incremental const * incremental, s_game_results_incremental_update * update);
extern void game_results_apply_incremental_update(s_game_results_incremental * incremental, s_game_results_incremental_update const * update);
extern void game_results_set_incremental(s_game_results_incremental const * incremental);
extern void game_results_get_incremental(s_game_results_incremental * incremental);
extern c_game_results const * game_results_get_current_results(void);
extern void game_results_cookies_add(long player_absolute_index, long cookie_count, e_cookie_award_host_authoritative_type cookie_award_type);
extern void game_results_local_cookies_add(e_controller_index controller_index, long cookie_count, e_cookie_award_client_authoritative_type cookie_award_type);
extern void game_results_commendation_increment(long player_absolute_index, long commendation_index);
extern void game_results_local_commendation_increment(e_controller_index controller_index, long commendation_index);
extern long game_results_statistic_get_current(long player_absolute_index, e_multiplayer_team team_index, e_game_results_statistic statistic);
extern void game_results_notify_active_teams_changed(void);
extern void game_results_statistic_increment(long player_absolute_index, e_multiplayer_team team_index, e_game_results_statistic statistic, long amount);
extern long game_results_count_damage_statistic(long player_index, e_game_results_damage_statistic statistic, e_damage_reporting_breakdown_type breakdown_type);
extern void game_results_post_game_sort_player_indices_for_game_results(long player_indices[], long count, c_game_results const * game_results);

extern void game_results_medal_increment(long player_index, long medal_index, long count);
extern void game_results_handle_incident(long incident_name, long cause_player_index, long cause_object_index, long effect_player_index, long effect_object_index, s_damage_reporting_info const & damage_reporting_info);

extern void game_results_randomize_realistic(long seed);
extern void game_results_copy_current_game_variant(void);

/* ---------- globals */

extern c_game_results g_current_game_results;

/* ---------- public code */

#endif // __GAME_RESULTS_H__
