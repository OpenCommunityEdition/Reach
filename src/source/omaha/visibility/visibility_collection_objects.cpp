/* ---------- headers */

#include "omaha\visibility\visibility_collection_objects.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\objects\lights.h"
#include "omaha\objects\object_marking.inl"
#include "omaha\objects\objects.h"
#include "omaha\profiler\profiler.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_lightmap_shadows.h"
#include "omaha\render\render_lights.h"
#include "omaha\render\render_objects_static_lighting.h"
#include "omaha\visibility\visibility_collection.h"
#include "omaha\visibility\visibility_collection_items.h"

/* ---------- constants */

#ifndef FLAG
#define FLAG(bit) (1UL << (bit))
#endif

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\visibility\\visibility_collection_objects.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool render_objects_enabled = true;
bool render_invisible_models = false;
float g_visibility_bounding_sphere_scale = 1.0f;
static float g_occlusion_max_camera_move_distance = 3.0f;

/* ---------- public code */

void c_visibility_collection::collect_objects_and_lights_from_regions(void)
{
    bool visible = !TEST_BIT(m_input->flags, _visibility_collection_ignore_objects_bit);

    static volatile unsigned long x_profile_guard = 0;
    static long x_profile_index = 0;
    if ((x_profile_guard & 1) == 0)
    {
        x_profile_guard |= 1;
        x_profile_index = profiler_add_new_definition("visibility_collect_object_and_lights", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 42);
    }
    c_profile_instance profile_scope(x_profile_index);
    if (g_profiler_collection_enabled)
    {
        profile_scope.begin();
    }

    static unsigned short x_mtp_index = 0;
    if ((x_profile_guard & 2) == 0)
    {
        x_profile_guard |= 2;
        x_mtp_index = profiler_get_index("visib", "objs_lits", _mt_color_visibility);
    }
    c_mtp_profiler_context mt_scope(x_mtp_index);

    m_object_index_map = NULL;
    if (m_input->collection_type == _visibility_collection_type_camera)
    {
        m_object_index_map = c_visible_items::get_global_items().object_index_map.get_elements();
        memset(m_object_index_map, NONE, 4096);
    }

    visible = visible && (render_objects_enabled || debug_objects);

    s_object_user_marking_data user_marking_data;
    s_object_user_marking_data * marking_data_ptr = object_marker_begin(&user_marking_data);
    long light_marker = light_marker_begin();

    for (long region_cluster_index = 0; region_cluster_index < m_input->region.cluster_count; region_cluster_index++)
    {
        visibility_cluster const * cluster = visibility_region_get_cluster(&m_input->region, region_cluster_index);
        if (visible)
        {
            s_collisoin_hierarchy_cluster_iterator cluster_iterator;
            s_object_marking_data marking_data;
            s_object_marking_data * region_marking = object_marker_begin(&marking_data);
            long local_lm = light_marker_begin();
            bool single_window = main_render_get_player_window_count() == 1;
            collision_hierarchy_cluster_test_frustum(
                cluster->cluster_reference,
                this,
                region_cluster_index,
                region_marking,
                marking_data_ptr,
                local_lm,
                light_marker,
                single_window);
            object_marker_end(region_marking);
            light_marker_end(local_lm);
        }
    }

    object_marker_end(marking_data_ptr);
    light_marker_end(light_marker);
}

void c_visibility_collection::expand_sky_object_into_real_object(long player_window_index)
{
    (void)player_window_index;
    long sky_count = c_visible_items::get_global_items().skies.get_count();
    if (sky_count > 0)
    {
        s_object_user_marking_data user_marking_data;
        s_object_user_marking_data * marking_handle = object_marker_begin(&user_marking_data);
        long sky_object_index = c_visible_items::get_global_items().skies[0];
        s_cluster_reference cluster_reference;
        cluster_reference.bsp_index = 0xFF;
        cluster_reference.cluster_index = NONE;
        c_flags<e_visible_object_heirarchy_flags, unsigned short, k_visible_object_heirarchy_flag_count, s_default_enum_string_resolver> flags;
        flags.clear();
        flags.set(_visible_object_heirarchy_visible_bit, true);
        flags.set(_visible_object_heirarchy_is_sky_bit, true);
        add_root_object(sky_object_index, 0.0f, cluster_reference, flags, false, false, NULL, marking_handle);
        object_marker_end(marking_handle);
    }
}

