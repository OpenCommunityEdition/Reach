#ifndef __LIGHT_VOLUMES_H__
#define __LIGHT_VOLUMES_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

class c_light_volume_system_definition;

class c_light_volume_system
{
public:
    c_light_volume_system_definition const * get_definition(void) const;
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
    long m_effect_definition_index;
    long m_first_location_index;
    unsigned short m_flags;
    unsigned char m_camera_mode;
    char m_first_person_user_mask;
    float m_age;
    float m_effect_scale_a;
    float m_effect_scale_b;
    long m_lod;
};

class c_light_volume
{
public:
    enum
    {
        k_random_seed_count = 2,
    };

    float get_random_seed(long index) const;

private:
    short m_identifier;
    long m_next_sibling_index;
    long m_light_volume_gpu_index;
    long m_definition_block_index;
    long m_parent_location_index;
    long m_flags;
    float m_length;
    float m_offset;
    float m_profile_density;
    float m_profile_length;
    unsigned long m_random_seed_starter;
    float m_random_seed[k_random_seed_count];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline float c_light_volume_system::get_age(void) const
{
    return m_age;
}

inline float c_light_volume_system::get_effect_scale_a(void) const
{
    return m_effect_scale_a;
}

inline float c_light_volume_system::get_effect_scale_b(void) const
{
    return m_effect_scale_b;
}

inline long c_light_volume_system::get_lod(void) const
{
    return m_lod;
}

inline float c_light_volume::get_random_seed(long index) const
{
    assert_decomp(VALID_INDEX(index, NUMBEROF(m_random_seed)), "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\effects\\light_volumes.h", 344);
    return m_random_seed[index];
}

#endif // __LIGHT_VOLUMES_H__

