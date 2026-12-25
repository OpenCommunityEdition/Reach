#pragma once
#ifndef __VEHICLE_TYPE_SPACE_FIGHTER_H__
#define __VEHICLE_TYPE_SPACE_FIGHTER_H__

#include "omaha\units\vehicle_type_base.h"

struct s_unit_camera_info;
struct s_observer_command;

class c_vehicle_type_space_fighter : public c_vehicle_type_base
{
public:
    void reset(long vehicle_index);
    bool apply_custom_camera(long vehicle_index, s_unit_camera_info const * camera_info, s_observer_command * observer_command) const;
    void adjust_gravity(long vehicle_index, float * gravity_acceleration);
    void update_control(long vehicle_index);
    bool should_override_deactivation(long vehicle_index);
    void deplete_function_variables(long vehicle_index);
    void update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance);
    static bool kills_riders_at_terminal_velocity(void);
    bool physics_disabled(long vehicle_index);
    bool vector_is_upsides_down(long vehicle_index, vector3d const * vector);
    bool compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active);
    void finished_trick(long vehicle_index, matrix3x3 const * orientation);
    void notify_in_soft_ceiling(long vehicle_index, vector3d const * normal);
    long get_active_soft_ceiling_normal(vector3d * normal) const;
    float get_turn(void) const { return m_turn; }

private:
    unsigned char m_state[0xC0 - 0xB0];
    float m_turn; // 0xC0
};

#endif // __VEHICLE_TYPE_SPACE_FIGHTER_H__
