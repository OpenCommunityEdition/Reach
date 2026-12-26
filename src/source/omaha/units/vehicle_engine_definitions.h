#pragma once
#ifndef __VEHICLE_ENGINE_DEFINITIONS_H__
#define __VEHICLE_ENGINE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_vehicle_gear
{
    _vehicle_gear_none = -2,
    _vehicle_gear_parking = -1,
    _vehicle_gear_reverse = 0,
    _vehicle_gear_1st,
};

/* ---------- definitions */

struct s_engine_function_definition
{
    long object_function_damage_region;
    float minimum_function_speed;
    float maximum_function_speed;
    float engine_function_acceleration;
    float maximum_vehicle_speed;
};

struct s_toruqe_curve_definition
{
    float min_torque;
    float max_torque;
    float peak_torque_scale;
    float past_peak_torque_exponent;
    float torque_at_max_angular_velocity;
};

struct s_toruqe_curve_definition_v1
{
    float min_torque;
    float max_torque;
    float peak_torque_scale;
    float past_peak_torque_exponent;
    float torque_at_max_angular_velocity;
    float torque_at_2x_max_angular_velocity;
};

struct s_vehicle_gear_definition
{
    s_toruqe_curve_definition loaded;
    s_toruqe_curve_definition cruising;
    float minimum_time_above_theshold_to_upshift;
    float up_shift_engine_scale;
    float gear_ratio;
    float minimum_time_below_theshold_to_downshift;
    float down_shift_engine_scale;
};

struct s_vehicle_gear_definition_v1
{
    s_toruqe_curve_definition_v1 loaded;
    s_toruqe_curve_definition_v1 cruising;
    float minimum_time_above_theshold_to_upshift;
    float up_shift_engine_scale;
    float gear_ratio;
    float minimum_time_below_theshold_to_downshift;
    float down_shift_engine_scale;
};

struct s_vehicle_engine_definition
{
    enum
    {
        k_gear_count_max = 16,
    };

    float engine_moment;
    float engine_max_angular_velocity;
    s_tag_block gears;
    s_tag_reference gear_shift_sound;
    union
    {
    unsigned char m_data_24[0x30 - 0x24];
        s_tag_block load_and_cruise_sound;
    };
};

struct s_load_and_cruise_block
{
    long load_cruise_function;
    long attachment_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __VEHICLE_ENGINE_DEFINITIONS_H__

