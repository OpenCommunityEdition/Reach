#pragma once
#ifndef __WALKER_PHYSICS_H__
#define __WALKER_PHYSICS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_walker_physics_definition;

class c_walker_physics
{
public:
    static void keyframe_leg_group(s_walker_physics_definition const * walker_physics_definition, matrix3x3 const * rotation, long object_index, long leg_group, long planted_leg_group, long const * stuck_foot_bit_vector, vector3d const * foot_displacement, float turn);
    static long change_leg_group_stuck_state(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_group, bool stuck);
    static bool calculate_foot_group_center_matrix(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_group, real_matrix4x3 * matrix);

private:
    static void keyframe_leg(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_index, bool stuck, real_matrix4x3 const * pivot_matrix, real_matrix4x3 const * inverse_pivot_matrix, vector3d const * pivot_center_foot_offset, float turn);
    static bool calculate_leg_in_contact_with_world(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_index, vector3d * leg_normal, real_point3d * contact_point);
    static void calculate_foot_matrix(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_index, bool use_foot_marker_position, real_matrix4x3 * foot_matrix);
    static void calculate_pivot_matrix(s_walker_physics_definition const * walker_physics_definition, long object_index, long leg_index, real_matrix4x3 * pivot_matrix);
};

/* ---------- prototypes */

extern float calculate_law_off_cosines_angle(float opposite_angle_to_solve_length, float a_length, float b_length);

/* ---------- globals */

/* ---------- public code */

#endif // __WALKER_PHYSICS_H__

