#pragma once
#ifndef __CAMERA_OBSTRUCTION_H__
#define __CAMERA_OBSTRUCTION_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_collision_test_flags;

struct s_camera_obstruction_parameters
{
    float cylinder_scale; // 0x0
    float cone_angle; // 0x4
    float inward_acceleration; // 0x8
    float outward_acceleration; // 0xC
    float maximum_speed; // 0x10
    float outward_delay; // 0x14
};

struct s_camera_obstruction_state
{
    void initialize(void);

    float t; // 0x0
    float velocity; // 0x4
    float outward_delay_remaining; // 0x8
    real_point3d obstruction_point; // 0xC
    bool obstruction_point_valid; // 0x18
    long first_ignore_object_index; // 0x1C
    long second_ignore_object_index; // 0x20
};

/* ---------- prototypes */

extern void camera_obstruction_update_spring(float delta_t, s_collision_test_flags const * flags, s_camera_obstruction_parameters const * parameters, s_camera_obstruction_state * state, real_point3d const * focus_point, real_point3d const * camera_point, float inward_spring_constant, float outward_spring_constant);

/* ---------- globals */

/* ---------- public code */


extern void camera_obstruction_update(
    float delta_t,
    s_collision_test_flags const * flags,
    s_camera_obstruction_parameters const * parameters,
    s_camera_obstruction_state * state,
    real_point3d const * focus_point,
    real_point3d const * camera_point);

extern float observer_collision_speed_scale;
extern bool observer_collision_debug;

#endif // __CAMERA_OBSTRUCTION_H__

