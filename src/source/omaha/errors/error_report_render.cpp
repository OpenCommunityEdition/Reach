#include <string.h>

#include "omaha\errors\error_report_render.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\scenario\scenario.h"
#include "omaha\camera\observer.h"
#include "omaha\render\render_debug.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\errors\\error_report_render.cpp"

extern e_output_user_index first_output_user(void);

static s_error_report_render_globals error_report_render_globals = { false, true };
bool error_geometry_environment_enabled = true;
bool error_geometry_instance_enabled = true;
bool error_geometry_draw_names = true;
s_error_geometry_enabled_mapping g_error_geometry_current_mapping;
bool error_geometry_lightmap_enabled;
bool error_geometry_object_enabled;
bool error_geometry_seam_enabled;
long error_geometry_tangent_space;
long error_geometry_lightmap_lights;

void error_report_render_initialize(void)
{
    memset(&g_error_geometry_current_mapping, 0, sizeof(g_error_geometry_current_mapping));
}

void error_report_render_dispose(void)
{
    // Retail immediately returns.
}

void error_report_render_initialize_for_new_map(void)
{
    s_error_geometry_enabled_mapping old_mapping = g_error_geometry_current_mapping;
    scenario * current_scenario = global_scenario_get();
    error_report_render_mapping_get(&g_error_geometry_current_mapping);
    if (!strcmp(g_error_geometry_current_mapping.scenario_name, old_mapping.scenario_name))
    {
        for (long bsp_index = 0; bsp_index < current_scenario->structure_bsp_references.count; bsp_index++)
        {
            for (long old_index = 0; old_index < MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO; old_index++)
            {
                if (!strcmp(g_error_geometry_current_mapping.structure_names[bsp_index].get_elements(),
                    old_mapping.structure_names[old_index].get_elements()))
                {
                    g_error_geometry_current_mapping.enabled[bsp_index] = old_mapping.enabled[old_index];
                    break;
                }
            }
        }
    }
}

void error_report_render_mapping_get(s_error_geometry_enabled_mapping * mapping)
{
    memset(mapping, 0, sizeof(*mapping));
    mapping->enabled.set_all(true);
    scenario * current_scenario = global_scenario_get();
    strncpy(mapping->scenario_name, tag_get_name(global_scenario_index_get()), sizeof(mapping->scenario_name));
    for (long bsp_index = 0; bsp_index < current_scenario->structure_bsp_references.count; bsp_index++)
    {
        char * bsp_name = mapping->structure_names[bsp_index].get_elements();
        s_tag_reference const * reference = global_structure_bsp_tag_reference_get(current_scenario, bsp_index);
        memcpy(bsp_name, reference->name, reference->name_length > sizeof(mapping->scenario_name) ? sizeof(mapping->scenario_name) : reference->name_length);
        bsp_name[reference->name_length > k_tag_long_string_length - 1 ? k_tag_long_string_length - 1 : reference->name_length] = 0;
    }
}

void error_report_render_dispose_from_old_map(void)
{
    // Retail immediately returns.
}

s_static_array<bool, 16> & error_geometry_structure_enabled_get(void)
{
    return g_error_geometry_current_mapping.enabled;
}

void error_report_show_substring(char const * substring)
{
    bool found = false;
    long index;
    assert_tag_debug_untracked_jul_11_2011(203, substring);
    assert_tag_debug_untracked_jul_11_2011(204, strlen(substring)<k_tag_long_string_length);

    for (index = 0; index < k_error_substring_count; index++)
    {
        if (csstristr(error_report_render_globals.hidden[index], substring))
            csstrnzcpy(error_report_render_globals.hidden[index], "", k_tag_long_string_length);
    }

    for (index = 0; index < k_error_substring_count; index++)
    {
        if (csstristr(error_report_render_globals.shown[index], substring))
        {
            csstrnzcpy(error_report_render_globals.shown[index], substring, k_tag_long_string_length);
            found = true;
            break;
        }
    }

    if (!found)
    {
        for (index = 0; index < k_error_substring_count; index++)
        {
            if (!error_report_render_globals.shown[index][0])
            {
                csstrnzcpy(error_report_render_globals.shown[index], substring, k_tag_long_string_length);
                found = true;
                break;
            }
        }
    }

    if (!found)
        generate_event(_event_warning, "tried to filter error rendering by too many substrings - max is %d", k_error_substring_count);
}

