/* ---------- headers */

#include "omaha\rasterizer\rasterizer_geometry.h"

#include <string.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\rasterizer\rasterizer_d3d_allocations.h"
#include "omaha\rasterizer\rasterizer_vertex_definitions.h"

#ifndef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_geometry.cpp"
#endif

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static unsigned long const g_vertex_buffer_usage_to_stream_mapping[k_number_of_vertex_buffer_usages] =
{
    0, // _vertex_buffer_usage_standard
    4, // _vertex_buffer_usage_lightmap_uv
    4, // _vertex_buffer_usage_vert_color
    2, // _vertex_buffer_usage_prt
    1, // _vertex_buffer_usage_instances
    2, // _vertex_buffer_usage_indices
    2, // _vertex_buffer_usage_water_indices
    3, // _vertex_buffer_usage_water_vertex
};

static e_vertex_buffer_usage const g_vertex_buffer_declaration_to_usage_mapping[k_number_of_vertex_buffer_declarations] =
{
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_lightmap_uv,
    _vertex_buffer_usage_vert_color,
    _vertex_buffer_usage_lightmap_uv,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_prt,
    _vertex_buffer_usage_prt,
    _vertex_buffer_usage_prt,
    _vertex_buffer_usage_prt,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_vert_color,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_instances,
    _vertex_buffer_usage_indices,
    _vertex_buffer_usage_instances,
    _vertex_buffer_usage_instances,
    _vertex_buffer_usage_instances,
    _vertex_buffer_usage_indices,
    _vertex_buffer_usage_indices,
    _vertex_buffer_usage_indices,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_water_indices,
    _vertex_buffer_usage_water_vertex,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_instances,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_prt,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_lightmap_uv,
    _vertex_buffer_usage_standard,
    _vertex_buffer_usage_standard,
};

/* ---------- public code */

void c_rasterizer_vertex_buffer::set(e_vertex_buffer_declaration declaration_type, long vertex_count, long stride)
{
    assert_tag_debug_untracked_jul_11_2011(28, m_d3d_buffer==NULL);
    m_declaration_type = static_cast<unsigned char>(declaration_type);
    m_vertex_count = vertex_count;
    m_stride = static_cast<unsigned char>(stride);
}

bool c_rasterizer_vertex_buffer_factory_interface::create(
    c_rasterizer_vertex_buffer * buffer,
    e_vertex_buffer_declaration declaration_type,
    long vertex_count,
    void const * vertex_data,
    long owner_tag_index)
{
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(46, buffer);
    buffer->set(declaration_type, vertex_count, rasterizer_vertex_get_stride_from_declaration(declaration_type));

    D3DVertexBuffer * d3d_vertex_buffer = NULL;
    HRESULT hr = c_d3d_resource_allocator::create_d3d_vertex_buffer(
        buffer->m_vertex_count * buffer->m_stride,
        c_rasterizer::get_managed_usage(),
        0,
        c_rasterizer::get_managed_pool_type(),
        &d3d_vertex_buffer,
        NULL);
    if (SUCCEEDED(hr))
    {
        buffer->set_d3d_buffer(d3d_vertex_buffer);
        if (vertex_data != NULL)
        {
            void * dest = write_lock(buffer);
            memcpy(dest, vertex_data, vertex_count * buffer->m_stride);
            unlock(buffer);
        }
        success = true;
    }
    else
    {
        if (false)
        {
            static volatile long category = -1;
            s_event_properties properties = { _event_critical, 0, category };
            if (event_query(&properties))
            {
                long event_id = event_process(&properties, "vwarn: '%s'", "d3d vertex buffer allocation failed");
                if (properties.category_index == -1)
                {
                    event_store_category(event_id, &category);
                }
            }
            if (assert_is_debugger_present())
            {
                __debugbreak();
            }
        }
        success = false;
    }
    return success;
}

void c_rasterizer_vertex_buffer::set_d3d_buffer(D3DVertexBuffer * d3d_buffer)
{
    m_d3d_buffer = d3d_buffer;
}

