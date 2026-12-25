#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\water_physics.cpp"

/* ---------- headers */

#include "omaha\physics\water_physics.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\camera\observer.h"
#include "omaha\effects\material_effects.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_time.h"
#include "omaha\math\matrix_math.h"
#include "omaha\models\models.h"
#include "omaha\motor\motor_system.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\havok.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_mopp_code_definitions.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\physics\impacts.h"
#include "omaha\physics\physics_constants.h"
#include "omaha\physics\physics_model_definitions.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_water.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\structures.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

static float const k_sinking_time_seconds = 5.0f;
static float const k_water_density = 1.0f;
static float const k_simple_water_physics_model_dimension = 0.2f;
static float const k_water_ripple_interaction_distance_maximum = 40.0f;
static float const k_maximum_ripple_depth[k_sweetener_size_count] = { 0.05f, 0.3f, 0.5f };
static float const k_minimum_ripples_per_second[k_sweetener_size_count] = { 6.2f, 12.5f, 15.0f };
static float const k_maximum_ripples_per_second[k_sweetener_size_count] = { 12.0f, 25.0f, 30.0f };
static float const k_maximum_ripples_velocity[k_sweetener_size_count] = { 2.0f, 3.0f, 5.0f };

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float water_physics_velocity_minimum = 0.5f;
float water_physics_velocity_maximum = 3.0f;
float k_full_scale_effect_velocity = 2.0f;
float k_minimum_water_effect_period = 0.5f;
float k_maximum_water_scale_velocity = 3.0f;
float k_maximum_surface_distance = 2.0f;
bool water_physics_debug = false;

__declspec(thread) s_data_array * g_water_physics_cache_data;
t_restricted_allocation_manager<1, NULL, NULL, &__tls_set_g_water_physics_cache_data_allocator> g_water_physics_cache_data_allocator;

static s_tag_struct_legacy_vtable physics_force_function_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition physics_force_function_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim physics_force_function_struct_vtable_shim(&physics_force_function_struct_legacy_vtable, &physics_force_function_struct_manual_fixup);

static s_tag_struct_legacy_vtable water_physics_drag_properties_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition water_physics_drag_properties_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim water_physics_drag_properties_struct_vtable_shim(&water_physics_drag_properties_struct_legacy_vtable, &water_physics_drag_properties_struct_manual_fixup);

static s_tag_struct_legacy_vtable water_physics_material_override_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition water_physics_material_override_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim water_physics_material_override_struct_definition_vtable_shim(&water_physics_material_override_struct_definition_legacy_vtable, &water_physics_material_override_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable water_physics_hull_surface_definition_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition water_physics_hull_surface_definition_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim water_physics_hull_surface_definition_block_struct_definition_vtable_shim(&water_physics_hull_surface_definition_block_struct_definition_legacy_vtable, &water_physics_hull_surface_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable water_physics_drag_properties_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition water_physics_drag_properties_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim water_physics_drag_properties_struct_definition_vtable_shim(&water_physics_drag_properties_struct_definition_legacy_vtable, &water_physics_drag_properties_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_water_physics_drag_properties_vtable;
s_tag_group_stream_definition legacy_water_physics_drag_properties_stream_definition;
s_tag_group_sync_definition legacy_water_physics_drag_properties_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_water_physics_drag_properties_vtable_shim(&legacy_water_physics_drag_properties_vtable, &legacy_water_physics_drag_properties_stream_definition, &legacy_water_physics_drag_properties_xsync_declaration);

/* ---------- public code */

void __tls_set_g_water_physics_cache_data_allocator(void * new_address)
{
    data_set_new_base_address(&g_water_physics_cache_data, static_cast<s_data_array *>(new_address));
}

void water_physics_initialize(void)
{
    g_water_physics_cache_data = data_new("water physics cache", k_maximum_water_physics_caches, sizeof(s_water_physics_cache), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 132, &g_water_physics_cache_data_allocator);
}

void water_physics_dispose(void)
{
    data_dispose(g_water_physics_cache_data, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 138);
}

void water_physics_initialize_for_new_map(void)
{
    data_make_valid(g_water_physics_cache_data);
}

void water_physics_dispose_from_old_map(void)
{
    data_make_invalid(g_water_physics_cache_data);
}

void water_physics_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask)
{
}

void water_physics_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask)
{
}

bool water_physics_object_should_update(long object_index)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(NONE)));
    bool result = false;
    bool update = false;

    assert_tag_debug_untracked_jul_11_2011(170, !objects_move_in_progress());

    if (object->object.water_physics_cache_index == NONE)
    {
        update = true;
        object->object.water_physics_cache_index = datum_new(g_water_physics_cache_data);
        if (object->object.water_physics_cache_index == NONE)
        {
            long best_index = NONE;
            long oldest_ticks = 0;
            c_data_iterator<s_water_physics_cache> cache_iterator;

            cache_iterator.begin(g_water_physics_cache_data);
            while (cache_iterator.next())
            {
                s_water_physics_cache * test_cache = cache_iterator.get_datum();
                object_header_datum * header = static_cast<object_header_datum *>(datum_get(object_header_data, test_cache->object_index));
                object_datum * cache_object = static_cast<object_datum *>(object_get_and_verify_type(test_cache->object_index, static_cast<unsigned long>(NONE)));

                if (!cache_object->object.physics_flags.test(_object_physics_in_water_bit)
                    && (!TEST_BIT(header->pad2, _object_header_active_bit)
                        || !TEST_BIT(header->pad2, _object_header_connected_to_map_bit)
                        || cache_object->object.physics_flags.test(_object_physics_at_rest_bit)))
                {
                    best_index = cache_iterator.get_index();
                    break;
                }
                else if ((cache_object->object.water_ticks >= 0 ? cache_object->object.water_ticks : -cache_object->object.water_ticks) <= oldest_ticks || best_index == NONE)
                {
                    best_index = cache_iterator.get_index();
                    oldest_ticks = cache_object->object.water_ticks >= 0 ? cache_object->object.water_ticks : -cache_object->object.water_ticks;
                }
            }

            static_cast<object_datum *>(object_get_and_verify_type(static_cast<s_water_physics_cache *>(datum_get(g_water_physics_cache_data, best_index))->object_index, static_cast<unsigned long>(NONE)))->object.water_physics_cache_index = NONE;
            datum_delete(g_water_physics_cache_data, best_index);
            object->object.water_physics_cache_index = datum_new(g_water_physics_cache_data);
        }

        {
            s_water_physics_cache * new_cache = static_cast<s_water_physics_cache *>(datum_get(g_water_physics_cache_data, object->object.water_physics_cache_index));
            new_cache->object_index = object_index;
        }
    }
    else
    {
        s_water_physics_cache * cache = static_cast<s_water_physics_cache *>(datum_get(g_water_physics_cache_data, object->object.water_physics_cache_index));
        real_point3d center;
        float radius;

        water_physics_get_object_test_bounding_sphere(object_index, &center, &radius);
        if (distance3d(&center, &cache->center) + radius < cache->radius)
        {
            if (cache->in_water)
            {
                float distance = plane3d_distance_to_point(&cache->result.plane, &center);
                if (distance < radius)
                {
                    result = true;
                }
                update |= !global_structure_design_is_active(cache->result.structure_design_index);
            }
        }
        else
        {
            update = true;
        }
    }

    if (update)
    {
        float const radius_expansion = 0.6f;
        s_water_physics_cache * cache = static_cast<s_water_physics_cache *>(datum_get(g_water_physics_cache_data, object->object.water_physics_cache_index));
        real_point3d center;
        float radius;

        water_physics_get_object_test_bounding_sphere(object_index, &center, &radius);
        radius += radius_expansion;
        cache->center = center;
        cache->radius = radius;
        cache->in_water = water_physics_test_sphere(true, &center, radius, &cache->result, cache);
        result |= cache->in_water;
    }

    return result;
}

bool water_physics_model_new(long object_index, s_water_physics_model * water_physics_model)
{
    object_datum * object_pointer = static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(NONE)));
    ::object_definition const * object_definition = static_cast<::object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object_pointer->object.definition_index));
    bool success = false;

    if (object_pointer->object.havok_component_index != NONE && object_definition->object.water_density_type != _water_density_type_none)
    {
        c_havok_component * havok_component = get_havok_component(object_pointer->object.havok_component_index);
        long const rigid_body_count = MIN(havok_component->get_rigid_body_count(), s_water_physics_model::k_maximum_rigid_bodies_count);

        water_physics_model->rigid_bodies.resize(rigid_body_count);
        water_physics_model->total_sphere_count = 0;

        for (long rigid_body_index = 0; rigid_body_index < water_physics_model->rigid_bodies.count(); rigid_body_index++)
        {
            if (rigid_body_index == 0)
            {
                water_physics_model->material_type = havok_component->get_rigid_body_material_type(rigid_body_index);
            }

            create_rigid_body_spheres(object_index, rigid_body_index, water_physics_model);
            set_rigid_body_water_density_type(object_index, rigid_body_index, water_physics_model);
            success = true;
        }
    }

    return success;
}