void error_report_hide_substring(char const * substring)
{
    bool found = false;
    long index;
    assert_tag_debug_untracked_jul_11_2011(254, substring);
    assert_tag_debug_untracked_jul_11_2011(255, strlen(substring)<k_tag_long_string_length);

    for (index = 0; index < k_error_substring_count; index++)
    {
        if (csstristr(error_report_render_globals.shown[index], substring))
            csstrnzcpy(error_report_render_globals.shown[index], "", k_tag_long_string_length);
    }

    for (index = 0; index < k_error_substring_count; index++)
    {
        if (csstristr(error_report_render_globals.hidden[index], substring))
        {
            csstrnzcpy(error_report_render_globals.hidden[index], substring, k_tag_long_string_length);
            found = true;
            break;
        }
    }

    if (!found)
    {
        for (index = 0; index < k_error_substring_count; index++)
        {
            if (!error_report_render_globals.hidden[index][0])
            {
                csstrnzcpy(error_report_render_globals.hidden[index], substring, k_tag_long_string_length);
                found = true;
                break;
            }
        }
    }

    if (!found)
        generate_event(_event_warning, "tried to filter error rendering by too many substrings - max is %d", k_error_substring_count);
}

void error_report_show_all(void)
{
    error_report_render_globals.show_all = true;
    error_report_render_globals.hide_all = false;
    for (long index = 0; index < k_error_substring_count; index++)
        csstrnzcpy(error_report_render_globals.hidden[index], "", k_tag_long_string_length);
}

void error_report_hide_all(void)
{
    error_report_render_globals.hide_all = true;
    error_report_render_globals.show_all = false;
    for (long index = 0; index < k_error_substring_count; index++)
        csstrnzcpy(error_report_render_globals.shown[index], "", k_tag_long_string_length);
}

void error_report_begin_frame(void)
{
    error_report_render_globals.inside_frame = true;
    error_report_render_globals.category_count = 0;
    error_report_render_globals.geometry_count = 0;
    error_report_render_globals.unrenderable_count = 0;
    error_report_render_globals.tangent_space_count = 0;
    error_report_render_globals.lightmap_light_count = 0;
    error_report_render_globals.too_many_categories = false;
}

void error_report_end_frame(void)
{
    error_report_render_globals.inside_frame = false;
}

