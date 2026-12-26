#pragma once
#ifndef __BIPED_LEAP_MOTOR_PROGRAM_H__
#define __BIPED_LEAP_MOTOR_PROGRAM_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\motor\motor_request.h"
#include "omaha\motor\motor_system.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool leap_build_trajectory(
    long biped_index,
    real_point3d const * destination,
    vector3d const * destination_normal,
    float const * forced_speed,
    vector3d * aim_vector_ref,
    float * velocity_ref,
    short * ticks_ref,
    float * total_distance);
extern bool leap_execute(long biped_index, c_biped_leap_state const * leap_state);
extern void biped_leap_render_debug(long biped_index);

/* ---------- globals */

extern s_motor_task_definition g_biped_leap_task;
extern bool g_leap_force_start_rotation;
extern bool g_leap_force_end_rotation;
extern bool g_leap_force_flight_start_rotation;
extern bool g_leap_force_flight_end_rotation;
extern float g_leap_flight_path_scale;
extern float g_leap_departure_power;
extern float g_leap_departure_scale;
extern float g_leap_arrival_power;
extern float g_leap_arrival_scale;
extern float g_leap_twist_power;
extern float g_leap_cannonball_power;
extern float g_leap_cannonball_scale;
extern float g_leap_idle_power;
extern float g_leap_idle_scale;
extern float g_leap_overlay_power;
extern float g_leap_overlay_scale;
extern float g_leap_interpolation_limit;

/* ---------- public code */

#endif // __BIPED_LEAP_MOTOR_PROGRAM_H__

