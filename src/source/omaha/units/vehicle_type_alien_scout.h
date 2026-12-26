#pragma once
#ifndef __VEHICLE_TYPE_ALIEN_SCOUT_H__
#define __VEHICLE_TYPE_ALIEN_SCOUT_H__

#include "omaha\animations\animation_id.h"
#include "omaha\units\vehicle_type_base.h"

class c_vehicle_type_alien_scout : public c_vehicle_type_base
{
public:
    void reset(long vehicle_index);
    static void adjust_gravity(long vehicle_index, float * gravity_acceleration);
    void update_control(long vehicle_index);
    bool should_override_deactivation(long vehicle_index);
    void deplete_function_variables(long vehicle_index);
    void update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance);
    bool physics_disabled(long vehicle_index);
    void create_effects(long vehicle_index);
    bool compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active);
    float get_turn(void) const { return m_turn; }

private:
    static void compute_throttle(long vehicle_index, vector3d * throttle);

    union
    {
    unsigned char m_state[0xCC - 0xB0];
        struct
        {
            unsigned char m_pad_B0[0xB4 - 0xB0];
            float m_engine_function_position; // 0xB4
            float m_engine_function_velocity; // 0xB8
            float m_boost_function_velocity;  // 0xBC
            float m_steering;                 // 0xC0
            float m_hover;                    // 0xC4
            float m_gear_position;            // 0xC8
        };
    };
    float m_turn; // 0xCC
    c_animation_id m_turn_animation_id; // 0xD0
};

#endif // __VEHICLE_TYPE_ALIEN_SCOUT_H__
