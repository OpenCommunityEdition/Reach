#pragma once
#ifndef __VEHICLE_TYPE_HUMAN_JEEP_H__
#define __VEHICLE_TYPE_HUMAN_JEEP_H__

#include "omaha\units\vehicle_type_base.h"

struct s_vehicle_engine;

class c_vehicle_type_human_jeep : public c_vehicle_type_base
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
    bool is_e_braking(long vehicle_index);
    s_vehicle_engine const * get_engine(long vehicle_index) const;
    float get_turn(void) const { return m_turn; }

private:
    unsigned char m_state[0xE8 - 0xB0];
    float m_turn; // 0xE8
};

#endif // __VEHICLE_TYPE_HUMAN_JEEP_H__