bool c_visibility_collection::object_was_occluded_last_frame(long object_index, long player_window_index, long * out_result)
{
    long query_result;
    bool occluded = false;
    c_player_view * view = c_player_view::get_global_player_view(player_window_index);
    bool too_far = view->m_camera_move_distance > g_occlusion_max_camera_move_distance;
    if (!too_far && visibility_enable_occlusion && screenshot_allow_instance_occlusion())
    {
        if (rasterizer_occlusions_get_result(static_cast<e_occlusion_query_types>(4), 0, object_index, player_window_index, out_result, &query_result))
        {
            occluded = (*out_result == 0);
        }
    }
    return occluded;
}

void c_visibility_collection::root_object_try_and_add_to_collection(long object_index, long region_cluster_index, bool force_visible, s_cluster_reference const & cluster_reference, s_object_cluster_payload const * payload, s_object_user_marking_data * user_marking_data)
{
    prefetch_memory(DATA_ARRAY_GET_DATA(object_header_data), DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index) * sizeof(object_header_datum));

    if (object_unmarked(object_index, user_marking_data))
    {
        bool shadow_visible = false;
        bool visible;
        bool fully_contained;

        if (true)
        {
            visible = force_visible
                || sphere_visible_through_portals(&payload->bounding_sphere_center, payload->bounding_sphere_radius * g_visibility_bounding_sphere_scale, static_cast<short>(region_cluster_index), &fully_contained)
                || TEST_BIT(m_input->flags, _visibility_collection_use_pvs_visibility);

            if (main_render_get_player_window_count() == 1)
            {
                shadow_visible = object_has_visible_shadow(object_index, visible, region_cluster_index, payload);
            }
        }
        else
        {
#line 274
            assert_tag_debug_untracked_jul_11_2011(274,
                sphere_visible_through_portals( &payload->bounding_sphere_center, payload->bounding_sphere_radius, region_cluster_index, &fully_contained) || TEST_BIT(m_input->flags, _visibility_collection_use_pvs_visibility) || object_has_visible_shadow( object_index, visible, region_cluster_index, payload));
        }

        if (visible || shadow_visible)
        {
            long occlusion_result = 0;
            prefetch_memory(DATA_ARRAY_GET_DATA(object_header_data), DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index) * sizeof(object_header_datum));

            c_flags<e_visible_object_heirarchy_flags, unsigned short, k_visible_object_heirarchy_flag_count, s_default_enum_string_resolver> flags;
            flags.set(_visible_object_heirarchy_visible_bit, visible);
            flags.set(_visible_object_heirarchy_has_visible_shadow_bit, shadow_visible);

            if (m_input->collection_type == _visibility_collection_type_camera)
            {
                if (object_was_occluded_last_frame(object_index, m_input->player_window_index, &occlusion_result))
                {
                    flags.set(_visible_object_heirarchy_occluded_bit, true);
                }
            }

            long root_object_index = add_root_object(
                object_index,
                -1.0f,
                cluster_reference,
                flags,
                true,
                flags.test(_visible_object_heirarchy_occluded_bit),
                m_object_index_map,
                user_marking_data);

            if (m_input->collection_type == _visibility_collection_type_camera && root_object_index != NONE)
            {
                s_visible_object_hierarchy * root_object = &c_visible_items::get_global_items().root_objects[root_object_index];
                root_object->occlusion_result = occlusion_result;
                root_object->flags.set(
                    _visible_object_heirarchy_camera_inside_bounds_bit,
                    camera_inside_instance_bounding_box(&payload->bounding_sphere_center, payload->bounding_sphere_radius));
            }
        }
    }
    else
    {
        bool success;
        bool contained;
        long item_index;
        success = object_mark_get_user_data(object_index, &item_index, user_marking_data);
#line 324
        assert_tag_debug_untracked_jul_11_2011(324, success);

        s_visible_object_hierarchy * root_object = &c_visible_items::get_global_items().root_objects[item_index];

        if (true)
        {
            if (m_input->region.clusters[region_cluster_index].cluster_index == NONE)
            {
                root_object->cluster_reference_count++;
            }
        }
        else
        {
            do
            {
                if (assert_is_debugger_present())
                {
                    __debugbreak();
                }
                else
                {
                    assert_halt();
                }
            } while (0);
        }

        if (get_collection_type() == _visibility_collection_type_camera && !root_object->flags.test(_visible_object_heirarchy_visible_bit))
        {
            if (force_visible || sphere_visible_through_portals(&payload->bounding_sphere_center, payload->bounding_sphere_radius, static_cast<short>(region_cluster_index), &contained))
            {
                root_object->flags.set(_visible_object_heirarchy_visible_bit, true);
            }
        }
    }
}

