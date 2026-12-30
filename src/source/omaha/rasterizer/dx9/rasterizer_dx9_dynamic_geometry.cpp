/* ---------- headers */

#include "omaha\rasterizer\dx9\rasterizer_dx9_dynamic_geometry.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\rasterizer\rasterizer_dynamic_geometry.h"
#include "omaha\rasterizer\rasterizer_global_definitions.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"
#include "omaha\rasterizer\rasterizer_shader_definitions.h"
#include "omaha\rasterizer\rasterizer_samplers.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"

#include <string.h>

/* ---------- constants */

static char const k_missing_shader_header[] = "missing shader";
static char const k_missing_shader_message[] = "You are missing shader tags. please do a get of tags and if that fails notify a programmer.";
static char const k_source_file[] = "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\dx9\\rasterizer_dx9_dynamic_geometry.cpp";

/* ---------- definitions */

/* ---------- prototypes */

extern s_game_globals * scenario_try_and_get_game_globals(void);
extern vector4d * set_real_vector4d(vector4d * vector, real i, real j, real k, real l);
extern bool bitmap_group_get_bitmap_hardware_format(long bitmap_group_index, long bitmap_index, c_rasterizer_texture_ref * hardware_format);
extern vector2d interface_get_aspect_ratio_scaling(void);
extern void interface_scale_screenspace_vertices_for_xenon_scaler(rasterizer_vertex_screen * vertices, long count, vector2d const * aspect_ratio_scale);
extern void interface_get_current_display_or_window_settings(short_rectangle2d * display_bounds, short_rectangle2d * title_safe_bounds, short_rectangle2d * window_bounds, short_rectangle2d * frame_bounds);
extern bool render_debug_lens_flares;

static void build_single_quad(rasterizer_vertex_screen * dest_vertices, long verts_per_prim, float x1, float x2, float y1, float y2);
static bool rasterizer_set_explicit_debug_shader(c_rasterizer_globals::e_explicit_shader shader_type);

/* ---------- globals */

float g_screenspace_scale_x = 1.0f;
float g_screenspace_scale_y = 1.0f;
float g_screenspace_pixel_center = -0.5f;
float g_screenspace_offset_x;
float g_screenspace_offset_y;

/* ---------- public code */

void c_rasterizer_dynamic_geometry::draw_dynamic_geometry(
    void (**callback)(s_rasterizer_dynamic_geometry_user_data *),
    s_rasterizer_dynamic_geometry_user_data * user_data)
{
    (void)callback;
    (void)user_data;
}

void * c_rasterizer_dynamic_geometry::allocate_dynamic_buffer(long size_in_bytes)
{
    (void)size_in_bytes;
    return NULL;
}

void c_rasterizer_dynamic_geometry::kickoff_indexed_dynamic_geometry(
    e_primitive_type type,
    unsigned short * indices,
    unsigned short index_count,
    void const * vertices)
{
    (void)type;
    (void)indices;
    (void)index_count;
    (void)vertices;
}

void c_rasterizer_dynamic_geometry::kickoff_dynamic_geometry(
    e_primitive_type type,
    unsigned short vertex_count,
    void const * vertices)
{
    (void)type;
    (void)vertex_count;
    (void)vertices;
}

