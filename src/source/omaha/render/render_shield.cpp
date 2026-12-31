/* ---------- headers */

#include "omaha\render\render_shield.h"

#include <xtl.h>
#include <d3d9.h>
#include <string.h>
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\effects\shield_impact_definitions.h"
#include "omaha\math\color_math.h"
#include "omaha\math\random_math.h"
#include "omaha\rasterizer\rasterizer_globals.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render\render.h"
#include "omaha\render\render_information.h"
#include "omaha\render\render_shield_parts.h"
#include "omaha\render\render_transparents.h"
#include "omaha\render\views\render_first_person_view.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\tag_files\string_ids.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_shield.cpp"

extern float object_get_active_shield_vitality(long object_index);
extern float object_get_function_value_simple(long object_index, long function_name, long owner_object_index);
extern rgb_color * scale_real_rgb_color(rgb_color const * color, float scale, rgb_color * result);
extern rgb_color * subtract_real_rgb_colors(rgb_color const * a, rgb_color const * b, rgb_color * result);

bool render_debug_shield_instrumentation;
bool render_function_instrumentation;
static float shield_depth_bias = -0.05f;
static float hit_color_scale = 4.0f;
static long const k_maximum_objects_per_map = 2048;

void c_render_shield::add_object_to_transparency_list(s_visible_object_render_visibility const * visibility_object, long render_index)
{
    real_point3d const * position = &visibility_object->info.object_values.center;
    float sort_offset = -0.05f;
    c_transparency_renderer::add_element(position, NULL, sort_offset, _transparent_sort_layer_shield,
        render_object_callback, visibility_object, render_index, -1, -1, 0.0f, false);
}

s_shield_parameters const * s_shield_parameters::get(long index)
{
    return static_cast<s_shield_parameters const *>(tag_get(SHIELD_IMPACT_TAG, index));
}

void c_render_shield::add_first_person_effect_object_to_transparency_list(long object_index, long shield_index, float scale, real_point3d * position)
{
    s_shield_parameters const * parameters = s_shield_parameters::get(shield_index);
    if (static_cast<short>(parameters->flags) & 4)
    {
        long iterator;
        for (s_visible_object_render_visibility * visibility_object = c_visible_items::get_global_items().objects.list_iterator_new(&iterator);
            visibility_object; visibility_object = c_visible_items::get_global_items().objects.list_iterator_next(&iterator))
        {
            if (visibility_object->object_index == object_index)
            {
                s_effect_object * effect_object = add_effect_object(visibility_object, object_index, shield_index, scale, position);
                {
                    real_point3d const * sort_position = &visibility_object->info.object_values.center;
                    float sort_offset = -0.05f;
                    c_transparency_renderer::add_element(sort_position, NULL, sort_offset, _transparent_sort_layer_shield,
                        render_effect_object_callback, effect_object, object_index, !visibility_object->flags.test(_visible_object_flag_3), -1, 0.0f, false);
                }
            }
        }
    }
}

void c_render_shield::add_effect_object_to_transparency_list(long object_index, long shield_index, float scale, real_point3d * position)
{
    assert_tag_debug_untracked_jul_11_2011(124, VALID_INDEX(DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index), k_maximum_objects_per_map));
    long visibility_index = c_visible_items::get_global_items().object_index_map[DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index)];
    if (visibility_index != NONE)
    {
        s_shield_parameters const * parameters = s_shield_parameters::get(shield_index);
        if (!(static_cast<short>(parameters->flags) & 8))
        {
            s_visible_object_render_visibility * visibility_object = &c_visible_items::get_global_items().objects[visibility_index];
            s_effect_object * effect_object = add_effect_object(visibility_object, object_index, shield_index, scale, position);
            {
                real_point3d const * sort_position = &visibility_object->info.object_values.center;
                c_transparency_renderer::add_element(sort_position, NULL, shield_depth_bias, _transparent_sort_layer_shield,
                    render_effect_object_callback, effect_object, object_index, 0, -1, 0.0f, false);
            }
        }
    }
}

float decompress_shield_damage(unsigned char damage)
{
    return damage / 255.0f;
}

