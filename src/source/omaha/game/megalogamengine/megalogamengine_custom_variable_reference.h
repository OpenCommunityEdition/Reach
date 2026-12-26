#pragma once
#ifndef __MEGALOGAMENGINE_CUSTOM_VARIABLE_REFERENCE_H__
#define __MEGALOGAMENGINE_CUSTOM_VARIABLE_REFERENCE_H__

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_explicit_object.h"
#include "omaha\game\megalogamengine\megalogamengine_explicit_player.h"
#include "omaha\game\megalogamengine\megalogamengine_explicit_team.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_custom_game_engine_definition;

#pragma pack(push, 1)
class c_custom_variable_reference
{
public:
    enum e_custom_variable_type
    {
        _custom_variable_type_immediate = 0,
        _custom_variable_type_player_variable = 1,
        _custom_variable_type_object_variable = 2,
        _custom_variable_type_team_variable = 3,
        _custom_variable_type_global_variable = 4,
        _custom_variable_type_user_defined_option = 5,
        _custom_variable_type_object_spawn_order = 6,
        _custom_variable_type_team_score = 7,
        _custom_variable_type_player_score = 8,
        _custom_variable_type_player_money = 9,
        _custom_variable_type_player_rating = 10,
        _custom_variable_type_player_statistic = 11,
        _custom_variable_type_team_statistic = 12,
        _custom_variable_type_round_index = 13,
        _custom_variable_type_symmetric_gametype = 14,
        _custom_variable_type_symmetric_gametype_writeable = 15,
        _custom_variable_type_score_to_win_round = 16,
        _custom_variable_type_fire_teams_enabled = 17,
        _custom_variable_type_teams_enabled = 18,
        _custom_variable_type_round_time_limit = 19,
        _custom_variable_type_round_limit = 20,
        _custom_variable_type_perfection_enabled = 21,
        _custom_variable_type_early_victory_win_count = 22,
        _custom_variable_type_sudden_death_time_limit = 23,
        _custom_variable_type_grace_period_time_limit = 24,
        _custom_variable_type_lives_per_round = 25,
        _custom_variable_type_team_lives_per_round = 26,
        _custom_variable_type_respawn_time = 27,
        _custom_variable_type_suicide_penalty = 28,
        _custom_variable_type_betrayal_penalty = 29,
        _custom_variable_type_respawn_growth = 30,
        _custom_variable_type_initial_loadout_selection_time = 31,
        _custom_variable_type_respawn_player_traits_duration = 32,
        _custom_variable_type_friendly_fire_enabled = 33,
        _custom_variable_type_betrayal_booting_enabled = 34,
        _custom_variable_type_enemy_voice_enabled = 35,
        _custom_variable_type_open_channel_voice_enabled = 36,
        _custom_variable_type_dead_player_voice_enabled = 37,
        _custom_variable_type_grenades_on_map_enabled = 38,
        _custom_variable_type_indestructible_vehicles_enabled = 39,
        _custom_variable_type_red_powerup_duration = 40,
        _custom_variable_type_blue_powerup_duration = 41,
        _custom_variable_type_yellow_powerup_duration = 42,
        _custom_variable_type_object_death_damage_type = 43,
        k_custom_variable_type_count,
        _custom_variable_type_first_game_option = _custom_variable_type_score_to_win_round,
        _custom_variable_type_last_game_option = _custom_variable_type_yellow_powerup_duration
    };

    long evaluate(void) const;
    void set_value(long value) const;
    void print_to(c_static_string<256> * string) const;
    bool resolve_references(void);
    bool is_writeable(void) const;
    bool is_networked(s_custom_game_engine_definition const * definition) const;
    void initialize_from_global_variable(long variable_index);
    bool operator==(c_custom_variable_reference const & other) const;
    bool operator!=(c_custom_variable_reference const & other) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void initialize(void);

private:
    union
    {
        struct
        {
            union
            {
                c_explicit_player m_explicit_player;
                c_explicit_object m_explicit_object;
                c_explicit_team m_explicit_team;
            };
            unsigned char m_variable_index; // 0x1
        };
        short m_immediate_value; // 0x0
    };
    c_enum_no_init<e_custom_variable_type, unsigned char, _custom_variable_type_immediate, k_custom_variable_type_count> m_type; // 0x2
};
#pragma pack(pop)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_CUSTOM_VARIABLE_REFERENCE_H__
