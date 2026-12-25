/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\beam_states.cpp"

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\effects\beam_states.h"
#include "omaha\effects\beams.h"
#include "omaha\effects\beam_definitions.h"
#include "omaha\render\render.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long highest_bit_set(unsigned long flags);

/* ---------- globals */

unsigned long c_beam_states::x_force_used_states = 0;

/* ---------- public code */

void c_beam_states::allocate_random_seed(unsigned long * used_states, unsigned char * state_index)
{
    e_input seed_index = _beam_random_seed_1;

    switch (*state_index)
    {
    case _beam_random:
        switch (highest_bit_set(*used_states & k_beam_random_seeds))
        {
        case NONE:
            seed_index = _beam_random_seed_1;
            break;

        case _beam_random_seed_1:
            seed_index = _beam_random_seed_2;
            break;

        case _beam_random_seed_2:
            {
                generate_event(_event_message, "effects:beams:Ran out of random seeds!");
                static unsigned long seed_counter = 0;
                static e_input const random_seeds[2] = { _beam_random_seed_1, _beam_random_seed_2 };
                seed_index = random_seeds[seed_counter % NUMBEROF(random_seeds)];
                seed_counter++;
            }
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(42, "unreachable");
            break;
        }
        *state_index = static_cast<unsigned char>(seed_index);
        *used_states |= FLAG(seed_index);
        break;
    }
}

void c_beam_states::update_states(unsigned long states)
{
    states = (states & m_used_states) & ~m_valid_states;
    if (states != 0)
    {
        if (states & k_dependent_on_profile_states)
        {
            halt_tag_debug_untracked_jul_11_2011(62, "unreachable");
        }
        if (states & k_dependent_on_beam_states)
        {
            m_state_values[_beam_random_seed_1] = m_beam->get_random_seed(0);
            m_state_values[_beam_random_seed_2] = m_beam->get_random_seed(1);
            m_state_values[_beam_length] = m_beam->get_capped_length();
        }
        if (states & k_dependent_on_system_states)
        {
            m_state_values[_system_age] = m_beam_system->get_age();
            m_state_values[_system_lod] = static_cast<float>(m_beam_system->get_lod());
            m_state_values[_effect_a_scale] = m_beam_system->get_effect_scale_a();
            m_state_values[_effect_b_scale] = m_beam_system->get_effect_scale_b();
        }
        if (TEST_BIT(states, _game_time))
        {
            m_state_values[_game_time] = g_render_time.game_time_seconds_repeat;
        }
        if (TEST_BIT(states, _beam_random))
        {
            generate_event(_event_error, "Called c_beam_states::update_states with state of '_beam_random'.  Need to first call allocate_random_seed, then clear this state.");
        }
    }
    m_valid_states |= states;
}

float c_beam_system::get_age(void) const
{
    return m_age;
}

float c_beam_system::get_effect_scale_a(void) const
{
    return m_effect_scale_a;
}

float c_beam_system::get_effect_scale_b(void) const
{
    return m_effect_scale_b;
}

long c_beam_system::get_lod(void) const
{
    return m_lod;
}

float c_beam::get_random_seed(long index) const
{
    return m_random_seed[index];
}

unsigned long c_beam_states::get_beam_system_used_states(void) const
{
    unsigned long states = 0;
    if (m_beam_system != 0)
    {
        c_beam_system_definition const * beam_system_definition = m_beam_system->get_definition();
        for (long beam_index = 0; beam_index < beam_system_definition->get_beam_count(); beam_index++)
        {
            c_beam_definition const * beam_definition = beam_system_definition->get_beam_definition(beam_index);
            states |= beam_definition->get_used_states();
        }
    }
    return states;
}

void c_beam_states::set_beam_system(c_beam_system const * beam_system)
{
    if (beam_system != m_beam_system)
    {
        m_used_states &= ~get_beam_system_used_states();
        m_beam_system = beam_system;
        invalidate_states(k_dependent_on_system_states);
        m_used_states |= get_beam_system_used_states();
        update_states(k_dependent_on_system_states | k_global_states);
    }
}

void c_beam_states::invalidate_states(unsigned long states)
{
    m_valid_states &= ~states;
}

void c_beam_states::set_beam_location(c_beam_location const * beam_location)
{
    if (beam_location != m_beam_location)
    {
        m_beam_location = beam_location;
        invalidate_states(k_dependent_on_location_states);
        update_states(k_dependent_on_location_states);
    }
}

void c_beam_states::set_beam(c_beam const * beam)
{
    if (beam != m_beam)
    {
        m_beam = beam;
        invalidate_states(k_dependent_on_beam_states);
        update_states(k_dependent_on_beam_states);
    }
}

/* ---------- private code */
