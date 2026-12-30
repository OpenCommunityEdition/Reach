/* ---------- headers */

#include "graphicslib\render_object_attachments.h"

#include "graphicslib\render_time.h"
#include "omaha\camera\director.h"
#include "omaha\effects\cheap_particle_system.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\objects\cheap_light_definitions.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\render\render_transparents.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\visibility\visibility_collection_items.h"

/* ---------- public code */

void c_object_renderer::render_object_widgets(e_pass pass)
{
    long iterator;
    for (s_visible_object_render_visibility * visibility = c_visible_items::get_global_items().objects.list_iterator_new(&iterator);
        visibility;
        visibility = c_visible_items::get_global_items().objects.list_iterator_next(&iterator))
    {
        if (visibility->flags.test(_visible_object_flag_0))
            widgets_render_opaque(visibility->object_index, pass);
    }
}

void c_object_renderer::render_unattached_widgets(e_pass pass)
{
    if (!c_view_stack::get_current_stack_level())
        widgets_render_unattached(pass);
}

short first_person_get_markers_by_string_id(e_output_user_index user_index, long marker_id, object_marker * markers, long maximum_marker_count)
{
    long marker_count = 0;
    if (user_index != -1 && director_get_perspective(user_index) == _director_perspective_first_person)
    {
        for (long model_index = 0; model_index < render_object_globals.first_person_model_count - 1; model_index++)
        {
            render_first_person_model const * model = &render_object_globals.first_person_models[model_index];
            if (model->render_model_index != NONE)
            {
                render_model_definition const * definition = static_cast<render_model_definition const *>(tag_get(RENDER_MODEL_DEFINITION_TAG, model->render_model_index));
                for (long group_index = 0; group_index < definition->marker_groups.count; group_index++)
                {
                    render_model_marker_group const * group = static_cast<render_model_marker_group const *>(
                        tag_block_get_element_with_size(&definition->marker_groups, group_index, sizeof(render_model_marker_group)));
                    if (group->name == marker_id)
                    {
                        for (long marker_index = 0; marker_index < group->markers.count; marker_index++)
                        {
                            if (marker_count < maximum_marker_count)
                            {
                                render_model_marker const * marker = static_cast<render_model_marker const *>(
                                    tag_block_get_element_with_size(&group->markers, marker_index, sizeof(render_model_marker)));
                                render_model_node const * node_data = static_cast<render_model_node const *>(
                                    tag_block_get_element_with_size(&definition->nodes, marker->node_index, sizeof(render_model_node)));
                                real_matrix4x3 node_matrix = model->node_matrices[marker->node_index];
                                real_matrix4x3 bind_pose;
                                real_matrix4x3 transform;
                                real_matrix4x3 marker_matrix;
                                matrix4x3_inverse(&node_data->default_inverse_matrix, &bind_pose);
                                matrix4x3_multiply(&node_matrix, &bind_pose, &transform);
                                matrix4x3_from_point_and_quaternion(&marker_matrix, &marker->translation, &marker->rotation);
                                matrix4x3_multiply(&node_matrix, &marker_matrix, &marker_matrix);

                                markers[marker_count].node_index = marker->node_index;
                                markers[marker_count].matrix = marker_matrix;
                                markers[marker_count].node_matrix = node_matrix;
                                markers[marker_count].radius = 1.0f;
                                marker_count++;
                            }
                        }
                    }
                }
            }
        }
    }
    return static_cast<short>(marker_count);
}

void c_object_renderer::render_attachments(e_output_user_index user_index)
{
    if (render_objects_enabled)
    {
        long iterator;
        for (long * object_index = c_visible_items::get_global_items().rendered_objects.list_iterator_new(&iterator);
            object_index;
            object_index = c_visible_items::get_global_items().rendered_objects.list_iterator_next(&iterator))
        {
            render_object_attachments(user_index, *object_index);
        }
    }
}