void const * c_rasterizer_vertex_buffer_factory_interface::read_lock(c_rasterizer_vertex_buffer * buffer, bool manually_flush)
{
    void * result = NULL;
    assert_tag_debug_untracked_jul_11_2011(90, buffer);
    if (c_rasterizer::get_device() && buffer->get_vertex_count())
    {
        assert_tag_debug_untracked_jul_11_2011(94, buffer);
        D3DVertexBuffer * d3d_buffer = buffer->get_d3d_buffer();
        assert_tag_debug_untracked_jul_11_2011(96, d3d_buffer);
        long const k_vertex_buffer_data_alignment_bits = 2;
        if (restricted_region_locked_for_current_thread(3))
        {
            unsigned long lock_flags = D3DLOCK_READONLY;
            if (manually_flush)
            {
                lock_flags |= D3DLOCK_NO_CPU_CACHE_FLUSH;
            }
            d3d_buffer->Lock(0, buffer->get_vertex_count() * buffer->get_vertex_stride(), &result, lock_flags);
            assert_tag_debug_untracked_jul_11_2011(107, GPU_CONVERT_CPU_TO_CPU_CACHED_READONLY_ADDRESS(reinterpret_cast<void *>(d3d_buffer->Format.BaseAddress << k_vertex_buffer_data_alignment_bits))==result);
        }
        else
        {
            result = GPU_CONVERT_CPU_TO_CPU_CACHED_READONLY_ADDRESS(reinterpret_cast<void *>(d3d_buffer->Format.BaseAddress << k_vertex_buffer_data_alignment_bits));
        }
    }
    return result;
}

unsigned char c_rasterizer_vertex_buffer::get_vertex_stride(void) const
{
    return m_stride;
}

void * c_rasterizer_vertex_buffer_factory_interface::write_lock(c_rasterizer_vertex_buffer * buffer)
{
    void * result = NULL;
    assert_tag_debug_untracked_jul_11_2011(127, buffer);
    if (c_rasterizer::get_device() && buffer->get_vertex_count())
    {
        assert_tag_debug_untracked_jul_11_2011(131, buffer);
        D3DVertexBuffer * d3d_buffer = buffer->get_d3d_buffer();
        assert_tag_debug_untracked_jul_11_2011(133, d3d_buffer);
        long const k_alignment_bits = 2;
        if (restricted_region_locked_for_current_thread(3))
        {
            d3d_buffer->Lock(0, buffer->get_vertex_count() * buffer->get_vertex_stride(), &result, 0);
            assert_tag_debug_untracked_jul_11_2011(142, (void *)((d3d_buffer->Format.BaseAddress<<k_alignment_bits))==result);
        }
        else
        {
            result = (void *)(d3d_buffer->Format.BaseAddress << k_alignment_bits);
        }
    }
    return result;
}

bool c_rasterizer_vertex_buffer_factory_interface::unlock(c_rasterizer_vertex_buffer * buffer)
{
    assert_tag_debug_untracked_jul_11_2011(159, buffer);
    bool success = false;
    if (c_rasterizer::get_device() && buffer->get_vertex_count())
    {
        assert_tag_debug_untracked_jul_11_2011(164, buffer->get_d3d_buffer()!=NULL);
        if (restricted_region_locked_for_current_thread(3))
        {
            HRESULT hr = buffer->get_d3d_buffer()->Unlock();
            success = SUCCEEDED(hr);
        }
        else
        {
            success = true;
        }
    }
    return success;
}

void c_rasterizer_vertex_buffer_factory_interface::release(c_rasterizer_vertex_buffer * buffer)
{
    assert_tag_debug_untracked_jul_11_2011(191, buffer);
    D3DVertexBuffer * d3d_buffer = buffer->get_d3d_buffer();
    HRESULT hr = c_d3d_resource_allocator::release_d3d_vertex_buffer(d3d_buffer);
    if (FAILED(hr))
    {
        if (false)
        {
            static volatile long category = -1;
            s_event_properties properties = { _event_critical, 0, category };
            if (event_query(&properties))
            {
                long event_id = event_process(&properties, "vwarn: '%s'", "d3d vertex buffer release failed");
                if (properties.category_index == -1)
                {
                    event_store_category(event_id, &category);
                }
            }
            if (assert_is_debugger_present())
            {
                __debugbreak();
            }
        }
    }
}

void c_rasterizer_vertex_buffer::delete_proc(void * element)
{
    if (element != NULL)
    {
        c_rasterizer_vertex_buffer * vertex_buffer = static_cast<c_rasterizer_vertex_buffer *>(element);
        vertex_buffer->release();
    }
}

bool c_rasterizer_index_buffer_factory_interface::create(
    c_rasterizer_index_buffer * buffer,
    e_primitive_type primitive_type,
    long index_count,
    bool is_32bit)
{
    bool success = true;
    buffer->setup(static_cast<unsigned char>(primitive_type), index_count, is_32bit);

    D3DIndexBuffer * d3d_index_buffer = NULL;
    D3DFORMAT format = is_32bit ? D3DFMT_INDEX32 : D3DFMT_INDEX16;
    HRESULT hr = c_d3d_resource_allocator::create_d3d_index_buffer(
        index_count * buffer->m_index_size,
        c_rasterizer::get_managed_usage(),
        format,
        c_rasterizer::get_managed_pool_type(),
        &d3d_index_buffer,
        NULL);
    if (SUCCEEDED(hr))
    {
        buffer->m_d3d_buffer = d3d_index_buffer;
        success = true;
    }
    else
    {
        if (false)
        {
            static volatile long category = -1;
            s_event_properties properties = { _event_critical, 0, category };
            if (event_query(&properties))
            {
                long event_id = event_process(&properties, "vwarn: '%s'", "d3d index buffer creation failed\n");
                if (properties.category_index == -1)
                {
                    event_store_category(event_id, &category);
                }
            }
            if (assert_is_debugger_present())
            {
                __debugbreak();
            }
        }
        buffer->m_d3d_buffer = NULL;
    }
    return success;
}

