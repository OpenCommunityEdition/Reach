/* ---------- headers */

#include "omaha\objects\object_early_movers.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\math\real_math.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\models.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\items\projectiles.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\physics\collision_bsp.h"
#include "omaha\physics\collision_model_definitions.h"
#include "omaha\physics\collision_models.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_contact_points.h"
#include "omaha\physics\physics_model_definitions.h"
#include "omaha\profiler\profiler.h"
#include "omaha\render\render_debug.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\object_early_movers.cpp"

/* ---------- constants */

static float const k_angular_velocity_deactivation_limit = 45.0f * k_degrees_to_radians;
static float const k_angular_velocity_reactivation_limit = 90.0f * k_degrees_to_radians;
static float const k_linear_velocity_deactivation_limit = 0.15f;
static float const k_linear_velocity_reactivation_limit = 0.30f;
static float const k_projectile_fixup_epsilon = 0.003f;

/* ---------- definitions */

/* ---------- prototypes */

static bool object_early_mover_get_obb(long object_index_array_index, s_object_early_mover_obb * obb);
static bool object_early_mover_obb_test_point(s_object_early_mover_obb const * obb, real_point3d const * point);
static bool object_early_mover_get_node_and_rigid_body_index(long early_mover_object_index, long * early_mover_node_index, long * early_mover_rigid_body_index);

/* ---------- globals */

__declspec(thread) s_object_early_movers_globals * g_object_early_movers_globals;
t_restricted_allocation_manager<k_game_state_shared_region, NULL, NULL, &__tls_set_g_object_early_movers_globals_allocator> g_object_early_movers_globals_allocator;

/* ---------- public code */

void __tls_set_g_object_early_movers_globals_allocator(void * new_address)
{
    g_object_early_movers_globals = static_cast<s_object_early_movers_globals *>(new_address);
}

void object_early_movers_initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(87, g_object_early_movers_globals==NULL);

    g_object_early_movers_globals = static_cast<s_object_early_movers_globals *>(g_object_early_movers_globals_allocator.reserve_memory("object early movers", NULL, sizeof(s_object_early_movers_globals), 0));
    memset(g_object_early_movers_globals, 0, sizeof(s_object_early_movers_globals));
}

void object_early_movers_dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(100, g_object_early_movers_globals!=NULL);

    g_object_early_movers_globals = NULL;
}

