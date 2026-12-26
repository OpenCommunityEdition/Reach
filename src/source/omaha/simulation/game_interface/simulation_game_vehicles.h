#ifndef __SIMULATION_GAME_VEHICLES_H__
#define __SIMULATION_GAME_VEHICLES_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_simulation_vehicle_update_flag
{
    _simulation_vehicle_update_auto_turret_bit = 17,
    _simulation_vehicle_update_auto_turret_aim_bit = 18,
    _simulation_vehicle_update_desired_weapon_set_bit = 20,
};

/* ---------- definitions */

struct s_simulation_vehicle_trick_event_data
{
    long vehicle_trick_type; // 0x0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_VEHICLES_H__

