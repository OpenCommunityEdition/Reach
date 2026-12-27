/* ---------- headers */

#include "omaha\render\render_error_report.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\errors\error_report_render.h"
#include "omaha\game\game_globals.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\models\model_skinning.h"
#include "omaha\models\models.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\collision_bsp_references.h"
#include "omaha\physics\collision_model_definitions.h"
#include "omaha\physics\collision_models.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\render\render_objects.h"
#include "omaha\render\views\render_player_view.h"
#include "omaha\render\views\render_view.h"
#include "omaha\scenario\scenario.h"
#include "omaha\structures\structure_bsp_definitions.h"
#include "omaha\structures\structure_seam_definitions.h"
#include "omaha\structures\structure_seams.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\visibility\visibility_collection.h"
#include "omaha\visibility\visibility_collection_items.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_error_report.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void render_report_error_report_model_begin(long object_index, long collision_model_index, long render_model_index, real_matrix4x3 const * object_node_matrices, long object_node_matrix_count, bool first_person, c_big_flags_typed_no_init<long, 256> render_only_node_flags);
static bool render_debug_drawing_active(void);

/* ---------- globals */

bool render_debug_safe_frame_bounds = false;
static short render_debug_texture_index = 0;
char render_debug_marker_name_filter[32];

static long x_stack_level = 0;

/* ---------- public code */

void render_debug_colorbars(long arg)
{
    (void)arg;
}

void render_report_render_debug(e_output_user_index user_index, bool draw_environment)
{
    if (render_debug_drawing_active())
    {
        error_report_begin_frame();
        if (error_geometry_object_enabled || render_report_needs_model_debug() || debug_render_model_nodes || debug_render_model_markers)
        {
            long iterator;
            for (s_visible_object_hierarchy * visibility_root_object = c_visible_items::get_global_items().root_objects.list_iterator_new(&iterator);
                visibility_root_object != NULL;
                visibility_root_object = c_visible_items::get_global_items().root_objects.list_iterator_next(&iterator))
            {
                if (visibility_root_object->first_visibility_object_index != NONE && visibility_root_object->visibility_object_index_count > 0)
                {
                    s_visible_object_render_visibility const * visibility_object = &c_visible_items::get_global_items().objects[visibility_root_object->first_visibility_object_index];
                    bool first_person = render_object_is_first_person_or_child_weapon(user_index, visibility_object->object_index);
                    if (first_person)
                    {
                        for (long render_model_index_index = 0; render_model_index_index < render_object_globals.first_person_model_count - 1; render_model_index_index++)
                        {
                            render_first_person_model const * first_person_model = &render_object_globals.first_person_models[render_model_index_index];
                            if (first_person_model->render_model_index != NONE)
                            {
                                c_big_flags_typed_no_init<long, 256> flags;
                                flags.clear();
                                render_report_error_report_model_begin(
                                    first_person_model->object_index,
                                    NONE,
                                    first_person_model->render_model_index,
                                    first_person_model->node_matrices,
                                    120,
                                    first_person,
                                    flags);
                            }
                        }
                    }
                    else
                    {
                        object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(visibility_object->object_index, 0xFFFFFFFFUL));
                        s_object_definition const * definition = static_cast<s_object_definition const *>(tag_get('obje', object->object.definition_index));
                        if (definition->model_definition_index != NONE)
                        {
                            s_model_definition const * model_definition = static_cast<s_model_definition const *>(tag_get('hlmt', definition->model_definition_index));
                            if (model_definition->render_model.index != NONE)
                            {
                                long node_count;
                                real_matrix4x3 const * node_matrices = object_get_node_matrices(visibility_object->object_index, &node_count);
                                render_report_error_report_model_begin(
                                    visibility_object->object_index,
                                    model_definition->collision_model.index,
                                    model_definition->render_model.index,
                                    node_matrices,
                                    node_count,
                                    first_person,
                                    model_definition->active_nodes);
                            }
                        }
                    }
                }
            }
        }
        if (draw_environment)
        {
            render_report_draw_environment_error_report();
        }
        error_report_end_frame();
    }

    if (render_debug_safe_frame_bounds)
    {
        short_rectangle2d bounds;
        real_point2d corners[4];
        c_rasterizer::get_fullscreen_render_title_safe_pixel_bounds(&bounds);
        corners[0].x = static_cast<float>(bounds.x0);
        corners[0].y = static_cast<float>(bounds.y0);
        corners[1].x = static_cast<float>(bounds.x1);
        corners[1].y = static_cast<float>(bounds.y0);
        corners[2].x = static_cast<float>(bounds.x1);
        corners[2].y = static_cast<float>(bounds.y1);
        corners[3].x = static_cast<float>(bounds.x0);
        corners[3].y = static_cast<float>(bounds.y1);
        render_debug_line2d(&corners[0], &corners[1], global_real_argb_white);
        render_debug_line2d(&corners[1], &corners[2], global_real_argb_white);
        render_debug_line2d(&corners[2], &corners[3], global_real_argb_white);
        render_debug_line2d(&corners[3], &corners[0], global_real_argb_white);
    }

    {
        s_game_globals * game_globals = scenario_get_game_globals();
        c_rasterizer_globals const * rasterizer_globals = (game_globals->rasterizer_globals.index != NONE)
            ? static_cast<c_rasterizer_globals const *>(tag_get('rasg', game_globals->rasterizer_globals.index))
            : NULL;
        s_tag_reference const * texture_reference = rasterizer_globals->get_default_texture_ref(3);
        if (NONE != texture_reference->index && NONE != render_debug_texture_index)
        {
        }
    }
}

