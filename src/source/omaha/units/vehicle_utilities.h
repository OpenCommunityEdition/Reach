#pragma once
#ifndef __VEHICLE_UTILITIES_H__
#define __VEHICLE_UTILITIES_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_vehicle_steering_control_definition;
struct s_vehicle_steering_animation_definition;
struct s_vehicle_turning_control_definition;
struct physics_variable_speed;
struct s_havok_vehicle_physics_instance;

class c_vehicle_stop_counter
{
public:
    void reset(void);
    void update(long vehicle_index, float throttle, bool is_braking);
    float calculate_fraction(long vehicle_index);

private:
    unsigned char m_stop_ticks;
};

class c_vehicle_braking_counter
{
public:
    void reset(void);
    void update(long vehicle_index);
    bool is_braking(long vehicle_index);

private:
    unsigned char m_braking_ticks; // 0x00
};

/* ---------- prototypes */

extern void vehicle_update_brake(long vehicle_index);
extern void vehicle_update_boost(long vehicle_index, bool force_boost_control);
extern void vehicle_apply_steering_definition(s_vehicle_steering_control_definition const * steering_definition, float * steering);
extern void vehicle_apply_turning_definition(s_vehicle_turning_control_definition const * turning_definition, bool reverse, float steering, float * turn);
extern float vehicle_update_control_classic(long vehicle_index, vector3d const * forward, vector3d const * up, float throttle_speed, float throttle_slide, s_vehicle_steering_control_definition const * steering_definition, s_vehicle_turning_control_definition const * turning_definition, physics_variable_speed const * speed_definition, physics_variable_speed const * slide_definition, bool reverse, bool force_jump, float * turn, float * speed, float * slide);
extern float vehicle_function_safe_divide(float numerator, float divisor);
extern float vehicle_compute_throttle1d(long vehicle_index);
extern void vehicle_compute_tank_controls(long vehicle_index, bool currently_reverse_ignored, vector3d const * throttle, float forward_arc, float turn_scale, bool currently_reverse, bool force_forward, float * steering, bool * reverse, bool * throttle_active);
extern float normalize_and_clamp_linear(float min_value, float max_value, float value, bool clamp_result);
extern void vehicle_degrade_variable(float * variable);
extern void vehicle_scale_gravity_for_friction_point_vehicle(long vehicle_index, vector3d const * up, float * gravity_acceleration, float scale);
extern void vehicle_update_antigravity_hover(s_havok_vehicle_physics_instance const * instance, float * hover);

extern void vehicle_compute_relative_throttle(long vehicle_index, vector3d * throttle);
extern void vehicle_animation_steering_position_update(long vehicle_index, s_vehicle_steering_animation_definition const * definition, float steering, float * turn_animation_position, bool force);

/* ---------- globals */

/* ---------- public code */

#endif // __VEHICLE_UTILITIES_H__

