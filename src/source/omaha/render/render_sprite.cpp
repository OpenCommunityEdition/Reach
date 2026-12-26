#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_sprite.cpp"

/* ---------- headers */

#include "omaha\render\render_sprite.h"

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\math\color_math.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\rasterizer\rasterizer_vertex_definitions.h"
#include "omaha\rasterizer\dx9\rasterizer_dx9_dynamic_geometry.h"
#include "omaha\render\render_cameras.h"
#include "omaha\render\views\render_view_stack.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void build_sprite_transform_origin_and_direction(unsigned long flags, real_point3d const * untransformed_origin, vector3d const * untransformed_direction, real_point3d * transformed_origin, vector3d * transformed_direction, vector3d * worldspace_direction);
static void build_sprite_compute_basis(short mode, unsigned long flags, real_point3d const * origin, vector3d const * direction, real_matrix4x3 * basis);
static void build_sprite_compute_scale(short mode, unsigned long flags, real_point3d const * origin, bitmap_data const * bitmap, vector2d * scale);

/* ---------- globals */

/* ---------- public code */

void build_sprite(
    long bitmap_group_index,
    short mode,
    short sequence_index,
    short sprite_index,
    real_point3d const * untransformed_origin,
    vector3d const * untransformed_direction,
    float rotation,
    vector2d scale,
    unsigned long flags,
    argb_color const * color)
{
    ::bitmap_group const * bitmap_group = static_cast<::bitmap_group const *>(tag_get(BITMAP_GROUP_TAG, bitmap_group_index));
    bitmap_group_sequence * sequence = static_cast<bitmap_group_sequence *>(tag_block_get_element_with_size(&bitmap_group->sequences, sequence_index, sizeof(bitmap_group_sequence)));
    bitmap_group_sprite * sprite = static_cast<bitmap_group_sprite *>(tag_block_get_element_with_size(&sequence->sprites, sprite_index, sizeof(bitmap_group_sprite)));
    bitmap_data * bitmap = static_cast<bitmap_data *>(tag_block_get_element_with_size(&bitmap_group->bitmaps, sprite->bitmap_index, sizeof(bitmap_data)));
    render_projection const * camera_projection = c_view_stack::top()->get_rasterizer_projection();
    float rotation_sine = 0.0f;
    float rotation_cosine = 1.0f;
    real_point3d origin;
    vector3d direction;
    vector3d worldspace_direction;
    real_matrix4x3 basis;
    rasterizer_vertex_transparent corners[4];
    short vertex_index;

    if (rotation != 0.0f)
    {
        rotation_sine = sine(rotation);
        rotation_cosine = cosine(rotation);
    }

    build_sprite_transform_origin_and_direction(flags, untransformed_origin, untransformed_direction, &origin, &direction, &worldspace_direction);
    build_sprite_compute_basis(mode, flags, &origin, &direction, &basis);
    build_sprite_compute_scale(mode, flags, &origin, bitmap, &scale);

    for (vertex_index = 0; vertex_index < static_cast<long>(NUMBEROF(corners)); vertex_index++)
    {
        float x = vertex_index < 2 ? sprite->bounds.x1 : sprite->bounds.x0;
        float y = (vertex_index & 1) == 0 ? sprite->bounds.y0 : sprite->bounds.y1;
        float dx = x - (sprite->bounds.x0 + sprite->registration_point.x);
        float dy = (sprite->bounds.y0 + sprite->registration_point.y) - y;

        dx *= scale.i;
        dy *= scale.j;

        {
            float dx_rotation_sine = dx * rotation_sine;

            dx = dx * rotation_cosine - dy * rotation_sine;
            dy = dx_rotation_sine + dy * rotation_cosine;
        }

        if (TEST_BIT(flags, _build_sprite_u_mirror_bit))
        {
            dx = -dx;
        }
        if (TEST_BIT(flags, _build_sprite_v_mirror_bit))
        {
            dy = -dy;
        }

        {
            real_point3d point;

            point.x = origin.x + (basis.forward.i * dx + basis.left.i * dy);
            point.y = origin.y + (basis.forward.j * dx + basis.left.j * dy);
            point.z = origin.z + (basis.forward.k * dx + basis.left.k * dy);
            matrix4x3_transform_point(&camera_projection->view_to_world, &point, &corners[vertex_index].position);
        }

        corners[vertex_index].texcoord.i = x;
        corners[vertex_index].texcoord.j = y;
        corners[vertex_index].color = real_argb_color_to_pixel32(color);
    }

    {
        c_rasterizer_texture_ref hardware_format;

        bitmap_group_get_bitmap_hardware_format(bitmap_group_index, sprite->bitmap_index, &hardware_format);
        c_rasterizer_samplers::set_sampler_texture(0, hardware_format);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_bilinear);
    }

    c_rasterizer_dynamic_geometry::draw_textured_transparent_quad(corners, _alpha_blend_alpha_blend);
}