void c_visibility_collection::sky_object_try_and_add_to_collection(long object_index, s_object_marking_data * marking_data)
{
    if (object_unmarked(object_index, marking_data) && get_collection_type() == _visibility_collection_type_camera)
    {
        long sky_index = c_visible_items::get_global_items().skies.add();
        if (sky_index != NONE)
        {
            c_visible_items::get_global_items().skies[sky_index] = object_index;
            object_mark(object_index, marking_data);
        }
    }
}

void c_visibility_collection::light_try_and_add_to_collection(long light_index, long light_marker, long region_cluster_index, bool force_visible)
{
    if (light_unmarked(light_index, light_marker))
    {
        if (light_theoretically_produces_light(light_index, m_input->user_index, m_input->player_window_index) || debug_lights || debug_light_passes)
        {
            bool sphere_visible = true;
            float light_fade;
            float priority;
            bool inside_region;
            float light_distance = m_radius * 2.0f;

            light_calculate_priority_and_fade(light_index, &m_camera_position, light_distance, &priority, &light_fade);

            if (light_fade > 0.0f)
            {
                if (!force_visible)
                {
                    real_point3d center;
                    float radius;

                    light_get_bounding_sphere(light_index, &center, &radius);

                    if (m_input->collection_shape == _visibility_collection_shape_projections)
                    {
                        sphere_visible = visibility_region_test_sphere(&m_input->region, region_cluster_index, &center, radius, &inside_region);
                    }
                    else if (m_input->collection_shape == _visibility_collection_shape_sphere)
                    {
                        sphere_visible = point_in_sphere(&m_input->sphere_center, &center, m_input->sphere_radius + radius);
                    }
                    else
                    {
#line 402
                        assert_tag_debug_untracked_jul_11_2011(402, m_input->collection_shape==_visibility_collection_shape_pvs);
                    }
                }

                if (sphere_visible || TEST_BIT(m_input->flags, _visibility_collection_use_pvs_visibility))
                {
                    long light_item_index = c_visible_items::get_global_items().lights.add();
                    if (light_item_index != NONE)
                    {
                        s_visible_light * visible_light = &c_visible_items::get_global_items().lights[light_item_index];
                        visible_light->light_index = light_index;
                        visible_light->priority = priority;
                        visible_light->fade = light_fade;
                        light_mark(light_index, light_marker);
                    }
                    else
                    {
                        generate_event(_event_critical, "render: running out of visible lights buffer.");
                    }
                }
            }
        }
        else
        {
            light_mark(light_index, light_marker);
        }
    }
}

bool c_visibility_collection::object_has_visible_shadow(long object_index, bool visible, long region_cluster_index, s_object_cluster_payload const * payload)
{
    bool shadow_visible = false;

    if (get_collection_type() == _visibility_collection_type_camera && !(payload->visibility_flags & 0x02))
    {
        if (m_input->collection_shape == _visibility_collection_shape_projections)
        {
            if (cinematic_in_progress() && !(payload->visibility_flags & 0x40))
            {
                shadow_visible = false;
            }
            else if (visible)
            {
                shadow_visible = true;
            }
            else
            {
                real_point3d shadow_center;
                float shadow_radius;
                bool shadow_fully_contained;

                c_lightmap_shadows_view::object_shadow_get_potential_bounds(&payload->bounding_sphere_center, payload->bounding_sphere_radius, &shadow_center, &shadow_radius);
                shadow_visible = visibility_region_test_sphere(&m_input->region, region_cluster_index, &shadow_center, shadow_radius, &shadow_fully_contained);
                shadow_visible = shadow_visible && c_lightmap_shadows_view::object_shadow_visible(object_index, NULL, NULL);
            }
        }
        else
        {
            shadow_visible = true;
        }
    }

    if (get_collection_type() == _visibility_collection_type_light)
    {
        shadow_visible = true;
    }

    return shadow_visible;
}

