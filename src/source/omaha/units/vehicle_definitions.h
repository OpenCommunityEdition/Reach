#pragma once
#ifndef __VEHICLE_DEFINITIONS_H__
#define __VEHICLE_DEFINITIONS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\math\function_definitions.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\physics\havok_vehicle_physics_definitions.h"
#include "omaha\physics\physics_variables.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\physics\walker_physics_definitions.h"
#include "omaha\units\vehicle_engine_definitions.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

enum
{
    VEHICLE_DEFINITION_TAG = 'vehi',
};

enum e_vehicle_definition_flags
{
    _vehicle_frictionless_with_driver_bit = 0,
    _vehicle_autoaim_when_teamless_bit,
    _vehicle_ai_weapon_cannot_rotate_bit,
    _vehicle_ai_does_not_require_driver_bit,
    _vehicle_ai_driver_enable_bit,
    _vehicle_ai_driver_flying_bit,
    _vehicle_ai_driver_can_sidestep_bit,
    _vehicle_ai_driver_hovering_bit,
    _vehicle_noncombat_bit,
    _vehicle_causes_collision_damage_bit,
    _vehicle_in_huge_vehicle_physics_group_bit,
    _vehicle_allows_wheelie_popping_bit,
    _vehicle_ai_auto_turret_bit,
    k_vehicle_definition_flags_count,
};

typedef c_flags_no_init<e_vehicle_definition_flags, unsigned long, k_vehicle_definition_flags_count> c_vehicle_definition_flags;

/* ---------- definitions */

struct s_vehicle_steering_control_definition
{
    float overdampen_cusp;
    float overdampen_exponent;
};

struct s_vehicle_turning_control_definition
{
    physics_variable_position turn;
    float turn_rate;
};

struct s_vehicle_steering_animation_definition
{
    float interpolation_scale;
    float interpolation_max_angle;
};

struct s_vehicle_guardian_definition
{
    s_vehicle_steering_control_definition steering; // 0x00
    physics_variable_speed speed;                  // 0x08
    physics_variable_speed slide;                  // 0x18
    float torque_scale;                            // 0x28
    float anti_gravity_force_center_of_mass_z_offset; // 0x2C
};

struct s_vehicle_human_tank_definition
{
    float forward_arc;
    unsigned char m_data_04[0x0C - 0x04];
    float turn_scale;
    float forward_turn_scale;
    float reverse_turn_scale;
    physics_variable_speed forward_differential;
    physics_variable_speed reverse_differential;
    s_vehicle_engine_definition engine;
    float wheel_circumference;
    float off_axis_gravity_scale;
};

struct s_vehicle_revenant_definition : public s_vehicle_human_tank_definition
{
    enum e_specific_type
    {
        _specific_type_none = 0,
        _specific_type_ghost = 1,
        _specific_type_spectre = 2,
        _specific_type_wraith = 3,
        _specific_type_hover_craft = 4,
        k_specific_type_count,
    };

    physics_variable_speed speed;              // 0x70
    physics_variable_speed slide;              // 0x80
    unsigned char m_pad_90[0x98 - 0x90];       // 0x90
    char specific_type;                        // 0x98
    unsigned char flags;                       // 0x99
    unsigned char m_pad_9a[2];                 // 0x9A
    float drag_coeficient;                     // 0x9C
    float constant_deceleration;               // 0xA0
    float torque_scale;                        // 0xA4
};

struct s_vehicle_human_jeep_definition
{
    s_vehicle_steering_control_definition steering;
    s_vehicle_turning_control_definition turning;
    s_vehicle_engine_definition engine;
    unsigned char m_data_44[0x50 - 0x44];
    float wheel_circumference;
    float off_axis_gravity_scale;
};

struct s_vehicle_human_plane_definition
{
    physics_variable_speed speed;
    physics_variable_speed slide;
    physics_variable_speed rise;
    float torque_scale;
    float air_friction_deceleration_scale;
    float thrust_scale;
    float turn_rate_scale_when_boosting;
    float maximum_roll;
    s_vehicle_steering_animation_definition steering_animation;
};

struct s_vehicle_alien_scout_definition
{
    enum e_specific_type
    {
        _specific_type_none = 0,
        _specific_type_ghost,
        _specific_type_spectre,
        _specific_type_wraith,
        _specific_type_hover_craft,
        k_specific_type_count,
    };

