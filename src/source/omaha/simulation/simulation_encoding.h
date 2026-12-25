#ifndef __SIMULATION_ENCODING_H__
#define __SIMULATION_ENCODING_H__
#pragma once

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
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
    unsigned char m_data_0004[0x1CD0 - 0x0004];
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
    long m_unknown_0C;
};

/* ---------- prototypes */

extern void simulation_player_update_encode(c_bitstream * bitstream, simulation_player_update const * update);
extern bool simulation_player_update_decode(c_bitstream * bitstream, simulation_player_update * update);

extern void simulation_update_encode(c_bitstream * bitstream, simulation_update const * update, bool a3);
extern bool simulation_update_decode(c_bitstream * bitstream, simulation_update * update, bool a3);
extern bool simulation_update_compare(simulation_update const * update1, simulation_update * update2);

extern void simulation_write_position(c_bitstream * bitstream, real_point3d const * position, long axis_encoding_size_in_bits, real_rectangle3d const * world_bounds);
extern void simulation_read_position(c_bitstream * bitstream, real_point3d * position, long axis_encoding_size_in_bits, bool exact_midpoints, bool exact_endpoints, real_rectangle3d const * world_bounds);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_ENCODING_H__
