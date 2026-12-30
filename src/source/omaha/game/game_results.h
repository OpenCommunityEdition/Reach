#pragma once
#ifndef __GAME_RESULTS_H__
#define __GAME_RESULTS_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_cookies.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\damage_reporting.h"

/* ---------- constants */

long const k_game_results_statistics_maximum_possible_statistics_count = 145;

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
    _game_results_event_type_none = 0,
    _game_results_event_type_kill = 1,
    _game_results_event_type_ai_kill = 2,
    _game_results_event_type_betrayal = 3,
    _game_results_event_type_ai_betrayal = 4,
    _game_results_event_type_ai_death = 5,
    _game_results_event_type_carry = 6,
    _game_results_event_type_score = 7,
    _game_results_event_type_medal = 8,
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

enum e_game_results_leave_reason
{
    _game_results_leave_reason_none = 0,
    k_game_results_leave_reason_count = 17
};

enum e_game_results_event_score_type
{
    _game_results_event_score_type_none = 0,
    k_game_results_event_score_type_count = 3
};

enum e_game_results_event_carry_type
{
    _game_results_event_carry_type_none = 0,
    k_game_results_event_carry_type_count = 5
};

enum e_game_results_player_vs_player_statistic
{
    _game_results_player_vs_player_statistic_kills = 0,
    _game_results_player_vs_player_statistic_deaths = 1,
    k_game_results_player_vs_player_statistic_count = 2
};

enum e_game_results_player_vs_ai_statistic
{
    _game_results_player_vs_ai_statistic_kills = 0,
    _game_results_player_vs_ai_statistic_betrayals = 1,
    k_game_results_player_vs_ai_statistic_count = 2
};

enum e_game_results_player_rewards_statistic
{
    k_game_results_player_rewards_statistic_count = 142
};

enum
{
    k_game_results_statistic_count = 21,
    k_game_results_damage_statistic_count = 5,
    k_game_results_griefing_statistic_count = 6,
    k_game_results_medal_count = 145,
    k_game_results_incident_count = 82,
    k_game_results_maximum_machines = 16,
    k_game_results_maximum_teams = 16,
    k_game_results_machine_identifier_bytes = 6,
};

/* ---------- definitions */

struct s_game_results_game_description
{
    unsigned char m_pad_00[9];
    bool metagame_enabled;
    e_game_mode game_mode;
    c_flags_no_init<e_game_skulls, unsigned long, k_game_skulls_count> active_skulls;
};

struct s_commendation_globals_definition;
class c_game_engine;
class c_bitstream;
struct s_machine_identifier;
struct s_player_identifier;
enum e_campaign_difficulty_level;
enum e_map_id;

struct s_game_results_game_engine_snapshot
{
    long m_data[4100 / 4];
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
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
            unsigned char m_pad_to_player_configuration[0x10];
            s_player_configuration configuration;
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
            unsigned char m_pad_before_machine;
            s_machine_identifier machine_identifier;
            s_player_identifier player_identifier;
        };
        struct
        {
            unsigned char m_data_before_standing[0xF8];
            char standing;
            unsigned char m_data_before_achievements[3];
            c_big_flags_typed_no_init<long, 256> achievements;
            c_flags_no_init<long, unsigned long, 16> voluntary_mute_mask;
            unsigned char m_pad_before_standing[2];
            short final_score;
            unsigned char m_pad_before_metagame_standing[4];
            long metagame_standing;
            unsigned char m_pad_before_ticks_played[12];
            long ticks_played;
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

    union
    {
    unsigned char m_data[24];
        struct
        {
    unsigned char identifier[6]; // 0x00
    bool exists; // 0x06
    bool m_pad_07; // 0x07
    bool host; // 0x08
    unsigned char m_pad_09[0x18 - 0x09];
        };
    };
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

struct s_integer_statistic_definition
{
    char const * name;
    unsigned short minimum_value;
    unsigned short maximum_value;
};

struct s_real_statistic_definition
{
    char const * name;
    float minimum_value;
    float maximum_value;
    long encoding_bits;
    bool exact_zero;
    bool exact_endpoints;
    unsigned char m_pad_12[2];
};

template<long k_statistic_count>
struct s_real_statistic_array
{
    float values[k_statistic_count];
};

struct s_integer_statistic_update
{
    unsigned short value : 15;
    unsigned short valid : 1;
};

struct s_game_results_local_player_rewards_cache_per_controller
{
    s_static_array<s_integer_statistic, 142> reward_statistics; // 0x000
}; // 0x11C

struct s_game_results_globals
{
    bool recording; // 0x0
    bool recording_paused; // 0x1
    bool updating; // 0x2
    bool m_pad_03; // 0x3
    long next_game_event_index; // 0x4
    long game_event_timer; // 0x8
    long m_pad_0c; // 0xC
    __int64 start_time_seconds; // 0x10
    bool player_rewards_reconciliation_pending; // 0x18
    unsigned char m_reserved_19;
    s_static_array<s_game_results_local_player_rewards_cache_per_controller, 4> local_player_rewards_cache; // 0x1A
    unsigned char m_pad_48A[0x490 - 0x48A];
}; // 0x490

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

    union
    {
        struct
        {
    c_enum<e_game_results_event_type, char, 0, k_game_results_event_type_count> type; // 0x00
    unsigned char m_data[0x23];
        };
        struct
        {
            char event_type;
            char player_index; // 0x01
            char other_index; // 0x02
            char bucket_class; // 0x03
            real_point3d player_position; // 0x04
            union
            {
                real_point3d other_position; // 0x10
                struct
                {
                    long value; // 0x10
                    c_enum_no_init<e_game_results_event_score_type, char, _game_results_event_score_type_none, k_game_results_event_score_type_count> score_type; // 0x14
                };
                struct
                {
                    long carry_value; // 0x10
                    c_enum_no_init<e_game_results_event_carry_type, char, _game_results_event_carry_type_none, k_game_results_event_carry_type_count> carry_type; // 0x14
                };
            };
            c_enum_no_init<e_damage_reporting_type, unsigned char, 0, 82> damage_reporting_type; // 0x1C
            c_enum_no_init<e_damage_reporting_type, unsigned char, 0, 82> dead_unit_weapon; // 0x1D
            short distance; // 0x1E
            unsigned long time; // 0x20
        };
    };
};