    s_vehicle_steering_control_definition steering;
    physics_variable_speed speed;
    physics_variable_speed slide;
    union
    {
    unsigned char m_data_28[0x2C - 0x28];
        float slide_speed_at_top_speed; // 0x28
    };
    union
    {
        struct
        {
    char specific_type;
    unsigned char m_data_2D[0x74 - 0x2D];
        };
        struct
        {
            unsigned char m_pad_2C[0x30 - 0x2C];
            float drag_coeficient;                                      // 0x30
            float constant_deceleration;                                // 0x34
            float torque_scale;                                         // 0x38
            s_engine_function_definition engine_function_definition;    // 0x3C
            s_engine_function_definition contrail_function_definition;  // 0x50
            float gear_cycle_rate_min;                                  // 0x64
            float gear_cycle_rate_max;                                  // 0x68
            s_vehicle_steering_animation_definition steering_animation; // 0x6C
        };
    };
};

struct s_vehicle_alien_fighter_definition
{
    s_vehicle_steering_control_definition steering;
    s_vehicle_turning_control_definition turning;
    physics_variable_speed speed;
    physics_variable_speed slide;
    float torque_scale;
    float fixed_gun_yaw;
    float fixed_gun_pitch;
    float maximum_trick_frequency;
    float loop_trick_duration;
    float roll_trick_duration;
    float zero_gravity_speed;
    float full_gravity_speed;
    float strafe_boost_scale_factor;
    float finger_off_stick_deceleration_factor;
    float cruising_throttle;
    float dive_speed_scale;
};

struct s_vehicle_turret_definition
{
    enum e_flag
    {
        _powered_by_parent_bit = 0,
        _idles_in_default_position_bit = 1,
        _invert_yaw_bit = 2,
        _invert_pitch_bit = 3,
        _invert_elevate_bit = 4,
        k_flag_count = 5,
    };

    c_flags_no_init<e_flag, unsigned short, k_flag_count> flags;
    long yaw_node_name;
    long pitch_node_name;
    long elevate_node_name;
    float operating_elevation_angle;
};

struct s_flight_surface_definition
{
    char offset_axis;
    char pivot_axis;
    char rotation_axis;
    char normal_axis;
    float offset_distance;
    float pivot_distance;
    float q;
    float k;
    float function_ceiling;
    float maximum_angle;
    float render_debug_radius;
};

struct s_vehicle_jackal_glider_drag_definition
{
    float q;
    float k;
    float constant_deceleration;
};

struct s_vtol_descent_function
{
    c_function_definition descent_to_boost;
    float maximum_downward_speed;
};

struct s_vehicle_vtol_interpolated_parameters
{
    float rotor_damping;
    float maximum_left_acceleration;
    float maximum_forward_acceleration;
    float drag_coefficient;
    float constant_deceleration;
    float angular_acceleration_exponent;
    float angular_acceleration_scale;
    float angular_acceleration_k;
};

struct s_vehicle_wolverine_definition
{
    s_vehicle_steering_control_definition steering;
    s_vehicle_turning_control_definition turning;
    s_vehicle_engine_definition engine;
    float wheel_circumference;
    float off_axis_gravity_scale;
    float turret_deployment_time;
    float turret_holster_time;
    float runtime_inverse_turret_deployment_time;
    float runtime_inverse_turret_holster_time;
    float deployed_camera_yaw_scale;
};

struct s_vehicle_jackal_glider_definition
{
    s_vehicle_steering_control_definition steering;
    physics_variable_speed speed;
    physics_variable_speed slide;
    float torque_scale;
    unsigned char m_data_2C[0x170 - 0x2C];
};

struct s_vehicle_mantis_definition
{
    s_vehicle_steering_control_definition steering;
    s_vehicle_turning_control_definition turning;
    physics_variable_speed speed;
    physics_variable_speed slide;
    s_walker_physics_definition walker_physics;
    float walk_cycle_pause;
    short stable_planted_legs;
    short m_pad_6E;
    float time_without_plant_buffer;
    float not_along_up_gravity_scale;
    float speed_acceleration_limit;
    float speed_acceleration_match_scale;
    float slide_acceleration_limit;
    float slide_acceleration_match_scale;
    float turn_acceleration_limit;
    float turn_acceleration_match_scale;
    float jump_set_time;
    float jump_set_interpolation_fraction;
    float jump_leap_time;
    float jump_recovery_time;
    float jump_recovery_fraction;
    float jump_leg_set_distance;
    float jump_leg_distance;
};

struct s_vehicle_vtol_definition
{
    s_vehicle_turning_control_definition turning;
    unsigned char m_data_0C[0x9C - 0x0C];
    s_tag_block speed_interpolated_parameters;
    float lift_angles_acceleration;
    float render_lift_angles_acceleration;
    float altitude_lock_offset_coefficient;
    float altitude_lock_velocity_coefficient;
    unsigned char m_data_B8[0xC0 - 0xB8];
    float landing_time;
    float takeoff_time;
    float landing_linear_velocity;
    float landing_angular_velocity;
};

