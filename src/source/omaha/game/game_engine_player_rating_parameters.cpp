#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_player_rating_parameters.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_player_rating_parameters.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void s_game_engine_player_rating_parameters::clear(void)
{
    parameters.set_memory(0);
    flags.clear();
}

void s_game_engine_player_rating_parameters::initialize_to_default(void)
{
    clear();
    rating_scale = 1.0f;
    kill_weight = 1.0f;
    assist_weight = 1.0f;
    betrayal_weight = 1.0f;
    death_weight = 0.33f;
    normalize_by_max_kills = 1.0f;
    base_rating = 1000.0f;
    rating_range = 1000.0f;
    loss_scalar = 0.96f;
}

bool s_game_engine_player_rating_parameters::is_valid(void) const
{
    bool valid = true;
    for (long parameter_index = 0; parameter_index < k_game_engine_player_rating_parameter_count; parameter_index++)
    {
        if (!valid_real(parameters[parameter_index]))
        {
            valid = false;
            break;
        }
    }
    valid = valid && flags.valid();
    return valid;
}

float s_game_engine_player_rating_parameters::get_megalo_custom_stat_parameter_weight(long custom_stat_index) const
{
#line 61
    assert_tag_debug_untracked_jul_11_2011(61, VALID_INDEX(custom_stat_index, k_maximum_megalo_game_statistics));
    return parameters[k_game_engine_player_rating_first_custom_stat_parameter + custom_stat_index];
}

void s_game_engine_player_rating_parameters::set_megalo_custom_stat_parameter_weight(long custom_stat_index, float weight)
{
#line 70
    assert_tag_debug_untracked_jul_11_2011(70, VALID_INDEX(custom_stat_index, k_maximum_megalo_game_statistics));
    parameters[k_game_engine_player_rating_first_custom_stat_parameter + custom_stat_index] = weight;
}

void s_game_engine_player_rating_parameters::encode(c_bitstream * packet) const
{
    for (long parameter_index = 0; parameter_index < k_game_engine_player_rating_parameter_count; parameter_index++)
    {
        unsigned long parameter_bits = *reinterpret_cast<unsigned long const *>(&parameters[parameter_index]);
        packet->write_integer("player-rating-parameter", parameter_bits, sizeof(parameter_bits) * CHAR_BITS);
    }
    packet->write_flags("flags", flags);
}

void s_game_engine_player_rating_parameters::decode(c_bitstream * packet)
{
    for (long parameter_index = 0; parameter_index < k_game_engine_player_rating_parameter_count; parameter_index++)
    {
        unsigned long parameter_bits = packet->read_integer("player-rating-parameter", sizeof(parameter_bits) * CHAR_BITS);
        parameters[parameter_index] = *reinterpret_cast<float *>(&parameter_bits);
    }
    packet->read_flags("flags", &flags);
}

/* ---------- private code */
