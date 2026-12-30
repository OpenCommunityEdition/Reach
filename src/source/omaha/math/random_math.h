#ifndef __RANDOM_MATH_H__
#define __RANDOM_MATH_H__
#pragma once

/* ---------- headers */

#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\random_math.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_type, long k_maximum_element_count>
class c_weighted_randomizer
{
public:
    c_weighted_randomizer(void)
    {
        memset(this, 0, sizeof(*this));
    }

    t_type get_random_entry(char const * purpose);
    void set_entry(t_type entry, float weight);
    float get_total_weight(void);

private:
    struct s_weighted_entry
    {
        t_type entry;
        float weight;
    };

    long find_entry(float weight);

    s_static_array<s_weighted_entry, k_maximum_element_count> m_weighted_entries;
    long m_weighted_entry_count;
};

/* ---------- prototypes */

extern void random_seed_allow_use(void);
extern void random_seed_disallow_use(void);
extern unsigned long * get_local_random_seed_address(void);
extern unsigned long * get_random_seed_address(void);
extern unsigned long generate_random_seed(void);
extern unsigned short _random(unsigned long * seed, char const * purpose, char const * file, unsigned long line);
extern bool _random_boolean(unsigned long * seed, char const * purpose, char const * file, unsigned long line);
extern short _random_range(unsigned long * seed, char const * purpose, char const * file, unsigned long line, short min, short max);
extern void random_seed_debug(unsigned long * seed, char const * function_name, char const * purpose, char const * file, unsigned long line);
extern float _real_random(unsigned long * seed, char const * purpose, char const * file, unsigned long line);
extern float _real_random_range(unsigned long * seed, char const * purpose, char const * file, unsigned long line, float min, float max);
union vector3d;

extern vector3d * _random_direction3d(unsigned long * seed, char const * purpose, char const * file, unsigned long line, vector3d * direction);
extern vector3d * _random_vector_in_cone3d(unsigned long * seed, char const * purpose, char const * file, unsigned long line, vector3d const * axis, float minimum_angle, float maximum_angle, vector3d * vector);

/* ---------- globals */

/* ---------- public code */

template<typename t_type, long k_maximum_element_count>
t_type c_weighted_randomizer<t_type, k_maximum_element_count>::get_random_entry(char const * purpose)
{
    float total_weight = get_total_weight();
    float random_weight = _real_random_range(get_random_seed_address(), purpose, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 279, 0.0f, total_weight);
    long entry_index = find_entry(random_weight);
    return VALID_INDEX(entry_index, m_weighted_entry_count) ? m_weighted_entries[entry_index].entry : 0;
}

template<typename t_type, long k_maximum_element_count>
void c_weighted_randomizer<t_type, k_maximum_element_count>::set_entry(t_type entry, float weight)
{
    long entry_index = NONE;
    for (long search_index = 0; search_index < m_weighted_entry_count; search_index++)
    {
        if (m_weighted_entries[search_index].entry == entry)
        {
            entry_index = search_index;
        }
    }
    if (entry_index == NONE)
    {
#line 303
        assert_tag_debug_untracked_jul_11_2011(303, VALID_COUNT(m_weighted_entry_count+1, k_maximum_element_count));
        entry_index = m_weighted_entry_count;
        m_weighted_entry_count++;
    }
    m_weighted_entries[entry_index].entry = entry;
    m_weighted_entries[entry_index].weight = weight;
}

template<typename t_type, long k_maximum_element_count>
long c_weighted_randomizer<t_type, k_maximum_element_count>::find_entry(float weight)
{
    long entry_index = NONE;
    float remaining_weight = weight;
    if (m_weighted_entry_count > 0)
    {
        entry_index = 0;
        while (remaining_weight >= m_weighted_entries[entry_index].weight)
        {
            remaining_weight -= m_weighted_entries[entry_index].weight;
            entry_index++;
        }
    }
    return entry_index;
}

template<typename t_type, long k_maximum_element_count>
float c_weighted_randomizer<t_type, k_maximum_element_count>::get_total_weight(void)
{
    float total_weight = 0.0f;
    for (long entry_index = 0; entry_index < k_maximum_element_count; entry_index++)
    {
        total_weight += m_weighted_entries[entry_index].weight;
    }
    return total_weight;
}

template<typename t_flags>
void _random_flags(unsigned long * seed, char const * purpose, char const * file, unsigned long line, t_flags * flags)
{
    assert_tag_debug_untracked_jul_11_2011(182, flags);
    random_seed_debug(seed, "random_flags", purpose, file, line);
    flags->clear();
    for (long bit_index = 0; bit_index < t_flags::k_maximum_count; bit_index++)
    {
        *seed = 1664525UL * *seed + 1013904223UL;
        flags->set(static_cast<typename t_flags::t_flag_enum>(bit_index), (*seed & 0x80000000UL) > 0);
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __RANDOM_MATH_H__
