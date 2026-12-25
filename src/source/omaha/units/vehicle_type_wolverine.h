#pragma once
#ifndef __VEHICLE_TYPE_WOLVERINE_H__
#define __VEHICLE_TYPE_WOLVERINE_H__

#include "omaha\units\vehicle_type_base.h"

struct s_vehicle_engine;

class c_vehicle_type_wolverine : public c_vehicle_type_base
{
public:
    void reset(long vehicle_index);
    void adjust_gravity(long vehicle_index, float * gravity_acceleration);
    void update_control(long vehicle_index);
    bool should_override_deactivation(long vehicle_index);
    void deplete_function_variables(long vehicle_index);
    void update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance);
    bool is_stopped(long vehicle_index);
    bool compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active);
    float get_camera_yaw_scale(long vehicle_index) const;
    float get_turret_power_fraction(long vehicle_index) const;
    void force_alternate_state(long vehicle_index, bool state);
    bool is_in_alternate_state(long vehicle_index) const;
    s_vehicle_engine const * get_engine(long vehicle_index) const;
    float get_turn(void) const { return m_turn; }

private:
    unsigned char m_state[0xE4 - 0xB0];
    float m_turn; // 0xE4
};

#endif // __VEHICLE_TYPE_WOLVERINE_H__
