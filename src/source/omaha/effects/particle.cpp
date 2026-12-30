#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\particle.cpp"

/* ---------- headers */

#include "omaha\effects\particle.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\location.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\effect_globals.h"
#include "omaha\effects\effects.h"
#include "omaha\effects\material_effects.h"
#include "omaha\effects\particle_definitions.h"
#include "omaha\effects\particle_emitter.h"
#include "omaha\effects\particle_event_definitions.h"
#include "omaha\effects\particle_location.h"
#include "omaha\effects\particle_states.h"
#include "omaha\effects\particle_system.h"
#include "omaha\effects\particle_system_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\game_sound_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_maximum_cpu_particles = 2048,
    k_particle_attachment_random_mask = 0x7F,
    k_particle_has_sweetener_flag = 0x10,
};

/* ---------- definitions */

template<typename t_datum>
extern void data_dump(s_data_array const * data, char const * prefix, e_event_level level);

/* ---------- prototypes */

void __tls_set_g_memory_pool_allocator(void * address);

/* ---------- globals */

e_effect_holdback_type const c_particle::x_holdback_type = _effect_holdback_type_cpu_particle;
__declspec(thread) s_data_array * c_particle::x_data_array;

static bool g_particle_holdback_available[k_effect_priority_max];

t_restricted_allocation_manager<
    k_game_state_render_region,
    NULL,
    NULL,
    &__tls_set_g_memory_pool_allocator> g_memory_pool_allocator;

/* ---------- public code */

void __tls_set_g_memory_pool_allocator(void * address)
{
    data_set_new_base_address(&c_particle::x_data_array, static_cast<s_data_array *>(address));
}

void c_particle::initialize_for_game(void)
{
    vassert_tag_debug_untracked_jul_11_2011(37, x_data_array == NULL, "c_particle::initialize_for_map()- called before dispose called");
    x_data_array = data_new("particles", k_maximum_cpu_particles, sizeof(c_particle), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 39, &g_memory_pool_allocator);
    vassert_tag_debug_untracked_jul_11_2011(41, x_data_array != NULL, "c_particle::initialize_for_map()- failed to allocate memory pool");
}

void c_particle::initialize_for_map(void)
{
    data_make_valid(x_data_array);
}

void c_particle::dispose_from_map(void)
{
    data_make_invalid(x_data_array);
}

void c_particle::dispose_from_game(void)
{
    x_data_array = NULL;
}

long c_particle::create(unsigned char priority)
{
    long datum_index = NONE;

    if (static_cast<unsigned long>(x_data_array->actual_count + 1)
        <= static_cast<s_effect_component_holdbacks::s_holdback const *>(
            tag_block_get_element_with_size(
                &static_cast<s_effect_component_holdbacks const *>(
                    tag_block_get_element_with_size(
                        &effect_globals->holdbacks,
                        x_holdback_type,
                        sizeof(s_effect_component_holdbacks)))->priorities,
                priority,
                sizeof(s_effect_component_holdbacks::s_holdback)))->available_count)
    {
        datum_index = datum_new(x_data_array);
        assert_tag_debug_untracked_jul_11_2011(75, datum_index!= NONE);
        g_particle_holdback_available[priority] = true;
    }
    else
    {
        e_event_level event_level = g_particle_holdback_available[priority] ? _event_warning : _event_message;
        g_particle_holdback_available[priority] = false;
        generate_event(
            event_level,
            "effects:particle:Failed to allocate cpu particle, priority '%s' in c_particle::create",
            effect_globals_get_priority_name(priority));
        data_dump<c_particle_system>(c_particle_system::x_data_array, "effects:particles: ", event_level);
    }

    return datum_index;
}

void c_particle::destroy(long datum_index)
{
    datum_delete(x_data_array, datum_index);
}

void c_particle::play_attachments(
    e_particle_attachment_type attachment_type,
    long object_index,
    c_particle_collision_event const * collision_event,
    c_particle_state_list const * state_list) const
{
    c_particle_emitter const * emitter = c_particle_emitter::get(m_parent_emitter_index);
    c_particle_location const * parent_location = c_particle_location::get(emitter->get_parent_location_index());
    c_particle_system const * parent_system = c_particle_system::get(parent_location->get_parent_system_index());
    c_particle_system_definition const * system_def = parent_system->get_particle_system_definition();
    c_particle_definition const * particle_def = system_def->get_particle_definition();

    for (unsigned long attachment_index = 0; attachment_index < particle_def->get_attachment_count(); attachment_index++)
    {
        s_particle_attachment const * attachment = particle_def->get_attachment(attachment_index);
        if (attachment_type == attachment->get_type())
        {
            if (attachment->get_tag_index() != NONE
                && (parent_system->internal_random() & k_particle_attachment_random_mask) >= attachment->m_skip_fraction)
            {
                switch (tag_get_group_tag(attachment->get_tag_index()))
                {
                case 'effe':
                    spawn_effect(object_index, attachment, collision_event, state_list, parent_system->get_location());
                    break;
                case 'snd!':
                    spawn_sound(attachment, collision_event);
                    break;
                case 'foot':
                {
                    e_sweetener_size sweetener_size = particle_def->get_particle_has_sweetener()
                        ? _small_sweetener
                        : static_cast<e_sweetener_size>(NONE);
                    spawn_material_effect(attachment, collision_event, sweetener_size);
                    break;
                }
                default:
                    halt_tag_debug_untracked_jul_11_2011(139, "unreachable");
                    break;
                }
            }
        }
    }
}

long s_particle_attachment::get_tag_index(void) const
{
    return m_tag.index;
}

