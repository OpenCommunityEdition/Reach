#ifndef __BEAMS_H__
#define __BEAMS_H__
#pragma once
#include <math.h>
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\effects\beam_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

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
    static c_beam_system * get(long datum_index);
    char const * get_name(void) const;
    long get_definition_tag_index(void) const;
    static __declspec(thread) s_data_array * x_data_array;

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
public:
    static c_beam_location * get(long datum_index);
    c_beam_system const * get_parent_system(void) const;
    real_point3d const * get_origin(void) const { return &m_origin; }
    vector3d const * get_direction(void) const { return &m_direction; }
    static __declspec(thread) s_data_array * x_data_array;
private:
    short m_identifier;
    long m_next_sibling;
    long m_parent_system_index;
    unsigned char m_reserved_0C[0x08];
    real_point3d m_origin;
    vector3d m_direction;
    float m_length_cap;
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
    static c_beam * get(long datum_index);
    c_beam_location const * get_parent_location(void) const;
    c_beam_definition const * get_definition(void) const;
    char const * get_name(void) const;
    long get_profile_count(void) const;
    float get_uncapped_length(void) const { return m_uncapped_length; }
    float get_offset(void) const { return m_offset; }
    float get_profile_density(void) const { return m_profile_density; }
    static __declspec(thread) s_data_array * x_data_array;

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


inline c_beam_system * c_beam_system::get(long datum_index)
{
    return DATUM_GET(x_data_array, c_beam_system, datum_index);
}

inline c_beam_system_definition const * c_beam_system::get_definition(void) const
{
    return c_beam_system_definition::get((*reinterpret_cast<c_tag_index const *>(&m_definition_index)));
}

inline char const * c_beam_system::get_name(void) const
{
    return tag_get_name((*reinterpret_cast<c_tag_index const *>(&m_definition_index)));
}

inline long c_beam_system::get_definition_tag_index(void) const
{
    return (*reinterpret_cast<c_tag_index const *>(&m_definition_index));
}

inline c_beam_location * c_beam_location::get(long datum_index)
{
    return DATUM_GET(x_data_array, c_beam_location, datum_index);
}

inline c_beam_system const * c_beam_location::get_parent_system(void) const
{
    return c_beam_system::get(m_parent_system_index);
}

inline c_beam * c_beam::get(long datum_index)
{
    return DATUM_GET(x_data_array, c_beam, datum_index);
}

inline c_beam_location const * c_beam::get_parent_location(void) const
{
    return c_beam_location::get(m_parent_location_index);
}

inline c_beam_definition const * c_beam::get_definition(void) const
{
    c_beam_system_definition const * sys_def = get_parent_location()->get_parent_system()->get_definition();
    return sys_def->get_beam_definition(m_definition_block_index);
}

inline char const * c_beam::get_name(void) const
{
    return get_parent_location()->get_parent_system()->get_name();
}

inline float c_beam::get_capped_length(void) const
{
    return m_capped_length;
}

inline long c_beam::get_profile_count(void) const
{
    return static_cast<long>(ceilf(get_capped_length() * get_profile_density()));
}

#endif // __BEAMS_H__