struct s_game_results_medal_event
{

    union
    {
        struct
        {
    c_enum<e_game_results_event_type, char, 0, k_game_results_event_type_count> type; // 0x00
    unsigned char m_data[0x17];
        };
        struct
        {
            char event_type;
            char player_index; // 0x01
            char reserved[2]; // 0x02
            long medal_index; // 0x04
            real_point3d position; // 0x08
            unsigned long time; // 0x14
        };
    };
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
    union
    {
        struct
        {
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
        };
        struct
        {
            unsigned char m_data_before_start_time[8];
            __int64 start_time;
            __int64 finish_time;
        };
    };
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
    union
    {
        s_integer_statistic player_vs_player[k_maximum_players][k_maximum_players][2];
    unsigned char m_pad_17C48[0x191C8 - 0x17C48];
    };
    s_game_results_team_statistics team_statistics[k_maximum_players]; // 0x191C8
    union
    {
        struct
        {
            s_game_results_events events;
        };
        struct
        {
            unsigned char m_pad_19428[0x368E8 - 0x19428];
            s_game_results_game_engine_snapshot game_engine_snapshot; // 0x368E8
            unsigned char m_pad_378EC[0x378F0 - 0x378EC];
        };
    unsigned char m_remaining_results[0x378F0 - 0x191C8 - sizeof(s_game_results_team_statistics) * k_maximum_players]; // 0x19428
    };
};

class c_game_results : public s_game_results
{
public:
    long get_first_unreferenced_machine_index(void);
    long add_machine(s_machine_identifier const * machine_identifier);
    static s_machine_identifier const * get_local_machine_identifier(void);
    long get_local_machine_index(void) const;
    long get_machine_index(s_machine_identifier const * machine_identifier) const;
    long get_host_machine_index(void) const;
    bool validate(void) const;
};

struct s_damage_reporting_info;

struct s_game_results_team_data_update
{
    bool valid; // 0x00
    bool data_valid; // 0x01
    bool exists; // 0x02
    char standing; // 0x03
    short score; // 0x04
}; // 0x06

struct s_game_results_damage_statistics_update
{
    bool valid; // 0x00
    unsigned char m_pad_01; // 0x01
    s_integer_statistic_update statistics[5]; // 0x02
}; // 0x0C

struct s_game_results_player_vs_player_statistics_update
{
    bool valid; // 0x00
    unsigned char m_pad_01; // 0x01
    s_integer_statistic_update statistics[2]; // 0x02
}; // 0x06

struct s_game_results_team_statistics_update
{
    bool valid; // 0x00
    unsigned char m_pad_01; // 0x01
    s_integer_statistic_update statistics[19]; // 0x02
}; // 0x28

