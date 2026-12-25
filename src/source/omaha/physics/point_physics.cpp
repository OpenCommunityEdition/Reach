#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\point_physics.cpp"

/* ---------- headers */

#include "omaha\physics\point_physics.h"

#include "blamlib\tag_defaults.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\location.h"
#include "omaha\game\materials.h"
#include "omaha\math\real_math.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collisions.h"
#include "omaha\physics\physics_constants.h"
#include "omaha\render\render_debug.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

enum
{
    MAXIMUM_POINT_PHYSICS_COLLISIONS = 3,
};

#define CUBIC_CENTIMETERS_PER_CUBIC_WORLD_UNIT 28316848.0f

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool debug_point_physics;

static float global_water_mass_over_radius_cubed;
static float global_air_mass_over_radius_cubed;

static s_tag_struct_legacy_vtable point_physics_struct_definition_legacy_vtable =
{
    NULL,
    reinterpret_cast<bool (*)(long, void *, bool)>(point_physics_postprocess),
};
static s_tag_struct_manual_fixup_definition point_physics_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim point_physics_struct_definition_vtable_shim(&point_physics_struct_definition_legacy_vtable, &point_physics_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_point_physics_vtable =
{
    NULL,
    handle_missing_point_physics,
};
s_tag_group_stream_definition legacy_point_physics_stream_definition;
s_tag_group_sync_definition legacy_point_physics_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_point_physics_vtable_shim(&legacy_point_physics_vtable, &legacy_point_physics_stream_definition, &legacy_point_physics_xsync_declaration);

/* ---------- public code */

void point_physics_initialize(void)
{
}

void point_physics_dispose(void)
{
}

void point_physics_initialize_for_new_map(void)
{
    global_air_mass_over_radius_cubed = 0.001f * global_air_density_get() * ((4.0f / 3.0f) * k_half_circle) * CUBIC_CENTIMETERS_PER_CUBIC_WORLD_UNIT;
    global_water_mass_over_radius_cubed = 0.001f * global_water_density_get() * ((4.0f / 3.0f) * k_half_circle) * CUBIC_CENTIMETERS_PER_CUBIC_WORLD_UNIT;
}

void point_physics_dispose_from_old_map(void)
{
}

bool point_physics_postprocess(long tag_index, point_physics_definition * definition, bool for_editor)
{
    bool success = true;

    if (!for_editor)
    {
        definition->air_friction *= 10000.0f;
        definition->water_friction *= 10000.0f;
        definition->runtime_water_buoyancy_scale = 1.0f;
        definition->runtime_air_buoyancy_scale = 1.0f;
        definition->runtime_mass_over_radius_cubed = 0.001f * definition->density * ((4.0f / 3.0f) * k_half_circle) * CUBIC_CENTIMETERS_PER_CUBIC_WORLD_UNIT;
    }

    return success;
}

float point_physics_definition_get_mass(point_physics_definition const * physics, float radius)
{
    return physics->runtime_mass_over_radius_cubed * radius * radius * radius;
}

unsigned long point_physics_update(long flags, point_physics_definition const * definition, s_location * location, short force_weather_palette_index, real_point3d * position, vector3d * translational_velocity, vector3d const * translational_force, vector3d * collision_normal, c_global_material_type * collision_global_material_type, float radius, float dt)
{
    unsigned long result_flags = 0;

    vassert_tag_debug_untracked_jul_11_2011(213, valid_real_point3d(position), c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "position", position->x, position->y, position->z));
    vassert_tag_debug_untracked_jul_11_2011(214, valid_real_vector3d(translational_velocity), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "translational_velocity", translational_velocity->i, translational_velocity->j, translational_velocity->k));
    assert_tag_debug_untracked_jul_11_2011(215, !translational_force || valid_real_vector3d(translational_force));
    assert_tag_debug_untracked_jul_11_2011(216, radius>=0.f);

    if (dt != 0.0f)
    {
        float radius2 = radius * radius;
        vector3d local_velocity;
        float radius3 = radius2 * radius;
        float velocity_fraction_lost;
        float dt_over_mass;
        float mass = definition->runtime_mass_over_radius_cubed;
        s_collision_test_flags collision_flags = _collision_test_empty_flags;
        float buoyancy_scale;
        float friction;
        bool under_water;

        if (TEST_BIT(flags, _point_physics_ignore_position_bit))
        {
            under_water = TEST_BIT(flags, _point_physics_ignore_position_under_water_bit) != 0;
            set_real_vector3d(&local_velocity, 0.0f, 0.0f, 0.0f);
        }
        else
        {
            under_water = false;
            set_real_vector3d(&local_velocity, 0.0f, 0.0f, 0.0f);
        }

        if (under_water)
        {
            mass += global_water_mass_over_radius_cubed;
            buoyancy_scale = 1.0f - 2.0f * definition->density / (definition->density + global_water_density_get());
            friction = definition->water_friction * radius2;
            SET_FLAG(result_flags, _point_physics_in_water_bit, true);
        }
        else
        {
            mass += global_air_mass_over_radius_cubed;
            buoyancy_scale = 1.0f - 2.0f * definition->density / (definition->density + global_air_density_get());
            friction = definition->air_friction * radius2;
            SET_FLAG(result_flags, _point_physics_in_air_bit, true);
        }

        if (TEST_BIT(definition->flags, _point_physics_no_gravity_bit))
        {
            buoyancy_scale = 0.0f;
        }

        mass *= radius3;

        if (mass != 0.0)
        {
            dt_over_mass = dt / mass;
            velocity_fraction_lost = friction * dt_over_mass;
            velocity_fraction_lost = PIN(velocity_fraction_lost, 0.0f, 1.0f);

            if (translational_force != NULL)
            {
                translational_velocity->i += translational_force->i * dt_over_mass;
                translational_velocity->j += translational_force->j * dt_over_mass;
                translational_velocity->k += translational_force->k * dt_over_mass;
            }
        }
        else
        {
            velocity_fraction_lost = (friction != 0.0f) ? 1.0f : 0.0f;
        }

        translational_velocity->k += buoyancy_scale * global_gravity_get(*location) * dt;
        translational_velocity->i += velocity_fraction_lost * (local_velocity.i - translational_velocity->i);
        translational_velocity->j += velocity_fraction_lost * (local_velocity.j - translational_velocity->j);
        translational_velocity->k += velocity_fraction_lost * (local_velocity.k - translational_velocity->k);

        if (TEST_BIT(definition->flags, _point_physics_structure_collisions_bit))
        {
            collision_flags.collision_flags.set(_collision_test_structure_bit, true);
            collision_flags.collision_flags.set(_collision_test_instanced_geometry_bit, true);
            collision_flags.collision_flags.set(_collision_test_front_facing_surfaces_bit, true);
        }

        if (TEST_BIT(definition->flags, _point_physics_water_collisions_bit))
        {
            collision_flags.collision_flags.set(_collision_test_media_bit, true);
            collision_flags.collision_flags.set(_collision_test_front_facing_surfaces_bit, true);
        }

        if ((collision_flags.collision_flags.get_unsafe() != 0 || collision_flags.object_flags.get_unsafe() != 0) && !TEST_BIT(flags, _point_physics_force_no_collisions_bit))
        {
            for (short collision_count = 0; dt != 0.0f && collision_count < MAXIMUM_POINT_PHYSICS_COLLISIONS; collision_count++)
            {
                vector3d displacement;
                collision_result collision;

                displacement.i = translational_velocity->i * dt;
                displacement.j = translational_velocity->j * dt;
                displacement.k = translational_velocity->k * dt;

                if (collision_test_vector(collision_flags, position, &displacement, NONE, NONE, &collision))
                {
                    float push_out_distance = MIN(0.005f, radius);
                    vector3d velocity_perpendicular;
                    vector3d velocity_parallel;

                    if (collision.type == _collision_result_media)
                    {
                        SET_FLAG(result_flags, _point_physics_collided_with_water_bit, true);
                    }
                    else if (collision.type == _collision_result_structure)
                    {
                        SET_FLAG(result_flags, _point_physics_collided_with_structure_bit, true);
                    }

                    if (collision_normal != NULL)
                    {
                        *collision_normal = collision.plane.n;
                    }

                    if (collision_global_material_type != NULL)
                    {
                        *collision_global_material_type = collision.global_material_type;
                    }

                    component_vectors_from_normal3d(translational_velocity, &collision.plane.n, &velocity_parallel, &velocity_perpendicular);

                    translational_velocity->i = (1.0f - definition->contact_friction) * velocity_perpendicular.i - definition->elasticity * velocity_parallel.i;
                    translational_velocity->j = (1.0f - definition->contact_friction) * velocity_perpendicular.j - definition->elasticity * velocity_parallel.j;
                    translational_velocity->k = (1.0f - definition->contact_friction) * velocity_perpendicular.k - definition->elasticity * velocity_parallel.k;

                    if (location_valid(collision.location))
                    {
                        *location = collision.location;
                    }

                    position->x = collision.point.x + push_out_distance * collision.plane.n.i;
                    position->y = collision.point.y + push_out_distance * collision.plane.n.j;
                    position->z = collision.point.z + push_out_distance * collision.plane.n.k;

                    dt -= collision.t * dt;
                }
                else
                {
                    if (location_valid(collision.location))
                    {
                        *location = collision.location;
                    }

                    *position = collision.point;
                    break;
                }
            }
        }
        else
        {
            s_location new_location;

            point_from_line3d(position, translational_velocity, dt, position);
            scenario_location_from_point(&new_location, position);
            if (location_valid(new_location))
            {
                *location = new_location;
            }
        }
    }

    if (debug_point_physics)
    {
        render_debug_point_physics(definition, position, radius);
    }

    return result_flags;
}