bool render_report_needs_model_debug(void)
{
    return debug_render_model_point_counts
        || debug_render_model_vertex_counts
        || debug_render_model_triangle_counts
        || debug_render_model_collision_vertex_counts
        || debug_render_model_collision_surface_counts
        || debug_render_model_texture_usage
        || debug_render_model_geometry_usage
        || debug_render_model_all_costs
        || debug_render_model_names;
}

void render_report_error_report_model_end(long object_index, long collision_model_index, long render_model_index, long level_of_detail, long current_vertices, long hidden_vertices, long current_bitmap_k, long hidden_bitmap_k, real_matrix4x3 const * node_matrix)
{
    (void)collision_model_index;

    if (render_report_needs_model_debug())
    {
        object_datum const * object = (object_index == NONE) ? NULL : static_cast<object_datum const *>(object_get_and_verify_type(object_index, 0xFFFFFFFFUL));
        static argb_color const * detail_level_colors[k_geometry_detail_level_count] =
        {
            global_real_argb_green,
            global_real_argb_yellow,
        };
        bool printed_anything = false;
#line 226
        assert_tag_debug_untracked_jul_11_2011(226, level_of_detail>=0 &&level_of_detail<k_geometry_detail_level_count);
        argb_color const * color = detail_level_colors[level_of_detail];
        char tempstring[256];
        csstrnzcpy(tempstring, "", sizeof(tempstring));

        if (debug_render_model_names || debug_render_model_all_costs)
        {
            char const * render_model_name = tag_get_name(render_model_index);
            render_model_name = tag_name_strip_path(render_model_name);
            csnzappendf(tempstring, sizeof(tempstring), "%s'%s'", printed_anything ? "/" : "", render_model_name);
            printed_anything = true;
        }

        if (object != NULL
            && (debug_render_model_collision_vertex_counts || debug_render_model_collision_surface_counts || debug_render_model_all_costs))
        {
            collision_model_instance instance;
            if (collision_model_instance_new(&instance, object_index))
            {
                collision_model_bsp_iterator iterator;
                long vertex_count = 0;
                long surface_count = 0;
                collision_model_bsp_iterator_new(&iterator, instance.model, instance.collision_model, instance.region_permutation_indices);
                while (collision_model_bsp_iterator_next(&iterator))
                {
                    vertex_count += iterator.bsp.get_vertex_count();
                    surface_count += iterator.bsp.get_surface_count();
                }

                if (debug_render_model_collision_vertex_counts || debug_render_model_all_costs)
                {
                    csnzappendf(tempstring, sizeof(tempstring), "%scv%d", printed_anything ? "|n" : "", vertex_count);
                    printed_anything = true;
                }

                if (debug_render_model_collision_surface_counts || debug_render_model_all_costs)
                {
                    csnzappendf(tempstring, sizeof(tempstring), "%scs%d", printed_anything ? "/" : "", surface_count);
                    printed_anything = true;
                }
            }
        }

        if (debug_render_model_texture_usage || debug_render_model_all_costs)
        {
            csnzappendf(tempstring, sizeof(tempstring), "%stx %d/%dk", printed_anything ? "|n" : "", current_bitmap_k, hidden_bitmap_k);
            printed_anything = true;
        }

        if (debug_render_model_geometry_usage || debug_render_model_all_costs)
        {
            csnzappendf(tempstring, sizeof(tempstring), "%sgm %d/%d", printed_anything ? "|n" : "", current_vertices, hidden_vertices);
            printed_anything = true;
        }

        real_point3d position;
        if (object != NULL)
        {
            point_from_line3d(&object->object.position, global_up3d, object->object.object_bounding_radius, &position);
        }
        else
        {
            position = node_matrix->origin;
        }

        render_debug_string_at_point(&position, tempstring, color);
    }
}

