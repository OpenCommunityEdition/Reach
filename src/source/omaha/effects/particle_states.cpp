/* ---------- headers */

#include "omaha\effects\particle_states.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\effects\particle.h"
#include "omaha\effects\particle_definitions.h"
#include "omaha\effects\particle_emitter.h"
#include "omaha\effects\particle_location.h"
#include "omaha\effects\particle_simulation.h"
#include "omaha\effects\particle_system.h"
#include "omaha\effects\particle_system_definitions.h"
#include "graphicslib\render_time.h"

/* ---------- constants */

static float const k_unsigned_short_max_real = 65535.0f;

/* ---------- definitions */

/* ---------- prototypes */

extern long highest_bit_set(unsigned long value);

/* ---------- globals */

unsigned long c_particle_state_list::x_force_used_states = 0;

/* ---------- public code */

void c_particle_state_list::update_states_internal(unsigned long states)
{
    mangled_ppc("?update_states_internal@c_particle_state_list@@AAAXK@Z");
    if ((m_particle == NULL && ((states & k_need_particle_states) != 0))
        || (m_particle_location == NULL && ((states & k_need_location_states) != 0))
        || (m_particle_system == NULL && ((states & k_need_system_states) != 0)))
    {
        generate_event(_event_error, "effects:particles:Missing necessary information for particle state evaluation.");
    }
    else
    {
        if (((states & k_particle_states) != 0))
        {
            float short_to_real_scale = 1.0f / k_unsigned_short_max_real;
            m_state_values[_particle_age] = m_particle->m_age;
            m_state_values[_particle_emit_time] = m_particle->m_emission_time;
            m_state_values[_particle_random_seed_1] = m_particle->m_random_seed[0] * short_to_real_scale;
            m_state_values[_particle_random_seed_2] = m_particle->m_random_seed[1] * short_to_real_scale;
            m_state_values[_particle_random_seed_3] = m_particle->m_random_seed[2] * short_to_real_scale;
            m_state_values[_particle_random_seed_4] = m_particle->m_random_seed[3] * short_to_real_scale;
            m_state_values[_particle_random_seed_5] = m_particle->m_random_seed[4] * short_to_real_scale;
            m_state_values[_particle_random_seed_6] = m_particle->m_random_seed[5] * short_to_real_scale;
            m_state_values[_particle_random_seed_7] = m_particle->m_random_seed[6] * short_to_real_scale;
            m_state_values[_particle_random_seed_8] = m_particle->m_random_seed[7] * short_to_real_scale;
        }
        if (((states & k_system_states) != 0))
        {
            m_state_values[_system_age] = m_particle_system->get_age();
            m_state_values[_system_random_seed_1] = m_particle_system->get_random_seed(0);
            m_state_values[_system_random_seed_2] = m_particle_system->get_random_seed(1);
            m_state_values[_system_random_seed_3] = m_particle_system->get_random_seed(2);
            m_state_values[_system_random_seed_4] = m_particle_system->get_random_seed(3);
        }
        if (((states & k_location_states) != 0))
        {
            m_state_values[_location_lod] = m_particle_location->get_lod_amount();
            m_state_values[_location_random_seed_1] = m_particle_location->get_random_seed();
        }
        if (TEST_BIT(states, _game_time))
        {
            m_state_values[_game_time] = g_render_time.four_hour_time;
        }
        if (TEST_BIT(states, _object_a_out))
        {
            m_state_values[_object_a_out] = m_particle_system->get_exported_function(0);
        }
        if (TEST_BIT(states, _object_b_out))
        {
            m_state_values[_object_b_out] = m_particle_system->get_exported_function(1);
        }
        if ((states & (FLAG(_particle_rotation_dot_eye_forward) | FLAG(_particle_rotation_dot_eye_left))) != 0)
        {
            particle_simulation_get_particle_state_values(
                m_particle,
                m_particle_system_definition,
                &m_state_values[_particle_rotation_dot_eye_forward]);
        }
        if (TEST_BIT(states, _particle_rotation))
        {
            m_state_values[_particle_rotation] = 0.0f;
        }
        if (TEST_BIT(states, _particle_random_seed) || TEST_BIT(states, _system_random_seed))
        {
            generate_event(_event_error, "Called c_particle_state_list::update_states_internal with state of '_particle_random_seed' or '_system_random_seed'.  Need to first call allocate_random_seed, then clear this state.");
        }
    }
}

float c_particle_system::get_age() const
{
    mangled_ppc("?get_age@c_particle_system@@QBAMXZ");
    return m_age;
}

float c_particle_system::get_random_seed(unsigned long index) const
{
    mangled_ppc("?get_random_seed@c_particle_system@@QBAMK@Z");
    assert_decomp(index < k_random_seed_count_per_particle_system, "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\effects\\particle_system.h", 325);
    return m_random_seeds[index];
}