void object_early_movers_initialize_for_new_map(void)
{
    assert_tag_debug_untracked_jul_11_2011(110, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(111, !g_object_early_movers_globals->map_initialized);

    memset(g_object_early_movers_globals, 0, sizeof(s_object_early_movers_globals));
    g_object_early_movers_globals->map_initialized = true;
}

void object_early_movers_dispose_from_old_map(void)
{
    assert_tag_debug_untracked_jul_11_2011(123, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(124, g_object_early_movers_globals->map_initialized);

    g_object_early_movers_globals->map_initialized = false;
}

void object_early_mover_new(long early_mover_object_index)
{
    assert_tag_debug_untracked_jul_11_2011(134, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(135, g_object_early_movers_globals->map_initialized);
    assert_tag_debug_untracked_jul_11_2011(136, IN_RANGE_INCLUSIVE(g_object_early_movers_globals->object_index_count, 0, k_maximum_object_early_movers_count));

    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(early_mover_object_index, NONE));
    object_definition const * definition = static_cast<object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    if (definition->object.flags.test(_object_early_mover_bit))
    {
        if (g_object_early_movers_globals->object_index_count < k_maximum_object_early_movers_count)
        {
            object->object.physics_flags.set(_object_is_early_mover_bit, true);
            g_object_early_movers_globals->object_indexes[g_object_early_movers_globals->object_index_count++] = early_mover_object_index;
        }
        else
        {
            generate_event(_event_warning, "you have register 1 too many early movers for this map, %s will not be an early mover", object_describe(early_mover_object_index));
        }
    }
}

void object_early_mover_delete(long early_mover_object_index)
{
    assert_tag_debug_untracked_jul_11_2011(161, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(162, g_object_early_movers_globals->map_initialized);
    assert_tag_debug_untracked_jul_11_2011(163, IN_RANGE_INCLUSIVE(g_object_early_movers_globals->object_index_count, 0, k_maximum_object_early_movers_count));

    object_datum * early_mover_object = static_cast<object_datum *>(object_get_and_verify_type(early_mover_object_index, NONE));
    if (early_mover_object->object.physics_flags.test(_object_is_early_mover_bit))
    {
        bool found = false;
        for (long object_index_array_index = 0; object_index_array_index < g_object_early_movers_globals->object_index_count; object_index_array_index++)
        {
            if (g_object_early_movers_globals->object_indexes[object_index_array_index] == early_mover_object_index)
            {
                early_mover_object->object.physics_flags.set(_object_is_early_mover_bit, false);
                g_object_early_movers_globals->object_indexes[object_index_array_index] = g_object_early_movers_globals->object_indexes[g_object_early_movers_globals->object_index_count - 1];
                memset(&g_object_early_movers_globals->meta[object_index_array_index], 0, sizeof(g_object_early_movers_globals->meta[object_index_array_index]));
                g_object_early_movers_globals->object_index_count--;
                found = true;
                break;
            }
        }

        if (found)
        {
            c_data_iterator_with_word_flags<object_header_datum> object_header_iterator;
            object_header_iterator.begin(object_header_data, 2, FLAG(_object_header_active_bit) | FLAG(_object_header_being_deleted_bit), FLAG(_object_header_active_bit));
            while (object_header_iterator.next())
            {
                long object_index = object_header_iterator.get_index();
                object_header_datum const * object_header = object_header_iterator.get_datum();
                object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, NONE));

                assert_tag_debug_untracked_jul_11_2011(199, TEST_BIT(object_header->flags, _object_header_active_bit));
                assert_tag_debug_untracked_jul_11_2011(200, !TEST_BIT(object_header->flags, _object_header_being_deleted_bit));

                if (object_local_physics_object_get(object_index) == early_mover_object_index)
                {
                    if ((FLAG(object_header->type) & (_object_type_mask_weapon | _object_type_mask_equipment)) != 0)
                    {
                        object_set_at_rest(object_index, false);
                        object_wake(object_index);
                    }
                    else if ((FLAG(object_header->type) & _object_type_mask_biped) != 0)
                    {
                        biped_notify_early_mover_deleted(object_index);
                        object_set_at_rest(object_index, false);
                        object_wake(object_index);
                    }

                    object->object.physics_flags.set(_object_was_in_local_physics_bit, false);
                    object->object.physics_flags.set(_object_in_local_physics_bit, false);
                    object->object.physics_flags.set(_object_accepted_local_physics_bit, false);
                    object->object.local_physics_space_object_index = NONE;
                }
            }
        }
    }
}

void object_get_early_movers(long const ** object_early_movers, long * object_early_movers_count)
{
    assert_tag_debug_untracked_jul_11_2011(232, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(233, g_object_early_movers_globals->map_initialized);
    assert_tag_debug_untracked_jul_11_2011(234, object_early_movers!=NULL);
    assert_tag_debug_untracked_jul_11_2011(235, object_early_movers_count!=NULL);
    assert_tag_debug_untracked_jul_11_2011(236, IN_RANGE_INCLUSIVE(g_object_early_movers_globals->object_index_count, 0, k_maximum_object_early_movers_count));

    *object_early_movers = g_object_early_movers_globals->object_indexes;
    *object_early_movers_count = g_object_early_movers_globals->object_index_count;
}

void object_early_mover_notify_local_objects(long early_mover_object_index)
{
    object_datum const * early_mover_object = static_cast<object_datum const *>(object_get_and_verify_type(early_mover_object_index, NONE));
    long objects_in_early_mover[1024];
    s_object_early_mover_obb obb;
    bool has_obb = false;

    assert_tag_debug_untracked_jul_11_2011(252, object_is_valid_early_mover(early_mover_object_index, false));
    assert_tag_debug_untracked_jul_11_2011(253, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(254, g_object_early_movers_globals->map_initialized);
    assert_tag_debug_untracked_jul_11_2011(255, IN_RANGE_INCLUSIVE(g_object_early_movers_globals->object_index_count, 0, k_maximum_object_early_movers_count));

    long object_in_early_mover_count = objects_in_sphere_attached(
        early_mover_object_index,
        0,
        _object_type_mask_unit | _object_type_mask_item | _object_type_mask_projectile | FLAG(_object_type_scenery) | _object_type_mask_crate,
        &early_mover_object->object.current_location,
        &early_mover_object->object.position,
        early_mover_object->object.object_bounding_radius,
        objects_in_early_mover,
        NUMBEROF(objects_in_early_mover));

    for (long early_mover_object_array_index = 0; early_mover_object_array_index < g_object_early_movers_globals->object_index_count; early_mover_object_array_index++)
    {
        if (g_object_early_movers_globals->object_indexes[early_mover_object_array_index] == early_mover_object_index)
        {
            has_obb = object_early_mover_get_obb(early_mover_object_array_index, &obb);
            break;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(271, VALID_COUNT(object_in_early_mover_count, NUMBEROF(objects_in_early_mover)));

    for (long object_indexes_index = 0; object_indexes_index < object_in_early_mover_count; object_indexes_index++)
    {
        long object_index = objects_in_early_mover[object_indexes_index];
        object_header_datum * object_header = static_cast<object_header_datum *>(datum_get(object_header_data, object_index));

        if (TEST_BIT(object_header->flags, _object_header_active_bit)
            && !TEST_BIT(object_header->flags, _object_header_being_deleted_bit)
            && !TEST_BIT(object_header->flags, _object_header_post_update_bit)
            && !object_header->datum->object.physics_flags.test(_object_in_local_physics_bit))
        {
            float radius;
            real_point3d center;

            object_get_bounding_sphere(object_index, &center, &radius);

            if (!has_obb || object_early_mover_obb_test_point(&obb, &center))
            {
                object_notify_in_local_physics_object(object_index, early_mover_object_index);
                object_wake(object_index);

                if ((FLAG(object_header->type) & _object_type_mask_projectile) != 0)
                {
                    object_set_requires_motion(object_index);
                    {
                        unsigned short set_word;
                        unsigned short updated_word;
                        if (true)
                        {
                            set_word = static_cast<unsigned short>(object_header->flags | FLAG(_object_header_post_update_bit));
                            object_header->flags = set_word;
                            updated_word = set_word;
                        }
                        else
                        {
                            unsigned short cleared_word = static_cast<unsigned short>(object_header->flags & ~FLAG(_object_header_post_update_bit));
                            object_header->flags = cleared_word;
                            updated_word = cleared_word;
                        }
                    }
                }
            }
        }
    }
}

void object_early_mover_update(long early_mover_object_index, long early_mover_array_index)
{
    static long x_profile_definition_index = profiler_add_new_definition("object_early_mover_update", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 309);
    c_profile_instance profile_instance(x_profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    assert_tag_debug_untracked_jul_11_2011(310, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(311, g_object_early_movers_globals->map_initialized);
    assert_tag_debug_untracked_jul_11_2011(312, IN_RANGE_INCLUSIVE(g_object_early_movers_globals->object_index_count, 0, k_maximum_object_early_movers_count));
    assert_tag_debug_untracked_jul_11_2011(313, VALID_INDEX(early_mover_array_index, g_object_early_movers_globals->object_index_count));

    object_datum const * early_mover_object = static_cast<object_datum const *>(object_get_and_verify_type(early_mover_object_index, NONE));
    s_object_early_movers_globals::s_meta * meta = &g_object_early_movers_globals->meta[early_mover_array_index];

    meta->bsp_reference_count = 0;

    if (early_mover_object->object.havok_component_index != NONE)
    {
        c_havok_component const * local_space_havok_component = get_havok_component(early_mover_object->object.havok_component_index);
        long local_space_node_index;
        long local_space_rigid_body_index;

        if (object_early_mover_get_node_and_rigid_body_index(early_mover_object_index, &local_space_node_index, &local_space_rigid_body_index))
        {
            collision_model_instance instance;

            local_space_havok_component->get_rigid_body_linear_velocity(local_space_rigid_body_index, &meta->current_linear_velocity);
            local_space_havok_component->get_rigid_body_angular_velocity(local_space_rigid_body_index, &meta->current_angular_velocity);
            local_space_havok_component->get_rigid_body_center_of_mass(local_space_rigid_body_index, &meta->current_center_of_mass);
            meta->valid_current_velocities = true;

            if (collision_model_instance_new(&instance, early_mover_object_index))
            {
                collision_model_bsp_iterator iterator;

                collision_model_bsp_iterator_new(&iterator, instance.model, instance.collision_model, instance.region_permutation_indices);
                while (collision_model_bsp_iterator_next(&iterator))
                {
                    long node_index = COLLISION_MODEL_BSP_REFERENCE_GET_NODE_INDEX(iterator.bsp_reference);

                    if (node_index == local_space_node_index)
                    {
                        if (meta->bsp_reference_count < meta->bsp_references.get_count())
                        {
                            meta->bsp_references[meta->bsp_reference_count++] = iterator.bsp_reference;
                        }
                    }
                }
            }
        }
    }
}

void object_early_mover_move(long early_mover_object_index, long early_mover_array_index)
{
    static long x_profile_definition_index = profiler_add_new_definition("object_early_mover_move", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 363);
    c_profile_instance x_profile_instance(x_profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        x_profile_instance.begin();
    }

    assert_tag_debug_untracked_jul_11_2011(364, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(365, g_object_early_movers_globals->map_initialized);
    assert_tag_debug_untracked_jul_11_2011(366, IN_RANGE_INCLUSIVE(g_object_early_movers_globals->object_index_count, 0, k_maximum_object_early_movers_count));
    assert_tag_debug_untracked_jul_11_2011(367, VALID_INDEX(early_mover_array_index, g_object_early_movers_globals->object_index_count));

    object_datum const * early_mover_object = static_cast<object_datum const *>(object_get_and_verify_type(early_mover_object_index, NONE));
    bool valid_step_transform = false;
    s_object_early_movers_globals::s_meta * meta = &g_object_early_movers_globals->meta[early_mover_array_index];

    if (early_mover_object->object.havok_component_index != NONE)
    {
        c_havok_component const * local_space_havok_component = get_havok_component(early_mover_object->object.havok_component_index);
        long local_space_node_index;
        long local_space_rigid_body_index;

        if (object_early_mover_get_node_and_rigid_body_index(early_mover_object_index, &local_space_node_index, &local_space_rigid_body_index))
        {
            if (meta->valid_frame_transform)
            {
                meta->last_frame_transform = meta->frame_transform;
                meta->last_frame_linear_velocity = meta->frame_linear_velocity;
                meta->last_frame_angular_velocity = meta->frame_angular_velocity;
                meta->last_frame_center_of_mass = meta->frame_center_of_mass;
                meta->valid_last_frame_transform = true;
            }

            local_space_havok_component->get_rigid_body_transform(local_space_rigid_body_index, &meta->frame_transform);
            local_space_havok_component->get_rigid_body_linear_velocity(local_space_rigid_body_index, &meta->frame_linear_velocity);
            local_space_havok_component->get_rigid_body_angular_velocity(local_space_rigid_body_index, &meta->frame_angular_velocity);
            local_space_havok_component->get_rigid_body_center_of_mass(local_space_rigid_body_index, &meta->frame_center_of_mass);

            meta->valid_frame_transform = true;
            valid_step_transform = true;
        }
    }

    if (!valid_step_transform)
    {
        meta->valid_frame_transform = false;
        meta->valid_last_frame_transform = false;
    }
    else if (meta->valid_frame_transform && meta->valid_last_frame_transform)
    {
        real_matrix4x3 inverse_last_frame_transform;

        matrix4x3_inverse(&meta->last_frame_transform, &inverse_last_frame_transform);
        matrix4x3_multiply(&meta->frame_transform, &inverse_last_frame_transform, &meta->step_transform);

        normalize3d(&meta->step_transform.forward);
        normalize3d(&meta->step_transform.left);
        normalize3d(&meta->step_transform.up);

        {
            vector3d component;
            float up_forward_dot = dot_product3d(&meta->step_transform.up, &meta->step_transform.forward);

            scale_vector3d(&meta->step_transform.forward, up_forward_dot, &component);
            subtract_vectors3d(&meta->step_transform.up, &component, &meta->step_transform.up);
            normalize3d(&meta->step_transform.up);

            cross_product3d(&meta->step_transform.up, &meta->step_transform.forward, &meta->step_transform.left);
            normalize3d(&meta->step_transform.left);
        }
    }
}

long object_early_mover_local_space_index(long moving_object_index)
{
    assert_tag_debug_untracked_jul_11_2011(438, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(439, g_object_early_movers_globals->map_initialized);
    assert_tag_debug_untracked_jul_11_2011(440, IN_RANGE_INCLUSIVE(g_object_early_movers_globals->object_index_count, 0, k_maximum_object_early_movers_count));

    long moving_object_ultimate_parent_index = object_get_ultimate_parent(moving_object_index);
    object_datum const * moving_object_ultimate_parent = static_cast<object_datum const *>(object_get_and_verify_type(moving_object_ultimate_parent_index, NONE));
    long mover_local_space_index = NONE;
    if (moving_object_ultimate_parent->object.physics_flags.test(_object_was_in_local_physics_bit) || moving_object_ultimate_parent->object.physics_flags.test(_object_in_local_physics_bit))
    {
        long early_mover_object_index = moving_object_ultimate_parent->object.local_physics_space_object_index;
        for (long early_mover_array_index = 0; early_mover_array_index < g_object_early_movers_globals->object_index_count; early_mover_array_index++)
        {
            if (g_object_early_movers_globals->object_indexes[early_mover_array_index] == early_mover_object_index)
            {
                mover_local_space_index = early_mover_array_index;
                break;
            }
        }
    }
    return mover_local_space_index;
}

bool object_move_in_early_mover_local_space(long moving_object_index, vector3d * local_space_velocity, vector3d * unswept_velocity, bool moving_object_can_use_early_mover_localized_physics)
{
    assert_tag_debug_untracked_jul_11_2011(471, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(472, g_object_early_movers_globals->map_initialized);
    assert_tag_debug_untracked_jul_11_2011(473, IN_RANGE_INCLUSIVE(g_object_early_movers_globals->object_index_count, 0, k_maximum_object_early_movers_count));
    assert_tag_debug_untracked_jul_11_2011(474, local_space_velocity!=NULL);
    assert_tag_debug_untracked_jul_11_2011(475, unswept_velocity!=NULL);

    object_datum * moving_object = static_cast<object_datum *>(object_get_and_verify_type(moving_object_index, NONE));
    bool result = false;
    if (moving_object->object.physics_flags.test(_object_in_local_physics_bit))
    {
        long early_mover_object_index = moving_object->object.local_physics_space_object_index;

        for (long early_mover_array_index = 0; early_mover_array_index < g_object_early_movers_globals->object_index_count; early_mover_array_index++)
        {
            if (g_object_early_movers_globals->object_indexes[early_mover_array_index] == early_mover_object_index)
            {
                s_object_early_movers_globals::s_meta const * meta = &g_object_early_movers_globals->meta[early_mover_array_index];

                if (meta->valid_last_frame_transform && meta->valid_frame_transform && moving_object->object.parent_object_index == NONE)
                {
                    object_datum const * early_mover_object = static_cast<object_datum const *>(object_get_and_verify_type(early_mover_object_index, NONE));
                    object_definition const * early_mover_object_definition = static_cast<object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, early_mover_object->object.definition_index));

                    if (early_mover_object->object.havok_component_index != NONE)
                    {
                        c_havok_component const * early_mover_havok_component = get_havok_component(early_mover_object->object.havok_component_index);
                        long rigid_body_index = early_mover_havok_component->get_object_postion_controlling_rigid_body_index();

                        if (rigid_body_index != NONE)
                        {
                            real_matrix4x3 world_matrix;

                            object_get_world_matrix(moving_object_index, &world_matrix);

                            if (moving_object_can_use_early_mover_localized_physics && early_mover_object_definition->object.flags.test(_object_early_mover_localized_physics_bit))
                            {
                                vector3d last_frame_early_mover_point_velocity;
                                vector3d last_frame_relative_position;
                                real_matrix4x3 transformed_world_matrix;

                                matrix4x3_multiply(&meta->step_transform, &world_matrix, &transformed_world_matrix);

                                vector_from_points3d(&meta->last_frame_center_of_mass, &world_matrix.position, &last_frame_relative_position);
                                cross_product3d(&meta->last_frame_angular_velocity, &last_frame_relative_position, &last_frame_early_mover_point_velocity);
                                add_vectors3d(&last_frame_early_mover_point_velocity, &meta->last_frame_linear_velocity, &last_frame_early_mover_point_velocity);
                                subtract_vectors3d(&moving_object->object.linear_velocity, &last_frame_early_mover_point_velocity, &moving_object->object.linear_velocity);
                                matrix4x3_transform_vector(&meta->step_transform, &moving_object->object.linear_velocity, &moving_object->object.linear_velocity);

                                {
                                    vector3d frame_relative_position;

                                    vector_from_points3d(&meta->frame_center_of_mass, &transformed_world_matrix.position, &frame_relative_position);
                                    cross_product3d(&meta->frame_angular_velocity, &frame_relative_position, local_space_velocity);
                                    add_vectors3d(local_space_velocity, &meta->frame_linear_velocity, local_space_velocity);
                                }

                                {
                                    collision_model_instance instance;

                                    if (meta->bsp_reference_count != 0 && (FLAG(object_get_type(moving_object_index)) & _object_type_mask_projectile) != 0)
                                    {
                                        projectile_datum * projectile = static_cast<projectile_datum *>(object_get_and_verify_type(moving_object_index, _object_type_mask_projectile));

                                        if (collision_model_instance_new(&instance, early_mover_object_index))
                                        {
                                            for (long bsp_reference_index = 0; bsp_reference_index < meta->bsp_reference_count; bsp_reference_index++)
                                            {
                                                unsigned long bsp_reference = meta->bsp_references[bsp_reference_index];
                                                long collision_node_index = COLLISION_MODEL_BSP_REFERENCE_GET_NODE_INDEX(bsp_reference);
                                                c_collision_bsp_reference bsp = collision_model_get_bsp(&instance, bsp_reference);
                                                real_matrix4x3 const * bsp_transform = &instance.matrices[collision_node_index];
                                                real_point3d bsp_point;

                                                assert_tag_debug_untracked_jul_11_2011(549, VALID_INDEX(collision_node_index, instance.collision_model->nodes.count));

                                                if (bsp3d_test_point(bsp.get_bsp3d_reference(), matrix4x3_inverse_transform_point(bsp_transform, &transformed_world_matrix.position, &bsp_point)) == NONE)
                                                {
                                                    point_from_line3d(&transformed_world_matrix.position, &projectile->projectile.hit_normal, k_projectile_fixup_epsilon, &transformed_world_matrix.position);
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                }

                                object_set_position(moving_object_index, &transformed_world_matrix.position, &transformed_world_matrix.forward, &transformed_world_matrix.up, NULL);
                                *unswept_velocity = moving_object->object.linear_velocity;
                            }
                            else
                            {
                                real_point3d new_position;
                                vector3d sweep_velocity;

                                matrix4x3_transform_point(&meta->step_transform, &world_matrix.position, &new_position);
                                vector_from_points3d(&new_position, &world_matrix.position, &sweep_velocity);
                                scale_vector3d(&sweep_velocity, static_cast<float>(game_tick_rate()), &sweep_velocity);

                                object_set_position(moving_object_index, &new_position, NULL, NULL, NULL);

                                *unswept_velocity = moving_object->object.linear_velocity;
                                add_vectors3d(&moving_object->object.linear_velocity, &sweep_velocity, &moving_object->object.linear_velocity);
                                scale_vector3d(&sweep_velocity, -1.0f, local_space_velocity);
                            }

                            result = true;
                        }
                    }
                }
                break;
            }
        }
    }
    return result;
}

bool object_get_early_mover_local_space_velocity(long moving_object_index, vector3d * linear_local_space_velocity, vector3d * angular_local_space_velocity, bool localized_physics_early_movers_only, bool current)
{
    real_point3d position;
    object_get_center_of_mass(moving_object_index, &position);
    return object_get_early_mover_local_space_velocity(moving_object_index, &position, linear_local_space_velocity, angular_local_space_velocity, localized_physics_early_movers_only, current);
}

bool object_get_early_mover_local_space_velocity(long moving_object_index, real_point3d const * position, vector3d * linear_local_space_velocity, vector3d * angular_local_space_velocity, bool localized_physics_early_movers_only, bool current)
{
    assert_tag_debug_untracked_jul_11_2011(614, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(615, g_object_early_movers_globals->map_initialized);
    assert_tag_debug_untracked_jul_11_2011(616, IN_RANGE_INCLUSIVE(g_object_early_movers_globals->object_index_count, 0, k_maximum_object_early_movers_count));
    assert_tag_debug_untracked_jul_11_2011(617, linear_local_space_velocity!=NULL && angular_local_space_velocity!=NULL);
    assert_tag_debug_untracked_jul_11_2011(618, position!=NULL);

    object_datum const * moving_object = static_cast<object_datum const *>(object_get_and_verify_type(moving_object_index, NONE));
    bool result = false;
    if (moving_object->object.physics_flags.test(_object_accepted_local_physics_bit))
    {
        long early_mover_array_index = object_early_mover_local_space_index(moving_object_index);
        if (early_mover_array_index != NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(629, VALID_INDEX(early_mover_array_index, NUMBEROF(g_object_early_movers_globals->object_indexes)));

            long early_mover_object_index = g_object_early_movers_globals->object_indexes[early_mover_array_index];
            s_object_early_movers_globals::s_meta const * meta = &g_object_early_movers_globals->meta[early_mover_array_index];
            object_datum const * early_mover_object = static_cast<object_datum const *>(object_get_and_verify_type(early_mover_object_index, NONE));
            object_definition const * early_mover_object_definition = static_cast<object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, early_mover_object->object.definition_index));
            if ((!localized_physics_early_movers_only || early_mover_object_definition->object.flags.test(_object_early_mover_localized_physics_bit)) && meta->valid_frame_transform)
            {
                vector3d const * frame_angular_velocity = current ? &meta->current_angular_velocity : &meta->frame_angular_velocity;
                vector3d const * frame_linear_velocity = current ? &meta->current_linear_velocity : &meta->frame_linear_velocity;
                real_point3d const * frame_center_of_mass = current ? &meta->current_center_of_mass : &meta->frame_center_of_mass;
                vector3d frame_relative_position;

                vector_from_points3d(frame_center_of_mass, position, &frame_relative_position);
                cross_product3d(frame_angular_velocity, &frame_relative_position, linear_local_space_velocity);
                add_vectors3d(linear_local_space_velocity, frame_linear_velocity, linear_local_space_velocity);
                *angular_local_space_velocity = *frame_angular_velocity;

                result = true;
            }
        }
    }
    return result;
}

bool object_get_early_mover_local_space_acceleration(long moving_object_index, real_point3d const * position, vector3d * linear_local_space_acceleration, vector3d * angular_local_space_acceleration, bool localized_physics_early_movers_only, bool current)
{
    object_datum const * moving_object = static_cast<object_datum const *>(object_get_and_verify_type(moving_object_index, NONE));
    bool result = false;
    if (moving_object->object.physics_flags.test(_object_accepted_local_physics_bit))
    {
        long early_mover_array_index = object_early_mover_local_space_index(moving_object_index);
        if (early_mover_array_index != NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(677, VALID_INDEX(early_mover_array_index, NUMBEROF(g_object_early_movers_globals->object_indexes)));

            long early_mover_object_index = g_object_early_movers_globals->object_indexes[early_mover_array_index];
            s_object_early_movers_globals::s_meta const * meta = &g_object_early_movers_globals->meta[early_mover_array_index];
            object_datum const * early_mover_object = static_cast<object_datum const *>(object_get_and_verify_type(early_mover_object_index, NONE));
            object_definition const * early_mover_object_definition = static_cast<object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, early_mover_object->object.definition_index));
            if ((!localized_physics_early_movers_only || early_mover_object_definition->object.flags.test(_object_early_mover_localized_physics_bit)) && meta->valid_frame_transform && meta->valid_current_velocities && meta->valid_last_frame_transform)
            {
                vector3d frame_linear_acceleration;
                vector3d frame_angular_acceleration;
                vector3d frame_relative_position;

                if (current)
                {
                    subtract_vectors3d(&meta->current_angular_velocity, &meta->frame_angular_velocity, &frame_angular_acceleration);
                    subtract_vectors3d(&meta->current_linear_velocity, &meta->frame_linear_velocity, &frame_linear_acceleration);
                    vector_from_points3d(&meta->current_center_of_mass, position, &frame_relative_position);
                }
                else
                {
                    subtract_vectors3d(&meta->frame_angular_velocity, &meta->last_frame_angular_velocity, &frame_angular_acceleration);
                    subtract_vectors3d(&meta->frame_linear_velocity, &meta->last_frame_linear_velocity, &frame_linear_acceleration);
                    vector_from_points3d(&meta->frame_center_of_mass, position, &frame_relative_position);
                }

                cross_product3d(&frame_angular_acceleration, &frame_relative_position, linear_local_space_acceleration);
                add_vectors3d(linear_local_space_acceleration, &frame_linear_acceleration, linear_local_space_acceleration);
                *angular_local_space_acceleration = frame_angular_acceleration;

                result = true;
            }
        }
    }
    return result;
}

bool object_is_valid_early_mover(long early_mover_object_index, bool localized_physics_early_movers_only)
{
    assert_tag_debug_untracked_jul_11_2011(725, g_object_early_movers_globals!=NULL);
    assert_tag_debug_untracked_jul_11_2011(726, g_object_early_movers_globals->map_initialized);
    assert_tag_debug_untracked_jul_11_2011(727, IN_RANGE_INCLUSIVE(g_object_early_movers_globals->object_index_count, 0, k_maximum_object_early_movers_count));

    bool found = false;
    if (early_mover_object_index != NONE)
    {
        for (long early_mover_array_index = 0; early_mover_array_index < g_object_early_movers_globals->object_index_count; early_mover_array_index++)
        {
            if (g_object_early_movers_globals->object_indexes[early_mover_array_index] == early_mover_object_index)
            {
                object_datum const * early_mover_object = static_cast<object_datum const *>(object_get_and_verify_type(early_mover_object_index, NONE));
                object_definition const * early_mover_object_definition = static_cast<object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, early_mover_object->object.definition_index));
                if (!localized_physics_early_movers_only || early_mover_object_definition->object.flags.test(_object_early_mover_localized_physics_bit))
                {
                    found = true;
                }
                break;
            }
        }
    }
    return found;
}

void object_in_early_mover_join(long early_mover_object_index, long joining_object_index, bool accept)
{
    object_datum * joining_object = static_cast<object_datum *>(object_get_and_verify_type(joining_object_index, NONE));
    if (object_early_mover_local_space_index(early_mover_object_index) != NONE)
    {
        joining_object->object.local_physics_space_object_index = early_mover_object_index;
        joining_object->object.physics_flags.set(_object_was_in_local_physics_bit, true);
        joining_object->object.physics_flags.set(_object_in_local_physics_bit, true);
        joining_object->object.physics_flags.set(_object_accepted_local_physics_bit, accept);
    }
}

void object_early_mover_delete_early_mover_childern(long early_mover_object_index)
{
    if (object_early_mover_local_space_index(early_mover_object_index) != NONE)
    {
        long child_object_index;
        object_datum const * early_mover_object = static_cast<object_datum const *>(object_get_and_verify_type(early_mover_object_index, NONE));
        for (child_object_index = early_mover_object->object.first_child_object_index; child_object_index != NONE;)
        {
            object_datum const * child_object = static_cast<object_datum const *>(object_get_and_verify_type(child_object_index, NONE));
            long next_object_index = child_object->object.next_object_index;
            if (child_object->object.physics_flags.test(_object_is_early_mover_child_bit))
            {
                object_delete(child_object_index);
            }
            child_object_index = next_object_index;
        }
    }
}

void object_in_early_mover_join(long object_index, long joining_object_index)
{
    object_datum * joining_object = static_cast<object_datum *>(object_get_and_verify_type(joining_object_index, NONE));
    long early_mover_array_index = object_early_mover_local_space_index(object_index);

    joining_object->object.local_physics_space_object_index = NONE;
    joining_object->object.physics_flags.set(_object_was_in_local_physics_bit, false);
    joining_object->object.physics_flags.set(_object_in_local_physics_bit, false);
    joining_object->object.physics_flags.set(_object_accepted_local_physics_bit, false);

    if (early_mover_array_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(812, VALID_INDEX(early_mover_array_index, NUMBEROF(g_object_early_movers_globals->object_indexes)));

        long early_mover_object_index = g_object_early_movers_globals->object_indexes[early_mover_array_index];
        if (early_mover_object_index != NONE)
        {
            object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
            joining_object->object.local_physics_space_object_index = object->object.local_physics_space_object_index;
            joining_object->object.physics_flags.set(_object_was_in_local_physics_bit, object->object.physics_flags.test(_object_was_in_local_physics_bit));
            joining_object->object.physics_flags.set(_object_in_local_physics_bit, object->object.physics_flags.test(_object_in_local_physics_bit));
            joining_object->object.physics_flags.set(_object_accepted_local_physics_bit, object->object.physics_flags.test(_object_accepted_local_physics_bit));
        }
    }
}

void object_in_early_mover_physics_update(long object_index)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, NONE));
    if (object->object.physics_flags.test(_object_connected_to_physics_bit)
        && object->object.physics_flags.test(_object_in_local_physics_bit)
        && object->object.parent_object_index == NONE
        && object_early_mover_local_space_index(object_index) != NONE
        && object->object.havok_component_index != NONE)
    {
        c_havok_component * havok_component = get_havok_component(object->object.havok_component_index);

        for (long rigid_body_index = 0; rigid_body_index < havok_component->get_rigid_body_count(); rigid_body_index++)
        {
            vector3d linear_acceleration;
            vector3d angular_acceleration;
            real_point3d position;

            havok_component->get_rigid_body_center_of_mass(rigid_body_index, &position);

            if (object_get_early_mover_local_space_acceleration(object_index, &position, &linear_acceleration, &angular_acceleration, true, true))
            {
                vector3d rigid_body_angular_velocity;
                vector3d rigid_body_linear_velocity;

                havok_component->get_rigid_body_linear_velocity(rigid_body_index, &rigid_body_linear_velocity);
                havok_component->get_rigid_body_angular_velocity(rigid_body_index, &rigid_body_angular_velocity);
                add_vectors3d(&rigid_body_linear_velocity, &linear_acceleration, &rigid_body_linear_velocity);
                add_vectors3d(&rigid_body_angular_velocity, &angular_acceleration, &rigid_body_angular_velocity);
                havok_component->set_rigid_body_linear_velocity(rigid_body_index, &rigid_body_linear_velocity);
                havok_component->set_rigid_body_angular_velocity(rigid_body_index, &rigid_body_angular_velocity);
            }
        }

        {
            long local_space_object_count = 0;
            long contact_point_count = 0;

            for (c_havok_contact_point_iterator iterator(object_index, false); iterator.valid(); iterator.next())
            {
                c_havok_contact_point const * contact_point = iterator.get_contact_point();
                long contact_object_index = contact_point->get_contact_point_object_index();

                if (contact_object_index == object->object.local_physics_space_object_index)
                {
                    local_space_object_count++;
                }
                else if (contact_object_index != NONE)
                {
                    object_datum const * contact_object = static_cast<object_datum const *>(object_get_and_verify_type(contact_object_index, NONE));

                    if (object->object.local_physics_space_object_index != contact_object->object.local_physics_space_object_index)
                    {
                        local_space_object_count++;
                    }
                }

                contact_point_count++;
            }

            if (contact_point_count != 0 && local_space_object_count == contact_point_count)
            {
                object->object.physics_flags.set(_object_accepted_local_physics_bit, true);
            }
        }
    }
}

void object_in_early_mover_physics_move(long object_index, bool localize_allowed, bool physics_active, void (*localize_callback)(long))
{
    long const k_deactivation_count = 8;
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, NONE));
    long early_mover_array_index = object_early_mover_local_space_index(object_index);
    bool updated = false;

    if ((early_mover_array_index != NONE || physics_active)
        && object->object.physics_flags.test(_object_connected_to_physics_bit)
        && object->object.physics_flags.test(_object_physics_has_early_mover_local_space_bit)
        && object->object.parent_object_index == NONE
        && object->object.havok_component_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(921, early_mover_array_index==NONE || VALID_INDEX(early_mover_array_index, NUMBEROF(g_object_early_movers_globals->object_indexes)));

        long early_mover_object_index = early_mover_array_index != NONE ? g_object_early_movers_globals->object_indexes[early_mover_array_index] : NONE;
        c_havok_component * havok_component = get_havok_component(object->object.havok_component_index);
        long deactivated_rigid_body_count = 0;
        long early_mover_contact_count = 0;
        long total_contact_count = 0;

        {
            for (c_havok_contact_point_iterator iterator(object_index, false); iterator.valid(); iterator.next())
            {
                if (early_mover_object_index != NONE && iterator.get_contact_point()->get_contact_point_object_index() == early_mover_object_index)
                {
                    early_mover_contact_count++;
                }
                total_contact_count++;
            }
        }

        if (total_contact_count == 0)
        {
            object->object.high_frequency_physics_deactivation_count = 0;
        }

        if (early_mover_contact_count != 0 || (early_mover_object_index == NONE && total_contact_count != 0))
        {
            for (long rigid_body_index = 0; rigid_body_index < havok_component->get_rigid_body_count(); rigid_body_index++)
            {
                float linear_velocity_squared;
                float angular_velocity_squared;
                real_point3d position;
                vector3d mover_linear_velocity = *global_zero_vector3d;
                vector3d mover_angular_velocity = *global_zero_vector3d;
                vector3d angular_velocity;
                vector3d linear_velocity;

                havok_component->get_rigid_body_center_of_mass(rigid_body_index, &position);
                object_get_early_mover_local_space_velocity(object_index, &position, &mover_linear_velocity, &mover_angular_velocity, true, false);
                havok_component->get_rigid_body_linear_velocity(rigid_body_index, &linear_velocity);
                havok_component->get_rigid_body_angular_velocity(rigid_body_index, &angular_velocity);

                subtract_vectors3d(&linear_velocity, &mover_linear_velocity, &linear_velocity);
                subtract_vectors3d(&angular_velocity, &mover_angular_velocity, &angular_velocity);

                linear_velocity_squared = magnitude_squared3d(&linear_velocity);
                angular_velocity_squared = magnitude_squared3d(&angular_velocity);

                if (linear_velocity_squared < k_linear_velocity_deactivation_limit * k_linear_velocity_deactivation_limit && angular_velocity_squared < k_angular_velocity_deactivation_limit * k_angular_velocity_deactivation_limit)
                {
                    deactivated_rigid_body_count++;
                }
                else if (linear_velocity_squared > k_linear_velocity_reactivation_limit * k_linear_velocity_reactivation_limit || angular_velocity_squared > k_angular_velocity_reactivation_limit * k_angular_velocity_reactivation_limit)
                {
                    object->object.high_frequency_physics_deactivation_count = 0;
                }
                updated = true;
            }
        }

        if (updated && deactivated_rigid_body_count == havok_component->get_rigid_body_count())
        {
            object->object.high_frequency_physics_deactivation_count = static_cast<unsigned char>(
                object->object.high_frequency_physics_deactivation_count + 1 < k_deactivation_count ?
                object->object.high_frequency_physics_deactivation_count + 1 :
                k_deactivation_count);
        }

        if (object->object.high_frequency_physics_deactivation_count == k_deactivation_count)
        {
            bool active_other_object = false;
            for (long rigid_body_index = 0; rigid_body_index < havok_component->get_rigid_body_count(); rigid_body_index++)
            {
                if (havok_component->get_rigid_body_is_in_simulation_island_with_active_rigid_bodies_of_other_objects(object->object.havok_component_index, rigid_body_index))
                {
                    active_other_object = true;
                    break;
                }
            }

            if (early_mover_contact_count != 0 || !active_other_object)
            {
                if (localize_allowed)
                {
                    if (localize_callback != NULL)
                    {
                        localize_callback(object_index);
                    }
                    if (early_mover_contact_count != 0)
                    {
                        bool result = object_in_early_mover_localize(object_index);
                        assert_tag_debug_untracked_jul_11_2011(1027, result);
                    }
                }
                else
                {
                    assert_tag_debug_untracked_jul_11_2011(1032, localize_callback==NULL);
                    object->object.physics_flags.set(_object_accepted_local_physics_bit, early_mover_contact_count != 0);
                    object_set_serial_motion_task(object_index, _object_serial_motion_task_early_mover);
                }
            }
        }
    }

    if (!updated)
    {
        object->object.high_frequency_physics_deactivation_count = 0;
    }
}

bool object_in_early_mover_localize(long object_index)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, NONE));
    long early_mover_array_index = object_early_mover_local_space_index(object_index);
    bool localized = false;

    if (early_mover_array_index != NONE)
    {
        long early_mover_object_index = g_object_early_movers_globals->object_indexes[early_mover_array_index];

        if (early_mover_object_index != NONE)
        {
            long early_mover_node_index;
            long early_mover_rigid_body_index;

            if (object_early_mover_get_node_and_rigid_body_index(early_mover_object_index, &early_mover_node_index, &early_mover_rigid_body_index))
            {
                vassert_tag_debug_untracked_jul_11_2011(1069, !object->object.physics_flags.test(_object_is_early_mover_child_bit), "!TEST_FLAG(object->object.physics_flags, _object_is_early_mover_child_bit)");

                object_attach_to_node(early_mover_object_index, object_index, static_cast<short>(early_mover_node_index));
                object->object.physics_flags.set(_object_is_early_mover_child_bit, true);
                localized = true;
            }
        }
    }

    return localized;
}

