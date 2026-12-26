#pragma once
#ifndef __VEHICLE_TYPE_BASE_H__
#define __VEHICLE_TYPE_BASE_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- definitions */

struct s_havok_vehicle_physics_instance;
struct s_unit_trick_definition;

class c_vehicle_type_base
{
public:
    void adjust_gravity(long vehicle_index, float * gravity_acceleration);
    static bool kills_riders_at_terminal_velocity(void);
    bool physics_disabled(long vehicle_index);
    bool is_stopped(long vehicle_index);
    void create_effects(long vehicle_index);
    bool vector_is_upsides_down(long vehicle_index, vector3d const * vector);
    void start_trick(long vehicle_index, long trick_type);
    bool is_running_trick(long vehicle_index) const;
    void get_trick_reference_up(long vehicle_index, vector3d * reference_up) const;
    void get_trick_reference_frame(long vehicle_index, real_matrix4x3 * reference_frame) const;
    void get_trick_desired_transform(long vehicle_index, real_matrix4x3 * desired_transform) const;
    s_unit_trick_definition const * get_current_trick_definition(long vehicle_index) const;
    long get_trick_ticks_left(long vehicle_index) const { return m_trick_ticks_left; }

protected:
    void update_friction_points(long vehicle_index, s_havok_vehicle_physics_instance * instance, float turn, float wheel_ground_speed, bool braking);
    void update_antigravity_points(long vehicle_index, s_havok_vehicle_physics_instance * instance);

    unsigned char m_base_data[0xAC];
    long m_trick_ticks_left; // 0xAC
};

#endif // __VEHICLE_TYPE_BASE_H__
