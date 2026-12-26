/* ---------- headers */

#include "omaha\interface\cui\cui_render_surface_allocator.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include <xgraphics.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_render_surface_allocator.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_cui_render_surface_allocator::c_cui_render_surface_allocator(e_surface source_surface) :
    m_source_surface(source_surface),
    m_source_edram_base_address(0),
    m_source_texture_base_address(0),
    m_surface_allocations(),
    m_texture_allocations(),
    m_edram_offset(0),
    m_texture_offset(0)
{
    c_render_surface * render_surface = c_render_surfaces_interface::get_render_surface(m_source_surface);
    XGTEXTURE_DESC texture_desc;
    XGGetSurfaceDesc(render_surface->get_d3d_surface(), &texture_desc);
    m_source_edram_size = XGSurfaceSize(
        texture_desc.Width,
        texture_desc.Height,
        texture_desc.Format,
        texture_desc.MultiSampleType);
    s_surface_description const & surface_description = render_surface->get_surface_description();
    m_source_edram_base_address = surface_description.m_base_EDRAM_tile_offset;
    m_source_texture_size = render_surface->m_maximum_memory_address - render_surface->m_minimum_memory_address + 1;
    m_source_texture_base_address = render_surface->m_minimum_memory_address;
    assert_tag_debug_untracked_jul_11_2011(42, !(m_source_texture_base_address % GPU_TEXTURE_ALIGNMENT));
}

c_cui_render_surface_allocator::s_surface_allocation * c_cui_render_surface_allocator::allocate_surface(
    unsigned int width,
    unsigned int height,
    D3DFORMAT format)
{
    s_surface_allocation * allocation = NULL;
    if (!m_surface_allocations.full())
    {
        unsigned int surface_size = XGSurfaceSize(width, height, format, D3DMULTISAMPLE_NONE);
        allocation = &m_surface_allocations[m_surface_allocations.push()];
        if (surface_size <= m_source_edram_size - m_edram_offset)
        {
            allocation->valid = true;
            allocation->size = surface_size;
            allocation->offset = m_edram_offset;
            D3DSURFACE_PARAMETERS parameters;
            parameters.Base = m_source_edram_base_address + m_edram_offset;
            parameters.ColorExpBias = 0;
            parameters.HierarchicalZBase = 0xFFFFFFFF;
            parameters.HiZFunc = D3DHIZFUNC_DEFAULT;
            XGSetSurfaceHeader(
                width,
                height,
                format,
                D3DMULTISAMPLE_NONE,
                &parameters,
                &allocation->d3d_surface,
                0);
            m_edram_offset += surface_size;
        }
        else
        {
            allocation->valid = false;
        }
    }
    return allocation;
}

c_cui_render_surface_allocator::s_surface_allocation * c_cui_render_surface_allocator::allocate_depth_stencil_surface(
    unsigned int width,
    unsigned int height,
    D3DFORMAT format)
{
    s_surface_allocation * allocation = NULL;
    if (!m_surface_allocations.full())
    {
        unsigned int surface_size = XGSurfaceSize(width, height, format, D3DMULTISAMPLE_NONE);
        allocation = &m_surface_allocations[m_surface_allocations.push()];
        if (surface_size <= m_source_edram_size - m_edram_offset)
        {
            allocation->valid = true;
            allocation->size = surface_size;
            allocation->offset = m_edram_offset;
            D3DSURFACE_PARAMETERS parameters;
            parameters.Base = m_source_edram_base_address + m_edram_offset;
            parameters.ColorExpBias = 0;
            parameters.HierarchicalZBase = 0;
            parameters.HiZFunc = D3DHIZFUNC_DEFAULT;
            XGSetSurfaceHeader(
                width,
                height,
                format,
                D3DMULTISAMPLE_NONE,
                &parameters,
                &allocation->d3d_surface,
                0);
            m_edram_offset += surface_size;
        }
        else
        {
            allocation->valid = false;
        }
    }
    return allocation;
}