void water_physics_disconnect_object(long object_index)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(NONE)));

    assert_tag_debug_untracked_jul_11_2011(308, !objects_move_in_progress());

    if (object->object.water_physics_cache_index != NONE)
    {
        datum_delete(g_water_physics_cache_data, object->object.water_physics_cache_index);
        object->object.water_physics_cache_index = NONE;
    }
}

bool water_physics_test_point(real_point3d const * point, c_global_material_type * material_type)
{
    s_water_physics_test_sphere_result result;
    bool hit = water_physics_test_sphere(false, point, 0.0f, &result);

    if (material_type != NULL)
    {
        *material_type = result.material_type;
    }

    return hit;
}

bool water_physics_test_point(real_point3d const * point, s_water_physics_test_sphere_result * result)
{
    return water_physics_test_sphere(true, point, 0.0f, result);
}

bool water_physics_test_sphere(real_point3d const * center, float radius, s_water_physics_test_sphere_result * result)
{
    return water_physics_test_sphere(true, center, radius, result);
}

bool water_physics_test_sphere(real_point3d const * center, float radius, long cache_index, s_water_physics_test_sphere_result * result)
{
    s_water_physics_cache const * cache = static_cast<s_water_physics_cache const *>(datum_get(g_water_physics_cache_data, cache_index));
    bool hit = false;

    if (!cache->primitives_overflowed)
    {
        result->structure_design_index = NONE;
        result->water_instance_index = NONE;
        result->water_velocity = *global_zero_vector3d;
        result->underwater_t = 0.0f;
        result->plane.n = *global_up3d;
        result->plane.d = 0.0f;

        for (long primitive_index = 0; primitive_index < cache->primitive_count; primitive_index++)
        {
            long water_instance_index = cache->primitives[primitive_index].water_instance_index;
            long structure_design_index = cache->primitives[primitive_index].structure_design_index;

            if (global_structure_design_is_active(structure_design_index))
            {
                s_structure_design const * active_design = global_structure_design_get(global_scenario_get(), structure_design_index);
                s_structure_design_physics const * structure_physics = &active_design->physics;
                float sphere_t;
                float surface_distance;
                plane3d surface_plane;
                long water_plane_index;
                bool hit_primitive = water_physics_test_primitive(structure_physics, water_instance_index, center, radius, &sphere_t, &surface_distance, &surface_plane, &water_plane_index);

                if (hit_primitive)
                {
                    if (result->water_instance_index == NONE || sphere_t > result->underwater_t)
                    {
                        s_structure_physics_water_instance const * instance = static_cast<s_structure_physics_water_instance const *>(tag_block_get_element_with_size(&structure_physics->water_instances, water_instance_index, sizeof(s_structure_physics_water_instance)));
                        plane3d const * plane = static_cast<plane3d const *>(tag_block_get_element_with_size(&instance->planes, water_plane_index, sizeof(plane3d)));

                        water_physics_test_sphere_result_write(result, surface_distance - radius, &surface_plane, plane, &instance->water_velocity, structure_design_index, water_instance_index, sphere_t);
                        hit = true;
                    }
                }
            }
        }
    }
    else
    {
        hit = water_physics_test_sphere(center, radius, result);
    }

    return hit;
}

bool water_physics_test_sphere(bool force_full_test, real_point3d const * center, float radius, s_water_physics_test_sphere_result * result)
{
    return water_physics_test_sphere(force_full_test, center, radius, result, NULL);
}

bool water_physics_test_sphere(bool force_full_test, real_point3d const * center, float radius, s_water_physics_test_sphere_result * result, s_water_physics_cache * cache)
{
    hkMemoryRouter hk_memory_router;
    bool created_instance = false;
    bool hit_water = false;

    result->structure_design_index = NONE;
    result->water_instance_index = NONE;
    result->water_velocity = *global_zero_vector3d;
    result->underwater_t = 0.0f;
    result->plane.n = *global_up3d;
    result->plane.d = 0.0f;

    if (hkMemoryRouter::getInstancePtr() == NULL)
    {
        hkMemoryRouter::replaceInstance(&hk_memory_router);
        created_instance = true;
    }

    if (cache != NULL)
    {
        cache->primitives_overflowed = false;
        cache->primitive_count = 0;
    }

    for (long active_design_index = global_structure_design_first_active_index_get(); active_design_index != NONE; active_design_index = global_structure_design_next_active_index_get(active_design_index))
    {
        s_structure_design const * structure_design = global_structure_design_get(global_scenario_get(), active_design_index);
        s_structure_design_physics const * physics = &structure_design->physics;

        if (physics->water_mopp_code.count != 0)
        {
            hkpMoppCode const * mopp_code = havok_mopp_code_definitions_get_mopp_code(&physics->water_mopp_code, 0);
            hkInplaceArray<unsigned int, k_maximum_water_mopp_hits> hits(0);
            hkVector4 havok_center;

            hkVector4_from_real_point3d(&havok_center, center);
            havok_prepare_fpu_for_update();
            hkMoppSphereVirtualMachine_querySphere(mopp_code, hkSphere(havok_center, radius), hits);
            havok_restore_fpu_from_update();

            if (radius == 0.0f && !force_full_test)
            {
                for (long hit_index = 0; hit_index < hits.getSize(); hit_index++)
                {
                    long water_instance_index = hits[hit_index];
                    s_structure_physics_water_instance const * instance = static_cast<s_structure_physics_water_instance const *>(tag_block_get_element_with_size(&physics->water_instances, water_instance_index, sizeof(s_structure_physics_water_instance)));
                    bool point_inside = true;

                    for (long plane_index = 0; plane_index < instance->planes.count; plane_index++)
                    {
                        plane3d const * plane = static_cast<plane3d const *>(tag_block_get_element_with_size(&instance->planes, plane_index, sizeof(plane3d)));
                        float distance = plane3d_distance_to_point(plane, center);

                        if (distance > 0.0f)
                        {
                            point_inside = false;
                            break;
                        }
                    }

                    if (point_inside)
                    {
                        result->material_type = scenario_get_game_globals()->global_water_material_type;
                        hit_water = true;

                        if (cache != NULL)
                        {
                            if (cache->primitive_count < k_maximum_water_physics_cache_primitives)
                            {
                                cache->primitives[cache->primitive_count].structure_design_index = static_cast<short>(active_design_index);
                                cache->primitives[cache->primitive_count].structure_design_index = static_cast<short>(water_instance_index);
                                cache->primitive_count++;
                            }
                            else
                            {
                                cache->primitives_overflowed = true;
                            }
                        }
                        break;
                    }
                }
            }
            else
            {
                for (long hit_index = 0; hit_index < hits.getSize(); hit_index++)
                {
                    long mopp_instance_index = hits[hit_index];
                    float underwater_t;
                    float surface_distance;
                    plane3d surface_plane;
                    long surface_plane_index;
                    bool sphere_hit = water_physics_test_primitive(physics, mopp_instance_index, center, radius, &underwater_t, &surface_distance, &surface_plane, &surface_plane_index);

                    if (sphere_hit)
                    {
                        if (cache != NULL)
                        {
                            if (cache->primitive_count < k_maximum_water_physics_cache_primitives)
                            {
                                cache->primitives[cache->primitive_count].structure_design_index = static_cast<short>(active_design_index);
                                cache->primitives[cache->primitive_count].water_instance_index = static_cast<short>(mopp_instance_index);
                                cache->primitive_count++;
                            }
                            else
                            {
                                cache->primitives_overflowed = true;
                            }
                        }

                        if (result->water_instance_index == NONE || underwater_t > result->underwater_t)
                        {
                            s_structure_physics_water_instance const * instance = static_cast<s_structure_physics_water_instance const *>(tag_block_get_element_with_size(&physics->water_instances, mopp_instance_index, sizeof(s_structure_physics_water_instance)));
                            plane3d const * plane = static_cast<plane3d const *>(tag_block_get_element_with_size(&instance->planes, surface_plane_index, sizeof(plane3d)));

                            water_physics_test_sphere_result_write(result, surface_distance - radius, &surface_plane, plane, &instance->water_velocity, active_design_index, mopp_instance_index, underwater_t);
                            hit_water = true;
                        }
                    }
                }
            }
        }
    }

    if (created_instance)
    {
        hkMemoryRouter::replaceInstance(NULL);
    }

    return hit_water;
}

