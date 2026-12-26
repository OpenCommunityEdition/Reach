#pragma once
#ifndef __VEHICLE_ENGINE_H__
#define __VEHICLE_ENGINE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_vehicle_engine_definition;
struct s_havok_vehicle_physics_instance;

struct s_vehicle_engine
{
    float cruising_to_loaded_transition;      // 0x00
    float engine_angular_velocity;            // 0x04
    float torque_from_wheels;                 // 0x08
    char gear;                                // 0x0C
    char desired_gear;                        // 0x0D
    unsigned char shift_counter;              // 0x0E
    unsigned char clutch_in_ticks;            // 0x0F
    unsigned char ticks_in_gear;              // 0x10
    unsigned char ticks_above_shift_threshold;// 0x11
    unsigned char ticks_below_shift_threshold;// 0x12
    union
    {
    unsigned char m_pad_13;                   // 0x13
        bool in_reverse;
    };
};

/* ---------- prototypes */

extern void vehicle_engine_reset(s_vehicle_engine * engine);
extern void vehicle_engine_deplete_function_variables(s_vehicle_engine * engine);
extern float vehicle_get_gear_ratio(s_vehicle_engine const * engine, s_vehicle_engine_definition const * engine_definition, short gear);
extern float vehicle_engine_get_rpm_function_scale(s_vehicle_engine const * engine);
extern short vehicle_engine_get_desired_gear(s_vehicle_engine const * engine, s_vehicle_engine_definition const * engine_definition, float input_throttle, bool is_braking, bool has_driver, bool only_consider_parking_brake);
extern void vehicle_engine_update(long object_index, s_vehicle_engine * engine, s_vehicle_engine_definition const * engine_definition, float input_throttle, short desired_gear, bool is_braking);
extern void vehicle_engine_post_physics_update(s_vehicle_engine * engine, s_vehicle_engine_definition const * engine_definition, s_havok_vehicle_physics_instance const * instance);
extern float vehicle_engine_get_wheel_ground_speed(s_vehicle_engine const * engine, s_vehicle_engine_definition const * engine_definition);

extern void vehicle_engine_debug(long object_index, s_vehicle_engine const * engine, s_vehicle_engine_definition const * engine_definition, float throttle, float angular_velocity);

/* ---------- globals */

/* ---------- public code */

#endif // __VEHICLE_ENGINE_H__

