/* ---------- headers */

#include "omaha/rasterizer/rasterizer_object_factory.h"

#include "omaha/rasterizer/rasterizer_d3d_allocations.h"
#include "omaha/rasterizer/rasterizer_geometry.h"

/* ---------- globals */

static s_rasterizer_object_factory_interface g_default_rasterizer_object_factory =
{
    c_rasterizer_object_factory::get_rasterizer_platform,
    c_rasterizer_object_factory::suppress,
    c_rasterizer_vertex_buffer_factory_interface::create,
    c_rasterizer_vertex_buffer_factory_interface::release,
    c_rasterizer_vertex_buffer_factory_interface::write_lock,
    c_rasterizer_vertex_buffer_factory_interface::unlock,
    c_rasterizer_index_buffer_factory_interface::create,
    c_rasterizer_index_buffer_factory_interface::release,
    c_rasterizer_index_buffer_factory_interface::write_lock,
    c_rasterizer_index_buffer_factory_interface::unlock,
    c_rasterizer_object_factory::vertex_shader_new,
    c_rasterizer_object_factory::vertex_shader_delete,
    c_rasterizer_object_factory::pixel_shader_new,
    c_rasterizer_object_factory::pixel_shader_delete,
    NULL,
    NULL
};

static s_rasterizer_object_factory_interface const * g_rasterizer_object_factory = &g_default_rasterizer_object_factory;

/* ---------- public code */

e_platform c_rasterizer_object_factory::get_rasterizer_platform(void)
{
    return c_rasterizer::get_runtime_platform();
}

bool c_rasterizer_object_factory::suppress(void)
{
    return c_rasterizer::get_device() == NULL;
}

void * c_rasterizer_object_factory::vertex_shader_new(unsigned long const * function)
{
    D3DVertexShader * shader = NULL;
    long result = c_d3d_resource_allocator::create_vertex_shader(function, &shader);
    if (FAILED(result))
        return NULL;
    return shader;
}

void c_rasterizer_object_factory::vertex_shader_delete(void * shader)
{
    long result = c_d3d_resource_allocator::release_vertex_shader(static_cast<D3DVertexShader *>(shader));
    (void)result;
}

void * c_rasterizer_object_factory::pixel_shader_new(unsigned long const * function)
{
    D3DPixelShader * shader = NULL;
    long result = c_d3d_resource_allocator::create_pixel_shader(function, &shader);
    if (FAILED(result))
        return NULL;
    return shader;
}

void c_rasterizer_object_factory::pixel_shader_delete(void * shader)
{
    long result = c_d3d_resource_allocator::release_pixel_shader(static_cast<D3DPixelShader *>(shader));
    (void)result;
}

s_rasterizer_object_factory_interface const * rasterizer_object_factory_set(s_rasterizer_object_factory_interface const * factory)
{
    s_rasterizer_object_factory_interface const * previous = g_rasterizer_object_factory;
    g_rasterizer_object_factory = factory;
    return previous;
}

s_rasterizer_object_factory_interface const * rasterizer_object_factory_get(void)
{
    return g_rasterizer_object_factory;
}

bool rasterizer_object_factory_suppressed(void)
{
    return g_rasterizer_object_factory->suppress && g_rasterizer_object_factory->suppress();
}