void water_physics_test_sphere_result_write(s_water_physics_test_sphere_result * result, float surface_distance, plane3d const * surface_plane, plane3d const * plane, vector3d const * water_velocity, long structure_design_index, long water_instance_index, float underwater_t)
{
    result->surface_distance = surface_distance;
    result->surface_plane = *surface_plane;
    result->water_velocity = *water_velocity;
    result->structure_design_index = structure_design_index;
    result->water_instance_index = water_instance_index;
    result->underwater_t = underwater_t;
    result->plane = *plane;
    result->material_type = scenario_get_game_globals()->global_water_material_type;
}

bool water_physics_test_primitive(s_structure_design_physics const * physics, long water_instance_index, real_point3d const * center, float radius, float * underwater_t, float * surface_distance, plane3d * surface_plane, long * plane_index)
{
    s_structure_physics_water_instance const * water_instance = static_cast<s_structure_physics_water_instance const *>(tag_block_get_element_with_size(&physics->water_instances, water_instance_index, sizeof(s_structure_physics_water_instance)));
    bool hit_primitive = false;
    float sphere_t = 1.0f;
    long best_plane_index = NONE;
    float minimum_surface_distance = k_maximum_surface_distance;
    plane3d best_plane;
    bool found_surface_plane = false;

    for (long i = 0; i < water_instance->planes.count; i++)
    {
        plane3d const * plane = static_cast<plane3d const *>(tag_block_get_element_with_size(&water_instance->planes, i, sizeof(plane3d)));
        float distance = plane3d_distance_to_point(plane, center);

        if (distance > radius)
        {
            hit_primitive = false;
            break;
        }

        if (plane->n.k > k_valid_real_epsilon)
        {
            float surface_t_distance;
            float t = water_physics_calculate_sphere_t(center, radius, plane, &surface_t_distance);

            if (t <= sphere_t)
            {
                sphere_t = t;
                best_plane_index = i;
            }
            hit_primitive = true;

            if (surface_t_distance >= 0.0f && surface_t_distance < minimum_surface_distance)
            {
                best_plane = *plane;
                minimum_surface_distance = surface_t_distance;
                found_surface_plane = true;
            }
        }
    }

    if (hit_primitive)
    {
        hit_primitive = sphere_intersects_rectangle3d(center, radius, &water_instance->bounds);
    }

    if (!found_surface_plane)
    {
        minimum_surface_distance = 0.0f;
        best_plane.d = 0.0f;
        best_plane.n = *global_up3d;
    }

    hit_primitive &= best_plane_index != NONE;
    *underwater_t = sphere_t;
    *surface_plane = best_plane;
    *surface_distance = minimum_surface_distance;
    *plane_index = best_plane_index;

    return hit_primitive;
}

float const water_physics_calculate_sphere_t(real_point3d const * center, float radius, plane3d const * plane, float * surface_distance)
{
    *surface_distance = 0.0f;
    vector_intersect_plane3d(center, global_up3d, plane, surface_distance);

    float t = !realcmp(radius, 0.0f) ? 0.5f * (1.0f + *surface_distance / radius) : 1.0f;
    return real_pin_0_1(t);
}

bool compare_underwater_hit_data(void const * a, void const * b, void const * context)
{
    instance_hit_info const * hit_a = static_cast<instance_hit_info const *>(a);
    instance_hit_info const * info_b = static_cast<instance_hit_info const *>(b);
    long result = 0;

    if (hit_a->t < info_b->t)
    {
        result = -1;
    }
    if (hit_a->t > info_b->t)
    {
        result = 1;
    }

    return result > 0;
}

bool water_physics_test_vector(real_point3d const * position, vector3d const * vector, bool thin, s_water_physics_test_vector_result * result)
{
    bool hit = false;
    bool inside_water = false;
    s_static_array<instance_hit_info, k_maximum_water_instance_hits> hit_infos;
    long hit_count = 0;
    long starts_inside_count = 0;

    result->t = 1.0f;

    for (long structure_design_index = global_structure_design_first_active_index_get(); (!inside_water || thin) && structure_design_index != NONE; structure_design_index = global_structure_design_next_active_index_get(structure_design_index))
    {
        s_structure_design const * structure_design = global_structure_design_get(global_scenario_get(), structure_design_index);
        s_structure_design_physics const * physics = &structure_design->physics;

        if (physics->water_mopp_code.count != 0)
        {
            hkpMoppRayVirtualMachine ray_machine;
            hkpMoppCode const * mopp_code = havok_mopp_code_definitions_get_mopp_code(&physics->water_mopp_code, 0);
            hkInplaceArray<hkpMoppPrimitiveInfo, k_maximum_water_mopp_hits> hits(0);
            hkVector4 havok_start;
            hkVector4 havok_end_position;
            real_point3d end_position;

            point_from_line3d(position, vector, 1.0f, &end_position);
            hkVector4_from_real_point3d(&havok_end_position, &end_position);
            hkVector4_from_real_point3d(&havok_start, position);
            havok_prepare_fpu_for_update();
            ray_machine.queryRay(mopp_code, havok_start, havok_end_position, 0.0f, &hits);
            havok_restore_fpu_from_update();

            for (long hit_index = 0; (!inside_water || thin) && hit_index < hits.getSize(); hit_index++)
            {
                long water_instance_index = hits[hit_index].ID;
                s_structure_physics_water_instance const * instance = static_cast<s_structure_physics_water_instance const *>(tag_block_get_element_with_size(&physics->water_instances, water_instance_index, sizeof(s_structure_physics_water_instance)));
                long behind_plane_count = 0;
                bool hit_instance = false;
                float entry_t = 0.0f;
                float behind_instance_t = 1.0f;
                long hit_plane_index = NONE;
                long exit_plane_index = NONE;
                plane3d entry_plane;
                real_point3d hit_point;

                for (long plane_index = 0; plane_index < instance->planes.count; plane_index++)
                {
                    plane3d const * plane = static_cast<plane3d const *>(tag_block_get_element_with_size(&instance->planes, plane_index, sizeof(plane3d)));
                    float distance = plane3d_distance_to_point(plane, position);
                    float t = 0.0f;

                    vector_intersect_plane3d(position, vector, plane, &t);

                    if (distance > -k_valid_real_epsilon)
                    {
                        if (t > entry_t)
                        {
                            entry_t = t;
                            entry_plane = *plane;
                            point_from_line3d(position, vector, t, &hit_point);
                            hit_plane_index = plane_index;
                            hit_instance = true;
                        }
                        else if (t <= 0.0f)
                        {
                            hit_instance = false;
                            break;
                        }
                    }
                    else
                    {
                        if (t > 0.0f && t < behind_instance_t)
                        {
                            behind_instance_t = behind_instance_t > t ? t : behind_instance_t;
                            exit_plane_index = plane_index;
                        }
                        behind_plane_count++;
                    }
                }

                if (behind_plane_count == instance->planes.count)
                {
                    result->structure_design_index = structure_design_index;
                    result->water_instance_index = water_instance_index;
                    result->t = 0.0f;
                    result->plane.n = *global_up3d;
                    result->plane.d = position->z;
                    result->position = *position;
                    result->material_type = scenario_get_game_globals()->global_water_material_type;
                    result->effect_parameters.water_interaction_velocity = *global_zero_vector3d;
                    result->effect_parameters.water_velocity = instance->water_velocity;
                    inside_water = true;
                    result->starts_inside = inside_water;
                    hit = true;
                    starts_inside_count++;
                }
                else if (hit_instance && entry_t <= 1.0f && entry_t < result->t && behind_instance_t >= entry_t)
                {
                    result->structure_design_index = structure_design_index;
                    result->water_instance_index = water_instance_index;
                    result->t = entry_t;
                    result->position = hit_point;
                    result->plane = entry_plane;
                    result->material_type = scenario_get_game_globals()->global_water_material_type;
                    result->effect_parameters.water_interaction_velocity = *global_zero_vector3d;
                    result->effect_parameters.water_velocity = instance->water_velocity;
                    result->starts_inside = false;
                    hit = true;
                }

                if (hit_plane_index != NONE)
                {
                    hit_infos[hit_count].structure_design_index = structure_design_index;
                    hit_infos[hit_count].water_instance_index = water_instance_index;
                    hit_infos[hit_count].plane_index = hit_plane_index;
                    hit_infos[hit_count].entering = true;
                    hit_infos[hit_count].t = entry_t;
                    hit_count++;
                }

                if (exit_plane_index != NONE)
                {
                    hit_infos[hit_count].structure_design_index = structure_design_index;
                    hit_infos[hit_count].water_instance_index = water_instance_index;
                    hit_infos[hit_count].plane_index = exit_plane_index;
                    hit_infos[hit_count].entering = false;
                    hit_infos[hit_count].t = behind_instance_t;
                    hit_count++;
                }
            }
        }
    }

    if (inside_water && thin)
    {
        assert_tag_debug_untracked_jul_11_2011(873, starts_inside_count>0);

        if (hit_count == 0)
        {
            hit = false;
        }
        else
        {
            hit_infos.sort_range(hit_count, compare_underwater_hit_data, NULL);

            long hit_info_index = 0;
            while (hit_info_index < hit_count)
            {
                if (hit_infos[hit_info_index].entering)
                {
                    starts_inside_count++;
                }
                else
                {
                    starts_inside_count--;
                }

                if (starts_inside_count <= 0)
                {
                    break;
                }

                hit_info_index++;
            }

            if (hit_info_index != hit_count)
            {
                s_structure_design const * structure_design = global_structure_design_get(global_scenario_get(), hit_infos[hit_info_index].structure_design_index);
                s_structure_design_physics const * physics = &structure_design->physics;
                long exit_instance_index = hit_infos[hit_info_index].water_instance_index;
                s_structure_physics_water_instance const * instance = static_cast<s_structure_physics_water_instance const *>(tag_block_get_element_with_size(&physics->water_instances, exit_instance_index, sizeof(s_structure_physics_water_instance)));
                plane3d const * plane = static_cast<plane3d const *>(tag_block_get_element_with_size(&instance->planes, hit_infos[hit_info_index].plane_index, sizeof(plane3d)));
                real_point3d hit_position;

                point_from_line3d(position, vector, hit_infos[hit_info_index].t, &hit_position);
                result->structure_design_index = hit_infos[hit_info_index].structure_design_index;
                result->water_instance_index = exit_instance_index;
                result->t = hit_infos[hit_info_index].t;
                result->plane = *plane;
                scale_vector3d(&result->plane.n, -1.0f, &result->plane.n);
                result->position = hit_position;
                result->material_type = scenario_get_game_globals()->global_air_material_type;
                result->effect_parameters.water_interaction_velocity = *global_zero_vector3d;
                result->effect_parameters.water_velocity = instance->water_velocity;
                inside_water = true;
                result->starts_inside = inside_water;
                hit = true;
            }
        }
    }

    return hit;
}