void c_rasterizer_index_buffer::setup(unsigned char primitive_type, long index_count, bool is_32bit)
{
    m_primitive_type = primitive_type;
    m_index_count = index_count;
    m_index_size = static_cast<unsigned char>(is_32bit ? 4 : 2);
}

unsigned short const * c_rasterizer_index_buffer_factory_interface::read_lock(c_rasterizer_index_buffer * buffer, bool manually_flush)
{
    unsigned short * result = NULL;
    if (c_rasterizer::get_device())
    {
        assert_tag_debug_untracked_jul_11_2011(257, buffer && buffer->get_d3d_buffer()!=NULL);
        if (restricted_region_locked_for_current_thread(3))
        {
            unsigned long lock_flags = D3DLOCK_READONLY;
            if (manually_flush)
            {
                lock_flags |= D3DLOCK_NO_CPU_CACHE_FLUSH;
            }
            buffer->get_d3d_buffer()->Lock(0, 0, reinterpret_cast<void **>(&result), lock_flags);
        }
        else
        {
            result = reinterpret_cast<unsigned short *>(buffer->get_d3d_buffer()->Address);
        }
    }
    return result;
}

D3DIndexBuffer * c_rasterizer_index_buffer::get_d3d_buffer(void) const
{
    return m_d3d_buffer;
}

unsigned short * c_rasterizer_index_buffer_factory_interface::write_lock(c_rasterizer_index_buffer * buffer)
{
    unsigned short * result = NULL;
    if (c_rasterizer::get_device())
    {
        assert_tag_debug_untracked_jul_11_2011(287, buffer && buffer->get_d3d_buffer()!=NULL);
        if (restricted_region_locked_for_current_thread(3))
        {
            buffer->get_d3d_buffer()->Lock(0, 0, reinterpret_cast<void **>(&result), 0);
        }
        else
        {
            result = reinterpret_cast<unsigned short *>(buffer->get_d3d_buffer()->Address);
        }
    }
    return result;
}

bool c_rasterizer_index_buffer_factory_interface::unlock(c_rasterizer_index_buffer * buffer)
{
    bool success = false;
    if (restricted_region_locked_for_current_thread(3))
    {
        if (c_rasterizer::get_device())
        {
            assert_tag_debug_untracked_jul_11_2011(317, buffer && buffer->get_d3d_buffer()!=NULL);
            HRESULT hr = buffer->get_d3d_buffer()->Unlock();
            success = SUCCEEDED(hr);
        }
    }
    else
    {
        success = true;
    }
    return success;
}

void c_rasterizer_index_buffer_factory_interface::release(c_rasterizer_index_buffer * buffer)
{
    assert_tag_debug_untracked_jul_11_2011(340, buffer);
    D3DIndexBuffer * d3d_buffer = buffer->get_d3d_buffer();
    HRESULT hr = c_d3d_resource_allocator::release_d3d_index_buffer(d3d_buffer);
    if (FAILED(hr))
    {
        static volatile long category = -1;
        s_event_properties properties = { _event_critical, 0, category };
        if (event_query(&properties))
        {
            long event_id = event_process(&properties, "vwarn: '%s'", "d3d index buffer release failed");
            if (properties.category_index == -1)
            {
                event_store_category(event_id, &category);
            }
        }
        if (assert_is_debugger_present())
        {
            __debugbreak();
        }
    }
}

void c_rasterizer_index_buffer::delete_proc(void * element)
{
    if (element != NULL)
    {
        c_rasterizer_index_buffer * index_buffer = static_cast<c_rasterizer_index_buffer *>(element);
        index_buffer->release();
    }
}

e_vertex_buffer_usage c_rasterizer_vertex_buffer::get_usage_from_declaration(e_vertex_buffer_declaration declaration)
{
    assert_tag_debug_untracked_jul_11_2011(421, declaration>= 0 && declaration< k_number_of_vertex_buffer_declarations);
    return g_vertex_buffer_declaration_to_usage_mapping[declaration];
}

unsigned long c_rasterizer_shaders::get_stream_from_declaration(e_vertex_buffer_declaration declaration)
{
    return g_vertex_buffer_usage_to_stream_mapping[g_vertex_buffer_declaration_to_usage_mapping[declaration]];
}

unsigned long c_rasterizer_shaders::get_stream_from_usage(e_vertex_buffer_usage usage)
{
    return g_vertex_buffer_usage_to_stream_mapping[usage];
}