struct s_game_results_player_statistics_update_layout
{
    bool valid; // 0x000
    bool statistics_valid; // 0x001
    s_integer_statistic_update statistics[19]; // 0x002
    bool reward_statistics_valid; // 0x028
    unsigned char m_pad_029; // 0x029
    s_integer_statistic_update reward_statistics[142]; // 0x02A
    bool medals_valid; // 0x146
    unsigned char m_pad_147; // 0x147
    s_integer_statistic_update medals[128]; // 0x148
    bool incidents_valid; // 0x248
    unsigned char m_pad_249; // 0x249
    s_integer_statistic_update incidents[50]; // 0x24A
    bool achievements_valid; // 0x2AE
    unsigned char m_pad_2AF; // 0x2AF
    c_big_flags_typed_no_init<long, 256> achievements; // 0x2B0
    s_game_results_damage_statistics_update damage_statistics[82]; // 0x2D0
    s_real_statistic_array_update<6> griefing_statistics; // 0x6A8
}; // 0x6C4

struct s_game_results_player_statistics_layout
{
    s_integer_statistic statistics[19]; // 0x000
    s_static_array<s_integer_statistic, 142> reward_statistics; // 0x026
    s_integer_statistic medals[128]; // 0x142
    s_integer_statistic incidents[50]; // 0x242
    unsigned char m_pad_2A6[2]; // 0x2A6
    c_big_flags_typed_no_init<long, 256> achievements; // 0x2A8
    s_game_results_damage_statistic damage_statistics[82]; // 0x2C8
    s_real_statistic_array<6> griefing_statistics; // 0x6A0
}; // 0x6B8

struct s_game_results_machine_data_layout
{
    unsigned char identifier[6]; // 0x00
    bool exists; // 0x06
    bool connected; // 0x07
    bool host; // 0x08
    bool initial_host; // 0x09
    c_enum<e_game_results_leave_reason, unsigned char, _game_results_leave_reason_none, k_game_results_leave_reason_count> leave_reason; // 0x0A
    bool only_team_with_full_connectivity; // 0x0B
    bool only_host; // 0x0C
    unsigned char bandwidth_events[5]; // 0x0D
    unsigned char m_pad_12[6]; // 0x12
}; // 0x18

struct s_game_results_machine_data_update_layout
{
    c_flags<e_machine_data_update_bit, unsigned char, k_machine_data_update_bit_count> flags; // 0x00
    s_game_results_machine_data_layout data; // 0x01
}; // 0x19

struct s_game_results_incremental_layout
{
    bool finalized; // 0x0000
    bool started; // 0x0001
    bool finished; // 0x0002
    unsigned char m_pad_0003[5]; // 0x0003
    __int64 start_time; // 0x0008
    __int64 finish_time; // 0x0010
    s_game_results_player_data players[k_maximum_players]; // 0x0018
    c_game_results::s_game_results_team_data teams[16]; // 0x1418
    s_game_results_player_statistics_layout player_statistics[k_maximum_players]; // 0x1458
    s_integer_statistic player_vs_player[16][16][2]; // 0x7FD8
    unsigned char m_pad_83D8[0x9558 - 0x83D8]; // 0x83D8
    s_game_results_team_statistics team_statistics[16]; // 0x9558
    s_game_results_machine_data_layout machines[16]; // 0x97B8
    s_game_results_game_engine_snapshot game_engine_snapshot; // 0x9938
    unsigned char m_pad_A93C[4]; // 0xA93C
}; // 0xA940

struct s_game_results_incremental_update_layout
{
    bool started; // 0x0000
    unsigned char m_pad_0001[7]; // 0x0001
    __int64 start_time; // 0x0008
    bool finished; // 0x0010
    unsigned char m_pad_0011[7]; // 0x0011
    __int64 finish_time; // 0x0018
    bool finalized; // 0x0020
    unsigned char m_pad_0021[7]; // 0x0021
    s_game_results_player_data_update players[k_maximum_players]; // 0x0028
    s_game_results_team_data_update teams[16]; // 0x1528
    s_game_results_player_statistics_update_layout player_statistics[k_maximum_players]; // 0x1588
    s_game_results_player_vs_player_statistics_update player_vs_player[16][16]; // 0x81C8
    s_game_results_team_statistics_update team_statistics[16]; // 0x87C8
    s_game_results_machine_data_update_layout machines[16]; // 0x8A48
    s_game_results_game_engine_snapshot game_engine_snapshot; // 0x8BD8
    bool cleared_for_comparison; // 0x9BDC
    unsigned char m_pad_9BDD[3]; // 0x9BDD
}; // 0x9BE0

