#ifndef __SIMULATION_ACTORS_H__
#define __SIMULATION_ACTORS_H__
#pragma once

/* ---------- headers */

#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_network_maximum_actors_per_simulation = 16
};

/* ---------- definitions */

struct s_player_motion;
class c_simulation_world;

class c_simulation_actor
{
public:
    bool exists(void) const;
    long get_control_index(void) const;
    void initialize(c_simulation_world * world, long simulation_actor_index, long unit_index);
    void destroy(void);
    void handle_authority_control(unit_control_data const * control);
    bool generate_control(long * control_unit_index, unit_control_data * control);
    bool build_motion_data(unit_control_data const * control, s_player_motion * motion) const;

private:
    long m_simulation_actor_index; // 0x00
    long m_unit_index; // 0x04
    c_simulation_world * m_world; // 0x08
    unsigned char m_pad_0C[0x10 - 0x0C];
    long m_current_control_time; // 0x10
    unit_control_data m_current_control; // 0x18
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_ACTORS_H__

