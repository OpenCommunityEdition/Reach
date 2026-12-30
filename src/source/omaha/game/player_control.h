#pragma once
#ifndef __PLAYER_CONTROL_H__
#define __PLAYER_CONTROL_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\replication\replication_encoding.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum e_player_interaction
{
    _player_interaction_none = 0,
    _player_interaction_pick_up_equipment = 1,
    _player_interaction_pick_up_weapon = 2,
    _player_interaction_pick_up_equipment_secondary = 3,
    _player_interaction_touch_device = 4,
    _player_interaction_evict_from_vehicle = 5,
    _player_interaction_enter_vehicle = 6,
    _player_interaction_7 = 7,
    _player_interaction_trade_weapon = 8,
    _player_interaction_board_vehicle = 9,
    _player_interaction_pick_up_multiplayer_weapon = 10,
    _player_interaction_flip_vehicle = 11,
    _player_interaction_12 = 12,
    _player_interaction_13 = 13,
    _player_interaction_14 = 14,
    k_player_interaction_count = 15,
};

enum e_player_pick_up_weapon_bits
{
    _player_pick_up_weapon_primary_add_bit = 0,
    _player_pick_up_weapon_primary_swap_bit = 1,
    _player_pick_up_weapon_secondary_add_bit = 2,
    _player_pick_up_weapon_secondary_swap_bit = 3,
};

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

enum e_player_action_control_context
{
    _player_action_control_context_none = 0,
    _player_action_control_context_unit,
    k_player_action_control_context_count
};

enum
{
    k_maximum_weapons_per_unit = 4,
    k_maximum_weapon_zoom_levels = 3,
    k_maximum_weapon_set_identifiers = 7
};

enum
{
    _weapon_trigger_primary = 0,
    _weapon_trigger_secondary,
    k_weapon_trigger_count
};

enum
{
    k_player_motion_flag_count = 4,
    k_player_motion_flag_count_sandbox = 6
};

enum e_weapon_set_flags
{
    _weapon_set_primary_weapon_valid_bit = 0,
    _weapon_set_secondary_weapon_valid_bit,
    k_weapon_set_flag_count
};

enum e_player_prediction_flag
{
    _player_prediction_aiming_angles_valid_bit = 0,
    _player_prediction_object_valid_bit,
    k_player_prediction_flag_count
};

enum e_player_prediction_object_flags
{
    _player_prediction_object_equipment_active_bit = 0,
    k_player_prediction_object_flag_count
};

/* ---------- definitions */

struct s_player_interaction
{
    c_enum_no_init<e_player_interaction, unsigned short, 0, k_player_interaction_count> type; // 0x00
    unsigned char pad_02[2];
    union
    {
        unsigned char pick_up_flags;
        short seat_index;
    } data; // 0x04
    unsigned char pad_06[2];
    long object_index; // 0x08
    unsigned char pad_0C[0x18 - 0x0C];
};

struct s_player_action_context
{
    s_player_interaction interaction;           // 0x00
    s_player_interaction directive_interaction; // 0x18
};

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
    union
    {
    unsigned char m_data_A0[0xAC - 0xA0];
        struct
        {
            unsigned char m_data_A0_A8[0xA8 - 0xA0];
            unsigned long creation_time_milliseconds; // 0xA8, local system clock
        };
    };
    unsigned long creation_time;
    long age_msec;
    long m_unknown_B4;
};

struct s_player_motion
{
    s_player_motion(void);

    e_player_action_control_context control_context; // 0x0
    unsigned char control_context_identifier; // 0x4
    vector2d throttle; // 0x8
    float primary_trigger; // 0x10
    float secondary_trigger; // 0x14
    unsigned short motion_flags; // 0x18
    bool predicted_weapon_fire[k_unit_weapon_set_count][k_weapon_trigger_count]; // 0x1A
    short weapon_set_identifier; // 0x1E
    s_unit_weapon_set weapon_set; // 0x20
    c_flags_no_init<e_weapon_set_flags, unsigned char, k_weapon_set_flag_count> weapon_set_flags; // 0x22
    bool predicted_aim_assist_valid; // 0x23
    s_player_predicted_aim_assist predicted_aim_assist; // 0x24
};

struct s_player_prediction
{
    s_player_prediction(void);

    c_flags<e_player_prediction_flag, unsigned char, k_player_prediction_flag_count> flags; // 0x0
    unsigned char control_context_identifier; // 0x1
    euler_angles3d aiming_angles; // 0x4
    long idle_aim_assist_entity_index; // 0x10
    long idle_aim_assist_object_glue_index; // 0x14
    c_player_prediction_object object; // 0x18
    short zoom_level; // 0x20
    float equipment_energy; // 0x24
    c_player_prediction_object equipment; // 0x28
    short weapon_set_identifier; // 0x30
    s_unit_weapon_set weapon_set; // 0x32
    real_point3d position; // 0x34
    vector3d forward; // 0x40
    vector3d up; // 0x4C
    vector3d translational_velocity; // 0x58
    vector3d angular_velocity; // 0x64
    c_flags<e_player_prediction_object_flags, unsigned char, k_player_prediction_object_flag_count> object_flags; // 0x70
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
extern s_player_action_context const * player_control_get_action_context(e_output_user_index output_user_index);
extern bool player_interaction_exists(long player_index, unsigned long type_mask, s_player_interaction const * interaction);
union vector3d;
extern void player_control_get_aiming_vector(e_output_user_index user_index, vector3d * aiming_vector);
extern euler_angles3d const * player_control_get_facing_angles(e_output_user_index user_index);
extern bool player_control_get_machinima_camera_use_old_controls(void);
extern bool player_control_get_machinima_camera_enabled(void);

extern bool player_control_get_machinima_camera_use_old_controls(void);
extern bool player_control_get_machinima_camera_enabled(void);

/* ---------- public code */

enum e_input_user_index;
extern void player_control_get_desired_angles(e_input_user_index user_index, euler_angles3d * desired_angles);

#endif // __PLAYER_CONTROL_H__