void c_render_shield::render_object_callback(void const * data, long index, short, short)
{
    s_visible_object_render_visibility const * visibility_object = static_cast<s_visible_object_render_visibility const *>(data);
    long render_index = index;
    s_shield_parameters const * shield_parameters = visibility_object->info.object_values.shield_parameters;
    s_cached_object * cached_object = get_cached_object(visibility_object->object_index);
    render_object_internal(visibility_object, render_index, shield_parameters,
        decompress_shield_damage(visibility_object->info.object_values.recent_shield_damage),
        decompress_shield_damage(visibility_object->info.object_values.current_shield_damage),
        object_get_active_shield_vitality(visibility_object->object_index), 0.0f, cached_object);
}

void c_render_shield::render_effect_object_callback(void const * data, long index, short override_projection, short)
{
    s_effect_object const * effect_object = static_cast<s_effect_object const *>(data);
    long object_index = index;
    if (effect_object->object_index == object_index)
    {
        if (override_projection)
            c_first_person_view::get()->override_projection(false);

        assert_tag_debug_untracked_jul_11_2011(381, effect_object->visibility_object->object_index == object_index);
        s_shield_parameters const * parameters = s_shield_parameters::get(effect_object->node_index);
        s_cached_object cached_object;
        cached_object.initialize(object_index);
        cached_object.points[0].node_index = 0;
        cached_object.points[0].region_index = -1;
        cached_object.points[0].position = effect_object->position;
        cached_object.points[0].age = effect_object->scale;
        render_object_internal(effect_object->visibility_object, -1, parameters, 1.0f, 1.0f, 1.0f, effect_object->scale, &cached_object);

        if (override_projection)
            c_first_person_view::get()->override_projection(true);
    }
}

void s_render_shield_parts::setup(e_pass pass, e_specialized_render specialized_render, s_shield_parameters const * parameters)
{
    m_pass = pass;
    m_specialized_render = specialized_render;
    m_parameters = parameters;
}

bool s_render_shield_parts::handle_object_mesh(s_mesh const * mesh) const
{
    if (!(static_cast<short>(m_parameters->flags) & 1))
        c_rasterizer_shaders::set_explicit_shaders(61, static_cast<e_vertex_type>(mesh->vertex_type), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default);
    else
        c_rasterizer_shaders::set_explicit_shaders(119, static_cast<e_vertex_type>(mesh->vertex_type), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default);
    return true;
}

void s_render_shield_parts::handle_object_part(s_part const * part) const
{
    if (part->specialized_render != 1)
    {
        assert_tag_debug_untracked_jul_11_2011(195, VALID_INDEX(part->render_method_index, m_render_model->materials.count));
        assert_tag_debug_untracked_jul_11_2011(196, m_materials[part->render_method_index].render_method.index != NONE);
        c_object_renderer::setup_shared_state_for_mesh_part(m_visibility_object, m_render_geometry, m_mesh, m_region_index, false, false);
        render_mesh_part_no_material(m_render_geometry, m_mesh, m_part, NULL);
    }
}

float eval_string_id(long name, s_shield_function_state const * state, float default_value)
{
    float result = default_value;
    switch (name)
    {
    case 0: break;
    case 463: result = state->intensity; break;
    case 443: result = state->current_damage; break;
    case 464: result = state->recent_damage; break;
    case 438: result = state->time; break;
    case 1194: result = state->scale; break;
    default:
        if (state->object_index != NONE)
            result = object_get_function_value_simple(state->object_index, name, -1);
    }
    return result;
}

float eval_scalar_function(s_shield_function const * function, s_shield_function_state const * state, float time)
{
    float function_input = eval_string_id(function->input_name, state, time);
    float function_range = eval_string_id(function->range_name, state, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 282));
    return function->function.evaluate_scalar(function_input, function_range);
}

void eval_color_function(s_shield_function const * color, s_shield_function const * intensity, s_shield_function_state const * state, float time, rgb_color * result)
{
    float function_input = eval_string_id(color->input_name, state, time);
    float function_range = eval_string_id(color->range_name, state, _real_random(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 295));
    if (render_function_instrumentation)
    {
        generate_event(_event_message, "render:shield_instrumentation: fn=%d color_input=%s (%f) color_range=%s (%f) data=%d size=%d",
            color, string_id_get(color->input_name), function_input, string_id_get(color->range_name), function_range, color->function.get_data()->address, color->function.get_data()->size);
    }
    if (!color->function.get_data()->address || color->function.get_data()->size < 1)
    {
        generate_event(_event_error, "render:shield_instrumentation: fn=%d color_input=%s (%f) color_range=%s (%f) data=%d size=%d",
            color, string_id_get(color->input_name), function_input, string_id_get(color->range_name), function_range, color->function.get_data()->address, color->function.get_data()->size);
    }
    color->function.evaluate_color(function_input, function_range, result);
    if (intensity)
    {
        float scale = eval_scalar_function(intensity, state, time);
        scale_real_rgb_color(result, scale, result);
    }
}

