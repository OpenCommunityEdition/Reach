/* ---------- headers */

#include "omaha\rasterizer\rasterizer_implicit_geometry.h"

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\math\real_value_compression.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\render\render.h"
#include "omaha\render\render_mesh.h"
#include "omaha\render\render_transparents.h"
#include "omaha\render_methods\render_method_definitions.h"
#include "omaha\render_methods\render_method_submit.h"

#include "omaha/geometry/geometry_definitions.h"
#include "omaha/rasterizer/rasterizer_resource_definitions.h"
#include "omaha/render_methods/render_method_types.h"
#include <math.h>
#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_implicit_geometry.cpp"

/* ---------- constants */

enum
{
    k_rasterizer_implicit_object_max_count = 64,
    k_circle_strip_segment_count = 64,
    k_circle_strip_primitive_count = 254,
    k_chamfer_segment_count = 8,
    k_chamfer_strip_primitive_count = 34,
    k_box_quad_primitive_count = 2,
};

static float const k_chamfer_radius = 0.25f;
static float const k_chamfer_distance = (2.0f * k_pi * k_chamfer_radius) / 4.0f;

static real_point2d const k_box_corners[4] =
{
    { 0.0f, 0.0f },
    { 1.0f, 0.0f },
    { 1.0f, 1.0f },
    { 0.0f, 1.0f },
};

static vector2d const k_box_normals[4] =
{
    { 1.0f, 0.0f },
    { 0.0f, 1.0f },
    { -1.0f, 0.0f },
    { 0.0f, -1.0f },
};

/* ---------- definitions */

/* ---------- prototypes */

static s_rasterizer_implicit_object * submit_implicit_object(long render_method_index, argb_color const * color, real_matrix4x3 const * transform);
static void rasterizer_implicit_object_render_callback(void const * user_data, long user_context, short sort_bias_1, short sort_bias_2);
static void initialize_circle_strip(void);
static void initialize_chamfer_strip(void);
static void initialize_box_quad(void);

/* ---------- globals */

__declspec(thread) s_rasterizer_implicit_geometry_globals * g_rasterizer_implicit_geometry_globals;
t_restricted_allocation_manager<4, NULL, NULL, &__tls_set_g_rasterizer_implicit_geometry_data_allocator> g_rasterizer_implicit_geometry_data_allocator;

/* ---------- public code */

void __tls_set_g_rasterizer_implicit_geometry_data_allocator(void * new_address)
{
    g_rasterizer_implicit_geometry_globals = static_cast<s_rasterizer_implicit_geometry_globals *>(new_address);
}

void c_rasterizer_dynamic_geometry::implicit_geometry_initialize(void)
{
    g_rasterizer_implicit_geometry_globals = static_cast<s_rasterizer_implicit_geometry_globals *>(
        g_rasterizer_implicit_geometry_data_allocator.reserve_memory("rasterizer", "implicit geometry data", sizeof(s_rasterizer_implicit_geometry_globals), 0));
    assert_tag_debug_untracked_jul_11_2011(89, g_rasterizer_implicit_geometry_globals);

    memset(g_rasterizer_implicit_geometry_globals, 0, sizeof(s_rasterizer_implicit_geometry_globals));

    initialize_circle_strip();
    initialize_chamfer_strip();
    initialize_box_quad();
}

void c_rasterizer_dynamic_geometry::implicit_geometry_dispose(void)
{
}

void c_rasterizer_dynamic_geometry::implicit_geometry_notify_game_tick_begin(void)
{
    g_rasterizer_implicit_geometry_globals->implicit_object_count = 0;
}

void c_rasterizer_dynamic_geometry::submit_implicit_cylinder_transparent(
    long render_method_index,
    argb_color const * color,
    real_matrix4x3 const * transform,
    float radius,
    float height_above,
    float height_below,
    long player_mask)
{
    s_rasterizer_implicit_object * implicit_object = submit_implicit_object(render_method_index, color, transform);
    if (implicit_object != NULL)
    {
        implicit_object->type = s_rasterizer_implicit_object::_implicit_type_cylinder;
        implicit_object->cylinder.radius = radius;
        implicit_object->cylinder.height_above = fabs(height_above);
        implicit_object->cylinder.height_below = fabs(height_below);
        implicit_object->player_mask = player_mask;
    }
    else
    {
        generate_event(_event_error, "Out of implicit objects!");
    }
}

