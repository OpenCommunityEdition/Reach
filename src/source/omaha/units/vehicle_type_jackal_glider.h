#pragma once
#ifndef __VEHICLE_TYPE_JACKAL_GLIDER_H__
#define __VEHICLE_TYPE_JACKAL_GLIDER_H__

#include "omaha\units\vehicle_type_base.h"

class c_vehicle_type_jackal_glider : public c_vehicle_type_base
{
public:
    void reset(long vehicle_index);
    void adjust_gravity(long vehicle_index, float * gravity_acceleration);
    void update_control(long vehicle_index);
    bool should_override_deactivation(long vehicle_index);
    void deplete_function_variables(long vehicle_index);
    void update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance);
    static bool kills_riders_at_terminal_velocity(void);
    bool physics_disabled(long vehicle_index);
    bool vector_is_upsides_down(long vehicle_index, vector3d const * vector);
    bool compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active);
    float get_turn(void) const { return m_turn; }

private:
    unsigned char m_state[0xC8 - 0xB0];
    float m_turn; // 0xC8
};

#endif // __VEHICLE_TYPE_JACKAL_GLIDER_H__