void render_report_draw_environment_error_report(void)
{
    s_cluster_reference camera_cluster_reference;
    reinterpret_cast<c_world_view *>(c_player_view::get_current())->get_starting_cluster(c_player_view::get_view_stack_element(), &camera_cluster_reference);

    long debug_structure_bsp_index = global_structure_bsp_is_active(camera_cluster_reference.bsp_index)
        ? camera_cluster_reference.bsp_index
        : global_structure_bsp_first_active_index_get();

    for (long structure_bsp_index = global_structure_bsp_first_active_index_get();
        structure_bsp_index != NONE;
        structure_bsp_index = global_structure_bsp_next_active_index_get(structure_bsp_index))
    {
        if (error_geometry_structure_enabled_get()[structure_bsp_index] && get_global_camera_collection()->get_bsp_visible(structure_bsp_index))
        {
            error_report_render(&global_structure_bsp_get(structure_bsp_index)->error_geometry, NULL, NONE, _error_report_source_environment);
        }
    }

    // Lightmap error geometry reporting is compiled out of this build (mirrors Halo 3),
    // leaving an empty branch that still advances the /Od scratch register ring by two.
    if (error_geometry_lightmap_enabled)
    {
    }
    if (s_structure_seams const * seams = global_structure_seams_get())
    {
        if (error_geometry_seam_enabled)
        {
            error_report_render(&seams->error_geometry, NULL, NONE, _error_report_source_default);
        }
        structure_seams_runtime_render_debug(
            debug_structure_bsp_index,
            debug_structure_seams,
            debug_structure_seam_triangles,
            debug_structure_seam_triangles_status,
            debug_structure_seam_index);
    }

    if (debug_structure_seam_identical_instances)
    {
        structure_seams_duplicate_instances_render_debug();
    }
}

void render_model_marker_name_filter(char const * filter)
{
    csnzprintf(render_debug_marker_name_filter, sizeof(render_debug_marker_name_filter), "%s", filter);
}

/* ---------- private code */

