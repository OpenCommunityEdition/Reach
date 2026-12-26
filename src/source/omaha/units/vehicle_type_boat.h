#pragma once
#ifndef __VEHICLE_TYPE_BOAT_H__
#define __VEHICLE_TYPE_BOAT_H__

#include "omaha\units\vehicle_type_base.h"
#include "omaha\units\vehicle_engine.h"
#include "omaha\units\vehicle_utilities.h"

struct s_vehicle_engine;

class c_vehicle_type_boat : public c_vehicle_type_base
{
public:
    void reset(long vehicle_index);
    void adjust_gravity(long vehicle_index, float * gravity_acceleration);
    void update_control(long vehicle_index);
    bool should_override_deactivation(long vehicle_index);
    void update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance);
    bool compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active);
    s_vehicle_engine const * get_engine(long vehicle_index) const;

private:
    unsigned char m_state[0xB4 - 0xB0];
    s_vehicle_engine m_engine;                   // 0xB4
    c_vehicle_braking_counter m_braking_counter; // 0xC8
    float m_turn;                                // 0xCC
    float m_boat_engine_state;                   // 0xD0
    bool m_reverse;                              // 0xD4
};

#endif // __VEHICLE_TYPE_BOAT_H__