void c_rasterizer_dynamic_geometry::submit_implicit_sphere_transparent(
    long render_method_index,
    argb_color const * color,
    real_matrix4x3 const * transform,
    float radius,
    long player_mask)
{
    s_rasterizer_implicit_object * implicit_object = submit_implicit_object(render_method_index, color, transform);
    if (implicit_object != NULL)
    {
        implicit_object->type = s_rasterizer_implicit_object::_implicit_type_sphere;
        implicit_object->sphere.radius = radius;
        implicit_object->player_mask = player_mask;
    }
    else
    {
        generate_event(_event_error, "Out of implicit objects!");
    }
}

void c_rasterizer_dynamic_geometry::submit_implicit_box_transparent(
    long render_method_index,
    argb_color const * color,
    real_matrix4x3 const * transform,
    float width,
    float length,
    float height_above,
    float height_below,
    long player_mask)
{
    s_rasterizer_implicit_object * implicit_object = submit_implicit_object(render_method_index, color, transform);
    if (implicit_object != NULL)
    {
        implicit_object->type = s_rasterizer_implicit_object::_implicit_type_box;
        implicit_object->box.width = width;
        implicit_object->box.length = length;
        implicit_object->box.height_above = fabs(height_above);
        implicit_object->box.height_below = fabs(height_below);
        implicit_object->player_mask = player_mask;
    }
    else
    {
        generate_event(_event_error, "Out of implicit objects!");
    }
}

void c_rasterizer_dynamic_geometry::implicit_geometry_submit(long player_index)
{
    for (long implicit_object_index = 0; implicit_object_index < g_rasterizer_implicit_geometry_globals->implicit_object_count; implicit_object_index++)
    {
        s_rasterizer_implicit_object * implicit_object = &g_rasterizer_implicit_geometry_globals->implicit_objects[implicit_object_index];
        e_transparent_sort_layer sort_layer = _transparent_sort_layer_shield;
        real_plane3d const * plane = NULL;
        float offset = 0.0f;
        long user_context = NONE;

        if ((implicit_object->player_mask & (1 << player_index)) != 0)
        {
            c_transparency_renderer::add_element(
                &implicit_object->transform.origin,
                plane,
                offset,
                sort_layer,
                rasterizer_implicit_object_render_callback,
                implicit_object,
                user_context,
                NONE,
                NONE,
                0.0f,
                false);
        }
    }
}

/* ---------- private code */

