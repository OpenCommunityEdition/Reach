#pragma once
#ifndef __COMBAT_RANGE_H__
#define __COMBAT_RANGE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_combat_range
{
public:
    bool place_actor(long actor_index);
    bool set_weapon_range_from_actor(long actor_index);
    static bool get_actor_weapon_bounds(long actor_index, float * range_min, float * range_max, float * firing_range_max);
    static float get_actor_max_firing_range(long actor_index);
    void set_custom_weapon_range(float min_range, float max_range, float firing_range_max);

private:
    float m_weapon_firing_range_max; // 0x00
    float m_weapon_range_min;        // 0x04
    float m_weapon_range_max;        // 0x08
    bool m_weapon_range_valid;       // 0x0C
    float m_range_max_firing;        // 0x10
    float m_range_max_outer;         // 0x14
    float m_range_ideal;             // 0x18
    float m_range_min_inner;         // 0x1C
    bool m_valid;                    // 0x20
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __COMBAT_RANGE_H__
