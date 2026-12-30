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
    long get_unit_index(void) const;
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


#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_actors.h"
inline bool c_simulation_actor::exists(void) const
{
    return m_simulation_actor_index != NONE;
}
inline long c_simulation_actor::get_control_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(107, exists());
    return m_simulation_actor_index + 16;
}
inline long c_simulation_actor::get_unit_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(115, exists());
    return m_unit_index;
}
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __SIMULATION_ACTORS_H__