static s_rasterizer_implicit_object * submit_implicit_object(long render_method_index, argb_color const * color, real_matrix4x3 const * transform)
{
    s_rasterizer_implicit_object * result = NULL;

    assert_tag_debug_untracked_jul_11_2011(120, color);
    assert_tag_debug_untracked_jul_11_2011(121, render_method_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(122, transform);

    if (g_rasterizer_implicit_geometry_globals->implicit_object_count < k_rasterizer_implicit_object_max_count)
    {
        assert_tag_debug_untracked_jul_11_2011(126, VALID_INDEX(g_rasterizer_implicit_geometry_globals->implicit_object_count, NUMBEROF(g_rasterizer_implicit_geometry_globals->implicit_objects)));

        result = &g_rasterizer_implicit_geometry_globals->implicit_objects[g_rasterizer_implicit_geometry_globals->implicit_object_count++];
        result->render_method_index = render_method_index;
        result->color = *color;
        result->transform = *transform;
    }

    return result;
}

static void rasterizer_implicit_object_render_callback(void const * user_data, long user_context, short sort_bias_1, short sort_bias_2)
{
    s_rasterizer_implicit_object const * implicit_object = static_cast<s_rasterizer_implicit_object const *>(user_data);

    if (implicit_object->render_method_index != NONE)
    {
        D3DDevice * device = c_rasterizer::get_device();
        device->SetIndices(NULL);

        c_render_method const * render_method = c_render_method::get(implicit_object->render_method_index);
        unsigned long pixel_color = real_argb_color_to_pixel32(&implicit_object->color);

        s_shader_extern_info extern_info;
        initialize_default_shader_extern_info(&extern_info);
        extern_info.lighting.change_colors[0] =
            extern_info.lighting.change_colors[1] =
            extern_info.lighting.change_colors[2] =
            extern_info.lighting.change_colors[3] = pixel_color;
        render_method_submit_data(NONE, &extern_info);

        bool succeeded = render_method_submit(
            implicit_object->render_method_index,
            render_method,
            _vertex_type_rigid,
            _transfer_vertex_none,
            _entry_point_static_lighting_sh);
        if (!succeeded)
        {
            generate_event(_event_error, "failed to submit shader for implicit geometry\n");
        }
        render_method_submit_valid(false);

        render_mesh_submit_rigid_matrix(&implicit_object->transform);

        if (implicit_object->type == s_rasterizer_implicit_object::_implicit_type_cylinder)
        {
            if (render_debug_pix_events)
            {
                PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "implicit_cylinder");
            }

            s_compression_optimized_info scale_info;
            memset(&scale_info, 0, sizeof(scale_info));
            scale_info.position_scale.i = 2.0f * implicit_object->cylinder.radius;
            scale_info.position_scale.j = 2.0f * implicit_object->cylinder.radius;
            scale_info.position_offset.i = -implicit_object->cylinder.radius;
            scale_info.position_offset.j = -implicit_object->cylinder.radius;
            scale_info.position_scale.k = implicit_object->cylinder.height_above + implicit_object->cylinder.height_below;
            scale_info.position_offset.k = -implicit_object->cylinder.height_below;

            float circumference = k_pi * implicit_object->cylinder.radius;
            float height = implicit_object->cylinder.height_above + implicit_object->cylinder.height_below;

            float int_part = floorf(circumference);
            float remainder = fmodf(circumference, int_part);
            if (remainder < 0.5f)
            {
                scale_info.texcoord_transform.i = int_part;
            }
            else
            {
                scale_info.texcoord_transform.i = int_part + 1.0f;
            }

            int_part = floorf(height);
            remainder = fmodf(height, int_part);
            if (remainder < 0.5f)
            {
                scale_info.texcoord_transform.j = int_part;
            }
            else
            {
                scale_info.texcoord_transform.j = int_part + 1.0f;
            }

            render_mesh_submit_compression_instance_optimized(&scale_info);

            e_cull_mode cull_mode = c_rasterizer_states::get_cull_mode();
            c_rasterizer_states::set_cull_mode(_cull_mode_cw);
            device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, k_circle_strip_primitive_count, g_rasterizer_implicit_geometry_globals->circle_strip, sizeof(s_rasterizer_implicit_vertex));
            c_rasterizer_states::set_cull_mode(cull_mode);

            if (render_debug_pix_events)
            {
                PIXEndNamedEvent();
            }
        }
        else if (implicit_object->type == s_rasterizer_implicit_object::_implicit_type_sphere)
        {
        }
        else
        {
            if (render_debug_pix_events)
            {
                PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "implicit_box");
            }

            vector2d box_size;
            box_size.i = implicit_object->box.width - k_chamfer_radius * 2.0f;
            box_size.j = implicit_object->box.length - k_chamfer_radius * 2.0f;
            float uv_scale_factor = 0.5f;
            float chamfer_u = k_chamfer_distance * uv_scale_factor;
            float side_u[2];
            side_u[0] = box_size.i * uv_scale_factor;
            side_u[1] = box_size.j * uv_scale_factor;

            s_compression_optimized_info scale_info;
            memset(&scale_info, 0, sizeof(scale_info));
            scale_info.position_scale.k = implicit_object->box.height_above + implicit_object->box.height_below;
            scale_info.position_offset.k = -implicit_object->box.height_below;
            scale_info.texcoord_transform.i = chamfer_u;

            float int_part = floorf(scale_info.position_scale.k);
            float remainder = fmodf(scale_info.position_scale.k, int_part);
            if (remainder < 0.5f)
            {
                scale_info.texcoord_transform.j = int_part;
            }
            else
            {
                scale_info.texcoord_transform.j = int_part + 1.0f;
            }

            for (long side_index = 0; side_index < 4; side_index++)
            {
                long axis = side_index & 1;

                scale_info.position_scale.i = 2.0f * k_chamfer_radius;
                scale_info.position_scale.j = 2.0f * k_chamfer_radius;
                scale_info.position_offset.i = box_size.i * (k_box_corners[side_index].x - 0.5f) - k_chamfer_radius;
                scale_info.position_offset.j = box_size.j * (k_box_corners[side_index].y - 0.5f) - k_chamfer_radius;
                scale_info.texcoord_transform.i = chamfer_u;

                render_mesh_submit_compression_instance_optimized(&scale_info);
                device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, k_chamfer_strip_primitive_count, &g_rasterizer_implicit_geometry_globals->chamfer_strip[side_index * 36], sizeof(s_rasterizer_implicit_vertex));

                scale_info.texcoord_transform.k += scale_info.texcoord_transform.i;

                scale_info.position_scale.i = box_size.i;
                scale_info.position_scale.j = box_size.j;
                scale_info.position_offset.i = box_size.i * -0.5f + k_box_normals[side_index].j * k_chamfer_radius;
                scale_info.position_offset.j = box_size.j * -0.5f + k_box_normals[side_index].i * -k_chamfer_radius;
                scale_info.texcoord_transform.i = side_u[axis];

                render_mesh_submit_compression_instance_optimized(&scale_info);
                device->DrawPrimitiveUP(D3DPT_QUADLIST, k_box_quad_primitive_count, &g_rasterizer_implicit_geometry_globals->box_quad[side_index * 8], sizeof(s_rasterizer_implicit_vertex));

                scale_info.texcoord_transform.k += scale_info.texcoord_transform.i;
            }

            if (render_debug_pix_events)
            {
                PIXEndNamedEvent();
            }
        }
    }
}

