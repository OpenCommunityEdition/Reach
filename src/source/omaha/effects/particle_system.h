#ifndef __PARTICLE_SYSTEM_H__
#define __PARTICLE_SYSTEM_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_particle_system_definition;

class c_particle_system
{
public:
    long get_object_index(void) const;
    unsigned short internal_random(void) const;
    float real_internal_random_range(float lower_bound, float upper_bound) const;

    enum
    {
        k_random_seed_count_per_particle_system = 4,
    };

    float get_age() const;
    float get_random_seed(unsigned long index) const;
    float get_exported_function(unsigned long index) const;
    c_particle_system_definition const * get_particle_system_definition() const;
    static c_particle_system * get(long datum_index);
    struct s_location const * get_location() const;
    static __declspec(thread) struct s_data_array * x_data_array;

private:
    short m_identifier; // 0x00
    float m_age; // 0x04
    unsigned short m_flags; // 0x08
    unsigned short m_particle_system_definition_index; // 0x0A
    long m_definition_index; // 0x0C
    unsigned char m_event_block_index; // 0x10
    unsigned char m_priority; // 0x11
    unsigned short m_event_counter; // 0x12
    long m_effect_index; // 0x14
    long m_lightprobe_index; // 0x18
    long m_breakable_surface_event_index; // 0x1C
    long m_location; // 0x20
    float m_effect_scale_a; // 0x24
    float m_effect_scale_b; // 0x28
    unsigned long m_random_seed; // 0x2C
    float m_random_seeds[k_random_seed_count_per_particle_system]; // 0x30
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_SYSTEM_H__