bool c_particle_definition::get_particle_has_sweetener(void) const
{
    return (m_definition_fields[0] & k_particle_has_sweetener_flag) != 0;
}

void c_particle::set_scales(
    unsigned long used_states,
    unsigned char primary_scale_input,
    unsigned char secondary_scale_input,
    float * primary_scale,
    float * secondary_scale) const
{
    if ((FLAG(primary_scale_input) | FLAG(secondary_scale_input)) & used_states)
    {
        c_particle_emitter const * emitter = c_particle_emitter::get(m_parent_emitter_index);
        c_particle_location const * location = c_particle_location::get(emitter->get_parent_location_index());
        c_particle_system const * system = c_particle_system::get(location->get_parent_system_index());

        c_particle_state_list particle_states;
        particle_states.set_particle_system(system);
        particle_states.set_particle_location(location);
        particle_states.set_particle(this);

        if ((FLAG(primary_scale_input) & used_states) != 0)
        {
            *primary_scale = particle_states.get_state_value(primary_scale_input);
        }
        if ((FLAG(secondary_scale_input) & used_states) != 0)
        {
            *secondary_scale = particle_states.get_state_value(secondary_scale_input);
        }
    }
}

c_particle_state_list::e_particle_state_input s_particle_attachment::get_primary_scale(void) const
{
    return static_cast<c_particle_state_list::e_particle_state_input>(m_primary_scale);
}

c_particle_state_list::e_particle_state_input s_particle_attachment::get_secondary_scale(void) const
{
    return static_cast<c_particle_state_list::e_particle_state_input>(m_secondary_scale);
}

real_point3d const * c_particle_collision_event::get_collision_point(void) const
{
    return &m_position;
}

vector3d const * c_particle_collision_event::get_collision_forward(void) const
{
    return &m_direction;
}

vector3d const * c_particle_collision_event::get_collision_normal(void) const
{
    return &m_normal;
}

c_global_material_type c_particle_collision_event::get_material_type(void) const
{
    return m_material_type;
}

/* ---------- private code */

float c_particle::calculate_effect_scale(void) const
{
    static float const k_min_effect_scale_speed = 0.5f;
    static float const k_max_effect_scale_speed = 1.5f;
    float speed_fraction = (magnitude3d(&m_velocity) - k_min_effect_scale_speed)
        / (k_max_effect_scale_speed - k_min_effect_scale_speed);
    return PIN(speed_fraction, 0.0f, 1.0f);
}

void c_particle::spawn_effect(
    long object_index,
    s_particle_attachment const * attachment,
    c_particle_collision_event const * collision_event,
    c_particle_state_list const * state_list,
    s_location const * location) const
{
    real_point3d const * position;
    vector3d const * direction;
    vector3d const * normal;

    if (collision_event != NULL)
    {
        position = collision_event->get_collision_point();
        direction = collision_event->get_collision_forward();
        normal = collision_event->get_collision_normal();
    }
    else
    {
        position = &m_position;
        direction = &m_velocity;
        normal = global_up3d;
    }

    float primary_scale = 0.0f;
    float secondary_scale = 0.0f;
    unsigned long state_mask = ~FLAG(c_particle_state_list::_invalid);

    if ((FLAG(attachment->get_primary_scale()) & state_mask) != 0)
    {
        primary_scale = state_list->get_state_value(attachment->get_primary_scale());
    }
    if ((FLAG(attachment->get_secondary_scale()) & state_mask) != 0)
    {
        secondary_scale = state_list->get_state_value(attachment->get_secondary_scale());
    }

    vassert_tag_debug_untracked_jul_11_2011(
        220,
        IN_RANGE_INCLUSIVE(primary_scale, 0.0f, 1.0f),
        c_string_builder("scale_a %f not in [0,1]", primary_scale));
    vassert_tag_debug_untracked_jul_11_2011(
        221,
        IN_RANGE_INCLUSIVE(secondary_scale, 0.0f, 1.0f),
        c_string_builder("scale_b %f not in [0,1]", secondary_scale));

    effect_new_attached_from_particle(
        attachment->get_tag_index(),
        object_index,
        static_cast<unsigned char>(attachment->get_primary_scale()),
        static_cast<unsigned char>(attachment->get_secondary_scale()),
        position,
        direction,
        normal,
        primary_scale,
        secondary_scale,
        location);
}

void c_particle::spawn_sound(
    s_particle_attachment const * attachment,
    c_particle_collision_event const * collision_event) const
{
    s_sound_location sound_location;
    sound_location.position = m_position;
    sound_location_set_identity_forward(&sound_location);
    sound_location.translational_velocity = *global_zero_vector3d;
    scenario_location_from_point(&sound_location.game_location, &sound_location.position);

    unattached_impulse_sound_new(attachment->get_tag_index(), &sound_location, calculate_effect_scale());
}

void c_particle::spawn_material_effect(
    s_particle_attachment const * attachment,
    c_particle_collision_event const * collision_event,
    e_sweetener_size sweetener_size) const
{
    s_location location;
    scenario_location_from_point(&location, &m_position);

    if (collision_event != NULL)
    {
        c_global_material_type material_type = collision_event->get_material_type();
        material_effect_new(
            attachment->get_tag_index(),
            NONE,
            _effect_type_collision_small,
            sweetener_size,
            material_type,
            true,
            collision_event->get_collision_point(),
            collision_event->get_collision_forward(),
            collision_event->get_collision_normal(),
            &location,
            calculate_effect_scale(),
            NULL,
            NULL);
    }
}