float c_particle_location::get_lod_amount() const
{
    mangled_ppc("?get_lod_amount@c_particle_location@@QBAMXZ");
    return m_lod_amount;
}

float c_particle_location::get_random_seed() const
{
    mangled_ppc("?get_random_seed@c_particle_location@@QBAMXZ");
    return (1.0f / BYTE_MAX) * m_random_seed;
}

unsigned long c_particle_state_list::get_particle_system_used_states() const
{
    mangled_ppc("?get_particle_system_used_states@c_particle_state_list@@QBAKXZ");
    unsigned long states = 0;
    if (m_particle_system_definition != NULL)
    {
        c_particle_definition const * particle_definition = m_particle_system_definition->get_particle_definition();
        states |= particle_definition->get_used_particle_states();
        for (long emitter_index = 0; emitter_index < m_particle_system_definition->m_emitter_count; emitter_index++)
        {
            c_particle_emitter_definition const * emitter_definition = m_particle_system_definition->get_emitter(emitter_index);
            states |= emitter_definition->get_used_particle_states();
        }
    }
    return states;
}

long c_particle_definition::get_used_particle_states() const
{
    mangled_ppc("?get_used_particle_states@c_particle_definition@@QBAJXZ");
    return m_used_particle_states;
}

void c_particle_state_list::set_particle_system(c_particle_system const * system)
{
    mangled_ppc("?set_particle_system@c_particle_state_list@@QAAXPBVc_particle_system@@@Z");
    if (system != m_particle_system)
    {
        m_used_states &= ~get_particle_system_used_states();
        m_particle_system = system;
        m_particle_system_definition = system->get_particle_system_definition();
        m_updated_states &= ~static_cast<unsigned long>(k_system_states);
        m_used_states |= get_particle_system_used_states();
        update_states(k_system_states | k_global_states);
    }
}

void c_particle_state_list::update_states(unsigned long states)
{
    mangled_ppc("?update_states@c_particle_state_list@@QAAXK@Z");
    unsigned long actual_states = states & m_used_states & ~m_updated_states & ~static_cast<unsigned long>(k_pseudo_states);
    if (actual_states != 0)
    {
        update_states_internal(actual_states);
        m_updated_states |= actual_states;
    }
}

void c_particle_state_list::set_particle_location(c_particle_location const * location)
{
    mangled_ppc("?set_particle_location@c_particle_state_list@@QAAXPBVc_particle_location@@@Z");
    if (location != m_particle_location)
    {
        m_particle_location = location;
        m_updated_states &= ~static_cast<unsigned long>(k_location_states);
        update_states(k_location_states);
    }
}

void c_particle_state_list::allocate_random_seed(unsigned long * used_states, unsigned char * seed_type)
{
    mangled_ppc("?allocate_random_seed@c_particle_state_list@@SAXPAKPAE@Z");
    static unsigned long fallback_index = 4;
    switch (*seed_type)
    {
    case _particle_random_seed:
    {
        long seed_index = highest_bit_set(~*used_states & k_particle_random_seeds);
        if (seed_index == NONE)
        {
            generate_event(_event_message, "effects:particles:Ran out of random seeds!");
            static long const k_particle_seed_fallback[] = {
                _particle_random_seed_5,
                _particle_random_seed_4,
                _particle_random_seed_6,
                _particle_random_seed_3,
                _particle_random_seed_7,
                _particle_random_seed_2,
                _particle_random_seed_8,
                _particle_random_seed_1,
            };
            *seed_type = static_cast<unsigned char>(k_particle_seed_fallback[fallback_index % NUMBEROF(k_particle_seed_fallback)]);
            fallback_index++;
        }
        else
        {
            *seed_type = static_cast<unsigned char>(seed_index);
        }
        *used_states |= FLAG(*seed_type);
        break;
    }
    case _system_random_seed:
    {
        long seed_index = highest_bit_set(~*used_states & k_system_random_seeds);
        if (seed_index == NONE)
        {
            generate_event(_event_message, "effects:particles:Ran out of random seeds!");
            static long const k_system_seed_fallback[] = {
                _system_random_seed_4,
                _system_random_seed_3,
                _system_random_seed_2,
                _system_random_seed_1,
            };
            *seed_type = static_cast<unsigned char>(k_system_seed_fallback[fallback_index % NUMBEROF(k_system_seed_fallback)]);
            fallback_index++;
        }
        else
        {
            *seed_type = static_cast<unsigned char>(seed_index);
        }
        *used_states |= FLAG(*seed_type);
        break;
    }
    }
}

/* ---------- private code */
