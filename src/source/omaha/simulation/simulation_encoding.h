#ifndef __SIMULATION_ENCODING_H__
#define __SIMULATION_ENCODING_H__
#pragma once

/* ---------- headers */

#include "omaha\game\player_control.h"
#include "omaha\game\players.h"
#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include <math.h>
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_encoding.h"
#include "omaha\simulation\simulation_queue.h"

/* ---------- constants */

enum e_simulation_player_update_type
{
    _simulation_player_update_type_left_game = 0,
    _simulation_player_update_type_swap = 1,
    _simulation_player_update_type_remove = 2,
    _simulation_player_update_type_added = 3,
    _simulation_player_update_type_configuration = 4,
    k_simulation_player_update_type_count = 5
};

enum e_simulation_update_metadata_flags
{
    _simulation_update_from_local_simulation_bit = 0,
    _simulation_update_from_synchronous_update_bit = 1,
    _simulation_update_from_saved_film_bit = 2,
    k_simulation_update_metadata_flags_count = 3
};

enum e_simulation_update_high_level_flags
{
    _simulation_update_high_level_0_bit = 0,
    _simulation_update_high_level_1_bit = 1,
    _simulation_update_high_level_2_bit = 2,
    _simulation_update_high_level_game_simulation_queue_requires_application_bit = 3,
    k_simulation_update_high_level_flags_count = 5
};

enum e_simulation_node_space_encoding_type
{
    _simulation_node_space_encoding_type_object = 0,
};

/* ---------- definitions */

class c_bitstream;

struct simulation_machine_update
{
    c_flags_no_init<long, unsigned long, 16> machine_valid_mask;
    s_machine_identifier machine_identifiers[16];
};

struct simulation_player_update
{
    long player_index;
    s_player_identifier player_identifier;
    e_simulation_player_update_type update_type;
    s_machine_identifier machine_identifier;
    e_input_user_index machine_input_user_index;
    e_controller_index machine_controller_index;
    bool player_left_game;
    bool joined_in_progress;
    s_player_configuration configuration;
    long swap_player_index;
    s_player_identifier swap_player_identifier;
};

struct simulation_update
{
    simulation_update(void);

    long update_number;
    union
    {
    unsigned char m_data_0004[0x0008 - 0x0004];
        c_flags_no_init<e_simulation_update_high_level_flags, unsigned short, k_simulation_update_high_level_flags_count, s_default_enum_string_resolver> high_level_flags;
    };
    union
    {
    unsigned long player_flags; // 0x8
        c_flags_no_init<long, unsigned long, 16> player_flags_mask; // 0x8
    };
    s_player_action player_actions[16]; // 0x10
    union
    {
    unsigned char m_data_0B90[0x1CD0 - 0x0B90];
        struct
        {
            unsigned long valid_actor_mask; // 0x0B90
            long actor_unit_indices[16]; // 0x0B94
            unsigned char m_pad_0BD4[4];
            unit_control_data actor_controls[16]; // 0x0BD8
            bool machine_update_exists; // 0x14D8
            unsigned char m_pad_14D9[3];
            simulation_machine_update machine_update; // 0x14DC
            unsigned long valid_player_prediction_mask; // 0x1540
            s_player_prediction player_prediction[16]; // 0x1544
            c_flags_no_init<long, unsigned long, 16> valid_client_rtt_ticks_mask; // 0x1C84
            s_static_array<long, 16> client_rtt_ticks; // 0x1C88
            long verify_game_time; // 0x1CC8
            unsigned long verify_random; // 0x1CCC
        };
    };
    unsigned char m_data_1CD0[0x1CF0 - 0x1CD0];
    unsigned char m_data_1CF0[0x1D18 - 0x1CF0];
    c_simulation_queue bookkeeping_simulation_queue;
    c_simulation_queue_array game_simulation_queue;
};

struct s_simulation_update_metadata
{
    s_simulation_update_metadata(void);

    c_flags<e_simulation_update_metadata_flags, unsigned short, k_simulation_update_metadata_flags_count> flags;
    long saved_film_position;
    long saved_film_tick;
    union
    {
    long m_unknown_0C;
        long update_number;
    };
};

/* ---------- prototypes */

extern void simulation_player_update_encode(c_bitstream * bitstream, simulation_player_update const * update);
extern bool simulation_player_update_decode(c_bitstream * bitstream, simulation_player_update * update);
extern void bit_block_flags_encode(c_bitstream * packet, c_flags<long, unsigned long, 32> const & bit_block_flags, long bit_count, long block_size_bits);
extern c_flags<long, unsigned long, 32> bit_block_flags_decode(c_bitstream * packet, long bit_count, long block_size_bits);

extern void simulation_update_encode(c_bitstream * bitstream, simulation_update const * update, bool a3);
extern bool simulation_update_decode(c_bitstream * bitstream, simulation_update * update, bool a3);
extern bool simulation_update_compare(simulation_update const * update1, simulation_update * update2);

extern void simulation_write_position(c_bitstream * bitstream, real_point3d const * position, long axis_encoding_size_in_bits, real_rectangle3d const * world_bounds);
extern void simulation_read_position(c_bitstream * bitstream, real_point3d * position, long axis_encoding_size_in_bits, bool exact_midpoints, bool exact_endpoints, real_rectangle3d const * world_bounds);
extern bool unit_throttle_encode(c_bitstream * packet, vector2d const * throttle, float trigger);
extern bool unit_throttle_decode(c_bitstream * packet, vector2d * throttle, float * trigger);
extern bool unit_throttle_compare(vector2d const * throttle1, float trigger1, vector2d * throttle2, float * trigger2);

extern e_simulation_node_space_encoding_type simulation_get_node_space_encoding_type(long object_index);

/* ---------- globals */

/* ---------- public code */

inline bool bit_block_flags_test(long bit_index, c_flags<long, unsigned long, 32> const & bit_block_flags, long block_size_bits)
{
    long block_index = bit_index / block_size_bits;
    return bit_block_flags.test(block_index);
}
template<typename t_flags>
c_flags<long, unsigned long, 32> bit_block_flags_build(t_flags flags, long bit_count, long block_size_bits)
{
    long block_count = static_cast<long>(
        ceil(static_cast<float>(bit_count) / static_cast<float>(block_size_bits)) +
        real_sgn(ceil(static_cast<float>(bit_count) / static_cast<float>(block_size_bits))) * 0.5f);
    c_flags<long, unsigned long, 32> bit_block_flags;
    assert_tag_debug_untracked_jul_11_2011(165, bit_count<=(bit_block_flags.k_maximum_count * block_size_bits));
    for (long block_index = 0; block_index < block_count; block_index++)
    {
        long block_start_bit = block_index * block_size_bits;
        for (long bit_index = 0; bit_index < block_size_bits; bit_index++)
        {
            typename t_flags::t_flag_enum flag_index = static_cast<typename t_flags::t_flag_enum>(bit_index + block_start_bit);
            if (t_flags::valid_bit(flag_index) && flags.test(flag_index))
            {
                bit_block_flags.set(block_index, true);
                break;
            }
        }
    }
    return bit_block_flags;
}
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __SIMULATION_ENCODING_H__
