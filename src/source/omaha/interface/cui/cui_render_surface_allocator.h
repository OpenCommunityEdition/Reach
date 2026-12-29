#pragma once
#ifndef __CUI_RENDER_SURFACE_ALLOCATOR_H__
#define __CUI_RENDER_SURFACE_ALLOCATOR_H__

/* ---------- headers */

#include <xtl.h>
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"
#include "omaha\rasterizer\rasterizer_textures.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_render_surface_allocator
{
public:
    struct s_surface_allocation
    {
        bool valid;
        unsigned int size;
        unsigned int offset;
        D3DSurface d3d_surface;
    };

    struct s_texture_allocation
    {
        bool valid;
        unsigned int size;
        unsigned int offset;
        D3DTexture d3d_texture;
        c_rasterizer_texture_ref texture_ref;
    };

    c_cui_render_surface_allocator(e_surface source_surface);

    s_surface_allocation * allocate_surface(unsigned int width, unsigned int height, D3DFORMAT format);
    s_surface_allocation * allocate_depth_stencil_surface(unsigned int width, unsigned int height, D3DFORMAT format);
    s_texture_allocation * allocate_texture(unsigned int width, unsigned int height, D3DFORMAT format);
    s_surface_allocation * allocate_alias_surface(unsigned int width, unsigned int height, D3DFORMAT format);
    s_texture_allocation * allocate_alias_texture(unsigned int width, unsigned int height, D3DFORMAT format);

    void release_surface(void);
    void release_texture(void);
    void release_alias_surface(void);
    void release_alias_texture(void);

    unsigned int get_surface_count(void) const
    {
        return m_surface_allocations.count();
    }

    unsigned int get_texture_count(void) const
    {
        return m_texture_allocations.count();
    }

    s_texture_allocation * get_texture(unsigned int index)
    {
        return &m_texture_allocations[index];
    }

    void release_surfaces(unsigned int count)
    {
        for (unsigned int i = 0; i < count; ++i)
        {
            release_surface();
        }
    }

    void release_textures(unsigned int count)
    {
        for (unsigned int i = 0; i < count; ++i)
        {
            release_texture();
        }
    }

private:
    enum
    {
        k_maximum_surface_allocations = 4,
        k_maximum_texture_allocations = 128,
    };

    e_surface m_source_surface;
    unsigned int m_source_edram_size;
    unsigned int m_source_texture_size;
    unsigned int m_source_edram_base_address;
    unsigned int m_source_texture_base_address;
    c_static_stack<s_surface_allocation, k_maximum_surface_allocations> m_surface_allocations;
    c_static_stack<s_texture_allocation, k_maximum_texture_allocations> m_texture_allocations;
    unsigned int m_edram_offset;
    unsigned int m_texture_offset;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_RENDER_SURFACE_ALLOCATOR_H__

