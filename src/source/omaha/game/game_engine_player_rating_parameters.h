#pragma once
#ifndef __GAME_ENGINE_PLAYER_RATING_PARAMETERS_H__
#define __GAME_ENGINE_PLAYER_RATING_PARAMETERS_H__

/* ---------- headers */

#include "blamlib\megalogamengine_statistics.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_engine_player_rating_flags
{
    _game_engine_player_rating_show_in_scoreboard_bit = 0,
    k_number_of_game_engine_player_rating_flags
};

enum
{
    k_game_engine_player_rating_first_custom_stat_parameter = 9,
    k_game_engine_player_rating_parameter_count = 15,
};

/* ---------- definitions */

class c_bitstream;

struct s_game_engine_player_rating_parameters
{
    void clear(void);
    void initialize_to_default(void);
    bool is_valid(void) const;
    float get_megalo_custom_stat_parameter_weight(long custom_stat_index) const;
    void set_megalo_custom_stat_parameter_weight(long custom_stat_index, float weight);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    union
    {
        struct
        {
            float rating_scale; // 0x0
            float kill_weight; // 0x4
            float assist_weight; // 0x8
            float betrayal_weight; // 0xC
            float death_weight; // 0x10
            float normalize_by_max_kills; // 0x14
            float base_rating; // 0x18
            float rating_range; // 0x1C
            float loss_scalar; // 0x20
            float custom_stat_weights[k_maximum_megalo_game_statistics]; // 0x24
            float expansion_parameters[2]; // 0x34
        };
        s_static_array<float, k_game_engine_player_rating_parameter_count> parameters;
    };
    c_flags_no_init<e_game_engine_player_rating_flags, unsigned char, k_number_of_game_engine_player_rating_flags, s_default_enum_string_resolver> flags; // 0x3C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_PLAYER_RATING_PARAMETERS_H__

