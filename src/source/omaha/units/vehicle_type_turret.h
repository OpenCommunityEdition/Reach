#pragma once
#ifndef __VEHICLE_TYPE_TURRET_H__
#define __VEHICLE_TYPE_TURRET_H__

#include "omaha\units\vehicle_type_base.h"
#include "omaha\units\vehicle_auto_turret.h"

class c_vehicle_type_turret : public c_vehicle_type_base
{
public:
    void reset(long vehicle_index);
    void handle_deleted_object(long vehicle_index, long deleted_object_index);
    void adjust_gravity(long vehicle_index, float * gravity_acceleration);
    void update_control(long vehicle_index);
    bool should_override_deactivation(long vehicle_index);
    void deplete_function_variables(long vehicle_index);
    void update_physics(long vehicle_index, s_havok_vehicle_physics_instance * instance);
    bool physics_disabled(long vehicle_index);
    bool compute_function_value(long vehicle_index, long function, float * magnitude, bool * force_active);
    c_vehicle_auto_turret * get_auto_turret(void) { return &m_auto_turret; }

private:
    unsigned char m_state[0xB4 - 0xB0];
    c_vehicle_auto_turret m_auto_turret; // 0xB4
};

#endif // __VEHICLE_TYPE_TURRET_H__