static void render_report_error_report_model_begin(long object_index, long collision_model_index, long render_model_index, real_matrix4x3 const * object_node_matrices, long object_node_matrix_count, bool first_person, c_big_flags_typed_no_init<long, 256> render_only_node_flags)
{
    (void)object_node_matrix_count;
#line 319
    assert_tag_debug_untracked_jul_11_2011(319, object_index!=NONE);
    s_model_skinning const * skinning;
    if (!should_render_debug_object(object_index))
    {
        return;
    }

    {
        skinning = NULL;
        x_stack_level++;
        s_object_definition const * definition = static_cast<s_object_definition const *>(tag_get('obje', static_cast<object_datum const *>(object_get_and_verify_type(object_index, 0xFFFFFFFFUL))->object.definition_index));
        long level_of_detail = 0;

        if (render_model_index != NONE
            && (error_report_requires_skinning(&static_cast<render_model_definition const *>(tag_get('mode', render_model_index))->errors)
                || collision_model_index != NONE && error_report_requires_skinning(&static_cast<collision_model_definition const *>(tag_get('coll', collision_model_index))->errors)
                || debug_render_model_nodes
                || debug_render_model_markers))
        {
            static s_model_skinning skinning_storage;
            memset(&skinning_storage, 0, sizeof(skinning_storage));
            skinning_storage.base_node_matrix_count = static_cast<unsigned short>(render_model_build_skinning_for_base_nodes(render_model_index, object_node_matrices, skinning_storage.matrices));
            skinning = &skinning_storage;
        }

        if (render_model_index != NONE)
        {
            error_report_render(&static_cast<render_model_definition const *>(tag_get('mode', render_model_index))->errors, skinning, NONE, _error_report_source_default);
        }

        if (collision_model_index != NONE)
        {
            error_report_render(&static_cast<collision_model_definition const *>(tag_get('coll', collision_model_index))->errors, NULL, object_index, _error_report_source_default);
        }

        if (render_model_index != NONE)
        {
            render_model_definition const * model = static_cast<render_model_definition const *>(tag_get('mode', render_model_index));
#line 378
            assert_tag_debug_untracked_jul_11_2011(378, !skinning || skinning->base_node_matrix_count<MAXIMUM_NODES_PER_MODEL);
            real_matrix4x3 new_worldspace_matrices[MAXIMUM_NODES_PER_MODEL];
            long node_index;
            real_matrix4x3 node_world_matrix;

            for (node_index = 0; node_index < model->nodes.count; node_index++)
            {
                render_model_node const * node = static_cast<render_model_node const *>(tag_block_get_element_with_size(&model->nodes, node_index, sizeof(render_model_node)));
                if (skinning != NULL)
                {
                    model_skinning_get_node_matrix(skinning, node_index, &node_world_matrix);
                }
                else
                {
                    node_world_matrix = *global_identity4x3;
                }
                real_matrix4x3 default_node_matrix;
                matrix4x3_inverse(&node->default_inverse_matrix, &default_node_matrix);
                matrix4x3_multiply(&node_world_matrix, &default_node_matrix, &new_worldspace_matrices[node_index]);
            }

            if (debug_render_model_nodes && skinning != NULL)
            {
                for (node_index = 0; node_index < model->nodes.count; node_index++)
                {
                    render_model_node const * node = static_cast<render_model_node const *>(tag_block_get_element_with_size(&model->nodes, node_index, sizeof(render_model_node)));
                    if (node->parent_node_index != NONE)
                    {
                        render_debug_line(true, &new_worldspace_matrices[node_index].origin, &new_worldspace_matrices[node->parent_node_index].origin, global_real_argb_white);
                    }
                    argb_color const * text_color = global_real_argb_white;
                    if (render_only_node_flags.test(node_index))
                    {
                        text_color = global_real_argb_yellow;
                    }
                    render_debug_string_at_point(&new_worldspace_matrices[node_index].origin, string_id_get_string_const(node->name), text_color);
                    render_debug_matrix(true, &new_worldspace_matrices[node_index], 0.05f);
                }
            }

            if (debug_render_model_markers)
            {
                object_datum const * object = (object_index == NONE) ? NULL : static_cast<object_datum const *>(object_get_and_verify_type(object_index, 0xFFFFFFFFUL));

                for (long marker_group_index = 0; marker_group_index < model->marker_groups.count; marker_group_index++)
                {
                    render_model_marker_group const * marker_group = static_cast<render_model_marker_group const *>(tag_block_get_element_with_size(&model->marker_groups, marker_group_index, sizeof(render_model_marker_group)));

                    for (long marker_index = 0; marker_index < marker_group->markers.count; marker_index++)
                    {
                        render_model_marker const * marker = static_cast<render_model_marker const *>(tag_block_get_element_with_size(&marker_group->markers, marker_index, sizeof(render_model_marker)));
                        bool marker_active = true;

                        if (object != NULL && marker->region_index != NONE)
                        {
                            long region_count;
                            char * region_permutation_indices;
                            object_get_region_information(object_index, &region_count, &region_permutation_indices, NULL);
#line 447
                            assert_tag_debug_untracked_jul_11_2011(447, region_count==model->regions.count);
#line 449
                            assert_tag_debug_untracked_jul_11_2011(449, marker->region_index>=0 && marker->region_index<region_count);
                            marker_active = (region_permutation_indices[marker->region_index] == marker->permutation_index);
                        }

                        if (marker_active)
                        {
                            if (marker->node_index >= 0 && marker->node_index < model->nodes.count)
                            {
                                real_matrix4x3 matrix;
                                matrix4x3_from_point_and_quaternion(&matrix, &marker->translation, &marker->rotation);
                                matrix4x3_multiply(&new_worldspace_matrices[marker->node_index], &matrix, &matrix);
                                char const * marker_name = string_id_get_string_const(marker_group->name);
                                if (render_debug_marker_name_filter[0] == '\0' || csstristr(marker_name, render_debug_marker_name_filter) != NULL)
                                {
                                    render_debug_matrix(true, &matrix, 0.05f);
                                    render_debug_string_at_point(&matrix.origin, marker_name, global_real_argb_white);
                                }
                            }
                            else
                            {
                                generate_event(_event_error, "render: marker reference invalid node from model\n");
                            }
                        }
                    }
                }
            }
        }

        {
            long current_vertices = 0;
            long hidden_vertices = 0;
            long current_bitmap_k = 0;
            long hidden_bitmap_k = 0;
            calculate_model_resource_usage(
                object_index,
                first_person ? NONE : definition->model_definition_index,
                render_model_index,
                NULL,
                NULL,
                NULL,
                &current_vertices,
                &hidden_vertices,
                &current_bitmap_k,
                &hidden_bitmap_k);
            render_report_error_report_model_end(
                object_index,
                collision_model_index,
                render_model_index,
                level_of_detail,
                current_vertices,
                hidden_vertices,
                current_bitmap_k,
                hidden_bitmap_k,
                object_get_node_matrix(object_index, 0));
        }

        if (!first_person && object_index != NONE && x_stack_level < 6)
        {
            object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, 0xFFFFFFFFUL));
            long child_object_index = object->object.first_child_object_index;
            while (child_object_index != NONE)
            {
                object_datum const * child_object = static_cast<object_datum const *>(object_get_and_verify_type(child_object_index, 0xFFFFFFFFUL));
                s_object_definition const * child_definition = static_cast<s_object_definition const *>(tag_get('obje', child_object->object.definition_index));
                if (child_definition->model_definition_index != NONE)
                {
                    s_model_definition const * model_definition = static_cast<s_model_definition const *>(tag_get('hlmt', child_definition->model_definition_index));
                    long node_count;
                    real_matrix4x3 const * node_matrices = object_get_node_matrices(child_object_index, &node_count);
                    render_report_error_report_model_begin(
                        child_object_index,
                        model_definition->collision_model.index,
                        model_definition->render_model.index,
                        node_matrices,
                        node_count,
                        first_person,
                        render_only_node_flags);
                }
                child_object_index = child_object->object.next_object_index;
            }
        }

        if (object_index != NONE)
        {
            x_stack_level--;
        }
    }
}

static bool render_debug_drawing_active(void)
{
    bool active = false;
    active = debug_render_model_point_counts
        || debug_render_model_vertex_counts
        || debug_render_model_triangle_counts
        || debug_render_model_collision_vertex_counts
        || debug_render_model_collision_surface_counts
        || debug_render_model_texture_usage
        || debug_render_model_geometry_usage
        || debug_render_model_all_costs
        || debug_render_model_names
        || debug_render_model_nodes
        || debug_render_model_markers
        || (debug_structure_seams && structure_seams_have_errors())
        || debug_structure_seam_triangles
        || debug_structure_seam_identical_instances;
    active = active || error_report_active();
    return active;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