bool water_physics_test_vector_solid(real_point3d const * position, vector3d const * vector, s_water_physics_test_vector_result * result)
{
    return water_physics_test_vector(position, vector, false, result);
}

bool water_physics_test_vector_thin(real_point3d const * position, vector3d const * vector, s_water_physics_test_vector_result * result)
{
    return water_physics_test_vector(position, vector, true, result);
}

float water_physics_calculate_water_depth_scale_at_position(real_point3d const * position)
{
    s_water_physics_test_sphere_result result;
    float depth_scale = 0.0f;

    if (water_physics_test_sphere(true, position, 0.0f, &result))
    {
        depth_scale = result.surface_distance / k_maximum_surface_distance;
        depth_scale = PIN(depth_scale, 0.0f, 1.0f);
    }

    return depth_scale;
}

void water_physics_get_object_test_bounding_sphere(long object_index, real_point3d * center, float * radius)
{
    float maximum_radius = 0.5f;

    object_get_bounding_sphere(object_index, center, radius);
    if (*radius > maximum_radius)
    {
        float radius_difference = *radius - maximum_radius;
        center->z -= radius_difference;
        *radius = maximum_radius;
    }
}

bool water_physics_update_internal(long object_index)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(NONE)));
    ::object_definition const * object_definition = static_cast<::object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    s_water_physics_model water_physics_model;
    s_water_effects_state * water_effects = water_effects_get(object_index);
    bool in_water = false;
    real_point3d bounding_sphere_center;
    float test_radius;

    if (water_effects != NULL)
    {
        water_effects->hull_surfaces.clear();
    }

    water_physics_get_object_test_bounding_sphere(object_index, &bounding_sphere_center, &test_radius);
    object->object.physics_flags.set(_object_physics_in_water_bit, false);

    if (water_physics_model_new(object_index, &water_physics_model))
    {
        c_havok_component * havok_component = get_havok_component(object->object.havok_component_index);
        long const sweetener_size = PIN(object_definition->object.sweetener_size, 0, k_sweetener_size_count - 1);
        bool totally_submerged = true;
        float fastest_speed = 0.0f;
        real_point3d effect_point;
        vector3d water_surface_normal;
        c_global_material_type water_material_type;
        s_water_physics_effect_parameters water_effect_parameters;
        long serialized_sphere_index = 0;
        bool resting = object->object.physics_flags.test(_object_physics_at_rest_bit);
        bool biped_dead = object->object.damage_flags.test(_object_dead_bit);
        bool const is_biped = TEST_BIT(_object_type_mask_biped, object_get_type(object_index)) != 0;
        bool alive_biped = !biped_dead && is_biped ? true : false;
        float sphere_volume_constant = 4.0f / 3.0f;
        long water_ripple_definition_index = NONE;
        s_water_physics_drag_properties const * properties = NULL;
        vector3d world_velocity;
        vector3d starting_angular_velocity;

        object_get_localized_velocities(object_index, &world_velocity, &starting_angular_velocity, NULL, NULL);

        for (long rigid_body_index = 0; rigid_body_index < water_physics_model.rigid_bodies.count(); rigid_body_index++)
        {
            vector3d total_force = *global_zero_vector3d;
            vector3d total_torque = *global_zero_vector3d;

            if (havok_component->get_rigid_body_is_dynamic(rigid_body_index))
            {
                s_water_physics_model::s_rigid_body * water_rigid_body = water_physics_model.rigid_bodies.get(rigid_body_index);

                if (water_rigid_body->spheres.count() != 0)
                {
                    float total_volume = 0.0f;
                    long body_density_type = water_rigid_body->water_density_type;
                    bool can_float = !alive_biped && IN_RANGE_INCLUSIVE(body_density_type, _water_density_type_super_floater, _water_density_type_super_sinker);
                    real_point3d mass_center;
                    real_matrix4x3 world_matrix;

                    havok_component->get_rigid_body_center_of_mass(rigid_body_index, &mass_center);
                    havok_component->get_rigid_body_transform(rigid_body_index, &world_matrix);

                    for (long volume_sphere_index = 0; volume_sphere_index < water_rigid_body->spheres.count(); volume_sphere_index++)
                    {
                        s_water_physics_model::s_sphere const * volume_sphere = water_rigid_body->spheres.get(volume_sphere_index);
                        total_volume += sphere_volume_constant * k_pi * volume_sphere->radius * volume_sphere->radius * volume_sphere->radius;
                        float sphere_speed = get_clamped_rigid_body_speed(havok_component, rigid_body_index, &volume_sphere->position);
                        fastest_speed = real_max(fastest_speed, sphere_speed);
                    }

                    if (total_volume > k_real_epsilon)
                    {
                        for (long sphere_index = 0; sphere_index < water_rigid_body->spheres.count(); sphere_index++, serialized_sphere_index++)
                        {
                            s_water_physics_model::s_sphere const * sphere = water_rigid_body->spheres.get(sphere_index);
                            s_water_physics_test_sphere_result result;
                            s_global_material_definition const * material;
                            real_point3d sphere_position;

                            matrix4x3_transform_point(&world_matrix, &sphere->position, &sphere_position);

                            if (water_physics_test_sphere(&sphere_position, sphere->radius, object->object.water_physics_cache_index, &result)
                                && (material = result.material_type.get_material(scenario_get_game_globals())) != NULL)
                            {
                                {
                                    float mass = havok_component->get_rigid_body_mass(rigid_body_index);
                                    float density = 1000.0f * k_water_density;
                                    long water_density_type = water_rigid_body->water_density_type;
                                    vector3d velocity;

                                    if (properties == NULL)
                                    {
                                        properties = water_physics_find_drag_properties(object_index, material);
                                    }

                                    if (can_float)
                                    {
                                        assert_tag_debug_untracked_jul_11_2011(1251, VALID_INDEX(water_density_type, NUMBEROF(material->physics_properties.water_densities)));
                                        density = material->physics_properties.water_densities[water_density_type] * k_water_density;
                                    }

                                    if (can_float
                                        && properties != NULL
                                        && !object->object.physics_flags.test(_object_physics_at_rest_bit)
                                        && mass > k_valid_real_epsilon
                                        && density > k_valid_real_epsilon
                                        && !resting)
                                    {
                                        float sphere_volume = sphere_volume_constant * k_pi * sphere->radius * sphere->radius * sphere->radius;
                                        float volume_fraction = sphere_volume / total_volume;
                                        float displaced_volume = sphere_volume * result.underwater_t;
                                        float buoyant_volume = volume_fraction * mass / density;
                                        float water_mass = k_water_density * buoyant_volume;
                                        float scale = result.underwater_t * game_tick_length() * global_gravity_get(object_get_location(object_index)) * water_mass / mass;
                                        vector3d acceleration;

                                        scale_vector3d(global_up3d, scale, &acceleration);
                                        havok_component->rigid_body_apply_acceleration_at_point(rigid_body_index, &sphere_position, &acceleration, 1.0f);
                                    }

                                    havok_component->get_rigid_body_linear_velocity_at_point(rigid_body_index, &velocity, &sphere_position);

                                    if (properties != NULL && normalize3d(&velocity) != 0.0f)
                                    {
                                        s_water_physics_hull_surface_definition surface_definition;
                                        s_water_physics_drag_results drag_result;
                                        s_water_physics_model::s_hull_surface hull_surface;
                                        vector3d left;

                                        memset(&drag_result, 0, sizeof(drag_result));
                                        memset(&surface_definition, 0, sizeof(surface_definition));
                                        surface_definition.marker_name = 0;
                                        surface_definition.radius = sphere->radius;
                                        generate_up_vector3d(&velocity, &left);
                                        matrix4x3_from_point_and_nonaxial_forward_and_left(&hull_surface.matrix, &sphere_position, &velocity, &left);
                                        hull_surface.rigid_body_index = rigid_body_index;
                                        hull_surface.definition = &surface_definition;
                                        hull_surface.drag_properties = properties;
                                        water_physics_compute_drag(&sphere_position, &velocity, &mass_center, &world_velocity, &starting_angular_velocity, surface_definition.radius, result.underwater_t, &result.surface_plane.n, &result.water_velocity, &properties->pressure, &properties->suction, false, &drag_result);

                                        if (drag_result.submerged_fraction != 0.0f)
                                        {
                                            add_vectors3d(&total_force, &drag_result.force, &total_force);
                                            add_vectors3d(&total_torque, &drag_result.torque, &total_torque);

                                            if (!object->object.physics_flags.test(_object_physics_at_rest_bit) && can_float)
                                            {
                                                water_physics_apply_total_forces(object_index, rigid_body_index, &hull_surface, result.underwater_t, &total_force, &total_torque);
                                            }

                                            if (debug_objects
                                                && (debug_objects_vehicle_effects
                                                    || debug_objects_vehicle_physics && !hull_surface.definition->flags.test(s_water_physics_hull_surface_definition::_hull_surface_effects_only_bit)))
                                            {
                                                render_debug_hull_surface(&hull_surface.matrix.position, &hull_surface.matrix.forward, hull_surface.definition->radius, drag_result.submerged_fraction, drag_result.force_fraction, &drag_result.center, &drag_result.force, &drag_result.torque);
                                            }
                                        }
                                    }
                                }

                                {
                                    float ripple_speed = get_clamped_rigid_body_speed(havok_component, rigid_body_index, &sphere->position);
                                    vector3d normal_velocity;
                                    vector3d tangent_velocity;
                                    real_point3d surface_point;

                                    scale_vector3d(&result.plane.n, dot_product3d(&result.plane.n, &world_velocity), &normal_velocity);
                                    subtract_vectors3d(&world_velocity, &normal_velocity, &tangent_velocity);
                                    float distance = plane3d_distance_to_point(&result.plane, &sphere_position);
                                    point_from_line3d(&sphere_position, &result.plane.n, -distance, &surface_point);
                                    float depth = sphere->radius - distance;

                                    if (!in_water)
                                    {
                                        s_material_effects_result effects_result;

                                        water_surface_normal = result.plane.n;
                                        effect_point = surface_point;
                                        water_material_type = result.material_type;
                                        water_effect_parameters.water_interaction_velocity = tangent_velocity;
                                        water_effect_parameters.water_velocity = result.water_velocity;
                                        in_water = true;
                                        object->object.physics_flags.set(_object_physics_in_water_bit, true);
                                        material_effect_find_effects(false, &surface_point, NONE, k_global_material_type_invalid, water_material_type, false, get_collision_material_effect_type_from_sweetener_size(sweetener_size), static_cast<e_sweetener_size>(sweetener_size), &effects_result);
                                        water_ripple_definition_index = effects_result.water_ripple_index;
                                    }

                                    if (water_ripple_definition_index != NONE
                                        && water_physics_model_sphere_should_create_ripple(&water_physics_model, object_index, depth, ripple_speed, serialized_sphere_index, water_physics_model.total_sphere_count)
                                        && active_user_close_to_point_not_deterministic(&surface_point, water_physics_get_water_ripple_interaction_max_distance(water_ripple_definition_index), _adjust_for_fov_scale_no))
                                    {
                                        float interaction_speed = magnitude_squared3d(&tangent_velocity) + magnitude_squared3d(&result.water_velocity);

                                        if (interaction_speed > 0.01f)
                                        {
                                            c_water_renderer::game_interation_event_add(water_ripple_definition_index, &surface_point, &tangent_velocity, &result.water_velocity);
                                        }
                                    }

                                    if (result.underwater_t < 1.0f)
                                    {
                                        totally_submerged = false;
                                    }
                                }
                            }
                            else
                            {
                                totally_submerged = false;
                            }
                        }
                    }
                }
            }
        }

        if (in_water)
        {
            if (game_ticks_to_seconds(static_cast<float>(-object->object.water_ticks)) > k_minimum_water_effect_period)
            {
                float effect_scale = magnitude3d(&object->object.linear_velocity) / k_full_scale_effect_velocity;
                effect_scale = PIN(effect_scale, 0.0f, 1.0f);
                material_effect_new(object_definition->object.material_effects.index, object_index, get_collision_material_effect_type_from_sweetener_size(sweetener_size), static_cast<e_sweetener_size>(PIN(object_definition->object.sweetener_size, 0, k_sweetener_size_count - 1)), water_material_type, false, &effect_point, &water_surface_normal, &water_surface_normal, reinterpret_cast<s_location const *>(object->object.location), effect_scale, &water_effect_parameters, NULL);
            }

            object->object.water_ticks = static_cast<short>(PIN(object->object.water_ticks, 0, SHRT_MAX - 1) + 1);

            {
                c_impact::s_contact_description contact_description;
                real_point3d center_of_mass;
                long index;

                object_get_center_of_mass(object_index, &center_of_mass);
                c_impact::initialize_contact_description(&contact_description, c_impact::_type_water, false, object_index, 0, water_physics_model.material_type, NONE, NONE, water_material_type, &center_of_mass, global_up3d, NONE, NULL);

                if ((index = havok_component->find_impact_which_includes_contact(&contact_description, false)) == NONE)
                {
                    c_impact::e_states state = c_impact::_state_active;
                    float score = c_impact::calculate_score(&contact_description.position, c_impact::_state_active);

                    if (havok_component->make_space_for_new_impact(score, contact_description.object_index_b))
                    {
                        index = impact_new(&contact_description, c_impact::_state_active);
                        havok_component->add_impact(index);
                        static_cast<c_impact *>(datum_get(g_impact_data, index))->add_reference(index);
                    }
                }
            }

            for (long i = 0; i < havok_component->get_impact_count(); i++)
            {
                long impact_datum_index = havok_component->get_impact_datum_index(i);
                c_impact * impact = static_cast<c_impact *>(datum_get(g_impact_data, impact_datum_index));

                if (impact->get_type() == c_impact::_type_water && impact->get_reference_count() != 0)
                {
                    float impact_scale = fastest_speed / k_maximum_water_scale_velocity;
                    impact_scale = PIN(impact_scale, k_valid_real_epsilon, 1.0f);
                    impact->update_water_impact(impact_datum_index, impact_scale, totally_submerged);
                }
            }
        }
        else
        {
            for (long j = 0; j < havok_component->get_impact_count(); j++)
            {
                long datum_index = havok_component->get_impact_datum_index(j);
                c_impact * old_impact = static_cast<c_impact *>(datum_get(g_impact_data, datum_index));

                if (old_impact->get_type() == c_impact::_type_water && old_impact->get_reference_count() != 0)
                {
                    old_impact->remove_reference(datum_index, false);
                }
            }

            object->object.water_ticks = static_cast<short>(PIN(object->object.water_ticks, -SHRT_MAX, 0) - 1);
        }
    }

    return in_water;
}