void object_in_early_mover_detach(long object_index)
{
    object_datum * object = static_cast<object_datum *>(object_get_and_verify_type(object_index, NONE));
    long early_mover_object_index = NONE;

    vassert_tag_debug_untracked_jul_11_2011(1088, object->object.physics_flags.test(_object_is_early_mover_child_bit), "TEST_FLAG(object->object.physics_flags, _object_is_early_mover_child_bit)");
    assert_tag_debug_untracked_jul_11_2011(1089, object->object.parent_object_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(1091, VALID_COUNT(g_object_early_movers_globals->object_index_count, NUMBEROF(g_object_early_movers_globals->object_indexes)));

    for (long early_mover_object_array_index = 0; early_mover_object_array_index < g_object_early_movers_globals->object_index_count; early_mover_object_array_index++)
    {
        if (g_object_early_movers_globals->object_indexes[early_mover_object_array_index] == object->object.parent_object_index)
        {
            early_mover_object_index = g_object_early_movers_globals->object_indexes[early_mover_object_array_index];
            break;
        }
    }

    if (early_mover_object_index != NONE)
    {
        vector3d linear_velocity;
        vector3d angular_velocity;

        object_detach(object_index);
        object->object.local_physics_space_object_index = early_mover_object_index;
        object->object.physics_flags.set(_object_was_in_local_physics_bit, true);
        object->object.physics_flags.set(_object_in_local_physics_bit, true);
        object->object.physics_flags.set(_object_accepted_local_physics_bit, true);
        object_get_early_mover_local_space_velocity(object_index, &linear_velocity, &angular_velocity, true, true);
        object_set_velocities(object_index, &linear_velocity, &angular_velocity);
    }
}

bool object_in_early_mover_transform_get(long object_index, real_matrix4x3 * transform)
{
    long early_mover_array_index = object_early_mover_local_space_index(object_index);
    bool success = false;
    if (early_mover_array_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(1130, VALID_INDEX(early_mover_array_index, NUMBEROF(g_object_early_movers_globals->meta)));

        s_object_early_movers_globals::s_meta const * meta = &g_object_early_movers_globals->meta[early_mover_array_index];
        if (meta->valid_frame_transform)
        {
            *transform = meta->frame_transform;
            success = true;
        }
    }
    return success;
}

void object_early_mover_render_debug(void)
{
    if (debug_objects && debug_objects_early_movers)
    {
        for (long object_index_array_index = 0; object_index_array_index < g_object_early_movers_globals->object_index_count; object_index_array_index++)
        {
            s_object_early_mover_obb obb;
            if (object_early_mover_get_obb(object_index_array_index, &obb))
            {
                render_debug_box_outline_oriented(true, &obb.aabb, &obb.transform, global_real_argb_blue);
            }
        }
    }
}

/* ---------- private code */

static bool object_early_mover_get_obb(long object_index_array_index, s_object_early_mover_obb * obb)
{
    assert_tag_debug_untracked_jul_11_2011(1171, VALID_INDEX(object_index_array_index, NUMBEROF(g_object_early_movers_globals->object_indexes)));

    long object_index = g_object_early_movers_globals->object_indexes[object_index_array_index];
    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    object_definition const * definition = static_cast<object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    bool result = false;

    if (definition->object.early_mover_obb_definition_block.count != 0)
    {
        s_model_definition const * model = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, definition->object.model.index));
        s_object_early_mover_obb_definition const * obb_definition = static_cast<s_object_early_mover_obb_definition const *>(tag_block_get_element_with_size(&definition->object.early_mover_obb_definition_block, 0, sizeof(s_object_early_mover_obb_definition)));
        real_matrix4x3 world_matrix;
        real_matrix4x3 matrix;
        real32_quaternion quaternion;

        object_get_world_matrix(object_index, &world_matrix);

        for (long node_index = 0; node_index < model->runtime_nodes.count; node_index++)
        {
            s_model_node * node = static_cast<s_model_node *>(tag_block_get_element_with_size(&model->runtime_nodes, node_index, sizeof(s_model_node)));

            if (node->name == obb_definition->node_name)
            {
                world_matrix = *object_get_node_matrix(object_index, static_cast<short>(node_index));
                break;
            }
        }

        quaternion_from_euler_angles_OLD_AND_INCORRECT(&quaternion, &obb_definition->angles);
        matrix4x3_rotation_from_quaternion(&matrix, &quaternion);
        matrix4x3_multiply(&world_matrix, &matrix, &world_matrix);

        obb->aabb = obb_definition->bounds;
        obb->transform = world_matrix;

        result = true;
    }

    return result;
}

