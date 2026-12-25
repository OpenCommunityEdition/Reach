#ifndef __CONTRAILS_H__
#define __CONTRAILS_H__
#pragma once

/* ---------- headers */

#include "core/corelib/cseries/cseries_asserts.h"
#include "core/corelib/cseries/cseries_macros.h"
#include "omaha/math/real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_contrail_system_definition;
class c_contrail_definition;

class c_contrail_system
{
public:
    c_contrail_system_definition const * get_definition(void) const;
    float get_age(void) const;
    float get_effect_scale_a(void) const;
    inline float get_effect_scale_b(void) const
    {
        return m_effect_scale_b;
    }
    inline long get_lod(void) const
    {
        return m_lod;
    }

private:
    short m_identifier;                  // 0x00
    long m_effect_index;                 // 0x04
    unsigned char m_event_block_index;   // 0x08
    unsigned char m_priority;            // 0x09
    unsigned short m_event_counter;      // 0x0A
    long m_part_block_index;             // 0x0C
    long m_definition_index;             // 0x10
    long m_lightprobe_index;             // 0x14
    long m_first_location_index;         // 0x18
    unsigned long m_flags;               // 0x1C
    unsigned char m_camera_mode;         // 0x20
    char m_first_person_user_mask;       // 0x21
    float m_age;                         // 0x24
    float m_effect_scale_a;              // 0x28
    float m_effect_scale_b;              // 0x2C
    long m_lod;                          // 0x30
};

class c_contrail_location
{
public:
    inline vector3d const * get_velocity(void) const
    {
        return &m_velocity;
    }

private:
    short m_identifier;                  // 0x00
    long m_next_sibling_index;           // 0x04
    long m_parent_system_index;          // 0x08
    long m_first_contrail_index;         // 0x0C
    long m_flags;                        // 0x10
    real_matrix4x3 m_matrix;             // 0x14 (0x34 bytes -> 0x48)
    vector3d m_velocity;                 // 0x48
    real_point3d m_origin;               // 0x54
};

class c_contrail
{
public:
    enum
    {
        k_random_seed_count = 2,
    };

    inline float get_random_seed(long index) const
    {
        assert_decomp(VALID_INDEX(index, NUMBEROF(m_random_seed)), "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\effects\\contrails.h", 345);
        return m_random_seed[index];
    }

private:
    short m_identifier;                  // 0x00
    long m_next_sibling_index;           // 0x04
    long m_contrail_gpu_index;           // 0x08
    long m_first_profile_index;          // 0x0C
    long m_definition_block_index;       // 0x10
    long m_parent_location_index;        // 0x14
    long m_flags;                        // 0x18
    unsigned long m_random_seed_starter; // 0x1C
    float m_random_seed[k_random_seed_count]; // 0x20
};

class c_contrail_profile
{
public:
    enum
    {
        k_random_seed_count = 4,
    };

    float get_age(void) const;
    inline float get_random_seed(long index) const
    {
        assert_decomp(VALID_INDEX(index, NUMBEROF(m_random_seed)), "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\effects\\contrails.h", 440);
        return static_cast<float>(m_random_seed[index]);
    }

private:
    short m_identifier;                  // 0x00
    long m_next_sibling_index;           // 0x04
    long m_flags;                        // 0x08
    float m_age;                         // 0x0C
    float m_lifespan;                    // 0x10
    unsigned short m_random_seed[k_random_seed_count]; // 0x14
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CONTRAILS_H__