void c_object_renderer::render_object_attachments(e_output_user_index user_index, long object_index)
{
    object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
    object_definition const * definition = static_cast<object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    long attachment_count;
    s_render_object_attachment const * attachments = static_cast<s_render_object_attachment const *>(
        object_header_block_get_with_count(object_index, &object->object.attachments, sizeof(s_render_object_attachment), &attachment_count));

    long attachment_index;
    for (attachment_index = 0; attachment_index < attachment_count && attachment_index < definition->object.attachments.count; attachment_index++)
    {
        s_global_object_attachment_block const * attachment_definition = static_cast<s_global_object_attachment_block const *>(
            tag_block_get_element_with_size(&definition->object.attachments, attachment_index, sizeof(s_global_object_attachment_block)));
        s_render_object_attachment const * attachment = &attachments[attachment_index];
        if (attachment->type != NONE && attachment->type == 3)
        {
            if (main_render_get_player_window_count() > 1 &&
                (attachment_definition->type.group_tag == 'lens' || attachment_definition->type.group_tag == k_cheap_light_definition_tag ||
                    attachment_definition->type.group_tag == 'cpem'))
                continue;

            bool is_first_person = render_object_is_first_person_or_child_weapon(user_index, object_index);
            float scale = 1.0f;
            rgb_color color = *global_real_rgb_white;
            long const k_maximum_markers = 16;
            object_marker markers[k_maximum_markers];
            long object_marker_count = 0;
            if (!is_first_person)
            {
                if (attachment_definition->marker && attachment_definition->marker != 434)
                    object_marker_count = object_get_markers_by_string_id(object_index, attachment_definition->marker, markers, k_maximum_markers);
                else
                {
                    object_marker_count = 1;
                    markers[0].matrix = *object_get_node_matrix(object_index, 0);
                }
            }
            else
                object_marker_count = first_person_get_markers_by_string_id(user_index, attachment_definition->marker, markers, k_maximum_markers);

            float scale_value;
            if (attachment_definition->primary_scale && attachment_definition->primary_scale != -1)
            {
                bool found = object_get_function_value(object_index, attachment_definition->primary_scale, object->object.definition_index, &scale_value);
                scale *= found ? scale_value : 0.0f;
            }
            if (attachment_definition->secondary_scale && attachment_definition->secondary_scale != -1)
            {
                bool found = object_get_function_value(object_index, attachment_definition->secondary_scale, object->object.definition_index, &scale_value);
                scale *= found ? scale_value : 0.0f;
            }

            if (attachment_definition->change_color_reference != _change_color_none)
                object_get_change_color(object_index, attachment_definition->change_color_reference, &color);

            if (scale > 0.0f)
            {
                switch (attachment_definition->type.group_tag)
                {
                case 'lens':
                    for (long marker_index = 0; marker_index < object_marker_count; marker_index++)
                    {
                        lens_flares_create(attachment_definition->type.index, static_cast<e_lens_flare_attachment_types>(2), object_index,
                            static_cast<unsigned short>(marker_index + attachment_index * k_maximum_markers), &markers[marker_index].matrix.position,
                            &markers[marker_index].matrix.forward, &color, 0.0f, scale, markers[marker_index].matrix.scale, is_first_person, user_index);
                    }
                    break;

                case k_cheap_light_definition_tag:
                    for (long marker_index = 0; marker_index < object_marker_count; marker_index++)
                    {
                        s_cheap_light_definition const * light_tag = static_cast<s_cheap_light_definition const *>(
                            tag_get(k_cheap_light_definition_tag, attachment_definition->type.index));
                        float render_time = g_render_time.four_hour_time;
                        rgb_color light_color;
                        light_tag->color.mapping.evaluate_color(render_time, 1.0f, &light_color);
                        float intensity = light_tag->intensity.mapping.evaluate_scalar(render_time, 1.0f);
                        scale_vector3d(reinterpret_cast<vector3d const *>(&light_color), intensity, reinterpret_cast<vector3d *>(&light_color));
                        float radius = light_tag->radius.mapping.evaluate_scalar(render_time, 1.0f);
                        intensity *= scale;
                        real_rgb_colors_multiply(&light_color, &color, &light_color);
                        c_lights_view::get()->add_cheap_screenspace_light_to_draw_list(markers[marker_index].matrix.position, radius, light_color, light_tag->falloff);
                    }
                    break;

                case 'cpem':
                    for (long marker_index = 0; marker_index < object_marker_count; marker_index++)
                    {
                        s_cheap_particle_system::add_active_emitter(&markers[marker_index].matrix.position,
                            &markers[marker_index].matrix.forward, &markers[marker_index].matrix.up, attachment_definition->type.index,
                            scale, 0.0f, 1.0f, object_index);
                    }
                    break;

                case 'ltvl':
                    {
                        real_matrix4x3 matrix = *object_get_node_matrix(object_index, 0);
                        c_transparency_renderer::add_element(&matrix.position, NULL, 0.0f, static_cast<e_transparent_sort_layer>(2),
                            c_light_volume_gpu::render_transparent_callback, reinterpret_cast<void const * const &>(scale),
                            object_index, static_cast<short>(attachment_index), 0, 0.1f, false);
                    }
                    break;
                }
            }
        }
    }

    if (main_render_get_player_window_count() == 1)
        widgets_object_submit_transparents(object_index);
    widgets_render_debug(object_index);
}
