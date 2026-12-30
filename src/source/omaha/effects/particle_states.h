#ifndef __PARTICLE_STATES_H__
#define __PARTICLE_STATES_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_particle_system;
class c_particle_system_definition;
class c_particle_location;
class c_particle;

class c_particle_state_list
{
public:
    enum e_particle_state_input
    {
        _particle_age = 0,
        _system_age = 1,
        _particle_random_seed = 2,
        _system_random_seed = 3,
        _particle_correlation_1 = 4,
        _particle_correlation_2 = 5,
        _particle_correlation_3 = 6,
        _particle_correlation_4 = 7,
        _system_correlation_1 = 8,
        _system_correlation_2 = 9,
        _particle_emit_time = 10,
        _location_lod = 11,
        _game_time = 12,
        _object_a_out = 13,
        _object_b_out = 14,
        _particle_rotation = 15,
        _location_random_seed_1 = 16,
        _particle_distance_from_emitter = 17,
        _particle_rotation_dot_eye_forward = 18,
        _particle_rotation_dot_eye_left = 19,
        _particle_velocity = 20,
        _invalid = 21,
        k_static_count = 22,
        _particle_random_seed_1 = 4,
        _particle_random_seed_2 = 5,
        _particle_random_seed_3 = 6,
        _particle_random_seed_4 = 7,
        _system_random_seed_1 = 8,
        _system_random_seed_2 = 9,
        _particle_random_seed_5 = 22,
        _particle_random_seed_6 = 23,
        _particle_random_seed_7 = 24,
        _particle_random_seed_8 = 25,
        _system_random_seed_3 = 26,
        _system_random_seed_4 = 27,
        k_total_count = 28,

        k_particle_random_seeds = 0x03C000F0,
        k_particle_states = 0x03DE84F1,
        k_pseudo_states = 0x0000000C,
        k_system_random_seeds = 0x0C000300,
        k_system_states = 0x0C006302,
        k_location_states = 0x00010800,
        k_global_states = 0x00201000,
        k_need_particle_states = 0x03DE84F5,
        k_need_system_states = 0x0C00630A,
        k_need_location_states = 0x00030800,
    };

    void update_states(unsigned long states);
    c_particle_state_list();
    void set_particle(c_particle const * particle);
    float get_state_value(long state_input) const;
    unsigned long get_particle_system_used_states() const;
    void set_particle_system(c_particle_system const * system);
    void set_particle_location(c_particle_location const * location);
    static void allocate_random_seed(unsigned long * used_states, unsigned char * seed_type);

private:
    void update_states_internal(unsigned long states);

    static unsigned long x_force_used_states;

    float m_state_values[k_total_count]; // 0x00
    unsigned long m_used_states; // 0x70
    unsigned long m_updated_states; // 0x74
    c_particle_system const * m_particle_system; // 0x78
    c_particle_system_definition const * m_particle_system_definition; // 0x7C
    c_particle_location const * m_particle_location; // 0x80
    c_particle const * m_particle; // 0x84
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_STATES_H__