static void initialize_circle_strip(void)
{
    s_rasterizer_implicit_vertex * dest_vertex = g_rasterizer_implicit_geometry_globals->circle_strip;

    for (long strip_segment_index = 0; strip_segment_index <= k_circle_strip_segment_count - 1; strip_segment_index++)
    {
        float t = static_cast<float>(strip_segment_index) / static_cast<float>(k_circle_strip_segment_count - 1);
        float theta = t * k_2pi;
        float sine_theta = sine(theta);
        float cos_theta = cosine(theta);
        float px = sine_theta * 0.5f + 0.5f;
        float y = cos_theta * 0.5f + 0.5f;
        vector3d circle_normal;
        set_real_vector3d(&circle_normal, sine_theta, cos_theta, 0.0f);

        for (long side_index = 0; side_index < 2; side_index++)
        {
            dest_vertex->position[0] = compress_real_to_word_int16_clamp(px);
            dest_vertex->position[1] = compress_real_to_word_int16_clamp(y);
            dest_vertex->position[2] = compress_real_to_word_int16_clamp(side_index != 0 ? 1.0f : 0.0f);
            dest_vertex->texcoord[0] = compress_real_to_word_int16_clamp(t);
            dest_vertex->texcoord[1] = compress_real_to_word_int16_clamp(side_index != 0 ? 0.0f : 1.0f);
            dest_vertex->normal = compress_real_vector3d_normalized_to_DHenN3(&circle_normal);
            dest_vertex->tangent = 0;
            dest_vertex++;
        }
    }

    for (long strip_segment_index = k_circle_strip_segment_count - 1; strip_segment_index >= 0; strip_segment_index--)
    {
        float t = static_cast<float>(strip_segment_index) / static_cast<float>(k_circle_strip_segment_count - 1);
        float theta = t * k_2pi;
        float sine_theta = sine(theta);
        float cos_theta = cosine(theta);
        float px = sine_theta * 0.5f + 0.5f;
        float y = cos_theta * 0.5f + 0.5f;
        vector3d circle_normal;
        set_real_vector3d(&circle_normal, -sine_theta, -cos_theta, 0.0f);

        for (long side_index = 0; side_index < 2; side_index++)
        {
            dest_vertex->position[0] = compress_real_to_word_int16_clamp(px);
            dest_vertex->position[1] = compress_real_to_word_int16_clamp(y);
            dest_vertex->position[2] = compress_real_to_word_int16_clamp(side_index != 0 ? 1.0f : 0.0f);
            dest_vertex->texcoord[0] = compress_real_to_word_int16_clamp(t);
            dest_vertex->texcoord[1] = compress_real_to_word_int16_clamp(side_index != 0 ? 0.0f : 1.0f);
            dest_vertex->normal = compress_real_vector3d_normalized_to_DHenN3(&circle_normal);
            dest_vertex->tangent = 0;
            dest_vertex++;
        }
    }
}