void water_physics_object_float_reset(long object_index)
{
}

float get_clamped_rigid_body_speed(c_havok_component const * havok_component, long rigid_body_index, real_point3d const * point)
{
    vector3d velocity;

    havok_component->get_rigid_body_linear_velocity_at_point(rigid_body_index, &velocity, point);
    for (long i = 0; i < 3; i++)
    {
        velocity.n[i] = real_pin(velocity.n[i], -1000.0f, 1000.0f);
    }

    return normalize3d(&velocity);
}

void set_rigid_body_water_density_type(long object_index, long rigid_body_index, s_water_physics_model * water_physics_model)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(NONE)));
    ::object_definition const * object_definition = static_cast<::object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    s_water_physics_model::s_rigid_body * water_rigid_body = water_physics_model->rigid_bodies.get(rigid_body_index);
    bool is_sinking = object->object.water_ticks > game_seconds_to_ticks_round(k_sinking_time_seconds) ? true : false;

    if (is_sinking)
    {
        water_rigid_body->water_density_type = _water_density_type_sinker;
    }
    else
    {
        water_rigid_body->water_density_type = object_definition->object.water_density_type;
        if (water_rigid_body->water_density_type == _water_density_type_default)
        {
            switch (water_physics_object_material_physics_drag_class_get(object_index))
            {
            case _material_physics_drag_unit:
                water_rigid_body->water_density_type = _water_density_type_super_sinker;
                break;
            default:
                water_rigid_body->water_density_type = _water_density_type_floater;
                break;
            }
        }
    }
}