c_cui_render_surface_allocator::s_texture_allocation * c_cui_render_surface_allocator::allocate_texture(
    unsigned int width,
    unsigned int height,
    D3DFORMAT format)
{
    s_texture_allocation * allocation = NULL;
    if (!m_texture_allocations.full())
    {
        allocation = &m_texture_allocations[m_texture_allocations.push()];
        unsigned int texture_size = XGSetTextureHeader(
            width,
            height,
            1,
            0,
            format,
            0,
            0,
            XGHEADER_CONTIGUOUS_MIP_OFFSET,
            0,
            &allocation->d3d_texture,
            NULL,
            NULL);
        texture_size = (texture_size + (GPU_TEXTURE_ALIGNMENT - 1)) & ~(GPU_TEXTURE_ALIGNMENT - 1);
        if (texture_size <= m_source_texture_size - m_texture_offset)
        {
            allocation->valid = true;
            allocation->size = texture_size;
            allocation->offset = m_source_texture_base_address + m_texture_offset;
            XGOffsetResourceAddress(&allocation->d3d_texture, reinterpret_cast<void *>(allocation->offset));
            allocation->texture_ref = c_rasterizer_texture_ref(0, format, &allocation->d3d_texture);
            m_texture_offset += texture_size;
        }
        else
        {
            allocation->valid = false;
        }
    }
    return allocation;
}

c_cui_render_surface_allocator::s_surface_allocation * c_cui_render_surface_allocator::allocate_alias_surface(
    unsigned int width,
    unsigned int height,
    D3DFORMAT format)
{
    s_surface_allocation * allocation = NULL;
    if (!m_surface_allocations.full())
    {
        unsigned int surface_size = XGSurfaceSize(width, height, format, D3DMULTISAMPLE_NONE);
        allocation = &m_surface_allocations[m_surface_allocations.push()];
        if (m_edram_offset - surface_size >= 0)
        {
            allocation->valid = true;
            allocation->size = surface_size;
            allocation->offset = m_edram_offset - surface_size;
            D3DSURFACE_PARAMETERS parameters;
            parameters.Base = m_source_edram_base_address + allocation->offset;
            parameters.ColorExpBias = 0;
            parameters.HierarchicalZBase = 0xFFFFFFFF;
            parameters.HiZFunc = D3DHIZFUNC_DEFAULT;
            XGSetSurfaceHeader(
                width,
                height,
                format,
                D3DMULTISAMPLE_NONE,
                &parameters,
                &allocation->d3d_surface,
                0);
        }
        else
        {
            allocation->valid = false;
        }
    }
    return allocation;
}

c_cui_render_surface_allocator::s_texture_allocation * c_cui_render_surface_allocator::allocate_alias_texture(
    unsigned int width,
    unsigned int height,
    D3DFORMAT format)
{
    s_texture_allocation * allocation = NULL;
    if (!m_texture_allocations.full())
    {
        allocation = &m_texture_allocations[m_texture_allocations.push()];
        unsigned int texture_size = XGSetTextureHeader(
            width,
            height,
            1,
            0,
            format,
            0,
            0,
            XGHEADER_CONTIGUOUS_MIP_OFFSET,
            0,
            &allocation->d3d_texture,
            NULL,
            NULL);
        texture_size = (texture_size + (GPU_TEXTURE_ALIGNMENT - 1)) & ~(GPU_TEXTURE_ALIGNMENT - 1);
        if (m_texture_offset - texture_size >= 0)
        {
            allocation->valid = true;
            allocation->size = texture_size;
            allocation->offset = m_source_texture_base_address + m_texture_offset - texture_size;
            XGOffsetResourceAddress(&allocation->d3d_texture, reinterpret_cast<void *>(allocation->offset));
            allocation->texture_ref = c_rasterizer_texture_ref(0, format, &allocation->d3d_texture);
        }
        else
        {
            allocation->valid = false;
        }
    }
    return allocation;
}

void c_cui_render_surface_allocator::release_surface(void)
{
    s_surface_allocation * allocation = &m_surface_allocations[m_surface_allocations.top()];
    if (allocation->valid)
    {
        m_edram_offset -= allocation->size;
    }
    m_surface_allocations.pop();
}

void c_cui_render_surface_allocator::release_texture(void)
{
    s_texture_allocation * allocation = &m_texture_allocations[m_texture_allocations.top()];
    if (allocation->valid)
    {
        c_rasterizer_texture_ref::force_release_unsafe(allocation->texture_ref);
        allocation->texture_ref.clear();
        m_texture_offset -= allocation->size;
    }
    m_texture_allocations.pop();
}

void c_cui_render_surface_allocator::release_alias_surface(void)
{
    m_surface_allocations.pop();
}

void c_cui_render_surface_allocator::release_alias_texture(void)
{
    s_texture_allocation * allocation = &m_texture_allocations[m_texture_allocations.top()];
    if (allocation->valid)
    {
        c_rasterizer_texture_ref::force_release_unsafe(allocation->texture_ref);
        allocation->texture_ref.clear();
    }
    m_texture_allocations.pop();
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