void error_report_render(s_tag_block const * report_categories, s_model_skinning const * skinning, long object_index, e_error_report_source source)
{
    long i;
    long closest_report_index;

    // Keep the per-frame category search and its distance limit together.
    {
        long closest_category = NONE;
        closest_report_index = NONE;
        float minimum_distance = k_real_max;

        assert_tag_debug_untracked_jul_11_2011(369, report_categories);
        vassert_tag_debug_untracked_jul_11_2011(370, error_report_render_globals.inside_frame,
            "programmers can only call error_report_render() inside of a frame");

        for (i = 0; i < report_categories->count; i++)
        {
            error_report_category const * report_category = static_cast<error_report_category const *>(
                tag_block_get_element_with_size(report_categories, i, sizeof(error_report_category)));
            long type_index = NONE;
            long report_index;
            for (long index = 0; index < error_report_render_globals.category_count; index++)
            {
                if (!strncmp(error_report_render_globals.category_names[index], report_category->name,
                    strlen(error_report_render_globals.category_names[index])))
                {
                    type_index = index;
                    break;
                }
            }

            if (type_index == NONE)
            {
                if (error_report_render_globals.category_count < k_error_category_count)
                {
                    type_index = error_report_render_globals.category_count;
                    error_report_render_globals.category_count++;
                    error_report_render_globals.category_names[type_index] = report_category->name;
                    error_report_render_globals.geometry_counts[type_index] = 0;
                    error_report_render_globals.unrenderable_counts[type_index] = 0;
                    error_report_render_globals.tangent_space_counts[type_index] = 0;
                }
                else
                    error_report_render_globals.too_many_categories = true;
            }

            for (report_index = 0; report_index < report_category->reports.count; report_index++)
            {
                error_report const * report = static_cast<error_report const *>(
                    tag_block_get_element_with_size(&report_category->reports, report_index, sizeof(error_report)));
                bool strings_visible, show_through_geometry;
                if (source == _error_report_source_default || report->source == _error_report_source_default ||
                    (report->source == _error_report_source_environment && error_geometry_environment_enabled) ||
                    (report->source == _error_report_source_instance && error_geometry_instance_enabled) ||
                    (report->source == _error_report_source_lightmap && error_geometry_lightmap_enabled))
                {
                    if (report->flags & 2)
                    {
                        error_report_render_globals.tangent_space_count++;
                        if (type_index != NONE)
                            error_report_render_globals.tangent_space_counts[type_index]++;
                    }
                    else if (report->flags & 8)
                    {
                        error_report_render_globals.lightmap_light_count++;
                        if (type_index != NONE)
                            error_report_render_globals.lightmap_light_counts[type_index]++;
                    }
                    else if (report->flags & 1)
                    {
                        error_report_render_globals.geometry_count++;
                        if (type_index != NONE)
                            error_report_render_globals.geometry_counts[type_index]++;
                    }
                    else
                    {
                        error_report_render_globals.unrenderable_count++;
                        if (type_index != NONE)
                            error_report_render_globals.unrenderable_counts[type_index]++;
                    }

                    if ((report->flags & 1) && error_report_visible(report_category, report))
                    {
                        bool comments_visible;
                        real_point3d center;
                        float distance;
                        error_report_get_render_properties(report_category, report, skinning, object_index,
                            &show_through_geometry, &strings_visible, &comments_visible, &center, &distance);
                        if (distance < minimum_distance)
                        {
                            closest_category = i;
                            closest_report_index = report_index;
                            minimum_distance = distance;
                        }

                        if (report_category->reports.count < 1000 || distance < 100.0f)
                        {
                            long element_index;
                            real_matrix4x3 matrix;

                            for (element_index = 0; element_index < report->lines.count; element_index++)
                            {
                                error_report_line const * line = static_cast<error_report_line const *>(
                                    tag_block_get_element_with_size(&report->lines, element_index, sizeof(error_report_line)));
                                real_point3d p0 = error_report_skin_point(&line->points[0], skinning, object_index, report->node_index, NULL);
                                real_point3d p1 = error_report_skin_point(&line->points[1], skinning, object_index, report->node_index, NULL);
                                render_debug_line(true, &p0, &p1, &line->color);
                            }

                            for (element_index = 0; element_index < report->triangles.count; element_index++)
                            {
                                error_report_triangle const * triangle = static_cast<error_report_triangle const *>(
                                    tag_block_get_element_with_size(&report->triangles, element_index, sizeof(error_report_triangle)));
                                real_point3d p0 = error_report_skin_point(&triangle->points[0], skinning, object_index, report->node_index, NULL);
                                real_point3d p1 = error_report_skin_point(&triangle->points[1], skinning, object_index, report->node_index, NULL);
                                real_point3d vertex2 = error_report_skin_point(&triangle->points[2], skinning, object_index, report->node_index, NULL);
                                render_debug_triangle(true, &p0, &p1, &vertex2, &triangle->color);
                            }

                            if (strings_visible && error_geometry_draw_names)
                            {
                                bool drew_comment = false;
                                if (comments_visible)
                                {
                                    for (element_index = 0; element_index < report->comments.count; element_index++)
                                    {
                                        error_report_comment const * comment = static_cast<error_report_comment const *>(
                                            tag_block_get_element_with_size(&report->comments, element_index, sizeof(error_report_comment)));
                                        real_point3d position = error_report_skin_point(&comment->point, skinning, object_index, report->node_index, &matrix);
                                        render_debug_string_at_point(&position, static_cast<char const *>(
                                            tag_data_get_pointer(&comment->text, 0, comment->text.size)), &comment->color);
                                        drew_comment = true;
                                    }
                                }
                                if (!drew_comment)
                                {
                                    if ((report->flags & 16) && report->report_key != NONE)
                                    {
                                        char buffer[k_tag_long_string_length];
                                        render_debug_string_at_point(&center, csnzprintf(buffer, sizeof(buffer), "%s %d",
                                            report_category->name, report->report_key), &report->color);
                                    }
                                    else
                                        render_debug_string_at_point(&center, report_category->name, &report->color);
                                }
                            }
                        }
                    }
                }
            }
        }

        if (closest_category != NONE && closest_report_index != NONE && minimum_distance < 2.0f)
        {
            error_report_category const * report_category = static_cast<error_report_category const *>(
                tag_block_get_element_with_size(report_categories, closest_category, sizeof(error_report_category)));
            error_report const * report = static_cast<error_report const *>(
                tag_block_get_element_with_size(&report_category->reports, closest_report_index, sizeof(error_report)));
            if (report->text.size > 1)
                status_printf("%s", report->text.address);
        }
    }
}