static bool object_early_mover_obb_test_point(s_object_early_mover_obb const * obb, real_point3d const * point)
{
    real_point3d transformed_point;
    matrix4x3_inverse_transform_point(&obb->transform, point, &transformed_point);
    return point_in_rectangle3d(&transformed_point, &obb->aabb);
}

static bool object_early_mover_get_node_and_rigid_body_index(long early_mover_object_index, long * early_mover_node_index, long * early_mover_rigid_body_index)
{
    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(early_mover_object_index, NONE));
    object_definition const * definition = static_cast<object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    bool found = false;

    vassert_tag_debug_untracked_jul_11_2011(1231, definition->object.flags.test(_object_early_mover_bit) && object->object.physics_flags.test(_object_is_early_mover_bit), "TEST_FLAG(object_definition->object.flags, _object_early_mover_bit) && TEST_FLAG(object->object.physics_flags, _object_is_early_mover_bit)");

    *early_mover_node_index = NONE;
    *early_mover_rigid_body_index = NONE;

    if (object->object.havok_component_index != NONE)
    {
        c_havok_component const * havok_component = get_havok_component(object->object.havok_component_index);

        if (definition->object.model.index != NONE)
        {
            s_model_definition const * model = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, definition->object.model.index));

            if (model->physics_model.index != NONE)
            {
                s_physics_model_definition const * physics_model = static_cast<s_physics_model_definition const *>(tag_get(k_physics_model_definition_tag, model->physics_model.index));

                if (definition->object.early_mover_obb_definition_block.count != 0)
                {
                    s_object_early_mover_obb_definition const * obb_definition = static_cast<s_object_early_mover_obb_definition const *>(tag_block_get_element_with_size(&definition->object.early_mover_obb_definition_block, 0, sizeof(s_object_early_mover_obb_definition)));

                    for (long rigid_body_index = 0; rigid_body_index < havok_component->get_rigid_body_count() && !found; rigid_body_index++)
                    {
                        for (long physics_model_rigid_body_iterator_index = 0; physics_model_rigid_body_iterator_index < havok_component->get_physics_model_rigid_body_index_count(rigid_body_index) && !found; physics_model_rigid_body_iterator_index++)
                        {
                            s_physics_model_rigid_body const * rigid_body;
                            long phyics_model_rigid_body_index = havok_component->get_physics_model_rigid_body_index(rigid_body_index, physics_model_rigid_body_iterator_index);
                            rigid_body = static_cast<s_physics_model_rigid_body const *>(tag_block_get_element_with_size(&physics_model->rigid_bodies, phyics_model_rigid_body_index, sizeof(s_physics_model_rigid_body)));

                            if (rigid_body->node_index != NONE)
                            {
                                s_physics_model_node const * node = static_cast<s_physics_model_node const *>(tag_block_get_element_with_size(&physics_model->nodes, rigid_body->node_index, sizeof(s_physics_model_node)));

                                if (node->name == obb_definition->node_name)
                                {
                                    *early_mover_rigid_body_index = rigid_body_index;
                                    *early_mover_node_index = rigid_body->node_index;
                                    found = true;
                                    break;
                                }
                            }
                        }
                    }
                }

                if (!found)
                {
                    long rigid_body_index = havok_component->get_object_postion_controlling_rigid_body_index();

                    if (rigid_body_index != NONE && havok_component->get_physics_model_rigid_body_index_count(rigid_body_index) > 0)
                    {
                        s_physics_model_rigid_body const * rigid_body;
                        long phyics_model_rigid_body_index = havok_component->get_physics_model_rigid_body_index(rigid_body_index, 0);
                        rigid_body = static_cast<s_physics_model_rigid_body const *>(tag_block_get_element_with_size(&physics_model->rigid_bodies, phyics_model_rigid_body_index, sizeof(s_physics_model_rigid_body)));

                        *early_mover_rigid_body_index = rigid_body_index;
                        *early_mover_node_index = rigid_body->node_index;
                        found = true;
                    }
                }
            }
        }
    }

    return found;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
