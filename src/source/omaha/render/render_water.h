#pragma once
#ifndef __RENDER_WATER_H__
#define __RENDER_WATER_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    WATER_RIPPLE_DEFINITION_TAG = 'rwrd',
};

/* ---------- definitions */

struct s_water_ripple_definition
{
    unsigned char m_pad_00[0x18];
    float maximum_visibility_distance;
};

class c_water_renderer
{
public:
    static void game_interation_event_add(long ripple_index, union real_point3d const * position, union vector3d const * velocity, union vector3d const * water_velocity);
};

/* ---------- prototypes */

extern void water_interaction_clear_all(long game_state_proc_flags);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_WATER_H__