void setup_texture(long sampler, long bitmap_index, e_sampler_address_mode address, e_sampler_filter_mode filter)
{
    render_method_submit_set_texture(sampler, bitmap_index, 0);
    c_rasterizer_samplers::set_sampler_address_mode(sampler, address);
    c_rasterizer_samplers::set_sampler_filter_mode(sampler, filter);
}

void c_render_shield::render_object_internal(s_visible_object_render_visibility const * visibility_object, long render_index,
    s_shield_parameters const * parameters, float recent_damage, float current_damage, float vitality, float scale, s_cached_object * cached_object)
{
    c_render_information::set_attribution(c_render_information::_attribution_object, c_render_information::_modifier_transparent);
    vector4d shader_constants[4];
    if (parameters)
    {
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[0], "shield impact effect");
        c_object_renderer::setup_conditional_render(render_index);
        float current_time = g_render_time.real_time_seconds;
        float maximum_intensity;
        s_shield_function_state state;
        state.object_index = visibility_object->object_index;
        state.recent_damage = recent_damage;
        state.current_damage = current_damage;
        state.intensity = parameters->recent_damage_intensity * state.recent_damage + parameters->current_damage_intensity * state.current_damage;
        state.vitality = vitality;
        state.time = current_time;
        state.scale = scale;
        {

        vector4d * plasma_offsets = &shader_constants[0];
        float scroll = parameters->scroll_speed * current_time;
        set_real_vector4d(plasma_offsets, (1.0f / 12.0f) * scroll, (1.0f / 13.0f) * scroll, (-1.0f / 11.0f) * scroll, (1.0f / 17.0f) * scroll);
        if (render_debug_shield_instrumentation)
        {
            generate_event(_event_message, "render:shield_instrumentation: time=%f", current_time);
            render_function_instrumentation = true;
        }

        rgb_color * edge_glow = reinterpret_cast<rgb_color *>(&shader_constants[1]);
        eval_color_function(&parameters->edge_glow_color, &parameters->edge_glow_intensity, &state, current_time, edge_glow);
        maximum_intensity = real_max(real_max(edge_glow->red, edge_glow->green), edge_glow->blue);
        shader_constants[1].l = 1.0f;

        rgb_color * center_color = reinterpret_cast<rgb_color *>(&shader_constants[2]);
        eval_color_function(&parameters->plasma_center_color, &parameters->plasma_center_intensity, &state, current_time, center_color);
        maximum_intensity = real_max(real_max(real_max(center_color->red, center_color->green), center_color->blue), maximum_intensity);
        shader_constants[2].l = 1.0f;
        render_function_instrumentation = false;

        rgb_color edge_color;
        eval_color_function(&parameters->plasma_edge_color, &parameters->plasma_edge_intensity, &state, current_time, &edge_color);
        maximum_intensity = real_max(real_max(real_max(edge_color.red, edge_color.green), edge_color.blue), maximum_intensity);
        subtract_real_rgb_colors(&edge_color, center_color, reinterpret_cast<rgb_color *>(&shader_constants[3]));
        shader_constants[3].l = 1.0f;

        }
        if (maximum_intensity > 0.0001f)
        {
            c_rasterizer_shaders::set_pixel_shader_constant(112, 4, shader_constants);
            unsigned long skip_mask = 0x70;
            float extrusion_amount, oscillation_amplitude;
            {
            setup_texture(0, parameters->plasma_noise_texture_0.index, _sampler_address_wrap, _sampler_filter_bilinear);
            setup_texture(1, parameters->plasma_noise_texture_1.index, _sampler_address_wrap, _sampler_filter_bilinear);
            setup_texture(20, parameters->oscillation_texture_0.index, _sampler_address_wrap, _sampler_filter_bilinear);
            setup_texture(21, parameters->oscillation_texture_1.index, _sampler_address_wrap, _sampler_filter_bilinear);
            c_surface::set_surface_as_texture(11, static_cast<e_surface>(8));
            c_rasterizer_samplers::set_sampler_address_mode(11, _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(11, _sampler_filter_point);
            {
                float z_near, z_far;
                c_view_stack * active_view = c_view_stack::top();
                if (active_view)
                {
                    render_camera const * camera = active_view->get_rasterizer_camera();
                    z_near = camera->z_near;
                    z_far = camera->z_far;
                }
                else
                    rasterizer_get_z_planes(&z_near, &z_far);

                vector4d depth_constants;
                depth_constants.i = 1.0f / z_near;
                depth_constants.j = -(z_far - z_near) / (z_far * z_near);
                depth_constants.k = depth_constants.i + depth_constants.j;
                depth_constants.l = 1.0f / real_max(parameters->depth_fade_range, 0.0001f);
                c_rasterizer_shaders::set_pixel_shader_constant(75, 1, &depth_constants);
            }

            c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_additive);
            c_rasterizer_shaders::set_pixel_shader_constant(116, 4, &parameters->edge_scales);
            extrusion_amount = eval_scalar_function(&parameters->extrusion_amount, &state, current_time);
            oscillation_amplitude = eval_scalar_function(&parameters->oscillation_amplitude, &state, current_time);
            vector4d oscillation_data[2];
            oscillation_data[0].i = extrusion_amount;
            oscillation_data[0].j = 0.0f;
            oscillation_data[0].k = oscillation_amplitude;
            oscillation_data[0].l = parameters->oscillation_tiling_scale;
            oscillation_data[1].i = current_time * parameters->oscillation_scroll_speed;
            oscillation_data[1].j = current_time * parameters->oscillation_scroll_speed;
            oscillation_data[1].k = current_time * parameters->oscillation_scroll_speed * -1.07f;
            oscillation_data[1].l = current_time * parameters->oscillation_scroll_speed * 1.08f;
            c_rasterizer_shaders::set_vertex_shader_constant(10, 2, oscillation_data);

            __declspec(align(16)) vector4d hit_positions[2];
            __declspec(align(16)) vector4d hit_colors[2];
            if (cached_object)
            {
                hit_positions[0].i = cached_object->points[0].position.x;
                hit_positions[0].j = cached_object->points[0].position.y;
                hit_positions[0].k = cached_object->points[0].position.z;
                float hit_time = real_pin_0_1(cached_object->points[0].age * parameters->hit_time);
                hit_positions[0].l = eval_scalar_function(&parameters->hit_radius, &state, hit_time);
                eval_color_function(&parameters->hit_color, NULL, &state, hit_time, reinterpret_cast<rgb_color *>(&hit_colors[0]));
                hit_colors[0].l = 1.0f;
                scale_real_rgb_color(reinterpret_cast<rgb_color *>(&hit_colors[0]), hit_color_scale, reinterpret_cast<rgb_color *>(&hit_colors[0]));
            }
            else
            {
                hit_positions[0] = visibility_object->info.object_values.bounding_sphere;
                hit_positions[0].l = 0.0001f;
                // Retail passes sizeof(vector4d) as the fill value and zero as the byte count.
                memset(&hit_colors[0], sizeof(hit_colors[0]), 0);
            }
            c_rasterizer_shaders::set_vertex_shader_constant(8, 1, &hit_positions[0]);
            c_rasterizer_shaders::set_pixel_shader_constant(108, 1, &hit_colors[0]);
            if (visibility_object->info.object_alpha > 0)
            {
                s_visible_object_instance_iterator<s_render_shield_parts> parts;
                parts.setup(_pass_static_lighting, static_cast<e_specialized_render>(0), parameters);
                parts.iterate_all_parts(visibility_object, skip_mask);
            }
            else if (visibility_object->info.imposter_alpha == 255)
            {
                c_rasterizer_shaders::set_explicit_shaders(119, static_cast<e_vertex_type>(27), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default);
                s_render_type_imposter::render_imposter_meshes(visibility_object, visibility_object->info.imposter_index);
            }
            c_object_renderer::end_conditional_render(render_index);
            render_method_submit_invalidate_cache();
        }
            }
        RASTERIZER_PIX_END_EVENT();
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
