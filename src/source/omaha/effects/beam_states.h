#ifndef __BEAM_STATES_H__
#define __BEAM_STATES_H__
#pragma once
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_beam_system;
class c_beam_location;
class c_beam;

class c_beam_states
{
public:
    enum e_input
    {
        _profile_capped_percentile = 0,
        _profile_uncapped_percentile = 1,
        _game_time = 2,
        _system_age = 3,
        _beam_random = 4,
        _beam_correlation_1 = 5,
        _beam_correlation_2 = 6,
        _beam_length = 7,
        _system_lod = 8,
        _effect_a_scale = 9,
        _effect_b_scale = 10,
        _invalid = 11,
        k_total_count = 12,
        _beam_random_seed_1 = 5,
        _beam_random_seed_2 = 6,
        k_all_states = 0x0FFF,
        k_virtual_states = 0x0013,
        k_actual_states = 0x0FEC,
        k_beam_random_seeds = 0x0060,
        k_dependent_on_system_states = 0x0708,
        k_independent_of_system_states = 0x08E4,
        k_dependent_on_location_states = 0x0000,
        k_independent_of_location_states = 0x0FEC,
        k_dependent_on_beam_states = 0x0060,
        k_independent_of_beam_states = 0x0F8C,
        k_dependent_on_profile_states = 0x0003,
        k_independent_of_profile_states = 0x0FEC,
        k_global_states = 0x0884,
        k_changing_over_time_states = 0x070C,
        k_static_over_time_states = 0xF8F3,
    };

    c_beam_states(void);
    void invalidate_states(unsigned long states);
    unsigned long get_beam_system_used_states(void) const;
    void set_beam_system(c_beam_system const * beam_system);
    void set_beam_location(c_beam_location const * beam_location);
    void set_beam(c_beam const * beam);
    float get_state_value(long state_index) const;
    void update_states(unsigned long states);
    static void allocate_random_seed(unsigned long * used_states, unsigned char * state_index);

    static unsigned long x_force_used_states;

private:
    c_beam_system const * m_beam_system;
    c_beam_location const * m_beam_location;
    c_beam const * m_beam;
    float m_state_values[k_total_count];
    unsigned long m_valid_states;
    unsigned long m_used_states;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\effects\\beam_states.h"

inline c_beam_states::c_beam_states(void)
    : m_beam_system(NULL)
    , m_beam_location(NULL)
    , m_beam(NULL)
    , m_valid_states(FLAG(_invalid))
    , m_used_states(x_force_used_states)
{
    m_state_values[_invalid] = 0.0f;
}

inline float c_beam_states::get_state_value(long state_index) const
{
    vassert_tag_debug_untracked_jul_11_2011(86, TEST_BIT(m_valid_states, state_index), "Tried to query a beam state which has not been calculated.");
    return m_state_values[state_index];
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __BEAM_STATES_H__