void error_report_list(void)
{
    long category_index;
    if (!error_report_render_globals.category_count)
        output_message("no error reports to list");
    else if (!error_report_render_globals.geometry_count && !error_report_render_globals.unrenderable_count &&
        !error_report_render_globals.tangent_space_count && !error_report_render_globals.lightmap_light_count)
        output_message("no errors found");
    else
    {
        bool first = true;

        if (error_report_render_globals.geometry_count > 0)
        {
            if (first)
                output_message_block_begin();
            output_message("%d error geometry reports%s:", error_report_render_globals.geometry_count,
                error_report_render_globals.too_many_categories ? " (TOO MANY TYPES TO LIST)" : "");
            for (category_index = 0; category_index < error_report_render_globals.category_count; category_index++)
            {
                char const * category_name = error_report_render_globals.category_names[category_index];
                long count = error_report_render_globals.geometry_counts[category_index];
                if (count > 0)
                    output_message("%4d %s", count, category_name);
            }
            if (first)
            {
                output_message_block_end();
                first = false;
            }
        }

        if (error_report_render_globals.unrenderable_count > 0)
        {
            if (first)
                output_message_block_begin();
            output_message("%d unrenderable errors%s:", error_report_render_globals.unrenderable_count,
                error_report_render_globals.too_many_categories ? " (TOO MANY TYPES TO LIST)" : "");
            for (category_index = 0; category_index < error_report_render_globals.category_count; category_index++)
            {
                char const * category_name = error_report_render_globals.category_names[category_index];
                long count = error_report_render_globals.unrenderable_counts[category_index];
                if (count > 0)
                    output_message("%4d %s", count, category_name);
            }
            if (first)
            {
                output_message_block_end();
                first = false;
            }
        }

        if (error_report_render_globals.tangent_space_count > 0)
        {
            if (first)
                output_message_block_begin();
            output_message("%d tangentspace errors%s:", error_report_render_globals.tangent_space_count,
                error_report_render_globals.too_many_categories ? " (TOO MANY TYPES TO LIST)" : "");
            for (category_index = 0; category_index < error_report_render_globals.category_count; category_index++)
            {
                char const * category_name = error_report_render_globals.category_names[category_index];
                long count = error_report_render_globals.tangent_space_counts[category_index];
                if (count > 0)
                    output_message("%4d %s", count, category_name);
            }
            if (first)
            {
                output_message_block_end();
                first = false;
            }
        }

        if (error_report_render_globals.lightmap_light_count > 0)
        {
            if (first)
                output_message_block_begin();
            output_message("%d lightmap light errors%s:", error_report_render_globals.lightmap_light_count,
                error_report_render_globals.too_many_categories ? " (TOO MANY TYPES TO LIST)" : "");
            for (category_index = 0; category_index < error_report_render_globals.category_count; category_index++)
            {
                char const * category_name = error_report_render_globals.category_names[category_index];
                long count = error_report_render_globals.lightmap_light_counts[category_index];
                if (count > 0)
                    output_message("%4d %s", count, category_name);
            }
            if (first)
            {
                output_message_block_end();
                first = false;
            }
        }
    }
}

bool error_report_active(void)
{
    bool active = false;
    if (error_report_render_globals.hide_all)
    {
        for (long index = 0; index < k_error_substring_count; index++)
        {
            if (error_report_render_globals.shown[index][0])
            {
                active = true;
                break;
            }
        }
    }
    else
        active = true;
    return active;
}

bool error_report_visible(error_report_category const * report_category, error_report const * report)
{
    if (report->flags & 2)
        return error_geometry_tangent_space > 0;
    else if (report->flags & 8)
        return error_geometry_lightmap_lights > 0;
    else if (error_report_shown(report_category, report))
        return true;
    else if (error_report_render_globals.hide_all)
    {
        assert_tag_debug_untracked_jul_11_2011(732, !error_report_render_globals.show_all);
        return false;
    }
    else if (error_report_hidden(report_category, report))
        return false;
    else
        return true;
}