/* ---------- private code */

static void build_sprite_transform_origin_and_direction(unsigned long flags, real_point3d const * untransformed_origin, vector3d const * untransformed_direction, real_point3d * transformed_origin, vector3d * transformed_direction, vector3d * worldspace_direction)
{
    assert_tag_debug_untracked_jul_11_2011(40, untransformed_origin);
    assert_tag_debug_untracked_jul_11_2011(41, transformed_origin);
    assert_tag_debug_untracked_jul_11_2011(42, transformed_direction);

    render_projection const * camera_projection = c_view_stack::top()->get_rasterizer_projection();
    if (TEST_BIT(flags, _build_sprite_viewer_space_bit))
    {
        *transformed_origin = *untransformed_origin;
        if (untransformed_direction)
        {
            *transformed_direction = *untransformed_direction;
        }
        if (untransformed_direction)
        {
            matrix4x3_inverse_transform_normal(&camera_projection->world_to_view, untransformed_direction, worldspace_direction);
        }
    }
    else
    {
        matrix4x3_transform_point(&camera_projection->world_to_view, untransformed_origin, transformed_origin);
        if (untransformed_direction)
        {
            matrix4x3_transform_normal(&camera_projection->world_to_view, untransformed_direction, transformed_direction);
        }
        if (untransformed_direction)
        {
            *worldspace_direction = *untransformed_direction;
        }
    }
}

static void build_sprite_compute_basis(short mode, unsigned long flags, real_point3d const * origin, vector3d const * direction, real_matrix4x3 * basis)
{
    assert_tag_debug_untracked_jul_11_2011(74, origin);
    assert_tag_debug_untracked_jul_11_2011(75, basis);

    render_camera const * camera = c_view_stack::top()->get_rasterizer_camera();
    if (mode == _build_sprite_normal)
    {
        basis->forward.i = 1.0f;
        basis->forward.j = 0.0f;
        basis->forward.k = 0.0f;
        basis->left.i = 0.0f;
        basis->left.j = 1.0f;
        basis->left.k = 0.0f;
    }
    else if (mode == _build_sprite_parallel)
    {
        vector3d const * incident = reinterpret_cast<vector3d const *>(origin);

        basis->forward = *direction;
        normalize3d(&basis->forward);
        cross_product3d(incident, &basis->forward, &basis->left);
        normalize3d(&basis->left);
    }
    else if (mode == _build_sprite_perpendicular)
    {
        vector3d const * second_direction = &camera->up;
        float direction_dot_second = dot_product3d(direction, second_direction);

        if (direction_dot_second * direction_dot_second > 0.99f * magnitude_squared3d(direction))
        {
            second_direction = &camera->forward;
        }

        cross_product3d(direction, second_direction, &basis->forward);
        normalize3d(&basis->forward);
        basis->left = basis->forward;
        basis->up = *direction;
        normalize3d(&basis->up);
        rotate_vector_about_axis(&basis->left, &basis->up, -1.0f, 0.0f);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(119, "halt()");
    }
}

static void build_sprite_compute_scale(short mode, unsigned long flags, real_point3d const * origin, bitmap_data const * bitmap, vector2d * scale)
{
    render_projection const * camera_projection = c_view_stack::top()->get_rasterizer_projection();

    if (mode == _build_sprite_normal && scale->i == 0.0f && scale->j == 0.0f)
    {
        float world_scale = -origin->z / camera_projection->world_to_screen_size.i;
        scale->i = world_scale;
        scale->j = world_scale;
    }

    scale_vector2d(scale, static_cast<float>(bitmap->width), scale);
}
