#pragma once
#ifndef __VEHICLE_TYPE_VTOL_H__
#define __VEHICLE_TYPE_VTOL_H__

#include "omaha\units\vehicle_type_base.h"
#include "omaha\math\real_math.h"

class c_vehicle_type_vtol : public c_vehicle_type_base
{
public:
    enum e_vtol_state
    {
        k_vtol_state_count = 4,
    };

    void reset(long vehicle_index);
    void accelerate_notify(long vehicle_index, vector3d const * linear_acceleration, vector3d const * angular_acceleration);
    void set_velocity_notify(long vehicle_index, vector3d const * linear_velocity, vector3d const * angular_velocity);
    void update_control(long vehicle_index);
    bool should_override_deactivation(long vehicle_index);
    void deplete_function_variables(long vehicle_index);
    void update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance);
    static bool kills_riders_at_terminal_velocity(void);
    bool physics_disabled(long vehicle_index);
    void create_effects(long vehicle_index);
    bool compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active) const;
    void force_flying(long vehicle_index);
    bool is_altitude_locked(long vehicle_index) { return m_locked_altitude != k_real_min; }

private:
    unsigned char m_state[0x148 - 0xB0];
    float m_locked_altitude; // 0x148
};

#endif // __VEHICLE_TYPE_VTOL_H__