bool c_rasterizer_shaders::set_vertex_stream(c_rasterizer_vertex_buffer const * stream)
{
    assert_tag_debug_untracked_jul_11_2011(438, c_rasterizer::get_device());
    assert_tag_debug_untracked_jul_11_2011(439, stream);
    unsigned long stream_index = get_stream_from_declaration(stream->get_declaration());
    return SUCCEEDED(c_rasterizer::get_device()->SetStreamSource(stream_index, stream->get_d3d_buffer(), 0, stream->get_vertex_stride()));
}

e_vertex_buffer_declaration c_rasterizer_vertex_buffer::get_declaration(void) const
{
    return static_cast<e_vertex_buffer_declaration>(m_declaration_type);
}

bool c_rasterizer_shaders::clear_vertex_stream(c_rasterizer_vertex_buffer const * stream)
{
    assert_tag_debug_untracked_jul_11_2011(448, c_rasterizer::get_device());
    assert_tag_debug_untracked_jul_11_2011(449, stream);
    unsigned long stream_index = get_stream_from_declaration(stream->get_declaration());
    return SUCCEEDED(c_rasterizer::get_device()->SetStreamSource(stream_index, NULL, 0, 0));
}

bool c_rasterizer_shaders::set_vertex_stream_with_offset(c_rasterizer_vertex_buffer const * stream, unsigned long offset_in_bytes)
{
    assert_tag_debug_untracked_jul_11_2011(459, c_rasterizer::get_device());
    assert_tag_debug_untracked_jul_11_2011(460, stream);
    unsigned long stream_index = get_stream_from_declaration(stream->get_declaration());
    return SUCCEEDED(c_rasterizer::get_device()->SetStreamSource(stream_index, stream->get_d3d_buffer(), offset_in_bytes, stream->get_vertex_stride()));
}

bool c_rasterizer_vertex_buffer::create(e_vertex_buffer_declaration declaration_type, long vertex_count)
{
    bool success = c_rasterizer_vertex_buffer_factory_interface::create(this, declaration_type, vertex_count, NULL, NONE);
    return success;
}

bool c_rasterizer_vertex_buffer::create_in_place(
    e_vertex_buffer_declaration declaration_type,
    long vertex_count,
    D3DVertexBuffer * hardware_vertex_buffer,
    void * vertex_data)
{
    bool success = true;
    set_d3d_buffer(NULL);
    set(declaration_type, vertex_count, rasterizer_vertex_get_stride_from_declaration(declaration_type));
    assert_tag_debug_untracked_jul_11_2011(497, hardware_vertex_buffer);
    set_d3d_buffer(hardware_vertex_buffer);
    unsigned long usage = D3DUSAGE_CPU_CACHED_MEMORY;
    usage |= D3DUSAGE_RUNCOMMANDBUFFER_TIMESTAMP;
    XGSetVertexBufferHeader(m_vertex_count * m_stride, usage, static_cast<D3DPOOL>(0), 0, m_d3d_buffer);
    XGOffsetResourceAddress(m_d3d_buffer, vertex_data);
    return success;
}

void c_rasterizer_vertex_buffer::release(void)
{
    c_rasterizer_vertex_buffer_factory_interface::release(this);
}

void const * c_rasterizer_vertex_buffer::read_lock(bool manually_flush)
{
    void const * result = c_rasterizer_vertex_buffer_factory_interface::read_lock(this, manually_flush);
    return result;
}

void * c_rasterizer_vertex_buffer::write_lock(void)
{
    void * result = c_rasterizer_vertex_buffer_factory_interface::write_lock(this);
    return result;
}

bool c_rasterizer_vertex_buffer::unlock(void)
{
    bool success = c_rasterizer_vertex_buffer_factory_interface::unlock(this);
    return success;
}

bool c_rasterizer_index_buffer::create(e_primitive_type primitive_type, long index_count, bool is_32bit)
{
    bool success = c_rasterizer_index_buffer_factory_interface::create(this, primitive_type, index_count, is_32bit);
    return success;
}

void c_rasterizer_index_buffer::release(void)
{
    c_rasterizer_index_buffer_factory_interface::release(this);
}

unsigned short const * c_rasterizer_index_buffer::read_lock(bool manually_flush)
{
    unsigned short const * result = c_rasterizer_index_buffer_factory_interface::read_lock(this, manually_flush);
    return result;
}

unsigned short * c_rasterizer_index_buffer::write_lock(void)
{
    unsigned short * result = c_rasterizer_index_buffer_factory_interface::write_lock(this);
    return result;
}

bool c_rasterizer_index_buffer::unlock(void)
{
    bool success = c_rasterizer_index_buffer_factory_interface::unlock(this);
    return success;
}

/* ---------- private code */