struct s_vehicle_chopper_definition
{
    s_vehicle_steering_control_definition steering;
    s_vehicle_turning_control_definition turning;
    s_vehicle_engine_definition engine;
    float wheel_circumference;
    long rotation_marker;
    float magic_turning_scale;
    float magic_turning_acceleration;
    float magic_turning_maximum_velocity;
    float magic_turning_exponent;
    float bank_to_slide_ratio;
    float bank_slide_exponent;
    float bank_to_turn_ratio;
    float bank_turn_exponent;
    float bank_fraction;
    float bank_rate;
    float wheel_acceleration;
    float gyroscopic_damping;
};

struct s_vehicle_space_fighter_definition
{
    s_vehicle_steering_control_definition steering;
    s_vehicle_turning_control_definition turning;
    float full_throttle_speed;
    float neutral_throttle_speed;
    float reverse_throttle_speed;
    float acceleration;
    float deceleration;
    physics_variable_speed slide;
    float torque_scale;
    unsigned char m_data_3C[0xC4 - 0x3C];
};

struct s_vehicle_physics_types
{
    s_static_array<s_tag_block, k_vehicle_type_count> tag_blocks;
};

struct vehicle_definition
{
    s_object_definition_fields object;                          // 0x000
    // The unit's powered seats are also part of the serialized unit block.
    union
    {
        struct
        {
    unsigned char m_pad_15C[0x464 - 0x15C];
    s_tag_block powered_seats;                                  // 0x464
    unsigned char m_pad_470[0x5D0 - 0x470];
        };
        struct
        {
            unsigned char m_object_tail[0x178 - 0x15C];
            unsigned char unit[0x3A0];                         // 0x178
            c_vehicle_definition_flags flags;                  // 0x518
            s_vehicle_physics_types physics_types;             // 0x51C
        };
    };
    s_havok_vehicle_physics_definition havok_vehicle_physics;   // 0x5D0
    unsigned char m_data_624[0x630 - 0x624];                    // 0x624
    char training_type;                                         // 0x630
    char vehicle_size;                                          // 0x631
    short m_pad_632;                                            // 0x632
    float flipping_angular_velocity_min;                        // 0x634
    float flipping_angular_velocity_max;                        // 0x638
    float crouch_transition_time;                               // 0x63C
    float runtime_crouch_transition_velocity;                   // 0x640
    float seat_entrance_acceleration_scale;                     // 0x644
    float seat_exit_acceleration_scale;                         // 0x648
    float blur_speed;                                           // 0x64C
    long flip_message;                                          // 0x650
    s_tag_reference suspension_sound;                           // 0x654
    s_tag_reference special_effect;                             // 0x664
    s_tag_reference driver_boost_damage_effect_or_response;     // 0x674
    s_tag_reference rider_boost_damage_effect_or_response;      // 0x684
};

/* ---------- prototypes */

extern void vehicle_definition_fixup(long vehicle_index);
extern void vehicle_definition_teardown(long vehicle_index);
extern s_vehicle_human_tank_definition const * vehicle_get_human_tank_definition(long vehicle_definition_index);
extern s_vehicle_human_jeep_definition const * vehicle_get_human_jeep_definition(long vehicle_definition_index);
extern s_vehicle_human_plane_definition const * vehicle_get_human_plane_definition(long vehicle_definition_index);
extern s_vehicle_wolverine_definition const * vehicle_get_wolverine_definition(long vehicle_definition_index);
extern s_vehicle_jackal_glider_definition const * vehicle_get_jackal_glider_definition(long vehicle_definition_index);
extern s_vehicle_alien_scout_definition const * vehicle_get_alien_scout_definition(long vehicle_definition_index);
extern s_vehicle_alien_fighter_definition const * vehicle_get_alien_fighter_definition(long vehicle_definition_index);
extern s_vehicle_mantis_definition const * vehicle_get_mantis_definition(long vehicle_definition_index);
extern s_vehicle_vtol_definition const * vehicle_get_vtol_definition(long vehicle_definition_index);
extern s_vehicle_chopper_definition const * vehicle_get_chopper_definition(long vehicle_definition_index);
extern s_vehicle_space_fighter_definition const * vehicle_get_space_fighter_definition(long vehicle_definition_index);
extern s_vehicle_guardian_definition const * vehicle_get_guardian_definition(long vehicle_definition_index);

extern s_vehicle_revenant_definition const * vehicle_get_revenant_definition(long vehicle_definition_index);

extern s_vehicle_turret_definition const * vehicle_get_turret_definition(long definition_index);

/* ---------- globals */

/* ---------- public code */

#endif // __VEHICLE_DEFINITIONS_H__