struct s_game_results_player_data_layout
{
    bool exists; // 0x000
    unsigned char machine_identifier[6]; // 0x001
    unsigned char player_identifier[8]; // 0x007
    unsigned char m_pad_00F; // 0x00F
    unsigned char configuration_data[0xE8]; // 0x010
    char standing; // 0x0F8
    unsigned char m_pad_0F9[0x11C - 0x0F9]; // 0x0F9
    c_flags_no_init<long, unsigned long, 16> voluntary_mute_mask; // 0x11C
    unsigned char m_pad_120[2]; // 0x120
    short score; // 0x122
    unsigned char m_pad_124[0x138 - 0x124]; // 0x124
    long ticks_played; // 0x138
    unsigned char m_pad_13C[4]; // 0x13C
}; // 0x140

struct s_game_results_statistics_copy_block
{
    unsigned char data[0x8360];
};

struct s_player_configuration_copy_block
{
    unsigned char data[0xE8];
};

struct s_player_challenge_state_copy_block
{
    unsigned long words[5];
};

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

extern void game_results_initialize(void);
extern void game_results_dispose(void);
extern void game_results_initialize_for_new_map(void);
extern void game_results_dispose_from_old_map(void);
extern bool game_results_get_game_started(void);
extern void game_results_update(void);
extern void game_results_clear(void);
extern void game_results_finalize(void);
extern void game_results_set_game_finished(void);
extern void game_results_start_recording(void);
extern void game_results_stop_recording(void);
extern void game_results_set_recording_pause(bool paused);
extern e_game_engine_type game_results_get_game_type(void);
extern e_damage_reporting_type game_results_tracked_damage_type_from_damage_reporting_info(s_damage_reporting_info const & damage_reporting_info);
extern e_damage_reporting_modifier game_results_tracked_damage_modifier_from_damage_reporting_info(s_damage_reporting_info const & damage_reporting_info);
extern s_game_results_game_engine_snapshot const * game_results_get_game_engine_snapshot(void);
extern void game_results_notify_game_end_reason(e_game_results_game_end_reason reason);
extern long game_results_get_final_statistic(long player_absolute_index, e_multiplayer_team team_index, e_game_results_statistic statistic);
extern bool game_results_get_final_player_alive_at_end_game(long player_absolute_index);
extern long game_results_get_final_team_score(e_multiplayer_team team_index);
extern long game_results_get_final_team_standing(e_multiplayer_team team_index);
extern bool game_results_player_won_uncontested(long player_absolute_index, c_game_results const * game_results);
extern void game_results_apply_player_configuration_update(s_game_results_player_data * player_data, s_game_results_player_data_update const * player_data_update);
extern long game_results_get_final_player_score(long player_absolute_index);
extern wchar_t * game_results_get_final_player_name(long player_absolute_index);
extern s_player_identifier * game_results_get_final_player_identifier(long player_absolute_index);
extern long game_results_get_final_player_skill_level(long player_absolute_index);
extern long game_results_get_maximum_rounds_completed(void);
extern long game_results_get_final_medal_statistic(long player_absolute_index, long medal_index);
extern long game_results_get_final_player_vs_player_statistic(long subject_player_absolute_index, long reference_player_absolute_index, e_game_results_player_vs_player_statistic statistic);
extern long game_results_get_final_player_standing(long player_absolute_index);
extern e_multiplayer_team game_results_get_final_player_team_index(long player_absolute_index);
extern void game_results_get_final_player_appearance(long player_absolute_index, s_player_appearance * out_player_appearance);
extern long game_results_get_player_index_from_player_identifier(s_player_identifier const * player_identifier);
extern void game_results_post_game_mvp_sort_player_indices_for_game_results(long * const player_index_array, long player_count, c_game_results const * game_results);
extern void game_results_get_final_sorted_players_and_teams(long * const player_indices, long * player_count, long * const team_indices, long * team_count);
extern void game_results_apply_incremental_statistics_update(s_integer_statistic_update const * statistics_update, long statistics_update_count, s_integer_statistic * statistics, long statistics_count);
extern void game_results_reconcile_player_rewards(void);
extern void game_results_statistics_encode(c_bitstream * packet, s_integer_statistic_update const * statistics, long statistics_count, void (* get_definition)(s_integer_statistic_definition *, long, void *), void * context);
extern bool game_results_statistics_decode(c_bitstream * packet, s_integer_statistic_update * statistics, long statistics_count, void (* get_definition)(s_integer_statistic_definition *, long, void *), void * context);

/* ---------- globals */

extern c_game_results g_current_game_results;

/* ---------- public code */

#endif // __GAME_RESULTS_H__