e_material_physics_drag_class water_physics_object_material_physics_drag_class_get(long object_index)
{
    object_header_datum const * object_header = static_cast<object_header_datum const *>(datum_get(object_header_data, object_index));
    object_datum const * object = object_header->datum;
    e_material_physics_drag_class result = _material_physics_drag_default;

    if (TEST_BIT(_object_type_mask_unit, object_header->type))
    {
        if (object->object.damage_flags.test(_object_dead_bit) && TEST_BIT(_object_type_mask_biped, object_header->type))
        {
            if (motor_system_relaxation_state(object_index) == 0)
            {
                result = _material_physics_drag_unit;
            }
        }
        else
        {
            result = _material_physics_drag_unit;
        }
    }

    return result;
}

s_water_physics_drag_properties const * water_physics_find_drag_properties(long object_index, s_global_material_definition const * material)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(NONE)));
    ::object_definition const * object_definition = static_cast<::object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    s_water_physics_drag_properties const * drag_properties = NULL;

    for (long override_block_index = 0; drag_properties == NULL && override_block_index < object_definition->object.water_physics_hull_surfaces.count; override_block_index++)
    {
        s_water_physics_hull_surface_definition const * material_override = static_cast<s_water_physics_hull_surface_definition const *>(tag_block_get_element_with_size(&object_definition->object.water_physics_hull_surfaces, override_block_index, sizeof(s_water_physics_hull_surface_definition)));

        for (long override_index = 0; override_index < material_override->drag_overrides.count; override_index++)
        {
            s_water_physics_drag_override const * drag_override = static_cast<s_water_physics_drag_override const *>(tag_block_get_element_with_size(&material_override->drag_overrides, override_index, sizeof(s_water_physics_drag_override)));

            if (drag_override->material_name == material->name)
            {
                drag_properties = &drag_override->drag_properties;
                break;
            }
        }
    }

    if (drag_properties == NULL && material != NULL && material->physics_properties.water_drag_properties.index != NONE)
    {
        s_material_water_drag_override const * object_type_override = static_cast<s_material_water_drag_override const *>(tag_block_get_element_with_size(&material->physics_properties.water_drag_overrides, object_get_type(object_index), sizeof(s_material_water_drag_override)));

        if (object_type_override->drag_properties.index != NONE)
        {
            drag_properties = static_cast<s_water_physics_drag_properties const *>(tag_get(WATER_PHYSICS_DRAG_PROPERTIES_TAG, object_type_override->drag_properties.index));
        }

        if (drag_properties == NULL)
        {
            drag_properties = static_cast<s_water_physics_drag_properties const *>(tag_get(WATER_PHYSICS_DRAG_PROPERTIES_TAG, material->physics_properties.water_drag_properties.index));
        }
    }

    return drag_properties;
}

bool water_physics_model_sphere_should_create_ripple(s_water_physics_model const * model, long object_index, float depth, float velocity, long serialized_sphere_index, long sphere_count)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(NONE)));
    ::object_definition const * object_definition = static_cast<::object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    long const sweetener_size = PIN(object_definition->object.sweetener_size, 0, k_sweetener_size_count - 1);
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(1805, sphere_count!=0);

    if (depth < k_maximum_ripple_depth[sweetener_size] && model->total_sphere_count > 0)
    {
        float velocity_limit = k_maximum_ripples_velocity[sweetener_size];
        float velocity_t = PIN(velocity / velocity_limit, 0.0f, 1.0f);
        float fast_ripple_rate = k_maximum_ripples_per_second[sweetener_size] / model->total_sphere_count;
        float slow_ripples_per_second = k_minimum_ripples_per_second[sweetener_size] / model->total_sphere_count;
        float ripples_per_second = velocity_t * fast_ripple_rate + (1.0f - velocity_t) * slow_ripples_per_second;
        float ripples_per_tick = ripples_per_second * game_tick_length();

        if (ripples_per_tick > k_valid_real_epsilon)
        {
            float ticks_per_ripple = 1.0f / ripples_per_tick / sphere_count;
            long tick_period = static_cast<long>(ticks_per_ripple + 0.5f);
            long ticks_per_sphere = static_cast<long>(ticks_per_ripple / sphere_count + 0.5f);

            ticks_per_sphere = MAX(ticks_per_sphere, 1);
            result = tick_period == 0 || (game_time_get() + ticks_per_sphere * serialized_sphere_index + object_index) % tick_period == 0;
        }
    }

    return result;
}

float water_physics_get_water_ripple_interaction_max_distance(long ripple_index)
{
    float distance = k_water_ripple_interaction_distance_maximum;
    s_water_ripple_definition const * ripple_definition = static_cast<s_water_ripple_definition const *>(tag_get(WATER_RIPPLE_DEFINITION_TAG, ripple_index));

    if (ripple_definition != NULL && ripple_definition->maximum_visibility_distance > 0.0f)
    {
        distance = ripple_definition->maximum_visibility_distance;
    }

    return distance;
}

void create_rigid_body_spheres(long object_index, long rigid_body_index, s_water_physics_model * water_physics_model)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(NONE)));
    ::object_definition const * object_definition = static_cast<::object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    c_havok_component * havok_component = get_havok_component(object->object.havok_component_index);
    s_water_physics_model::s_rigid_body * water_rigid_body = water_physics_model->rigid_bodies.get(rigid_body_index);
    real_rectangle3d bounds;

    if (havok_component->calculate_local_space_physics_bounding_box(rigid_body_index, &bounds))
    {
        long minimum_dimension_index = 0;
        float smallest_dimension = k_real_max;
        float largest_dimension_length = k_real_min;

        if (havok_component->is_physics_model_havok_component())
        {
            s_model_definition const * model_definition = static_cast<s_model_definition const *>(tag_get('hlmt', object_definition->object.model.index));
            s_physics_model_definition const * physics_model_definition = static_cast<s_physics_model_definition const *>(tag_get(k_physics_model_definition_tag, model_definition->physics_model.index));

            if (havok_component->get_physics_model_rigid_body_index_count(rigid_body_index) > 0)
            {
                long physics_model_rigid_body_index = havok_component->get_physics_model_rigid_body_index(rigid_body_index, 0);

                if (physics_model_rigid_body_index != NONE)
                {
                    s_physics_model_rigid_body const * physics_model_rigid_body = static_cast<s_physics_model_rigid_body const *>(tag_block_get_element_with_size(&physics_model_definition->rigid_bodies, physics_model_rigid_body_index, sizeof(s_physics_model_rigid_body)));

                    if (TEST_BIT(physics_model_rigid_body->runtime_flags, _physics_model_rigid_body_override_water_bounds_bit))
                    {
                        bounds = physics_model_rigid_body->water_physics_bounds;
                    }
                }
            }
        }

        for (long dimension_index = 0; dimension_index < 3; dimension_index++)
        {
            float dimension_length = bounds.m[dimension_index][1] - bounds.m[dimension_index][0];

            if (dimension_length < smallest_dimension)
            {
                minimum_dimension_index = dimension_index;
                smallest_dimension = dimension_length;
            }
            largest_dimension_length = MAX(dimension_length, largest_dimension_length);
        }

        float body_radius = 0.5f * smallest_dimension;
        long first_axis = (minimum_dimension_index + 1) % 3;
        long second_index = (minimum_dimension_index + 2) % 3;
        float first_dimension_length = bounds.m[first_axis][1] - bounds.m[first_axis][0];
        float second_dimension = bounds.m[second_index][1] - bounds.m[second_index][0];
        real_point3d center;

        rectangle3d_center(&bounds, &center);

        long sphere_index = 0;
        if (havok_component->is_physics_model_havok_component()
            && !havok_component->get_rigid_body_has_infinite_inertia_tensor(rigid_body_index)
            && largest_dimension_length > k_simple_water_physics_model_dimension
            && largest_dimension_length - smallest_dimension < smallest_dimension)
        {
            long const length_count = object_is_boat(object_index) ? 5 : 2;
            long const width_count = 2;

            water_rigid_body->spheres.resize(length_count * width_count);
            water_physics_model->total_sphere_count += length_count * width_count;

            for (long a = 0; a < length_count; a++)
            {
                float a_factor = -1.0f + 2.0f * (static_cast<float>(a) / static_cast<float>(length_count - 1));

                for (long b = 0; b < width_count; b++)
                {
                    s_water_physics_model::s_sphere * sphere = water_rigid_body->spheres.get(sphere_index++);
                    float b_factor = -1.0f + 2.0f * (static_cast<float>(b) / static_cast<float>(width_count - 1));

                    sphere->position.n[minimum_dimension_index] = center.n[minimum_dimension_index];
                    sphere->position.n[first_axis] = center.n[first_axis] + a_factor * (0.5f * first_dimension_length - body_radius);
                    sphere->position.n[second_index] = center.n[second_index] + b_factor * (0.5f * second_dimension - body_radius);
                    sphere->radius = body_radius;
                }
            }
        }
        else
        {
            static float const k_one_third = 1.0f / 3.0f;
            float average_dimension = k_one_third * (largest_dimension_length + first_dimension_length + second_dimension);

            water_rigid_body->spheres.resize(1);
            water_physics_model->total_sphere_count++;

            s_water_physics_model::s_sphere * single_sphere = water_rigid_body->spheres.get(sphere_index++);
            single_sphere->position = center;
            single_sphere->radius = average_dimension * 0.5f;

            if (TEST_BIT(_object_type_mask_biped | FLAG(_object_type_creature), object_get_type(object_index)))
            {
                single_sphere->radius = smallest_dimension * 0.5f;
                single_sphere->position.z = single_sphere->position.z - 0.5f * (bounds.z1 - bounds.z0) + 0.5f * smallest_dimension;
            }
        }

        assert_tag_debug_untracked_jul_11_2011(1960, sphere_index==water_rigid_body->spheres.count());
    }
    else
    {
        water_rigid_body->spheres.resize(0);
    }
}

