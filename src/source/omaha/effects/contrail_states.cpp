/* ---------- headers */

#include "omaha/effects/contrail_states.h"
#include "omaha/cseries/cseries.h"
#include "core/corelib/cseries/cseries_asserts.h"
#include "core/corelib/cseries/cseries_events.h"
#include "core/corelib/cseries/cseries_macros.h"
#include "graphicslib/render_time.h"
#include "omaha/effects/contrails.h"
#include "omaha/effects/contrail_definitions.h"
#include "omaha/math/real_math.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\contrail_states.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long highest_bit_set(unsigned long value);

/* ---------- globals */

unsigned long c_contrail_states::x_force_used_states = 0;

/* ---------- public code */

void c_contrail_states::allocate_random_seed(unsigned long * used_states, unsigned char * state_index)
{
    static unsigned long seed_index = 0;
    e_input result = _profile_random_seed_1;
    switch (*state_index)
    {
    case _profile_random:
        switch (highest_bit_set(*used_states & k_profile_random_seeds))
        {
        case NONE:
            result = _profile_random_seed_1;
            break;
        case _profile_random_seed_1:
            result = _profile_random_seed_2;
            break;
        case _profile_random_seed_2:
            result = _profile_random_seed_3;
            break;
        case _profile_random_seed_3:
            result = _profile_random_seed_4;
            break;
        case _profile_random_seed_4:
            {
                generate_event(_event_message, "effects:contrails:Ran out of random seeds!");
                static e_input const k_profile_random_seed_table[] =
                {
                    _profile_random_seed_1,
                    _profile_random_seed_2,
                    _profile_random_seed_3,
                    _profile_random_seed_4,
                };
                result = k_profile_random_seed_table[seed_index % NUMBEROF(k_profile_random_seed_table)];
                seed_index++;
            }
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(55, "unreachable");
            break;
        }
        *state_index = static_cast<unsigned char>(result);
        *used_states |= FLAG(result);
        break;
    case _contrail_random:
        switch (highest_bit_set(*used_states & k_contrail_random_seeds))
        {
        case NONE:
            result = _contrail_random_seed_1;
            break;
        case _contrail_random_seed_1:
            result = _contrail_random_seed_2;
            break;
        case _contrail_random_seed_2:
            {
                generate_event(_event_message, "effects:contrails:Ran out of random seeds!");
                static e_input const k_contrail_random_seed_table[] =
                {
                    _contrail_random_seed_1,
                    _contrail_random_seed_2,
                };
                result = k_contrail_random_seed_table[seed_index % NUMBEROF(k_contrail_random_seed_table)];
                seed_index++;
            }
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(74, "unreachable");
            break;
        }
        *state_index = static_cast<unsigned char>(result);
        *used_states |= FLAG(result);
        break;
    }
}

void c_contrail_states::update_states(unsigned long states)
{
    states = (states & m_used_states) & ~m_valid_states;
    if (states != 0)
    {
        if (states & k_dependent_on_profile_states)
        {
            m_state_values[_profile_age] = m_contrail_profile->get_age();
            m_state_values[_profile_random_seed_1] = m_contrail_profile->get_random_seed(0);
            m_state_values[_profile_random_seed_2] = m_contrail_profile->get_random_seed(1);
            m_state_values[_profile_random_seed_3] = m_contrail_profile->get_random_seed(2);
            m_state_values[_profile_random_seed_4] = m_contrail_profile->get_random_seed(3);
        }
        if (states & k_dependent_on_contrail_states)
        {
            m_state_values[_contrail_random_seed_1] = m_contrail->get_random_seed(0);
            m_state_values[_contrail_random_seed_2] = m_contrail->get_random_seed(1);
        }
        if (states & k_dependent_on_location_states)
        {
            m_state_values[_location_speed] = magnitude3d(m_contrail_location->get_velocity());
        }
        if (states & k_dependent_on_system_states)
        {
            m_state_values[_system_age] = m_contrail_system->get_age();
            m_state_values[_system_lod] = static_cast<float>(m_contrail_system->get_lod());
            m_state_values[_effect_a_scale] = m_contrail_system->get_effect_scale_a();
            m_state_values[_effect_b_scale] = m_contrail_system->get_effect_scale_b();
        }
        if (TEST_BIT(states, _game_time))
        {
            m_state_values[_game_time] = g_render_time.game_time;
        }
        if (TEST_BIT(states, _profile_random) || TEST_BIT(states, _contrail_random))
        {
            generate_event(_event_error, "Called c_contrail_states::update_states with state of '_profile_random' or '_contrail_random'.  Need to first call allocate_random_seed, then clear this state.");
        }
    }
    m_valid_states |= states;
}

unsigned long c_contrail_states::get_contrail_system_used_states(void) const
{
    unsigned long states = 0;
    if (m_contrail_system != 0)
    {
        c_contrail_system_definition const * contrail_system_definition = m_contrail_system->get_definition();
        for (long contrail_index = 0; contrail_index < contrail_system_definition->get_contrail_count(); contrail_index++)
        {
            c_contrail_definition const * contrail_definition = contrail_system_definition->get_contrail_definition(contrail_index);
            states |= contrail_definition->get_used_states();
        }
    }
    return states;
}

void c_contrail_states::set_contrail_system(c_contrail_system const * contrail_system)
{
    if (contrail_system != m_contrail_system)
    {
        m_used_states &= ~get_contrail_system_used_states();
        m_contrail_system = contrail_system;
        invalidate_states(k_dependent_on_system_states);
        m_used_states |= get_contrail_system_used_states();
        update_states(k_dependent_on_system_states | k_global_states);
    }
}

void c_contrail_states::set_contrail_location(c_contrail_location const * contrail_location)
{
    if (contrail_location != m_contrail_location)
    {
        m_contrail_location = contrail_location;
        invalidate_states(k_dependent_on_location_states);
        update_states(k_dependent_on_location_states);
    }
}

void c_contrail_states::set_contrail(c_contrail const * contrail)
{
    if (contrail != m_contrail)
    {
        m_contrail = contrail;
        invalidate_states(k_dependent_on_contrail_states);
        update_states(k_dependent_on_contrail_states);
    }
}
