/* ---------- headers */

#include "omaha/rasterizer/rasterizer_global_shaders.h"

#include "core/corelib/cseries/cseries_asserts.h"
#include "core/corelib/cseries/cseries_events.h"
#include "omaha/rasterizer/rasterizer_d3d_allocations.h"
#include "omaha/rasterizer/rasterizer_global_shaders_bytecode.h"
#include "omaha/rasterizer/rasterizer_primitives.h"

/* ---------- constants */

static char const k_rasterizer_global_shaders_file[] =
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_global_shaders.cpp";

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_rasterizer_global_shader_globals g_rasterizer_global_shader_globals;

/* ---------- private variables */

static bool x_initialized;

/* ---------- public code */

void c_rasterizer_global_shaders::initialize(void)
{
    bool failed = false;

    for (long index = 0; index < k_number_of_global_shaders; index++)
    {
        HRESULT result;
        D3DPixelShader * pixel_shader = NULL;
        unsigned long const * shader_code = get_global_pixel_shader_code((e_global_shader_type)index);
        if (shader_code != NULL)
        {
            result = c_d3d_resource_allocator::create_pixel_shader(shader_code, &pixel_shader);
            if (result >= 0)
            {
                g_rasterizer_global_shader_globals.pixel_shaders[index] = pixel_shader;
            }
            else
            {
                failed = true;
                generate_event(_event_critical, "Cannot create GLOBAL pixel shader %d", index);
            }
        }

        D3DVertexShader * vertex_shader = NULL;
        shader_code = get_global_vertex_shader_code((e_global_shader_type)index);
        if (shader_code != NULL)
        {
            result = c_d3d_resource_allocator::create_vertex_shader(shader_code, &vertex_shader);
            if (result >= 0)
            {
                g_rasterizer_global_shader_globals.vertex_shaders[index] = vertex_shader;
            }
            else
            {
                failed = true;
                generate_event(_event_critical, "Cannot create GLOBAL vertex shader %d", index);
            }
        }
    }

    if (failed)
    {
        generate_event(
            _event_critical,
            "Could not create REQUIRED global shaders (possibly running on an old video card? out of memory?)");
    }

    x_initialized = true;
}

void c_rasterizer_global_shaders::dispose(void)
{
    assert_decomp(x_initialized, k_rasterizer_global_shaders_file, 87);

    for (long pixel_shader_index = 0; pixel_shader_index < k_number_of_global_shaders; pixel_shader_index++)
    {
        if (g_rasterizer_global_shader_globals.pixel_shaders[pixel_shader_index] != NULL)
        {
            c_d3d_resource_allocator::release_pixel_shader(
                g_rasterizer_global_shader_globals.pixel_shaders[pixel_shader_index]);
            g_rasterizer_global_shader_globals.pixel_shaders[pixel_shader_index] = NULL;
        }
    }

    for (long vertex_shader_index = 0; vertex_shader_index < k_number_of_global_shaders; vertex_shader_index++)
    {
        if (g_rasterizer_global_shader_globals.vertex_shaders[vertex_shader_index] != NULL)
        {
            c_d3d_resource_allocator::release_vertex_shader(
                g_rasterizer_global_shader_globals.vertex_shaders[vertex_shader_index]);
            g_rasterizer_global_shader_globals.vertex_shaders[vertex_shader_index] = NULL;
        }
    }
}

void c_rasterizer_global_shaders::setup_global_shader(e_global_shader_type shader)
{
    assert_decomp(x_initialized, k_rasterizer_global_shaders_file, 110);
    assert_decomp(g_rasterizer_global_shader_globals.pixel_shaders[shader]!=NULL, k_rasterizer_global_shaders_file, 111);
    assert_decomp(g_rasterizer_global_shader_globals.vertex_shaders[shader]!=NULL, k_rasterizer_global_shaders_file, 112);

    c_rasterizer::get_device()->SetPixelShader(g_rasterizer_global_shader_globals.pixel_shaders[shader]);
    c_rasterizer::get_device()->SetVertexShader(g_rasterizer_global_shader_globals.vertex_shaders[shader]);
}

/* ---------- private code */

unsigned long const * c_rasterizer_global_shaders::get_global_vertex_shader_code(e_global_shader_type index)
{
    assert_decomp(index>=0 && index<k_number_of_global_shaders, k_rasterizer_global_shaders_file, 344);

    if (k_number_of_global_shaders != 8)
    {
        if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
    }

    unsigned long const * shader_code_array[k_number_of_global_shaders] =
    {
        k_vs_screen_copy,
        k_vs_screen_copy,
        k_vs_loading_screen,
        k_vs_loading_screen_lines,
        k_vs_loading_screen_points,
        k_vs_loading_screen_composite,
        k_vs_loading_screen_background,
        k_vs_pure_copy,
    };

    return shader_code_array[index];
}

unsigned long const * c_rasterizer_global_shaders::get_global_pixel_shader_code(e_global_shader_type index)
{
    assert_decomp(index>=0 && index<k_number_of_global_shaders, k_rasterizer_global_shaders_file, 698);

    if (k_number_of_global_shaders != 8)
    {
        if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
    }

    unsigned long const * shader_code_array[k_number_of_global_shaders] =
    {
        k_ps_screen_copy,
        k_ps_yuv_to_rgb,
        k_ps_loading_screen,
        k_ps_loading_screen_lines,
        k_ps_loading_screen_points,
        k_ps_loading_screen_composite,
        k_ps_loading_screen_background,
        k_ps_pure_copy,
    };

    return shader_code_array[index];
}