bool object_is_boat(long object_index)
{
    return TEST_BIT(_object_type_mask_vehicle, object_get_type(object_index)) && vehicle_get_type(object_index) == _vehicle_type_boat;
}

void water_physics_compute_drag(real_point3d const * position, vector3d const * forward, real_point3d const * center_of_mass, vector3d const * linear_velocity, vector3d const * angular_velocity, float radius, float underwater_t, vector3d const * water_normal, vector3d const * water_velocity, s_physics_force_function const * pressure, s_physics_force_function const * suction, bool apply_at_position, s_water_physics_drag_results * results)
{
    assert_tag_debug_untracked_jul_11_2011(2224, results);

    results->force = *global_zero_vector3d;
    results->torque = *global_zero_vector3d;

    vector3d up = *global_up3d;
    float fraction = 0.0f;
    vector3d left;

    cross_product3d(water_normal, forward, &left);
    if (normalize3d(&left) != 0.0f)
    {
        cross_product3d(forward, &left, &up);
        float dot = dot_product3d(&up, water_normal);

        assert_tag_debug_untracked_jul_11_2011(2243, dot>=0.0f);
        if (dot > k_real_epsilon)
        {
            fraction = 2.0f * (underwater_t - 0.5f) / dot;
            fraction = 0.5f * (fraction + 1.0f);
            fraction = PIN(fraction, 0.0f, 1.0f);
        }
    }
    else
    {
        fraction = underwater_t >= 0.5f ? 1.0f : 0.0f;
    }

    if (fraction != 0.0f)
    {
        float surface_area = (radius * 2.0f) * (radius * 2.0f);
        float surface_offset = 2.0f * (fraction - 0.5f);
        real_point3d force_point;
        vector3d position_offset;
        vector3d force_lever;
        vector3d total_velocity;
        vector3d relative_velocity;

        point_from_line3d(position, &up, surface_offset * radius, &force_point);
        vector_from_points3d(center_of_mass, position, &position_offset);
        vector_from_points3d(center_of_mass, &force_point, &force_lever);
        cross_product3d(angular_velocity, &force_lever, &total_velocity);
        add_vectors3d(&total_velocity, linear_velocity, &total_velocity);
        scale_vector3d(&total_velocity, -1.0f, &relative_velocity);
        add_vectors3d(&relative_velocity, water_velocity, &relative_velocity);

        float forward_speed = dot_product3d(&relative_velocity, forward);
        s_physics_force_function const * active_function = forward_speed < 0.0f ? pressure : suction;
        float sign = static_cast<float>(forward_speed != 0.0f ? (forward_speed < 0.0f ? -1 : 1) : 0);
        float function_input = active_function->maximum_velocity > k_real_epsilon ? fabs(forward_speed / active_function->maximum_velocity) : 0.0f;
        float force_magnitude = fraction * surface_area * sign * active_function->velocity_to_pressure.evaluate_scalar(function_input, 0.0f);

        scale_vector3d(forward, force_magnitude, &results->force);
        if (apply_at_position)
        {
            cross_product3d(&position_offset, &results->force, &results->torque);
        }
        else
        {
            cross_product3d(&force_lever, &results->force, &results->torque);
        }

        results->submerged_fraction = fraction;
        results->center = force_point;
        results->velocity_fraction = sign * PIN(function_input, 0.0f, 1.0f);
        point_from_line3d(position, &up, surface_offset * radius, &results->surface_point);

        float maximum_force = surface_area * active_function->velocity_to_pressure.evaluate_scalar(1.0f, 0.0f);
        results->force_fraction = maximum_force > 0.0f ? force_magnitude / maximum_force : 0.0f;

        if (debug_objects && debug_objects_vehicle_physics && fraction > 0.0f && fraction < 1.0f)
        {
            render_debug_vector(false, position, &up, radius, global_real_argb_blue);
        }
    }
}

void water_physics_apply_total_forces(long object_index, long rigid_body_index, s_water_physics_model::s_hull_surface const * surface, float underwater_t, vector3d const * total_force, vector3d const * total_torque)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(NONE)));
    c_havok_component * havok_component = get_havok_component(object->object.havok_component_index);
    float dt = game_tick_length();
    vector3d total_linear_velocity;
    vector3d angular_velocity;
    vector3d linear_reference_velocity;
    vector3d local_angular_velocity;
    vector3d translational_acceleration;
    vector3d angular_acceleration;

    object_get_localized_velocities(object_index, &total_linear_velocity, &angular_velocity, &linear_reference_velocity, &local_angular_velocity);

    {
        float mass = havok_component->get_rigid_body_mass(rigid_body_index);
        real_matrix4x3 world_matrix;
        matrix3x3 inverse_inertia;
        matrix3x3 rotation;

        assert_tag_debug_untracked_jul_11_2011(2397, mass>0.0f);

        scale_vector3d(total_force, 1.0f / mass, &translational_acceleration);
        object_get_world_matrix(object_index, &world_matrix);
        havok_component->get_rigid_body_inverse_inertia_tensor(rigid_body_index, &inverse_inertia);
        rotation = world_matrix.matrix3x3;
        matrix3x3_multiply(&rotation, &inverse_inertia, &inverse_inertia);
        matrix3x3_multiply(&inverse_inertia, matrix3x3_transpose(&rotation, &rotation), &inverse_inertia);
        matrix3x3_transform_vector(&inverse_inertia, total_torque, &angular_acceleration);
    }

    if (debug_objects && debug_objects_vehicle_physics)
    {
        vector3d scaled_acceleration;
        real_point3d origin;

        scale_vector3d(&translational_acceleration, dt, &scaled_acceleration);
        object_get_origin(object_index, &origin);
        render_debug_vector(false, &origin, &total_linear_velocity, magnitude3d(&total_linear_velocity), global_real_argb_yellow);
        render_debug_vector(false, &origin, &scaled_acceleration, magnitude3d(&scaled_acceleration), global_real_argb_red);
    }

    vassert_tag_debug_untracked_jul_11_2011(2436, valid_real_vector3d(&translational_acceleration), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "&translational_acceleration", translational_acceleration.i, translational_acceleration.j, translational_acceleration.k));
    point_from_line3d(reinterpret_cast<real_point3d const *>(&total_linear_velocity), &translational_acceleration, dt, reinterpret_cast<real_point3d *>(&total_linear_velocity));

    vassert_tag_debug_untracked_jul_11_2011(2440, valid_real_vector3d(&angular_acceleration), c_string_builder("%s: assert_valid_real_vector3d(%f, %f, %f)", "&angular_acceleration", angular_acceleration.i, angular_acceleration.j, angular_acceleration.k));
    point_from_line3d(reinterpret_cast<real_point3d const *>(&angular_velocity), &angular_acceleration, dt, reinterpret_cast<real_point3d *>(&angular_velocity));

    compute_velocity_damping(surface, underwater_t, &total_linear_velocity, &angular_velocity);
    add_vectors3d(&total_linear_velocity, &linear_reference_velocity, &total_linear_velocity);
    add_vectors3d(&angular_velocity, &local_angular_velocity, &angular_velocity);

    if (rigid_body_index != NONE)
    {
        havok_component->set_rigid_body_linear_velocity(rigid_body_index, &total_linear_velocity);
        havok_component->set_rigid_body_angular_velocity(rigid_body_index, &angular_velocity);
    }
}

