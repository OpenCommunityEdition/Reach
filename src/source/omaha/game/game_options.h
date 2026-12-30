#pragma once
#ifndef __GAME_OPTIONS_H__
#define __GAME_OPTIONS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\language.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\scenario\scenario_map_variant.h"

/* ---------- constants */

enum e_game_mode
{
    _game_mode_none = 0,
    _game_mode_campaign = 1,
    _game_mode_multiplayer = 3,
    _game_mode_survival = 2,
    _game_mode_competitive = 3,
    _game_mode_mainmenu = 3,
    _game_mode_shared = 4,
    k_game_mode_count = 5
};

enum e_gui_game_mode
{
    k_gui_game_mode_none = -1,
    _gui_game_mode_campaign = 0,
    _gui_game_mode_matchmaking = 1,
    _gui_game_mode_multiplayer = 2,
    _gui_game_mode_forge = 3,
    _gui_game_mode_theater = 4,
    _gui_game_mode_firefight = 5,
    _gui_game_mode_custom_game_6 = 6,
    _gui_game_mode_campaign_lobby = 1,
    _gui_game_mode_matchmaking_lobby = 2,
    _gui_game_mode_custom_games_lobby = 3,
    _gui_game_mode_map_editor_lobby = 4,
    _gui_game_mode_theater_lobby = 5,
    _gui_game_mode_survival_lobby = 6,
    _gui_game_setup_mode_matchmaking = 2,
    _gui_game_setup_mode_mapeditor = 4,
    k_gui_game_mode_count = 7
};

enum e_campaign_id
{
    _campaign_id_none = -1,
    k_campaign_id_none = -1,
    _campaign_id_default = 1
};

enum e_map_id
{
    _map_id_campaign_epilogue = 5075,
    _map_id_use_scenario_path = -2,
    _map_id_none = -1,
    k_map_id_none = -1
};

enum e_campaign_difficulty_level
{
    _campaign_difficulty_level_easy = 0,
    _campaign_difficulty_level_normal = 1,
    _campaign_difficulty_level_hard = 2,
    _campaign_difficulty_level_impossible = 3,
    k_campaign_difficulty_levels_count = 4
};

enum e_campaign_metagame_scoring
{
    _campaign_metagame_scoring_none = 0,
    k_metagame_scoring_count = 3
};

enum e_game_skulls
{
    _skull_iron = 0,
    _skull_black_eye,
    _skull_tough_luck,
    _skull_catch,
    _skull_fog,
    _skull_famine,
    _skull_thunderstorm,
    _skull_tilt,
    _skull_mythic,
    _skull_assassin,
    _skull_blind,
    _skull_superman,
    _skull_birthday_party,
    _skull_daddy,
    _skull_red,
    _skull_yellow,
    _skull_blue,
    k_game_skull_count = 17,
    k_game_skulls_count = 17
};

enum e_game_matchmaking_options_flags
{
    _game_matchmaking_options_flag_0 = 0,
    _game_matchmaking_options_flag_1 = 1,
    _game_matchmaking_options_flag_2 = 2,
    _game_matchmaking_options_flag_3 = 3,
    _game_matchmaking_options_flag_4 = 4,
    _game_matchmaking_options_flag_5 = 5,
    k_game_matchmaking_options_flags_count = 6
};

enum e_network_game_simulation_protocol
{
    _network_game_simulation_protocol_none = 0,
    _network_game_simulation_protocol_synchronous = 1,
    _network_game_simulation_protocol_distributed = 2,
    k_network_game_simulation_protocol_count = 3
};

enum
{
    k_max_campaign_insertion_points = 12,
    k_maximum_players = 16
};

/* ---------- definitions */

struct s_matchmaking_game_configuration_data
{
    c_flags_no_init<e_game_set_replicated_data_flags, unsigned char, 1> flags; // 0x0
    short game_set_entry_index; // 0x2
    long leaderboard_column_index; // 0x4
    float cookie_earn_scaling_factor; // 0x8
    float cookie_winner_bonus_scaling_factor; // 0xC
    float cookie_performance_scaling_factor; // 0x10
}; // 0x14

struct s_game_matchmaking_team_options
{
    e_game_engine_team_options_model_override_type model_override_type;
};

struct s_game_matchmaking_options
{
    s_game_matchmaking_options(void);

