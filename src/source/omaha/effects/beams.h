#ifndef __BEAMS_H__
#define __BEAMS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_beam_system_definition;
class c_beam_definition;

class c_beam_system
{
public:
    c_beam_system_definition const * get_definition(void) const;
    float get_age(void) const;
    float get_effect_scale_a(void) const;
    float get_effect_scale_b(void) const;
    long get_lod(void) const;

private:
    short m_identifier;
    long m_effect_index;
    unsigned char m_event_block_index;
    unsigned char m_priority;
    unsigned short m_event_counter;
    long m_part_block_index;
    long m_definition_index;
    long m_first_location_index;
    unsigned long m_flags;
    unsigned char m_camera_mode;
    char m_first_person_user_mask;
    float m_age;
    float m_effect_scale_a;
    float m_effect_scale_b;
    long m_lod;
};

class c_beam_location
{
};

class c_beam
{
public:
    enum
    {
        k_random_seed_count = 2,
    };

    float get_capped_length(void) const;
    float get_random_seed(long index) const;

private:
    short m_identifier;
    long m_next_sibling_index;
    long m_beam_gpu_index;
    long m_definition_block_index;
    long m_parent_location_index;
    long m_flags;
    float m_uncapped_length;
    float m_capped_length;
    float m_offset;
    float m_profile_density;
    unsigned long m_random_seed_starter;
    float m_random_seed[k_random_seed_count];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BEAMS_H__