void compute_velocity_damping(s_water_physics_model::s_hull_surface const * surface, float underwater_t, vector3d * linear_velocity, vector3d * angular_velocity)
{
    float tick_length = game_tick_length();
    float total_area = 0.0f;

    total_area += (surface->definition->radius * 2.0f) * (surface->definition->radius * 2.0f);

    if (total_area > k_real_epsilon && underwater_t != 0.0f)
    {
        float surface_area = (surface->definition->radius * 2.0f) * (surface->definition->radius * 2.0f);

        assert_tag_debug_untracked_jul_11_2011(2361, surface->drag_properties);

        float angular_damping = surface_area / total_area * underwater_t * tick_length * surface->drag_properties->angular_damping;
        float linear_damping = surface_area / total_area * underwater_t * tick_length * surface->drag_properties->linear_damping;
        vector3d perpendicular_component;
        vector3d parallel_velocity;
        float spin = dot_product3d(&surface->matrix.forward, angular_velocity);

        point_from_line3d(reinterpret_cast<real_point3d const *>(angular_velocity), &surface->matrix.forward, -spin, reinterpret_cast<real_point3d *>(&perpendicular_component));
        subtract_vectors3d(angular_velocity, &perpendicular_component, &parallel_velocity);
        scale_vector3d(&perpendicular_component, 1.0f - angular_damping, &perpendicular_component);
        add_vectors3d(&perpendicular_component, &parallel_velocity, angular_velocity);
        scale_vector3d(linear_velocity, 1.0f - linear_damping, linear_velocity);
    }
}

bool water_physics_test_extruded_water(long object_index, float depth, real_point3d const * position, vector3d const * direction, float radius, float * underwater_t)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, static_cast<unsigned long>(NONE)));
    float diameter = 2.0f * radius;
    bool hit = false;
    s_havok_ray_test ray_test;

    scale_vector3d(direction, diameter + depth, &ray_test.vector);
    ray_test.point = *position;
    point_from_line3d(position, direction, -radius, &ray_test.point);

    if (radius > k_real_epsilon
        && object->object.havok_component_index != NONE
        && havok_ray_cast(&ray_test, _havok_group_water_ray, object->object.havok_component_index, NONE, true))
    {
        float hit_distance = ray_test.t * (diameter + depth);

        *underwater_t = (hit_distance - depth) / diameter;
        *underwater_t = PIN(*underwater_t, 0.0f, 1.0f);
        *underwater_t = 1.0f - *underwater_t;
        hit = true;
    }
    else
    {
        *underwater_t = 0.0f;
    }

    return hit;
}

void render_debug_hull_surface(real_point3d const * position, vector3d const * forward, float radius, float submerged_fraction, float force_fraction, real_point3d const * force_position, vector3d const * force, vector3d const * torque)
{
    bool in_water = true;
    bool is_pressure = force_fraction > 0.0f;
    argb_color const * force_color = global_real_argb_pink;
    argb_color const * torque_color = global_real_argb_purple;
    argb_color const * plate_color;
    argb_color const * circle_color;

    if (submerged_fraction == 0.0f)
    {
        plate_color = global_real_argb_grey;
        force_color = global_real_argb_grey;
        torque_color = global_real_argb_grey;
        in_water = false;
    }
    else if (submerged_fraction == 1.0f)
    {
        plate_color = global_real_argb_yellow;
    }
    else
    {
        plate_color = global_real_argb_blue;
    }

    if (is_pressure)
    {
        circle_color = global_real_argb_red;
    }
    else
    {
        circle_color = global_real_argb_green;
    }

    render_debug_disk(position, forward, radius, plate_color);
    if (in_water)
    {
        render_debug_circle(false, position, forward, fabs(force_fraction * radius), circle_color);
        render_debug_vector(false, force_position, force, fabs(force_fraction * radius), force_color);
        render_debug_point(false, force_position, 0.05f, plate_color);
    }
}

void render_debug_disk(real_point3d const * center, vector3d const * normal, float radius, argb_color const * color)
{
    real_point3d normal_point;

    point_from_line3d(center, normal, radius, &normal_point);
    render_debug_circle(false, center, normal, radius, color);
    render_debug_line(false, center, &normal_point, color);
}

void water_physics_render_debug(real_point3d const * camera_position, vector3d const * camera_forward)
{
    if (debug_structure_water)
    {
        c_render_debug_line_drawer surface_drawer;
        c_render_debug_line_drawer red_drawer;

        surface_drawer.set_color(global_real_argb_green);
        red_drawer.set_color(global_real_argb_red);

        for (long structure_design_index = global_structure_design_first_active_index_get(); structure_design_index != NONE; structure_design_index = global_structure_design_next_active_index_get(structure_design_index))
        {
            s_structure_design const * structure_design = global_structure_design_get(global_scenario_get(), structure_design_index);
            s_structure_design_physics const * physics = &structure_design->physics;

            for (long water_instance_index = 0; water_instance_index < physics->water_instances.count; water_instance_index++)
            {
                s_structure_physics_water_instance const * instance = static_cast<s_structure_physics_water_instance const *>(tag_block_get_element_with_size(&physics->water_instances, water_instance_index, sizeof(s_structure_physics_water_instance)));
                real_rectangle3d bounds = *global_null_rectangle3d;

                for (long triangle_index = 0; triangle_index < instance->debug_triangles.count; triangle_index++)
                {
                    s_structure_physics_water_debug_triangle const * triangle = static_cast<s_structure_physics_water_debug_triangle const *>(tag_block_get_element_with_size(&instance->debug_triangles, triangle_index, sizeof(s_structure_physics_water_debug_triangle)));

                    for (long vertex_index = 0; vertex_index < 3; vertex_index++)
                    {
                        real_point3d const * p0 = &triangle->points[vertex_index];
                        real_point3d const * p1 = &triangle->points[(vertex_index + 1) % 3];

                        surface_drawer.add_line_3d_unclipped(p0, p1);
                        real_rectangle3d_enclose_point(&bounds, p0);
                    }
                }

                if (instance->debug_triangles.count > 0)
                {
                    real_point3d center;
                    real_point3d end_position;

                    rectangle3d_center(&bounds, &center);
                    point_from_line3d(&center, &instance->water_velocity, 1.0f, &end_position);
                    red_drawer.add_line_3d_unclipped(&center, &end_position);
                    render_debug_sphere(true, &center, 0.1f, global_real_argb_red);
                }
            }
        }
    }

    if (water_physics_debug)
    {
        s_water_physics_test_vector_result vector_result;
        vector3d ray_vector;
        real_point3d debug_position;

        scale_vector3d(camera_forward, 100.0f, &ray_vector);
        point_from_line3d(camera_position, camera_forward, 10.0f, &debug_position);

        if (water_physics_test_vector_thin(camera_position, &ray_vector, &vector_result))
        {
            s_structure_design const * structure_design = global_structure_design_get(global_scenario_get(), vector_result.structure_design_index);
            s_structure_design_physics const * hit_physics = &structure_design->physics;
            s_structure_physics_water_instance const * hit_instance = static_cast<s_structure_physics_water_instance const *>(tag_block_get_element_with_size(&hit_physics->water_instances, vector_result.water_instance_index, sizeof(s_structure_physics_water_instance)));
            c_render_debug_line_drawer drawer;

            drawer.set_color(global_real_argb_green);
            render_debug_point(true, &vector_result.position, 0.1f, global_real_argb_red);
            render_debug_vector(true, &vector_result.position, &vector_result.plane.n, 0.1f, global_real_argb_blue);

            for (long triangle_index = 0; triangle_index < hit_instance->debug_triangles.count; triangle_index++)
            {
                s_structure_physics_water_debug_triangle const * triangle = static_cast<s_structure_physics_water_debug_triangle const *>(tag_block_get_element_with_size(&hit_instance->debug_triangles, triangle_index, sizeof(s_structure_physics_water_debug_triangle)));

                for (long vertex_index = 0; vertex_index < 3; vertex_index++)
                {
                    real_point3d const * p0 = &triangle->points[vertex_index];
                    real_point3d const * p1 = &triangle->points[(vertex_index + 1) % 3];

                    drawer.add_line_3d_unclipped(p0, p1);
                }
            }
        }
    }
}