void draw_tesselated_quad(void)
{
    rasterizer_vertex_screen vertices[1500];
    static long k_rects_x = 16;
    static long k_rects_y = 1;
    static bool k_horiz_striping = true;
    long const k_verts_per_prim = 3;
    long x;
    long y;

    if (k_rects_x * k_verts_per_prim * k_rects_y > static_cast<long>(NUMBEROF(vertices)))
    {
        return;
    }
    if (k_horiz_striping)
    {
        for (y = 0; y < k_rects_y; y++)
        {
            for (x = 0; x < k_rects_x; x++)
            {
                float x1 = static_cast<float>(x) / static_cast<float>(k_rects_x);
                float x2 = static_cast<float>(x + 1) / static_cast<float>(k_rects_x);
                float y1 = static_cast<float>(y) / static_cast<float>(k_rects_y);
                float y2 = static_cast<float>(y + 1) / static_cast<float>(k_rects_y);
                long base_vertex = (x + y * k_rects_x) * k_verts_per_prim;

                build_single_quad(&vertices[base_vertex], k_verts_per_prim, x1, x2, y1, y2);
            }
        }
    }
    else
    {
        for (x = 0; x < k_rects_x; x++)
        {
            for (y = 0; y < k_rects_y; y++)
            {
                float x1 = static_cast<float>(x) / static_cast<float>(k_rects_x);
                float x2 = static_cast<float>(x + 1) / static_cast<float>(k_rects_x);
                float y1 = static_cast<float>(y) / static_cast<float>(k_rects_y);
                float y2 = static_cast<float>(y + 1) / static_cast<float>(k_rects_y);
                long base_vertex = (y + x * k_rects_y) * k_verts_per_prim;

                build_single_quad(&vertices[base_vertex], k_verts_per_prim, x1, x2, y1, y2);
            }
        }
    }

    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer::get_device()->SetIndices(NULL);
    c_rasterizer::get_device()->DrawPrimitiveUP(
        D3DPT_RECTLIST,
        k_rects_x * k_rects_y,
        vertices,
        sizeof(rasterizer_vertex_screen));
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_fullscreen_quad(void)
{
    rasterizer_vertex_screen vertices[3];

    vertices[0].position.x = -1.0f;
    vertices[0].position.y = 1.0f;
    vertices[0].texcoord.i = 0.0f;
    vertices[0].texcoord.j = 0.0f;
    vertices[0].color = 0xFFFFFFFFu;

    vertices[1].position.x = 1.0f;
    vertices[1].position.y = 1.0f;
    vertices[1].texcoord.i = 1.0f;
    vertices[1].texcoord.j = 0.0f;
    vertices[1].color = 0xFFFFFFFFu;

    vertices[2].position.x = -1.0f;
    vertices[2].position.y = -1.0f;
    vertices[2].texcoord.i = 0.0f;
    vertices[2].texcoord.j = 1.0f;
    vertices[2].color = 0xFFFFFFFFu;

    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer::get_device()->SetIndices(NULL);
    c_rasterizer::get_device()->DrawPrimitiveUP(
        D3DPT_RECTLIST,
        1,
        vertices,
        sizeof(rasterizer_vertex_screen));
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_fullscreen_quad(int target_width, int target_height)
{
    float target_offset_v;
    float target_offset_u;
    rasterizer_vertex_screen vertices[3];

    target_offset_u = 0.5f / static_cast<float>(target_width);
    target_offset_v = 0.5f / static_cast<float>(target_height);

    vertices[0].position.x = -1.0f;
    vertices[0].position.y = 1.0f;
    vertices[0].texcoord.i = 0.0f + target_offset_u;
    vertices[0].texcoord.j = 0.0f + target_offset_v;
    vertices[0].color = 0xFFFFFFFFu;

    vertices[1].position.x = 1.0f;
    vertices[1].position.y = 1.0f;
    vertices[1].texcoord.i = 1.0f + target_offset_u;
    vertices[1].texcoord.j = 0.0f + target_offset_v;
    vertices[1].color = 0xFFFFFFFFu;

    vertices[2].position.x = -1.0f;
    vertices[2].position.y = -1.0f;
    vertices[2].texcoord.i = 0.0f + target_offset_u;
    vertices[2].texcoord.j = 1.0f + target_offset_v;
    vertices[2].color = 0xFFFFFFFFu;

    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer::get_device()->SetIndices(NULL);
    c_rasterizer::get_device()->DrawPrimitiveUP(
        D3DPT_RECTLIST,
        1,
        vertices,
        sizeof(rasterizer_vertex_screen));
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_fullscreen_quad_msaa(int target_width, int target_height)
{
    static float k_pixel_offset = 1.0f;
    static float k_texcoord_offset = 0.0f;

    rasterizer_vertex_screen vertices[3];
    float target_offset_x = -k_pixel_offset / static_cast<float>(target_width);
    float target_offset_y = k_pixel_offset / static_cast<float>(target_height);
    float target_offset_u = k_texcoord_offset / static_cast<float>(target_width);
    float target_offset_v = k_texcoord_offset / static_cast<float>(target_height);

    vertices[0].position.x = -1.0f + target_offset_x;
    vertices[0].position.y = 1.0f + target_offset_y;
    vertices[0].texcoord.i = 0.0f + target_offset_u;
    vertices[0].texcoord.j = 0.0f + target_offset_v;
    vertices[0].color = 0xFFFFFFFFu;

    vertices[1].position.x = 1.0f + target_offset_x;
    vertices[1].position.y = 1.0f + target_offset_y;
    vertices[1].texcoord.i = 1.0f + target_offset_u;
    vertices[1].texcoord.j = 0.0f + target_offset_v;
    vertices[1].color = 0xFFFFFFFFu;

    vertices[2].position.x = -1.0f + target_offset_x;
    vertices[2].position.y = -1.0f + target_offset_y;
    vertices[2].texcoord.i = 0.0f + target_offset_u;
    vertices[2].texcoord.j = 1.0f + target_offset_v;
    vertices[2].color = 0xFFFFFFFFu;

    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer::get_device()->SetIndices(NULL);
    c_rasterizer::get_device()->DrawPrimitiveUP(
        D3DPT_RECTLIST,
        1,
        vertices,
        sizeof(rasterizer_vertex_screen));
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_tesselated_fullscreen_quad_GPU(int rects_x, int rects_y, int target_width, int target_height)
{
    float target_offset_u = 0.5f / static_cast<float>(target_width);
    float target_offset_v = 0.5f / static_cast<float>(target_height);
    long vertex_count = (rects_x * 4) * rects_y;

    float min_x = -1.0f;
    float min_y = 1.0f;
    float min_u = 0.0f + target_offset_u;
    float min_v = 0.0f + target_offset_v;

    float max_x = 1.0f;
    float max_y = -1.0f;
    float max_u = 1.0f + target_offset_u;
    float max_v = 1.0f + target_offset_v;

    {
        vector4d constants[3];
        constants[0].i = static_cast<float>(rects_x);
        constants[0].j = 1.0f / static_cast<float>(rects_x);
        constants[0].k = static_cast<float>(rects_y);
        constants[0].l = 1.0f / static_cast<float>(rects_y);

        constants[1].i = (max_x - min_x) / static_cast<float>(rects_x);
        constants[1].j = (max_y - min_y) / static_cast<float>(rects_y);
        constants[1].k = min_x;
        constants[1].l = min_y;

        constants[2].i = (max_u - min_u) / static_cast<float>(rects_x);
        constants[2].j = (max_v - min_v) / static_cast<float>(rects_y);
        constants[2].k = min_u;
        constants[2].l = min_v;

        c_rasterizer_shaders::set_vertex_shader_constant(16, 3, constants);
    }
    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer::draw_vertices(_primitive_type_quad_list, 0, vertex_count);
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_tesselated_fullscreen_quad_GPU_rect(int rects_x, int rects_y, int target_width, int target_height)
{
    float target_offset_u = 0.5f / static_cast<float>(target_width);
    float target_offset_v = 0.5f / static_cast<float>(target_height);
    long vertex_count = (rects_x * 3) * rects_y;

    float min_x = -1.0f;
    float min_y = 1.0f;
    float min_u = 0.0f + target_offset_u;
    float min_v = 0.0f + target_offset_v;

    float max_x = 1.0f;
    float max_y = -1.0f;
    float max_u = 1.0f + target_offset_u;
    float max_v = 1.0f + target_offset_v;

    {
        vector4d constants[3];
        constants[0].i = static_cast<float>(rects_x);
        constants[0].j = 1.0f / static_cast<float>(rects_x);
        constants[0].k = static_cast<float>(rects_y);
        constants[0].l = 1.0f / static_cast<float>(rects_y);

        constants[1].i = (max_x - min_x) / static_cast<float>(rects_x);
        constants[1].j = (max_y - min_y) / static_cast<float>(rects_y);
        constants[1].k = min_x;
        constants[1].l = min_y;

        constants[2].i = (max_u - min_u) / static_cast<float>(rects_x);
        constants[2].j = (max_v - min_v) / static_cast<float>(rects_y);
        constants[2].k = min_u;
        constants[2].l = min_v;

        c_rasterizer_shaders::set_vertex_shader_constant(16, 3, constants);
    }
    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer::draw_vertices(_primitive_type_rect_list, 0, vertex_count);
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_fullscreen_quad_with_texture_xform(
    int target_width,
    int target_height,
    real_rectangle2d const * texture_rect)
{
    float target_offset_v;
    float target_offset_u;
    rasterizer_vertex_screen vertices[3];

    target_offset_u = 0.5f / static_cast<float>(target_width);
    target_offset_v = 0.5f / static_cast<float>(target_height);

    vertices[0].position.x = -1.0f;
    vertices[0].position.y = 1.0f;
    vertices[0].texcoord.i = texture_rect->x0 + target_offset_u;
    vertices[0].texcoord.j = texture_rect->y0 + target_offset_v;
    vertices[0].color = 0xFFFFFFFFu;

    vertices[1].position.x = 1.0f;
    vertices[1].position.y = 1.0f;
    vertices[1].texcoord.i = texture_rect->x1 + target_offset_u;
    vertices[1].texcoord.j = texture_rect->y0 + target_offset_v;
    vertices[1].color = 0xFFFFFFFFu;

    vertices[2].position.x = -1.0f;
    vertices[2].position.y = -1.0f;
    vertices[2].texcoord.i = texture_rect->x0 + target_offset_u;
    vertices[2].texcoord.j = texture_rect->y1 + target_offset_v;
    vertices[2].color = 0xFFFFFFFFu;

    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer::get_device()->SetIndices(NULL);
    c_rasterizer::get_device()->DrawPrimitiveUP(
        D3DPT_RECTLIST,
        1,
        vertices,
        sizeof(rasterizer_vertex_screen));
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_screen_quad_with_texture_transform(
    int target_width,
    int target_height,
    real_rectangle2d const * dest_texcoords,
    real_rectangle2d const * source_texcoords)
{
    float target_offset_v;
    float target_offset_u;
    rasterizer_vertex_screen vertices[3];

    target_offset_u = 0.5f / static_cast<float>(target_width);
    target_offset_v = 0.5f / static_cast<float>(target_height);

    vertices[0].position.x = dest_texcoords->x0 * 2.0f - 1.0f;
    vertices[0].position.y = dest_texcoords->y0 * -2.0f + 1.0f;
    vertices[0].texcoord.i = source_texcoords->x0 + target_offset_u;
    vertices[0].texcoord.j = source_texcoords->y0 + target_offset_v;
    vertices[0].color = 0xFFFFFFFFu;

    vertices[1].position.x = dest_texcoords->x1 * 2.0f - 1.0f;
    vertices[1].position.y = dest_texcoords->y0 * -2.0f + 1.0f;
    vertices[1].texcoord.i = source_texcoords->x1 + target_offset_u;
    vertices[1].texcoord.j = source_texcoords->y0 + target_offset_v;
    vertices[1].color = 0xFFFFFFFFu;

    vertices[2].position.x = dest_texcoords->x0 * 2.0f - 1.0f;
    vertices[2].position.y = dest_texcoords->y1 * -2.0f + 1.0f;
    vertices[2].texcoord.i = source_texcoords->x0 + target_offset_u;
    vertices[2].texcoord.j = source_texcoords->y1 + target_offset_v;
    vertices[2].color = 0xFFFFFFFFu;

    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer::get_device()->SetIndices(NULL);
    c_rasterizer::get_device()->DrawPrimitiveUP(
        D3DPT_RECTLIST,
        1,
        vertices,
        sizeof(rasterizer_vertex_screen));
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_textured_screen_quad(float x0, float y0, float x1, float y1)
{
    rasterizer_vertex_screen vertices[3];

    vertices[0].position.x = x0;
    vertices[0].position.y = y0;
    vertices[0].texcoord.i = 0.0f;
    vertices[0].texcoord.j = 1.0f;
    vertices[0].color = 0xFFFFFFFFu;

    vertices[1].position.x = x1;
    vertices[1].position.y = y0;
    vertices[1].texcoord.i = 1.0f;
    vertices[1].texcoord.j = 1.0f;
    vertices[1].color = 0xFFFFFFFFu;

    vertices[2].position.x = x0;
    vertices[2].position.y = y1;
    vertices[2].texcoord.i = 0.0f;
    vertices[2].texcoord.j = 0.0f;
    vertices[2].color = 0xFFFFFFFFu;

    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer::get_device()->SetIndices(NULL);
    c_rasterizer::get_device()->DrawPrimitiveUP(
        D3DPT_RECTLIST,
        1,
        vertices,
        sizeof(rasterizer_vertex_screen));
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_textured_screen_quad(rasterizer_vertex_screen const * vertices, bool strip)
{
    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
    c_vertex_declaration_table::set(_vertex_type_screen, _transfer_vertex_none, _entry_point_default);
    c_rasterizer::get_device()->SetIndices(NULL);
    c_rasterizer::get_device()->DrawPrimitiveUP(
        strip ? D3DPT_TRIANGLESTRIP : D3DPT_TRIANGLEFAN,
        2,
        vertices,
        sizeof(rasterizer_vertex_screen));
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_textured_screen_triangle_list(rasterizer_vertex_screen const * vertices, long triangle_count)
{
    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
    c_rasterizer::get_device()->SetIndices(NULL);
    c_rasterizer::get_device()->DrawPrimitiveUP(
        D3DPT_TRIANGLELIST,
        triangle_count,
        vertices,
        sizeof(rasterizer_vertex_screen));
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_textured_screen_quad_list(rasterizer_vertex_screen const * vertices, long quad_count)
{
    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
    c_rasterizer::get_device()->SetIndices(NULL);
    c_rasterizer::get_device()->DrawPrimitiveUP(
        D3DPT_QUADLIST,
        quad_count,
        vertices,
        sizeof(rasterizer_vertex_screen));
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_worldspace_polygon(real_point3d const * points, long point_count)
{
    rasterizer_vertex_world vertices[128];

    assert_decomp(
        point_count<=NUMBEROF(vertices),
        k_source_file,
        709);

    for (long point_index = 0; point_index < point_count; point_index++)
    {
        set_real_vector4d(&vertices[point_index].position, points[point_index].x, points[point_index].y, points[point_index].z, 1.0f);
    }

    draw_worldspace_polygon(vertices, point_count);
}

void c_rasterizer_dynamic_geometry::draw_worldspace_polygon(rasterizer_vertex_world const * vertices, long vertex_count)
{
    c_rasterizer_states::set_cull_mode(_cull_mode_off);
    c_rasterizer::get_device()->SetIndices(NULL);
    HRESULT hr = c_rasterizer::get_device()->DrawPrimitiveUP(
        D3DPT_TRIANGLEFAN,
        vertex_count - 2,
        vertices,
        sizeof(rasterizer_vertex_world));
    assert_decomp(hr==D3D_OK, k_source_file, 736);
    c_rasterizer_states::set_cull_mode(_cull_mode_cw);
}

void c_rasterizer_dynamic_geometry::draw_debug_line(
    real_point3d const & point1,
    real_point3d const & point2,
    unsigned long color0,
    unsigned long color1)
{
    rasterizer_vertex_debug vertices[2];
    vertices[0].position = point1;
    vertices[0].color = color0;
    vertices[1].position = point2;
    vertices[1].color = color1;

    if (rasterizer_set_explicit_debug_shader(c_rasterizer_globals::_shader_debug))
    {
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
        c_rasterizer::get_device()->SetIndices(NULL);
        c_rasterizer::get_device()->DrawPrimitiveUP(
            D3DPT_LINELIST,
            1,
            vertices,
            sizeof(rasterizer_vertex_debug));
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
    }
}

void c_rasterizer_dynamic_geometry::draw_debug_line_list_explicit(
    rasterizer_vertex_debug const * points,
    long line_count,
    bool z_read)
{
    if (rasterizer_set_explicit_debug_shader(c_rasterizer_globals::_shader_debug))
    {
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        if (z_read)
        {
            c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
        }
        c_rasterizer::get_device()->SetIndices(NULL);
        c_rasterizer::get_device()->DrawPrimitiveUP(
            D3DPT_LINELIST,
            line_count,
            points,
            sizeof(rasterizer_vertex_debug));
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
    }
}

void c_rasterizer_dynamic_geometry::draw_debug_polygon(
    rasterizer_vertex_debug const * vertices,
    long primitive_count,
    e_primitive_type primitive_type)
{
    if (rasterizer_set_explicit_debug_shader(c_rasterizer_globals::_shader_debug))
    {
        D3DPRIMITIVETYPE platform_type = rasterizer_get_platform_primitive_type(primitive_type);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
        c_rasterizer::get_device()->SetIndices(NULL);
        c_rasterizer::get_device()->DrawPrimitiveUP(
            platform_type,
            primitive_count,
            vertices,
            sizeof(rasterizer_vertex_debug));
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
    }
}

void c_rasterizer_dynamic_geometry::draw_debug_polygon2d(
    rasterizer_vertex_debug const * vertices,
    long primitive_count,
    e_primitive_type primitive_type)
{
    if (rasterizer_set_explicit_debug_shader(c_rasterizer_globals::_shader_debug2d))
    {
        D3DPRIMITIVETYPE platform_type = rasterizer_get_platform_primitive_type(primitive_type);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_opaque);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
        c_rasterizer::get_device()->SetIndices(NULL);
        c_rasterizer::get_device()->DrawPrimitiveUP(
            platform_type,
            primitive_count,
            vertices,
            sizeof(rasterizer_vertex_debug));
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
    }
}

void c_rasterizer_dynamic_geometry::draw_debug_line2d(
    real_point3d const & point1,
    real_point3d const & point2,
    unsigned long color0,
    unsigned long color1)
{
    rasterizer_vertex_debug vertices[2];
    vertices[0].position.x = point1.x;
    vertices[0].position.y = point1.y;
    vertices[0].position.z = 0.0f;
    vertices[0].color = color0;
    vertices[1].position.x = point2.x;
    vertices[1].position.y = point2.y;
    vertices[1].position.z = 0.0f;
    vertices[1].color = color1;

    short_rectangle2d screen_bounds = *c_rasterizer_states::get_last_viewport();
    float one_over_screen_bounds_width = 1.0f / static_cast<float>(screen_bounds.x1 - screen_bounds.x0);
    float one_over_screen_bounds_height = 1.0f / static_cast<float>(screen_bounds.y1 - screen_bounds.y0);

    vertices[0].position.x = vertices[0].position.x * one_over_screen_bounds_width * 2.0f - 1.0f - 2.0f * static_cast<float>(screen_bounds.x0) * one_over_screen_bounds_width;
    vertices[0].position.y = -(vertices[0].position.y * one_over_screen_bounds_height * 2.0f - 1.0f) + 2.0f * static_cast<float>(screen_bounds.y0) * one_over_screen_bounds_height;
    vertices[1].position.x = vertices[1].position.x * one_over_screen_bounds_width * 2.0f - 1.0f - 2.0f * static_cast<float>(screen_bounds.x0) * one_over_screen_bounds_width;
    vertices[1].position.y = -(vertices[1].position.y * one_over_screen_bounds_height * 2.0f - 1.0f) + 2.0f * static_cast<float>(screen_bounds.y0) * one_over_screen_bounds_height;

    if (rasterizer_set_explicit_debug_shader(c_rasterizer_globals::_shader_debug2d))
    {
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
        c_rasterizer::get_device()->SetIndices(NULL);
        c_rasterizer::get_device()->DrawPrimitiveUP(
            D3DPT_LINELIST,
            1,
            vertices,
            sizeof(rasterizer_vertex_debug));
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
    }
}

void c_rasterizer_dynamic_geometry::draw_debug_line_list2d_explicit(
    rasterizer_vertex_debug const * points,
    long line_count)
{
    if (rasterizer_set_explicit_debug_shader(c_rasterizer_globals::_shader_debug2d))
    {
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_off);
        c_rasterizer::get_device()->SetIndices(NULL);
        c_rasterizer::get_device()->DrawPrimitiveUP(
            D3DPT_LINELIST,
            line_count,
            points,
            sizeof(rasterizer_vertex_debug));
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
    }
}

void c_rasterizer_dynamic_geometry::draw_debug_linestrip2d(
    int16_point2d const * points,
    long point_count,
    unsigned long color)
{
    assert_decomp(points!=NULL, k_source_file, 971);

    for (long line_count = point_count - 1; --line_count >= 0; )
    {
        real_point3d debug_points[2];
        debug_points[0].x = static_cast<float>(points->x);
        debug_points[0].y = static_cast<float>(points->y);
        debug_points[0].z = 0.0f;
        points++;
        debug_points[1].x = static_cast<float>(points->x);
        debug_points[1].y = static_cast<float>(points->y);
        debug_points[1].z = 0.0f;
        draw_debug_line2d(debug_points[0], debug_points[1], color, color);
    }
}

void c_rasterizer_dynamic_geometry::draw_rigid_world_geometry(
    rasterizer_vertex_transparent const * vertices,
    long vertex_count,
    e_alpha_blend_mode alpha_blend_mode,
    e_primitive_type primitive_type,
    bool skip_shader_setup,
    bool use_pixel_shader)
{
    if (!skip_shader_setup)
    {
        s_game_globals * game_globals = scenario_get_game_globals();
        c_rasterizer_globals * rasterizer_globals =
            game_globals->rasterizer_globals.index != NONE ?
            static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, game_globals->rasterizer_globals.index)) :
            NULL;
        s_tag_reference const * vertex_shader = rasterizer_globals->get_explicit_vertex_shader_ref(c_rasterizer_globals::_shader_rigid_world_geometry);
        s_tag_reference const * pixel_shader = rasterizer_globals->get_explicit_pixel_shader_ref(c_rasterizer_globals::_shader_rigid_world_geometry);

        if (pixel_shader->index != NONE && vertex_shader->index != NONE)
        {
            c_rasterizer_states::set_alpha_blend_mode(alpha_blend_mode);
            c_vertex_declaration_table::set(_vertex_type_transparent, _transfer_vertex_none, _entry_point_default);
            c_rasterizer_shaders::set_vertex_shader(
                c_rasterizer_vertex_shader::get(vertex_shader->index),
                _vertex_type_transparent,
                _transfer_vertex_none,
                _entry_point_default);
            if (use_pixel_shader)
            {
                c_rasterizer_shaders::set_pixel_shader(
                    c_rasterizer_pixel_shader::get(pixel_shader->index),
                    _entry_point_default);
            }
            else
            {
                c_rasterizer_shaders::set_pixel_shader(NULL, _entry_point_default);
            }
        }
        else
        {
            static bool printed_error = false;
            if (!printed_error)
            {
                char output[256];
                assert_decomp(
                    strlen("missing shader")+strlen("You are missing shader tags. please do a get of tags and if that fails notify a programmer.")<250,
                    k_source_file,
                    1027);
                csnzprintf(output, sizeof(output), "%s: %s", k_missing_shader_header, k_missing_shader_message);
                generate_event(_event_warning, "%s", output);
                printed_error = true;
            }
        }
    }

    {
        D3DPRIMITIVETYPE d3d_type;
        unsigned int num_primitives;
        switch (primitive_type)
        {
        case _primitive_type_triangle_list:
            num_primitives = vertex_count / 3;
            d3d_type = D3DPT_TRIANGLELIST;
            break;
        case _primitive_type_triangle_fan:
            num_primitives = vertex_count - 2;
            d3d_type = D3DPT_TRIANGLEFAN;
            break;
        case _primitive_type_triangle_strip:
            num_primitives = vertex_count - 2;
            d3d_type = D3DPT_TRIANGLESTRIP;
            break;
        case _primitive_type_quad_list:
            num_primitives = vertex_count / 4;
            d3d_type = D3DPT_QUADLIST;
            break;
        default:
            return;
        }

        c_rasterizer::get_device()->SetIndices(NULL);
        HRESULT hr = c_rasterizer::get_device()->DrawPrimitiveUP(
            d3d_type,
            num_primitives,
            vertices,
            sizeof(rasterizer_vertex_transparent));
        assert_decomp(hr==D3D_OK, k_source_file, 1061);
    }
}

void c_rasterizer_dynamic_geometry::draw_textured_transparent_polygons(
    rasterizer_vertex_transparent const * vertices,
    long vertex_count,
    e_alpha_blend_mode alpha_blend_mode,
    e_primitive_type primitive_type)
{
    s_game_globals * game_globals = scenario_get_game_globals();
    c_rasterizer_globals * rasterizer_globals =
        game_globals->rasterizer_globals.index != NONE ?
        static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, game_globals->rasterizer_globals.index)) :
        NULL;
    s_tag_reference const * vertex_shader = rasterizer_globals->get_explicit_vertex_shader_ref(c_rasterizer_globals::_shader_transparent);
    s_tag_reference const * pixel_shader = rasterizer_globals->get_explicit_pixel_shader_ref(c_rasterizer_globals::_shader_transparent);

    if (pixel_shader->index != NONE && vertex_shader->index != NONE)
    {
        if (VALID_INDEX(alpha_blend_mode, k_number_of_alpha_blend_modes))
        {
            c_rasterizer_states::set_alpha_blend_mode(alpha_blend_mode);
        }

        c_vertex_declaration_table::set(_vertex_type_transparent, _transfer_vertex_none, _entry_point_default);
        c_rasterizer_shaders::set_vertex_shader(
            c_rasterizer_vertex_shader::get(vertex_shader->index),
            _vertex_type_transparent,
            _transfer_vertex_none,
            _entry_point_default);
        c_rasterizer_shaders::set_pixel_shader(
            c_rasterizer_pixel_shader::get(pixel_shader->index),
            _entry_point_default);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);

        D3DPRIMITIVETYPE d3d_type;
        unsigned int num_primitives;
        switch (primitive_type)
        {
        case _primitive_type_triangle_list:
            num_primitives = vertex_count / 3;
            d3d_type = D3DPT_TRIANGLELIST;
            break;
        case _primitive_type_triangle_fan:
            num_primitives = vertex_count - 2;
            d3d_type = D3DPT_TRIANGLEFAN;
            break;
        case _primitive_type_triangle_strip:
            num_primitives = vertex_count - 2;
            d3d_type = D3DPT_TRIANGLESTRIP;
            break;
        case _primitive_type_quad_list:
            num_primitives = vertex_count / 4;
            d3d_type = D3DPT_QUADLIST;
            break;
        default:
            return;
        }

        c_rasterizer::get_device()->SetIndices(NULL);
        HRESULT hr = c_rasterizer::get_device()->DrawPrimitiveUP(
            D3DPT_TRIANGLEFAN,
            vertex_count - 2,
            vertices,
            sizeof(rasterizer_vertex_transparent));
        assert_decomp(hr==D3D_OK, k_source_file, 1123);
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
    }
    else
    {
        static bool printed_error = false;
        if (!printed_error)
        {
            char output[256];
            assert_decomp(
                strlen("missing shader")+strlen("You are missing shader tags. please do a get of tags and if that fails notify a programmer.")<250,
                k_source_file,
                1131);
            csnzprintf(output, sizeof(output), "%s: %s", k_missing_shader_header, k_missing_shader_message);
            generate_event(_event_warning, "%s", output);
            printed_error = true;
        }
    }
}

void c_rasterizer_dynamic_geometry::draw_textured_transparent_quad(
    rasterizer_vertex_transparent const * vertices,
    e_alpha_blend_mode alpha_blend_mode)
{
    s_game_globals * game_globals = scenario_get_game_globals();
    c_rasterizer_globals * rasterizer_globals =
        game_globals->rasterizer_globals.index != NONE ?
        static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, game_globals->rasterizer_globals.index)) :
        NULL;
    s_tag_reference const * vertex_shader = rasterizer_globals->get_explicit_vertex_shader_ref(c_rasterizer_globals::_shader_transparent);
    s_tag_reference const * pixel_shader = rasterizer_globals->get_explicit_pixel_shader_ref(c_rasterizer_globals::_shader_transparent);

    if (pixel_shader->index != NONE && vertex_shader->index != NONE)
    {
        if (alpha_blend_mode < k_number_of_alpha_blend_modes)
        {
            c_rasterizer_states::set_alpha_blend_mode(alpha_blend_mode);
        }
        c_rasterizer_states::set_z_buffer_mode(_z_buffer_mode_read);
        c_rasterizer_states::set_cull_mode(_cull_mode_off);
        c_vertex_declaration_table::set(_vertex_type_transparent, _transfer_vertex_none, _entry_point_default);
        c_rasterizer_shaders::set_vertex_shader(
            c_rasterizer_vertex_shader::get(vertex_shader->index),
            _vertex_type_transparent,
            _transfer_vertex_none,
            _entry_point_default);
        c_rasterizer_shaders::set_pixel_shader(
            c_rasterizer_pixel_shader::get(pixel_shader->index),
            _entry_point_default);
        c_rasterizer::get_device()->SetIndices(NULL);
        c_rasterizer::get_device()->DrawPrimitiveUP(
            D3DPT_TRIANGLESTRIP,
            2,
            vertices,
            sizeof(rasterizer_vertex_transparent));
        c_rasterizer_states::set_cull_mode(_cull_mode_cw);
    }
    else
    {
        static bool printed_error = false;
        if (!printed_error)
        {
            char output[256];
            assert_decomp(
                strlen("missing shader")+strlen("You are missing shader tags. please do a get of tags and if that fails notify a programmer.")<250,
                k_source_file,
                1171);
            csnzprintf(output, sizeof(output), "%s: %s", k_missing_shader_header, k_missing_shader_message);
            generate_event(_event_warning, "%s", output);
            printed_error = true;
        }
    }
}

void rasterizer_quad_screenspace(
    int16_point2d const (&points)[4],
    unsigned long color,
    s_tag_reference const * reference,
    short bitmap_index,
    bool point_sampled)
{
    c_rasterizer_texture_ref hardware_format;
    s_tag_reference const * bitmap_reference = reference;
    if (bitmap_reference == NULL)
    {
        s_game_globals * game_globals = scenario_try_and_get_game_globals();
        if (game_globals != NULL)
        {
            c_rasterizer_globals const * rasterizer_globals =
                game_globals->rasterizer_globals.index != NONE ?
                static_cast<c_rasterizer_globals const *>(tag_get(RASTERIZER_GLOBALS_TAG, game_globals->rasterizer_globals.index)) :
                NULL;
            bitmap_reference = rasterizer_globals->get_default_texture_ref(0);
        }
    }

    if (bitmap_reference != NULL)
    {
        bitmap_group const * group = static_cast<bitmap_group const *>(tag_get(BITMAP_GROUP_TAG, bitmap_reference->index));
        long index = PIN(bitmap_index, 0, group->bitmaps.count - 1);

        if (bitmap_group_get_bitmap_hardware_format(bitmap_reference->index, index, &hardware_format))
        {
            rasterizer_quad_screenspace_explicit(points, color, hardware_format, point_sampled, _alpha_blend_alpha_blend);
        }
    }
}

void rasterizer_quad_screenspace_explicit(
    int16_point2d const (&points)[4],
    unsigned long color,
    c_rasterizer_texture_ref texture_ref,
    bool point_sampled,
    e_alpha_blend_mode blend_mode)
{
    rasterizer_dynamic_screen_geometry_parameters parameters;
    memset(&parameters, 0, sizeof(parameters));

    rasterizer_vertex_screen vertices[4];
    real_point2d uvs[4] =
    {
        { 0.0f, 0.0f },
        { 0.0f, 1.0f },
        { 1.0f, 1.0f },
        { 1.0f, 0.0f },
    };
    for (unsigned long vertex_index = 0; vertex_index < NUMBEROF(vertices); vertex_index++)
    {
        vertices[vertex_index].texcoord.i = uvs[vertex_index].x;
        vertices[vertex_index].texcoord.j = uvs[vertex_index].y;
        vertices[vertex_index].position.x = static_cast<float>(points[vertex_index].x);
        vertices[vertex_index].position.y = static_cast<float>(points[vertex_index].y);
        vertices[vertex_index].color = color;
    }

    vector2d aspect_ratio_scale = interface_get_aspect_ratio_scaling();
    interface_scale_screenspace_vertices_for_xenon_scaler(vertices, NUMBEROF(vertices), &aspect_ratio_scale);

    parameters.map_scale[0].j = 1.0f;
    parameters.map_scale[0].i = parameters.map_scale[0].j;
    parameters.map_texture_scale[0].j = 1.0f;
    parameters.map_texture_scale[0].i = parameters.map_texture_scale[0].j;
    parameters.hardware_formats[0] = texture_ref;
    parameters.explicit_override_index = NONE;
    parameters.framebuffer_blend_function = static_cast<short>(blend_mode);
    parameters.point_sampled = point_sampled;

    rasterizer_psuedo_dynamic_screen_quad_draw(&parameters, vertices);
}

void rasterizer_psuedo_dynamic_screen_quad_draw(
    rasterizer_dynamic_screen_geometry_parameters const * parameters,
    rasterizer_vertex_screen * vertices)
{
    s_game_globals * game_globals = scenario_get_game_globals();
    c_rasterizer_globals * rasterizer_globals =
        game_globals->rasterizer_globals.index != NONE ?
        static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, game_globals->rasterizer_globals.index)) :
        NULL;

    s_tag_reference const * vertex_shader_reference = rasterizer_globals->get_explicit_vertex_shader_ref(
        parameters->explicit_override_index == NONE ?
        c_rasterizer_globals::_shader_copy_scaled :
        parameters->explicit_override_index);
    s_tag_reference const * pixel_shader_reference = rasterizer_globals->get_explicit_pixel_shader_ref(
        parameters->explicit_override_index == NONE ?
        c_rasterizer_globals::_shader_copy_scaled :
        parameters->explicit_override_index);

    c_rasterizer_vertex_shader const * vertex_shader =
        vertex_shader_reference->index != NONE ?
        c_rasterizer_vertex_shader::get(vertex_shader_reference->index) :
        NULL;
    c_rasterizer_pixel_shader const * pixel_shader =
        pixel_shader_reference->index != NONE ?
        c_rasterizer_pixel_shader::get(pixel_shader_reference->index) :
        NULL;

    if (pixel_shader != NULL && vertex_shader != NULL)
    {
        if (parameters->hardware_formats[0].valid())
        {
            c_rasterizer_shaders::set_vertex_shader(vertex_shader, _vertex_type_screen, _transfer_vertex_none, _entry_point_default);
            c_rasterizer_shaders::set_pixel_shader(pixel_shader, _entry_point_default);

            c_rasterizer_samplers::set_sampler_texture(0, parameters->hardware_formats[0]);
            c_rasterizer_samplers::set_sampler_address_mode(
                0,
                parameters->map_wrapped[0] ? _sampler_address_wrap : _sampler_address_clamp);
            c_rasterizer_samplers::set_sampler_filter_mode(
                0,
                parameters->point_sampled ? _sampler_filter_point : _sampler_filter_bilinear);

            if (parameters->hardware_formats[1].valid())
            {
                c_rasterizer_samplers::set_sampler_texture(1, parameters->hardware_formats[1]);
                c_rasterizer_samplers::set_sampler_address_mode(
                    1,
                    parameters->map_wrapped[1] ? _sampler_address_wrap : _sampler_address_clamp);
                c_rasterizer_samplers::set_sampler_filter_mode(
                    1,
                    parameters->point_sampled ? _sampler_filter_point : _sampler_filter_bilinear);
            }

            vector4d scale;
            scale.k = 1.0f;
            scale.j = scale.k;
            scale.i = scale.j;
            scale.l = c_surface::get_alpha_multiplier(0);
            c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &scale);

            c_rasterizer_states::set_alpha_blend_mode(static_cast<e_alpha_blend_mode>(parameters->framebuffer_blend_function));

            short_rectangle2d window_bounds;
            interface_get_current_display_or_window_settings(&window_bounds, NULL, NULL, NULL);

            float one_over_window_bounds_width = 1.0f / static_cast<float>(window_bounds.x1 - window_bounds.x0);
            float one_over_window_bounds_height = 1.0f / static_cast<float>(window_bounds.y1 - window_bounds.y0);

            c_rasterizer_dynamic_geometry::normalize_screenspace_vertices(
                one_over_window_bounds_width,
                one_over_window_bounds_height,
                static_cast<float>(window_bounds.x0),
                static_cast<float>(window_bounds.y0),
                vertices,
                4);
            c_rasterizer_dynamic_geometry::draw_textured_screen_quad(vertices, false);
        }
    }
    else
    {
        static bool printed_error = false;
        if (!printed_error)
        {
            char output[256];
            assert_decomp(
                strlen("missing shader")+strlen("You are missing shader tags. please do a get of tags and if that fails notify a programmer.")<250,
                k_source_file,
                1336);
            csnzprintf(output, sizeof(output), "%s: %s", k_missing_shader_header, k_missing_shader_message);
            generate_event(_event_warning, "%s", output);
            printed_error = true;
        }
    }
}