    union
    {
    c_flags_no_init<e_game_matchmaking_options_flags, unsigned char, k_game_matchmaking_options_flags_count> flags;
        struct
        {
            c_flags<e_game_matchmaking_options_flags, unsigned char, k_game_matchmaking_options_flags_count> matchmaking_flags;
        };
    };
    unsigned short hopper_identifier;
    unsigned char hopper_type;
    wchar_t hopper_name[32];
    unsigned char m_pad_46[2];
    long field_48;
    float field_4C;
    float field_50;
    union
    {
    c_flags_no_init<long, unsigned char, 1> field_54;
        struct
        {
            c_enum<e_hopper_player_investment_category, unsigned char, 0, k_hopper_player_investment_category_count> player_investment_category;
        };
    };
    unsigned char m_pad_55[3];
    c_flags_no_init<long, long, 1> field_58;
    long field_5C;
    long field_60;
    union
    {
    c_flags_no_init<e_multiplayer_team, unsigned long, 16> team_flags;
        struct
        {
            c_flags<e_multiplayer_team, unsigned long, 16> valid_teams;
        };
    };
    s_static_array<s_game_matchmaking_team_options, k_multiplayer_team_count> teams;
    e_game_engine_team_options_model_override_type model_override_type;
    long season_id;
    union
    {
    s_matchmaking_game_configuration_data game_configuration;
        struct
        {
            s_game_set_replicated_data game_set_replicated_data;
        };
    };
};

struct game_machine_options
{
    unsigned long machine_valid_mask;
    s_machine_identifier machine_identifiers[16];
    bool local_machine_exists;
    s_machine_identifier local_machine_identifier;
    unsigned char m_pad_6B;
};

struct game_player_options
{
    game_player_options(void);

    bool valid;
    bool player_left_game;
    unsigned char m_pad_02[2];
    union
    {
        long player_left_game_time;
        long fireteam_index;
    };
    c_enum<e_input_user_index, char, _input_user_0, k_number_of_input_users> input_user_index;
    unsigned char m_pad_09[3];
    e_controller_index controller_index;
    s_machine_identifier machine_identifier;
    union
    {
        s_player_identifier identifier;
        s_player_identifier player_identifier;
    };
    unsigned char m_pad_1E[2];
    s_player_configuration configuration;
};

struct s_game_options
{
    s_game_options(void);

    e_game_mode game_mode;
    long simulation_protocol;
    long game_network_type;
    union
    {
        long m_pad_0C;
        struct
        {
            short game_tick_rate;
            short m_pad_0E;
        };
    };
    unsigned __int64 game_instance;
    long random_seed;
    e_language language;
    c_enum<e_gui_game_mode, char, -1, 7> gui_game_mode;
    long determinism_version;
    c_game_variant game_variant;
    e_campaign_id campaign_id;
    e_map_id map_id;
    char scenario_path[260];
    char campaign_insertion_zone_set_name[128];
    union
    {
    unsigned char m_pad_F9B8[4];
        bool load_level_only;
    };
    long field_F9BC;
    bool record_saved_film;
    unsigned char m_pad_F9C1[3];
    long film_playback_field_21C;
    long film_playback_field_218;
    e_campaign_difficulty_level campaign_difficulty;
    short campaign_insertion_point;
    unsigned char m_pad_F9D2[2];
    e_campaign_metagame_scoring metagame_scoring;
    bool metagame_enabled;
    unsigned char m_pad_F9D9[3];
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> active_skulls;
    unsigned char campaign_progression[112];
    bool matchmaking_enabled;
    unsigned char m_pad_FA51[3];
    s_game_matchmaking_options matchmaking_options;
    c_opaque_data<c_map_variant, 55728, 4> map_variant;
    union
    {
        game_machine_options machine_options;
        struct
        {
            unsigned long machine_valid_mask;
            s_machine_identifier machine_identifiers[16];
            bool local_machine_exists;
            s_machine_identifier local_machine_identifier;
            unsigned char pad_6B;
        } machines;
    };
    unsigned char m_pad_1D514[4];
    s_static_array<game_player_options, k_maximum_players> players;
};

/* ---------- prototypes */

extern c_flags_no_init<e_multiplayer_team, unsigned long, 16> const & matchmaking_valid_teams_mask(void); // placeholder if needed
extern e_multiplayer_team operator++(e_multiplayer_team & value, int);
extern e_multiplayer_team & operator++(e_multiplayer_team & value);
extern void assert_game_options_verify(s_game_options const * options);
extern void game_options_new(s_game_options * options);
extern bool game_options_verify(s_game_options const * options, char * error_string, long error_string_length);
extern s_game_options const * game_options_get(void);
extern void game_options_validate(s_game_options * options);
extern bool game_options_valid(void);
extern bool game_options_build_checksum(s_game_options const * options, unsigned long * checksum);

extern s_game_options const * game_options_get(void);

#endif // __GAME_OPTIONS_H__