long c_visibility_collection::add_root_object(long object_index, float lod_distance, s_cluster_reference const & cluster_reference, c_flags<e_visible_object_heirarchy_flags, unsigned short, k_visible_object_heirarchy_flag_count, s_default_enum_string_resolver> flags, bool ignore_first_person_objects, bool perform_child_object_visibility, short * object_index_map, s_object_user_marking_data * user_marking_data)
{
    long root_object_index = c_visible_items::get_global_items().root_objects.add();
    if (root_object_index != NONE)
    {
        s_visible_object_hierarchy * root_object = &c_visible_items::get_global_items().root_objects[root_object_index];
        prefetch_memory(DATUM_GET(object_header_data, object_header_datum, object_index)->datum, 0);

        root_object->flags = flags;
        root_object->visibility_object_index_count = 0;
        root_object->cluster_reference_count = 1;
        root_object->cluster_reference = cluster_reference;
        root_object->first_visibility_object_index = NONE;
        root_object->occlusion_result = NONE;

        long first_visibility_object_index = object_add_to_items(
            object_index,
            lod_distance,
            flags.test(_visible_object_heirarchy_is_sky_bit),
            ignore_first_person_objects,
            perform_child_object_visibility,
            object_index_map,
            &root_object->visibility_object_index_count);

        if (first_visibility_object_index != NONE && root_object->visibility_object_index_count != 0)
        {
            root_object->first_visibility_object_index = static_cast<unsigned short>(first_visibility_object_index);
            object_mark_with_user_data(object_index, root_object_index, user_marking_data);
        }
        else
        {
            c_visible_items::get_global_items().root_objects.delete_last_element();
            root_object_index = NONE;
        }
    }
    return root_object_index;
}

long c_visibility_collection::object_add_to_items(long object_index, float lod_distance, bool check_portals, bool ignore_first_person_objects, bool flag, short * object_index_map, unsigned short * object_count)
{
    long first_object_index_index = NONE;
    bool is_first_person = render_object_is_current_first_person(object_index);

    if (is_first_person)
    {
        long fp_index = c_visible_items::get_global_items().first_person_objects.add();
        if (fp_index != NONE)
        {
            c_visible_items::get_global_items().first_person_objects[fp_index] = object_index;
        }
    }

    if (!ignore_first_person_objects || !is_first_person)
    {
        if (!check_portals || object_visible_no_portals(object_index))
        {
            s_render_object_info render_info;
            bool add_to_rendered_objects;
            long item_slot;
            long child_index;
            object_datum * object;
            render_object_info_new(&render_info);

            if (visibility_render_objects_setup_render_info(object_index, lod_distance, flag, &render_info, &add_to_rendered_objects))
            {
                first_object_index_index = c_visible_items::get_global_items().objects.add();
                if (first_object_index_index != NONE)
                {
                    setup_object_visibility(first_object_index_index, object_index, &render_info);
                    if (object_index_map != NULL)
                    {
                        object_index_map[DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index)] = static_cast<short>(first_object_index_index);
                    }
                    (*object_count)++;
                }
            }

            if (add_to_rendered_objects)
            {
                item_slot = c_visible_items::get_global_items().rendered_objects.add();
                if (item_slot != NONE)
                {
                    c_visible_items::get_global_items().rendered_objects[item_slot] = object_index;
                }
            }

            object = static_cast<object_datum *>(object_get_and_verify_type(object_index, NONE));
            child_index = object->object.first_child_object_index;
            while (child_index != NONE)
            {
                prefetch_memory(DATA_ARRAY_GET_DATA(object_header_data), DATUM_INDEX_TO_ABSOLUTE_INDEX(child_index) * sizeof(object_header_datum));
                object_add_to_items(child_index, lod_distance, check_portals, ignore_first_person_objects, flag, object_index_map, object_count);
                object = static_cast<object_datum *>(object_get_and_verify_type(child_index, NONE));
                child_index = object->object.next_object_index;
            }
        }
    }

    return first_object_index_index;
}

void c_visibility_collection::setup_object_visibility(long visibility_object_index, long object_index, s_render_object_info * info)
{
    s_visible_object_render_visibility * visibility = &c_visible_items::get_global_items().objects[visibility_object_index];
    visibility->object_index = object_index;
    visibility->info = *info;
    visibility->flags.set(_visible_object_flag_0, visibility->info.flags.test(_visibility_object_values_flag_3));
    visibility->flags.set(_visible_object_flag_1, visibility->info.flags.test(_visibility_object_values_flag_4));
    visibility->flags.set(_visible_object_flag_2, false);
    visibility->flags.set(_visible_object_flag_3, false);
}

/* ---------- private code */

/* ---------- reverse engineering */
