#ifndef __SIMULATION_GAME_BIPEDS_H__
#define __SIMULATION_GAME_BIPEDS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_simulation_biped_update_flag
{
    _simulation_biped_update_laser_designation_bit = 49,
    _simulation_unit_update_map_editor_flags_bit = 50
};

/* ---------- definitions */

struct s_simulation_biped_laser_designation_event_data
{
    bool enable; // 0x0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_BIPEDS_H__

