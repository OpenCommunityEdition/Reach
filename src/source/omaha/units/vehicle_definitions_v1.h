#pragma once
#ifndef __VEHICLE_DEFINITIONS_V1_H__
#define __VEHICLE_DEFINITIONS_V1_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\physics\havok_vehicle_physics_definitions.h"
#include "omaha\physics\physics_variables.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_vehicle_definition_flags_v1
{
    _vehicle_v1_flag_causes_collision_damage_bit = 7,
    _vehicle_v1_flag_ai_weapon_cannot_rotate_bit = 8,
    _vehicle_v1_flag_ai_does_not_require_driver_bit = 9,
    _vehicle_v1_flag_ai_driver_enable_bit = 11,
    _vehicle_v1_flag_ai_driver_flying_bit = 12,
    _vehicle_v1_flag_ai_driver_can_sidestep_bit = 13,
    _vehicle_v1_flag_ai_driver_hovering_bit = 14,
    _vehicle_v1_flag_noncombat_bit = 18,
    _vehicle_v1_flag_frictionless_with_driver_bit = 19,
    _vehicle_v1_flag_autoaim_when_teamless_bit = 21,
    k_vehicle_definition_flags_v1_count = 22,
};

enum e_vehicle_type_v1
{
    _vehicle_type_v1_human_tank = 0,
    _vehicle_type_v1_human_jeep = 1,
    _vehicle_type_v1_human_boat = 2,
    _vehicle_type_v1_human_plane = 3,
    _vehicle_type_v1_alien_scout = 4,
    _vehicle_type_v1_alien_fighter = 5,
    k_vehicle_type_v1_count,
};

/* ---------- definitions */

typedef c_flags_no_init<e_vehicle_definition_flags_v1, unsigned long, k_vehicle_definition_flags_v1_count> c_vehicle_definition_flags_v1;

struct vehicle_definition_v1
{
    s_object_definition_fields object;                          // 0x000
    unsigned char m_data_15C[0x178 - 0x15C];                    // 0x15C
    unsigned char unit[0x3A0];                                  // 0x178
    c_vehicle_definition_flags_v1 flags;                        // 0x518
    short type;                                                 // 0x51C
    short m_pad_51E;                                            // 0x51E
    physics_variable_speed speed;                               // 0x520
    physics_variable_position turn;                             // 0x530
    float wheel_circumference;                                  // 0x538
    float turn_rate;                                            // 0x53C
    float blur_speed;                                           // 0x540
    short specific_type;                                        // 0x544
    short training_type;                                        // 0x546
    long flip_message;                                          // 0x548
    float forward_arc;                                          // 0x54C
    unsigned char m_data_550[0x558 - 0x550];                    // 0x550
    physics_variable_speed slide;                               // 0x558
    float flipping_angular_velocity_min;                        // 0x568
    float flipping_angular_velocity_max;                        // 0x56C
    short vehicle_size;                                         // 0x570
    short m_pad_572;                                            // 0x572
    float fixed_gun_yaw;                                        // 0x574
    float fixed_gun_pitch;                                      // 0x578
    float overdampen_cusp;                                      // 0x57C
    float overdampen_exponent;                                  // 0x580
    float crouch_transition_time;                               // 0x584
    float runtime_crouch_transition_velocity;                   // 0x588
    float engine_moment;                                        // 0x58C
    float engine_max_angular_velocity;                          // 0x590
    s_tag_block gears;                                          // 0x594
    float torque_scale;                                         // 0x5A0
    float seat_entrance_acceleration_scale;                     // 0x5A4
    float seat_exit_acceleration_scale;                         // 0x5A8
    float air_friction_deceleration_scale;                      // 0x5AC
    float thrust_scale;                                         // 0x5B0
    s_tag_reference suspension_sound;                           // 0x5B4
    unsigned char m_data_5C4[0x5E4 - 0x5C4];                    // 0x5C4
    s_tag_reference special_effect;                             // 0x5E4
    unsigned char m_data_5F4[0x604 - 0x5F4];                    // 0x5F4
    s_havok_vehicle_physics_definition havok_vehicle_physics;   // 0x604
};

/* ---------- prototypes */

extern bool load_old_vehicle_definition_v1(
    unsigned long version,
    s_tag_field const * old_fields,
    long old_count,
    long old_element_size,
    void * old_element,
    s_tag_field const * new_fields,
    long new_count,
    long new_element_size,
    void * new_element);

/* ---------- globals */

/* ---------- public code */

#endif // __VEHICLE_DEFINITIONS_V1_H__

