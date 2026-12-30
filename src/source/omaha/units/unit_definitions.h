#pragma once
#ifndef __UNIT_DEFINITIONS_H__
#define __UNIT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    UNIT_DEFINITION_TAG = 'unit',
};

enum e_unit_camera_flags
{
    _unit_camera_pitch_bounds_absolute_space_bit = 0,
    _unit_camera_only_collides_with_environment_bit = 1,
    _unit_camera_hides_player_unit_bit = 2,
    _unit_camera_use_aiming_vector_instead_of_marker_forward_bit = 3,
    k_unit_camera_flag_count,
};

enum e_unit_seat_flags
{
    _unit_seat_is_invisible_bit = 0,
    _unit_seat_is_locked_bit,
    _unit_seat_is_driver_bit,
    _unit_seat_is_gunner_bit,
    _unit_seat_allows_weapons_bit = 5,
    _unit_seat_slave_first_person_camera_bit = 7,
    _unit_seat_boarding_bit = 10,
    k_unit_seat_flag_count = 32,
};

#define unit_definition_get(definition_index) (static_cast< ::unit_definition *>(tag_get(UNIT_DEFINITION_TAG, (definition_index))))

/* ---------- definitions */

struct s_unit_camera_track
{
    s_tag_reference track;
    s_tag_reference screen_effect; // 0x10
};

struct s_unit_camera_acceleration_displacement_function
{
    signed char input_variable;       // 0x00
    unsigned char pad_01[3];          // 0x01
    unsigned char mapping[0x14];      // 0x04
    float maximum_value;              // 0x18
    float camera_scale_axial;         // 0x1C
    float camera_scale_perpendicular; // 0x20
};

struct s_unit_camera_acceleration
{
    float maximum_velocity;
    unsigned char data_04[0x70 - 0x04];
};

struct s_unit_camera
{
    unsigned short flags;           // 0x00
    unsigned char pad_02[2];
    long camera_marker_name;        // 0x04
    unsigned char data_08[0x14 - 0x08];
    s_tag_block tracks; // 0x14
    unsigned char data_20[0x38 - 0x20];
    float field_of_view; // 0x38
    unsigned char data_3C[0x54 - 0x3C];
    s_tag_block acceleration; // 0x54
    s_tag_block move_stick_overrides; // 0x60
    s_tag_block look_stick_overrides; // 0x6C
};

struct unit_seat
{
    c_flags_no_init<e_unit_seat_flags, unsigned long, k_unit_seat_flag_count> flags; // 0x0
    c_old_string_id label; // 0x4
    union
    {
        struct
        {
            unsigned char pad_08_10[0x10 - 0x08];
            long boarding_grenade_marker; // 0x10
            long boarding_grenade_string_id; // 0x14
            long boarding_melee_string_id; // 0x18
            long in_seat_string_id; // 0x1C
            unsigned char pad_20[0xF4 - 0x20];
            long enter_seat_string_id; // 0xF4
        };
        struct
        {
            unsigned char pad_08_70[0x70 - 0x08];
            s_unit_camera camera; // 0x70
        };
    unsigned char pad_08[0x13C - 0x08];
    };
};

struct _unit_definition
{
    union
    {
    unsigned char pad_000[0x488];
        struct
        {
            unsigned char pad_to_blip_type[0x420];
            short blip_type; // 0x420
        };
        struct
        {
            unsigned char pad_to_item_scale[0x422];
            unsigned short item_scale;
        };
        struct
        {
            unsigned char pad_to_hologram_unit[0x180];
            s_tag_reference hologram_unit; // 0x180
        };
        struct
        {
            unsigned char pad_to_grenade_anchor[0x378];
            long grenade_anchor_name; // 0x378
        };
        struct
        {
            unsigned char pad_to_grenade_params[0x450];
            float grenade_pitch_offset; // 0x450
            float grenade_aim_min; // 0x454
            float grenade_aim_max; // 0x458
            float grenade_velocity; // 0x45C
        };
        struct
        {
            unsigned char pad_to_camera_field_of_view[0x1E4];
            float camera_field_of_view; // 0x1E4
        };
    };
    s_tag_block seats; // 0x488
    unsigned char pad_494[0x4C4 - 0x494];
    float boost_peak_power; // 0x4C4
};

struct s_unit_object_definition_part
{
    unsigned char pad_00[0x64];
    s_tag_reference model; // 0x64 (index at 0x70)
};

struct unit_definition
{
    union
    {
        s_unit_object_definition_part object;
        _unit_definition unit;
    };
};

struct s_unit_seat
{
    unsigned char pad0[0x04];
    c_old_string_id label;
    unsigned char pad8[0x13C - 0x08];
};

struct s_unit_definition
{
    unsigned char pad0[0x70];
    long model_definition_index;
    unsigned char pad74[0x488 - 0x74];
    s_tag_block seats;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __UNIT_DEFINITIONS_H__