static void initialize_chamfer_strip(void)
{
    s_rasterizer_implicit_vertex * dest_vertex = g_rasterizer_implicit_geometry_globals->chamfer_strip;

    for (long corner_index = 0; corner_index < 4; corner_index++)
    {
        float quarter_circle = 0.25f;
        float angle_offset = static_cast<float>(corner_index) * 0.25f;

        for (long segment_index = 0; segment_index <= k_chamfer_segment_count; segment_index++)
        {
            float segment_t = static_cast<float>(segment_index) / static_cast<float>(k_chamfer_segment_count);
            float t = segment_t * quarter_circle + angle_offset;
            float theta = t * k_2pi;
            float sine_theta = sine(theta);
            float cosine_val = cosine(theta);
            float pos_x = -cosine_val * 0.5f + 0.5f;
            float point_y = -sine_theta * 0.5f + 0.5f;
            vector3d normal;
            set_real_vector3d(&normal, cosine_val, sine_theta, 0.0f);

            for (long side_index = 0; side_index < 2; side_index++)
            {
                dest_vertex->position[0] = compress_real_to_word_int16_clamp(pos_x);
                dest_vertex->position[1] = compress_real_to_word_int16_clamp(point_y);
                dest_vertex->position[2] = compress_real_to_word_int16_clamp(side_index != 0 ? 1.0f : 0.0f);
                dest_vertex->texcoord[0] = compress_real_to_word_int16_clamp(segment_t);
                dest_vertex->texcoord[1] = compress_real_to_word_int16_clamp(side_index != 0 ? 0.0f : 1.0f);
                dest_vertex->normal = compress_real_vector3d_normalized_to_DHenN3(&normal);
                dest_vertex->tangent = 0;
                dest_vertex++;
            }
        }

        for (long segment_index = k_chamfer_segment_count; segment_index >= 0; segment_index--)
        {
            float segment_t = static_cast<float>(segment_index) / static_cast<float>(k_chamfer_segment_count);
            float t = segment_t * quarter_circle + angle_offset;
            float theta = t * k_2pi;
            float sine_theta = sine(theta);
            float cosine_val = cosine(theta);
            float pos_x = -cosine_val * 0.5f + 0.5f;
            float point_y = -sine_theta * 0.5f + 0.5f;
            vector3d normal;
            set_real_vector3d(&normal, -cosine_val, -sine_theta, 0.0f);

            for (long side_index = 0; side_index < 2; side_index++)
            {
                dest_vertex->position[0] = compress_real_to_word_int16_clamp(pos_x);
                dest_vertex->position[1] = compress_real_to_word_int16_clamp(point_y);
                dest_vertex->position[2] = compress_real_to_word_int16_clamp(side_index != 0 ? 1.0f : 0.0f);
                dest_vertex->texcoord[0] = compress_real_to_word_int16_clamp(segment_t);
                dest_vertex->texcoord[1] = compress_real_to_word_int16_clamp(side_index != 0 ? 0.0f : 1.0f);
                dest_vertex->normal = compress_real_vector3d_normalized_to_DHenN3(&normal);
                dest_vertex->tangent = 0;
                dest_vertex++;
            }
        }
    }
}

static void initialize_box_quad(void)
{
    for (long side_index = 0; side_index < 4; side_index++)
    {
        for (long face_index = 0; face_index < 2; face_index++)
        {
            for (long corner_index = 0; corner_index < 4; corner_index++)
            {
                s_rasterizer_implicit_vertex * dest_vertex = &g_rasterizer_implicit_geometry_globals->box_quad[side_index * 8 + face_index * 4 + corner_index];
                long winding = face_index * 2 - 1;
                long corner_offset = (corner_index * winding + 4) & 3;
                real_point3d position;
                set_real_point3d(
                    &position,
                    k_box_corners[side_index].x + k_box_normals[side_index].i * k_box_corners[corner_offset].x,
                    k_box_corners[side_index].y + k_box_normals[side_index].j * k_box_corners[corner_offset].x,
                    k_box_corners[corner_offset].y);
                vector3d normal;
                set_real_vector3d(
                    &normal,
                    static_cast<float>(winding) * k_box_normals[side_index].j,
                    static_cast<float>(-winding) * k_box_normals[side_index].i,
                    0.0f);

                dest_vertex->position[0] = compress_real_to_word_int16_clamp(position.x);
                dest_vertex->position[1] = compress_real_to_word_int16_clamp(position.y);
                dest_vertex->position[2] = compress_real_to_word_int16_clamp(position.z);
                dest_vertex->texcoord[0] = compress_real_to_word_int16_clamp(k_box_corners[corner_offset].x);
                dest_vertex->texcoord[1] = compress_real_to_word_int16_clamp(1.0f - k_box_corners[corner_offset].y);
                dest_vertex->normal = compress_real_vector3d_normalized_to_DHenN3(&normal);
                dest_vertex->tangent = 0;
            }
        }
    }
}
