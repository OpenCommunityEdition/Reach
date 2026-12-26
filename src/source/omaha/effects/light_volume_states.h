#pragma once
#ifndef __LIGHT_VOLUME_STATES_H__
#define __LIGHT_VOLUME_STATES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_light_volume;
class c_light_volume_location;
class c_light_volume_system;

class c_light_volume_states
{
public:
    enum e_input
    {
        _profile_percentile = 0,
        _game_time = 1,
        _system_age = 2,
        _light_volume_random = 3,
        _light_volume_correlation_1 = 4,
        _light_volume_correlation_2 = 5,
        _system_lod = 6,
        _effect_a_scale = 7,
        _effect_b_scale = 8,
        _invalid = 9,
        k_total_count = 10,
        _light_volume_random_seed_1 = 4,
        _light_volume_random_seed_2 = 5,
        k_light_volume_random_seeds = 0x0030,
        k_dependent_on_system_states = 0x01C4,
        k_dependent_on_location_states = 0x0000,
        k_dependent_on_light_volume_states = 0x0030,
        k_dependent_on_profile_states = 0x0001,
        k_global_states = 0x0202,
    };

    static void allocate_random_seed(unsigned long * used_states, unsigned char * state_index);
    void invalidate_states(unsigned long states);
    unsigned long get_light_volume_system_used_states(void) const;
    void set_light_volume_system(c_light_volume_system const * light_volume_system);
    void set_light_volume_location(c_light_volume_location const * light_volume_location);
    void set_light_volume(c_light_volume const * light_volume);
    void update_states(unsigned long states);

    static unsigned long x_force_used_states;

private:
    c_light_volume_system const * m_light_volume_system;
    c_light_volume_location const * m_light_volume_location;
    c_light_volume const * m_light_volume;
    float m_state_values[k_total_count];
    unsigned long m_valid_states;
    unsigned long m_used_states;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_light_volume_states::invalidate_states(unsigned long states)
{
    m_valid_states &= ~states;
}

#endif // __LIGHT_VOLUME_STATES_H__