void c_rasterizer_dynamic_geometry::normalize_screenspace_vertices(
    float one_over_screen_bounds_width,
    float one_over_screen_bounds_height,
    float x0,
    float y0,
    rasterizer_vertex_screen * vertices,
    long count)
{
    float oow_times_two = one_over_screen_bounds_width * 2.0f;
    float ooh_times_two = one_over_screen_bounds_height * 2.0f;
    float x_offset = (-2.0f * x0) * one_over_screen_bounds_width;
    float y_offset = (2.0f * y0) * one_over_screen_bounds_height;

    while (--count >= 0)
    {
        vertices[count].position.x = (vertices[count].position.x * g_screenspace_scale_x + g_screenspace_offset_x + g_screenspace_pixel_center) * oow_times_two - 1.0f + x_offset;
        vertices[count].position.y = -((vertices[count].position.y * g_screenspace_scale_y + g_screenspace_offset_y + g_screenspace_pixel_center) * ooh_times_two - 1.0f) + y_offset;
    }
}

void rasterizer_draw_screen_facing_lens_flare(
    rasterizer_vertex_screen const * const vertices,
    long bitmap_group_index,
    long bitmap_index,
    float brightness,
    float modulation_factor,
    float tint_power)
{
    if (bitmap_group_index != NONE)
    {
        c_rasterizer_texture_ref bitmap_hardware_format;
        bitmap_group_get_bitmap_hardware_format(bitmap_group_index, bitmap_index, &bitmap_hardware_format);

        c_rasterizer_samplers::set_sampler_texture(0, bitmap_hardware_format);
        c_rasterizer_samplers::set_sampler_address_mode(0, _sampler_address_clamp);
        c_rasterizer_samplers::set_sampler_filter_mode(0, _sampler_filter_bilinear);

        vector4d scale;
        scale.k = 1.0f;
        scale.j = scale.k;
        scale.i = scale.j;
        scale.l = c_surface::get_alpha_multiplier(0);
        c_rasterizer_shaders::set_pixel_shader_constant(2, 1, &scale);

        long const k_register_index = 50;
        vector4d modulation;
        set_real_vector4d(&modulation, 1.0f - modulation_factor, tint_power, brightness, 1.0f - modulation_factor);
        c_rasterizer_shaders::set_pixel_shader_constant(k_register_index, 1, &modulation);

        c_rasterizer_states::set_alpha_blend_mode(_alpha_blend_additive);
        c_rasterizer_dynamic_geometry::draw_textured_screen_quad(vertices, false);

        if (render_debug_lens_flares)
        {
            c_rasterizer_states::set_fill_mode(static_cast<e_fill_mode>(37));
            c_rasterizer_shaders::set_explicit_pixel_shader(c_rasterizer_globals::_shader_lens_flare_debug, _entry_point_default);

            vector4d debug_color;
            debug_color.i = 1.0f;
            debug_color.j = 1.0f;
            debug_color.k = 0.0f;
            debug_color.l = 1.0f;
            c_rasterizer_shaders::set_pixel_shader_constant(58, 1, &debug_color);

            c_rasterizer_dynamic_geometry::draw_textured_screen_quad(vertices, false);
            c_rasterizer_states::set_fill_mode(static_cast<e_fill_mode>(0));
            c_rasterizer_shaders::set_explicit_shaders(
                c_rasterizer_globals::_shader_lens_flare,
                _vertex_type_screen,
                _transfer_vertex_none,
                _entry_point_default);
        }
    }
}

