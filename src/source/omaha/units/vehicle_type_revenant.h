#pragma once
#ifndef __VEHICLE_TYPE_REVENANT_H__
#define __VEHICLE_TYPE_REVENANT_H__

#include "omaha\animations\animation_id.h"
#include "omaha\units\vehicle_engine.h"
#include "omaha\units\vehicle_utilities.h"
#include "omaha\units\vehicle_type_base.h"

struct s_vehicle_engine;

class c_vehicle_type_revenant : public c_vehicle_type_base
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
    s_vehicle_engine const * get_engine(long vehicle_index) const;

private:
    unsigned char m_state[0xB4 - 0xB0];
    s_vehicle_engine m_engine;                   // 0xB4
    c_animation_id m_ground_speed_animation_id;  // 0xC8
    float m_differential;                        // 0xCC
    float m_left_tread;                          // 0xD0
    float m_hover;                               // 0xD4
    float m_right_tread;                         // 0xD8
    c_vehicle_stop_counter m_stop_counter;       // 0xDC
    bool m_reversing;                            // 0xDD
    unsigned char m_pad_de[2];                   // 0xDE
    long m_reverse_time;                         // 0xE0
    float m_steering;                            // 0xE4
};

#endif // __VEHICLE_TYPE_REVENANT_H__