point_physics_definition * point_physics_definition_interpolate(point_physics_definition const * physics1, point_physics_definition const * physics2, float t, point_physics_definition * result)
{
    float om_t = 1.0f - t;

    assert_tag_debug_untracked_jul_11_2011(389, physics1);
    assert_tag_debug_untracked_jul_11_2011(390, physics2);
    assert_tag_debug_untracked_jul_11_2011(391, t>=0.f && t<=1.f);
    assert_tag_debug_untracked_jul_11_2011(392, result);

    result->flags = physics1->flags;
    result->density = physics1->density * om_t + physics2->density * t;
    result->runtime_water_buoyancy_scale = physics1->runtime_water_buoyancy_scale * om_t + physics2->runtime_water_buoyancy_scale * t;
    result->runtime_air_buoyancy_scale = physics1->runtime_air_buoyancy_scale * om_t + physics2->runtime_air_buoyancy_scale * t;
    result->runtime_mass_over_radius_cubed = physics1->runtime_mass_over_radius_cubed * om_t + physics2->runtime_mass_over_radius_cubed * t;
    result->air_friction = physics1->air_friction * om_t + physics2->air_friction * t;
    result->water_friction = physics1->water_friction * om_t + physics2->water_friction * t;
    result->contact_friction = physics1->contact_friction * om_t + physics2->contact_friction * t;
    result->elasticity = physics1->elasticity * om_t + physics2->elasticity * t;

    return result;
}

void render_debug_point_physics(point_physics_definition const * definition, real_point3d const * position, float radius)
{
    render_debug_point(true, position, radius, TEST_BIT(definition->flags, _point_physics_structure_collisions_bit) ? global_real_argb_red : global_real_argb_green);
}