void error_report_get_render_properties(error_report_category const * report_category, error_report const * report,
    s_model_skinning const * skinning, long object_index, bool * out_show_through_geometry, bool * out_strings_visible,
    bool * out_comments_visible, real_point3d * out_center, float * out_distance)
{
    s_observer_result const * camera = observer_try_and_get_camera(first_output_user());
    bool show_through_geometry = false;
    bool strings_visible = false;
    float camera_distance;

    // Calculate visibility relative to the report's transformed center.
    {
        bool comments_visible = false;
        camera_distance = 0.0f;
        real_point3d center;
        assert_tag_debug_untracked_jul_11_2011(763, report_category && report);

        center.x = (report->bounds.x0 + report->bounds.x1) / 2.0f;
        center.y = (report->bounds.y0 + report->bounds.y1) / 2.0f;
        center.z = (report->bounds.z0 + report->bounds.z1) / 2.0f;
        if (skinning && report->node_index >= 0 && report->node_index < skinning->base_node_matrix_count)
            model_skinning_transform_point(skinning, report->node_index, &center, &center);
        else if (object_index != NONE)
        {
            real_matrix4x3 matrix;
            if (report->node_index == NONE)
                object_get_world_matrix(object_index, &matrix);
            else
                matrix = *object_get_node_matrix(object_index, static_cast<short>(report->node_index));
            matrix4x3_transform_point(&matrix, &center, &center);
        }

        if (camera)
        {
            camera_distance = distance3d(&center, &camera->position);
            if (camera->position.x > report->bounds.x0 - 4.0f && camera->position.x < report->bounds.x1 + 4.0f &&
                camera->position.y > report->bounds.y0 - 4.0f && camera->position.y < report->bounds.y1 + 4.0f &&
                camera->position.z > report->bounds.z0 - 4.0f && camera->position.z < report->bounds.z1 + 4.0f)
                comments_visible = true;
        }

        if (((report->flags & 2) && error_geometry_tangent_space >= 2) ||
            ((report->flags & 8) && error_geometry_lightmap_lights >= 2))
            show_through_geometry = true;

        if (((report->flags & 2) && error_geometry_tangent_space < 3) ||
            ((report->flags & 8) && error_geometry_lightmap_lights < 3))
        {
            // These display modes suppress labels even when the category is explicitly shown.
        }
        else if (error_report_shown(report_category, report) || error_report_render_globals.show_all)
            strings_visible = true;

        assert_tag_debug_untracked_jul_11_2011(822, (out_show_through_geometry != NULL) && (out_strings_visible != NULL) && (out_comments_visible != NULL));
        *out_show_through_geometry = show_through_geometry;
        *out_strings_visible = strings_visible;
        *out_comments_visible = comments_visible && strings_visible;
        *out_center = center;
        *out_distance = camera_distance;
    }
}

bool error_report_requires_skinning(s_tag_block const * report_categories)
{
    bool required = false;
    for (long category_index = 0; category_index < report_categories->count && !required; category_index++)
    {
        error_report_category const * category = static_cast<error_report_category const *>(
            tag_block_get_element_with_size(report_categories, category_index, sizeof(error_report_category)));
        for (long report_index = 0; report_index < category->reports.count && !required; report_index++)
        {
            error_report const * report = static_cast<error_report const *>(
                tag_block_get_element_with_size(&category->reports, report_index, sizeof(error_report)));
            required = report->node_index > 0;
        }
    }
    return required;
}

bool error_report_hidden(error_report_category const * report_category, error_report const * report)
{
    bool hidden = false;
    if (report->flags & 2)
        hidden = error_geometry_tangent_space <= 0;
    else if (report->flags & 8)
        hidden = error_geometry_lightmap_lights <= 0;
    else
    {
        for (long index = 0; index < k_error_substring_count; index++)
        {
            if (error_report_render_globals.hidden[index][0] && csstristr(report_category->name, error_report_render_globals.hidden[index]))
            {
                hidden = true;
                break;
            }
        }
    }
    return hidden;
}

bool error_report_shown(error_report_category const * report_category, error_report const * report)
{
    bool shown = false;
    if (report->flags & 2)
        shown = error_geometry_tangent_space >= 2;
    else if (report->flags & 8)
        shown = error_geometry_lightmap_lights >= 2;
    else
    {
        for (long index = 0; index < k_error_substring_count; index++)
        {
            if (error_report_render_globals.shown[index][0] && csstristr(report_category->name, error_report_render_globals.shown[index]))
            {
                shown = true;
                break;
            }
        }
    }
    return shown;
}

real_point3d error_report_skin_point(error_report_point const * point, s_model_skinning const * skinning,
    long object_index, long node_index, real_matrix4x3 * out_matrix)
{
    real_point3d position;
    assert_tag_debug_untracked_jul_11_2011(937, point);
    if (skinning)
    {
        real_matrix4x3 matrix;
        model_skinning_build_blended_matrix(skinning, point->node_indices, point->node_weights, 4, &matrix);
        matrix4x3_transform_point(&matrix, &point->position, &position);
        if (out_matrix)
            *out_matrix = matrix;
    }
    else if (object_index != NONE)
    {
        real_matrix4x3 matrix;
        if (node_index == NONE)
            object_get_world_matrix(object_index, &matrix);
        else
            matrix = *object_get_node_matrix(object_index, static_cast<short>(node_index));
        matrix4x3_transform_point(&matrix, &point->position, &position);
        if (out_matrix)
            *out_matrix = matrix;
    }
    else
        position = point->position;
    return position;
}
