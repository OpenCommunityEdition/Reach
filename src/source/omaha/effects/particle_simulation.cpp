#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\particle_simulation.cpp"

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\jetwash.h"
#include "omaha\effects\particle.h"
#include "omaha\effects\particle_emitter.h"
#include "omaha\effects\particle_simulation.h"
#include "omaha\effects\particle_system.h"
#include "omaha\effects\particle_system_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\physics\boat_effects.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool particle_simulation_emitter_should_pulse(
    c_particle_emitter const * emitter,
    c_particle_system const * system,
    c_particle_emitter_definition const * emitter_def,
    c_particle_system_definition const * system_def)
{
    bool result = true;
    switch (emitter_def->get_emission_shape())
    {
    case _emission_shape_boat_hull:
        break;
    case _emission_shape_jetwash:
        result = jetwash_emitter_should_pulse(emitter, system, emitter_def, system_def);
        break;
    default:
        break;
    }
    return result;
}

bool particle_simulation_is_particle_spawn_valid(
    c_particle_emitter const * emitter,
    c_particle_system const * system,
    c_particle_emitter_definition const * emitter_def)
{
    bool result = true;
    switch (emitter_def->get_emission_shape())
    {
    case _emission_shape_boat_hull:
        result = boat_effects_particle_spawn_has_begun(emitter_def, system);
        break;
    case _emission_shape_jetwash:
        result = jetwash_prepare_for_particle_spawn(emitter, system, emitter_def);
        break;
    default:
        break;
    }
    return result;
}

void particle_simulation_get_particle_state_values(
    c_particle const * particle,
    c_particle_system_definition const * system_def,
    float * values)
{
    assert_tag_debug_untracked_jul_11_2011(67, values);
    if (system_def && particle && particle->m_parent_emitter_index != NONE)
    {
        c_particle_emitter * emitter = c_particle_emitter::get(particle->m_parent_emitter_index);
        long emitter_def_index = emitter->get_definition_block_index();
        c_particle_emitter_definition const * emitter_def = system_def->get_emitter(emitter_def_index);
        switch (emitter_def->get_emission_shape())
        {
        case _emission_shape_boat_hull:
            boat_effects_get_particle_simulation_values(values);
            break;
        case _emission_shape_jetwash:
            jetwash_get_particle_simulation_values(values);
            break;
        default:
            break;
        }
    }
}

bool particle_simulation_initialize_particle(
    c_particle * particle,
    c_particle_emitter const * emitter,
    c_particle_system const * system,
    c_particle_emitter_definition const * emitter_def)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(96, emitter_def);
    assert_tag_debug_untracked_jul_11_2011(97, emitter);
    assert_tag_debug_untracked_jul_11_2011(98, system);
    assert_tag_debug_untracked_jul_11_2011(99, particle);
    switch (emitter_def->get_emission_shape())
    {
    case _emission_shape_boat_hull:
        result = boat_effects_boat_hull_compute_particle_position_and_velocity(
            system->get_object_index(),
            emitter->get_property_values()->m_emission_angle * k_degrees_to_radians,
            &particle->m_position,
            &particle->m_velocity);
        break;
    case _emission_shape_jetwash:
        result = jetwash_compute_particle_position_and_velocity(
            system->get_object_index(),
            emitter->get_property_values()->m_emission_angle * k_degrees_to_radians,
            &particle->m_position,
            &particle->m_velocity);
        break;
    default:
        break;
    }
    return result;
}

/* ---------- private code */