/* ---------- private code */

static void build_single_quad(
    rasterizer_vertex_screen * dest_vertices,
    long verts_per_prim,
    float x1,
    float x2,
    float y1,
    float y2)
{
    dest_vertices[0].texcoord.i = x1;
    dest_vertices[0].texcoord.j = y1;
    dest_vertices[1].texcoord.i = x2;
    dest_vertices[1].texcoord.j = y1;
    dest_vertices[2].texcoord.i = x1;
    dest_vertices[2].texcoord.j = y2;

    for (long i = 0; i < verts_per_prim; i++)
    {
        dest_vertices[i].color = 0xFFFFFFFFu;
        dest_vertices[i].position.x = 2.0f * dest_vertices[i].texcoord.i - 1.0f;
        dest_vertices[i].position.y = 1.0f - 2.0f * dest_vertices[i].texcoord.j;
    }
}

static bool rasterizer_set_explicit_debug_shader(c_rasterizer_globals::e_explicit_shader shader_type)
{
    bool success = false;
    s_game_globals * game_globals = scenario_try_and_get_game_globals();
    if (game_globals != NULL)
    {
        c_rasterizer_globals * rasterizer_globals =
            game_globals->rasterizer_globals.index != NONE ?
            static_cast<c_rasterizer_globals *>(tag_get(RASTERIZER_GLOBALS_TAG, game_globals->rasterizer_globals.index)) :
            NULL;
        s_tag_reference const * vertex_shader_ref = rasterizer_globals->get_explicit_vertex_shader_ref(shader_type);
        s_tag_reference const * pixel_shader_ref = rasterizer_globals->get_explicit_pixel_shader_ref(shader_type);

        if (pixel_shader_ref->index != NONE && vertex_shader_ref->index != NONE)
        {
            c_rasterizer_states::set_cull_mode(_cull_mode_off);
            c_vertex_declaration_table::set(_vertex_type_debug, _transfer_vertex_none, _entry_point_default);
            c_rasterizer_shaders::set_vertex_shader(
                c_rasterizer_vertex_shader::get(vertex_shader_ref->index),
                _vertex_type_debug,
                _transfer_vertex_none,
                _entry_point_default);
            c_rasterizer_shaders::set_pixel_shader(
                c_rasterizer_pixel_shader::get(pixel_shader_ref->index),
                _entry_point_default);
            success = true;
            c_rasterizer_states::set_cull_mode(_cull_mode_cw);
        }
        else
        {
            static bool printed_error = false;
            if (!printed_error)
            {
                char output[256];
                assert_decomp(
                    strlen("missing shader")+strlen("You are missing shader tags. please do a get of tags and if that fails notify a programmer.")<250,
                    k_source_file,
                    773);
                csnzprintf(output, sizeof(output), "%s: %s", k_missing_shader_header, k_missing_shader_message);
                generate_event(_event_warning, "%s", output);
                printed_error = true;
            }
        }
    }
    return success;
}
