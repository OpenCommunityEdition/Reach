#pragma once
#ifndef __PLAYER_CONTROL_H__
#define __PLAYER_CONTROL_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_player_action_flags
{
    k_player_action_flag_count = 24
};

enum e_player_action_validity_test_type
{
    _player_action_validity_test_0 = 0,
    _player_action_validity_test_everything = 1,
    k_player_action_validity_test_type_count = 2
};

/* ---------- definitions */

class c_bitstream;

typedef c_flags<e_player_action_flags, unsigned long, k_player_action_flag_count> t_player_action_flags;

static t_player_action_flags const k_player_action_primary_mask(0x0000000F);
static t_player_action_flags const k_player_action_secondary_mask(0x000000F0);
static t_player_action_flags const k_player_action_tertiary_mask(0x00000F00);
static t_player_action_flags const k_player_action_quaternary_mask(0x0000F000);
static t_player_action_flags const k_player_action_meta_mask(0x00010000);
static t_player_action_flags const k_player_action_latch_mask(0x00810000);

struct s_player_action
{
    s_player_action(void);

    unsigned __int64 alignment_anchor;
    unsigned char m_data_08[0x78 - 0x08];
    unsigned char m_targeting_data[0xA0 - 0x78]; // c_opaque_data<s_aim_assist_targeting_result, 40, 4>
    unsigned char m_data_A0[0xAC - 0xA0];
    unsigned long creation_time;
    long age_msec;
    long m_unknown_B4;
};

struct s_player_motion
{
    s_player_motion(void);

    unsigned __int64 alignment_anchor;
    unsigned char m_data[72 - 8];
};

struct s_player_prediction
{
    s_player_prediction(void);

    unsigned long m_data[116 / 4];
};

struct s_player_control_globals_deterministic
{
    unsigned char pad_00[0x40];
};

/* ---------- prototypes */

extern void player_action_clear(s_player_action * action);
extern void player_action_consume(s_player_action * action);
extern void player_action_merge(s_player_action * target_action, s_player_action const * source_action);
extern bool player_action_valid(s_player_action const * action, e_player_action_validity_test_type test_type);
extern void player_action_encode(c_bitstream * bitstream, s_player_action const * action);
extern bool player_action_decode(c_bitstream * bitstream, s_player_action * action);
extern bool player_action_compare(s_player_action const * action1, s_player_action * action2);
extern bool player_motion_valid(s_player_motion const * motion);
extern bool player_prediction_valid(s_player_prediction const * prediction);

enum e_output_user_index;
union vector3d;
extern void player_control_get_aiming_vector(e_output_user_index user_index, vector3d * aiming_vector);

/* ---------- public code */

#endif // __PLAYER_CONTROL_H__
