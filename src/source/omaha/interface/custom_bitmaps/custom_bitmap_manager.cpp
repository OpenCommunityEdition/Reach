/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include "omaha/interface/custom_bitmaps/custom_bitmap_manager.h"
#include "omaha/interface/jpeg/jpeg_argb_image.h"
#include "omaha/interface/user_interface_memory.h"
#include "omaha/multithreading/synchronization_spasm.h"
#include <xgraphics.h>
#include "omaha/networking/session/network_session_parameter_types.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\custom_bitmaps\\custom_bitmap_manager.cpp"

/* ---------- globals */

static __declspec(align(8)) c_typed_opaque_data<c_custom_bitmap_manager, sizeof(c_custom_bitmap_manager), 8> g_manager;

/* ---------- public code */

template<typename t_type>
void swap(t_type & first, t_type & second)
{
    t_type temporary = first;
    first = second;
    second = temporary;
}

c_custom_bitmap_storage::~c_custom_bitmap_storage(void)
{
    if (m_buffer)
        user_interface_free(m_buffer);
}

void c_custom_bitmap_storage::swap(c_custom_bitmap_storage & other)
{
    ::swap(m_buffer, other.m_buffer);
    ::swap(m_texture_buffer, other.m_texture_buffer);
    ::swap(m_texture_size, other.m_texture_size);
}

c_custom_bitmap_storage::c_custom_bitmap_storage(void) :
    m_buffer(NULL),
    m_texture_buffer(NULL),
    m_texture_size(0)
{
}

c_custom_bitmap_storage::c_custom_bitmap_storage(unsigned char * buffer, unsigned char * texture_buffer, unsigned int texture_size) :
    m_buffer(buffer),
    m_texture_buffer(texture_buffer),
    m_texture_size(texture_size)
{
}

unsigned char * c_custom_bitmap_storage::get_texture_buffer(void) const
{
    return m_texture_buffer;
}

bool c_custom_bitmap_storage::is_valid(void) const
{
    return m_texture_buffer && m_texture_size;
}

c_custom_bitmap_size::c_custom_bitmap_size(void) :
    m_width(0),
    m_height(0)
{
}

bool c_custom_bitmap_size::is_valid(void) const
{
    return m_width && m_height;
}

c_custom_bitmap_source::c_custom_bitmap_source(void) :
    m_type(_type_invalid)
{
}

bool c_custom_bitmap_source::is_valid(void) const
{
    return m_type != _type_invalid;
}

bool c_custom_bitmap_source::operator==(c_custom_bitmap_source const & other) const
{
    bool equal = false;
    if (m_type == other.m_type)
    {
        switch (m_type)
        {
        case _type_file:
            equal = file_references_equal(&m_file, &other.m_file);
            break;
        case _type_content:
            equal = *m_content.get_const() == *other.m_content.get_const();
            break;
        case _type_file_id:
            equal = m_file_id == other.m_file_id;
            break;
        case _type_url:
            equal = m_url.is_equal(other.m_url.get_string());
            break;
        }
    }
    return equal;
}

c_custom_bitmap_source const & c_custom_bitmap_key::get_source(void) const
{
    return m_source;
}

bool c_custom_bitmap_key::is_valid(void) const
{
    return m_source.is_valid() && m_size.is_valid();
}

c_custom_bitmap::c_custom_bitmap(void) :
    m_reference_count(0),
    m_min_width(0),
    m_max_width(0),
    m_min_height(0),
    m_max_height(0)
{
    XGSetTextureHeader(1, 1, 1, 0, D3DFMT_LIN_X8R8G8B8, D3DPOOL_DEFAULT, 0, -1, 0, &m_texture, NULL, NULL);
    m_texture_ref = c_rasterizer_texture_ref(0, D3DFMT_LIN_X8R8G8B8, &m_texture);
}

c_custom_bitmap::~c_custom_bitmap(void)
{
    if (m_reference_count)
    {
        assert_tag_debug_untracked_jul_11_2011(110, is_valid());
        generate_event(_event_critical, "ui:custom_bitmap: dangling reference for source %d", m_key.get_source());
    }
    c_rasterizer_texture_ref::release(m_texture_ref);
}

bool c_custom_bitmap::is_valid(void) const
{
    return m_reference_count && m_key.is_valid() && m_storage.is_valid();
}

void c_custom_bitmap::get_jpeg_argb_image(s_jpeg_argb_image * out_jpeg_argb_image) const
{
    assert_tag_debug_untracked_jul_11_2011(123, out_jpeg_argb_image);
    assert_tag_debug_untracked_jul_11_2011(124, is_valid());

    unsigned int width = m_key.get_width();
    unsigned int height = m_key.get_height();
    unsigned int pitch = 0;
    XGTEXTURE_DESC texture_desc;
    XGGetTextureDesc(const_cast<D3DTexture *>(&m_texture), 0, &texture_desc);
    assert_tag_debug_untracked_jul_11_2011(136, texture_desc.Width == width);
    assert_tag_debug_untracked_jul_11_2011(137, texture_desc.Height == height);
    pitch = texture_desc.RowPitch / sizeof(unsigned long);
    *out_jpeg_argb_image = c_jpeg_argb_image(m_storage.get_texture_buffer(), width, height, pitch);
}

long c_custom_bitmap::get_reference_count(void) const
{
    return m_reference_count;
}

c_custom_bitmap_key const & c_custom_bitmap::get_key(void) const
{
    return m_key;
}

void c_custom_bitmap::acquire(void)
{
    assert_tag_debug_untracked_jul_11_2011(147, is_valid());
    ++m_reference_count;
}

void c_custom_bitmap::release(void)
{
    assert_tag_debug_untracked_jul_11_2011(154, is_valid());
    if (--m_reference_count == 0)
    {
        m_key = c_custom_bitmap_key();
        c_custom_bitmap_storage().swap(m_storage);
        generate_event(_event_message, "ui:custom_bitmap: released for source %d", m_key.get_source());
    }
}

void c_custom_bitmap::release_rendered(void)
{
    assert_tag_debug_untracked_jul_11_2011(169, is_valid());
    if (--m_reference_count == 0)
    {
        m_texture.BlockUntilNotBusy();
        m_key = c_custom_bitmap_key();
        c_custom_bitmap_storage().swap(m_storage);
        generate_event(_event_message, "ui:custom_bitmap: released for source %d", m_key.get_source());
    }
}

c_custom_bitmap * c_custom_bitmap_manager::acquire(c_custom_bitmap_key const & key, c_custom_bitmap_size const & request_size)
{
    assert_tag_debug_untracked_jul_11_2011(192, key.is_valid());
    assert_tag_debug_untracked_jul_11_2011(193, request_size.is_valid());

    c_critical_section_scope scope(_critical_section_ui_custom_bitmaps == k_invalid_critical_section
        ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_ui_custom_bitmaps]);

    c_custom_bitmap * custom_bitmap = find(key, request_size);
    if (custom_bitmap)
        custom_bitmap->acquire();
    return custom_bitmap;
}

c_custom_bitmap * c_custom_bitmap_manager::allocate(c_custom_bitmap_key const & key, c_custom_bitmap_size const & request_size)
{
    assert_tag_debug_untracked_jul_11_2011(207, key.is_valid());
    assert_tag_debug_untracked_jul_11_2011(208, request_size.is_valid());
    c_custom_bitmap * custom_bitmap = NULL;
    {
        c_critical_section_scope section(_critical_section_ui_custom_bitmaps == k_invalid_critical_section
            ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_ui_custom_bitmaps]);
        assert_tag_debug_untracked_jul_11_2011(216, !find(key, request_size));
    }

    D3DTexture texture;
    unsigned int texture_buffer_size = XGSetTextureHeader(key.get_width(), key.get_height(), 1, D3DUSAGE_CPU_CACHED_MEMORY,
        D3DFMT_LIN_X8R8G8B8, D3DPOOL_DEFAULT, 0, -1, 0, &texture, NULL, NULL);
    unsigned int buffer_size = texture_buffer_size + 4096;
    unsigned char * buffer = static_cast<unsigned char *>(user_interface_malloc_tracked(buffer_size, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 234));
    if (buffer)
    {
        unsigned char * texture_buffer = reinterpret_cast<unsigned char *>((reinterpret_cast<unsigned int>(buffer) + 4095) & ~4095);
        XGOffsetResourceAddress(&texture, texture_buffer);
        c_custom_bitmap_storage storage(buffer, texture_buffer, texture_buffer_size);
        c_critical_section_scope section(_critical_section_ui_custom_bitmaps == k_invalid_critical_section
            ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_ui_custom_bitmaps]);

        for (unsigned int index = 0; index < k_maximum_bitmap_count; ++index)
        {
            if (m_custom_bitmaps[index].get_reference_count() == 0)
            {
                custom_bitmap = &m_custom_bitmaps[index];
                assert_tag_debug_untracked_jul_11_2011(257, !custom_bitmap->is_valid());
                custom_bitmap->m_reference_count = 1;
                custom_bitmap->m_texture = texture;
                custom_bitmap->m_key = key;
                custom_bitmap->m_storage.swap(storage);
                custom_bitmap->m_ready.set(0);
                custom_bitmap->m_min_width = key.get_width() > request_size.get_width() ? request_size.get_width() : key.get_width();
                custom_bitmap->m_max_width = key.get_width() > request_size.get_width() ? key.get_width() : request_size.get_width();
                custom_bitmap->m_min_height = key.get_height() > request_size.get_height() ? request_size.get_height() : key.get_height();
                custom_bitmap->m_max_height = key.get_height() > request_size.get_height() ? key.get_height() : request_size.get_height();
                break;
            }
        }
    }
    return custom_bitmap;
}

void c_custom_bitmap_manager::acquire(c_custom_bitmap * custom_bitmap)
{
    assert_tag_debug_untracked_jul_11_2011(282, custom_bitmap >= m_custom_bitmaps.begin() && custom_bitmap < m_custom_bitmaps.end());
    c_critical_section_scope scope(_critical_section_ui_custom_bitmaps == k_invalid_critical_section
        ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_ui_custom_bitmaps]);
    custom_bitmap->acquire();
}

void c_custom_bitmap_manager::release(c_custom_bitmap * custom_bitmap)
{
    assert_tag_debug_untracked_jul_11_2011(291, custom_bitmap >= m_custom_bitmaps.begin() && custom_bitmap < m_custom_bitmaps.end());
    c_critical_section_scope scope(_critical_section_ui_custom_bitmaps == k_invalid_critical_section
        ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_ui_custom_bitmaps]);
    custom_bitmap->release();
}

void c_custom_bitmap_manager::release_rendererd(c_custom_bitmap * custom_bitmap)
{
    assert_tag_debug_untracked_jul_11_2011(300, custom_bitmap >= m_custom_bitmaps.begin() && custom_bitmap < m_custom_bitmaps.end());
    c_critical_section_scope scope(_critical_section_ui_custom_bitmaps == k_invalid_critical_section
        ? g_omaha_invalid_critical_section : g_omaha_critical_sections[_critical_section_ui_custom_bitmaps]);
    custom_bitmap->release_rendered();
}

c_custom_bitmap * c_custom_bitmap_manager::find(c_custom_bitmap_key const & key, c_custom_bitmap_size const & request_size)
{
    c_custom_bitmap * result = NULL;
    for (unsigned int index = 0; index < k_maximum_bitmap_count; ++index)
    {
        c_custom_bitmap & custom_bitmap = m_custom_bitmaps[index];
        if (custom_bitmap.is_valid() && custom_bitmap.get_key().get_source() == key.get_source())
        {
            result = &custom_bitmap;
            break;
        }
    }
    return result;
}

void c_custom_bitmap_ptr::acquire(void)
{
    if (m_custom_bitmap)
    {
        c_custom_bitmap_manager * manager = custom_bitmap_manager_get();
        if (manager)
            manager->acquire(m_custom_bitmap);
        else
            generate_event(_event_critical, "ui:custom_bitmap_ptr: manager unavailable; can't acquire for source %d", m_custom_bitmap->get_key().get_source());
    }
}

void c_custom_bitmap_ptr::release(void)
{
    if (m_custom_bitmap)
    {
        c_custom_bitmap_manager * manager = custom_bitmap_manager_get();
        if (manager)
            manager->release(m_custom_bitmap);
        else
            generate_event(_event_critical, "ui:custom_bitmap_ptr: manager unavailable; dangling pointer for source %d", m_custom_bitmap->get_key().get_source());
    }
}

void custom_bitmap_manager_initialize_for_new_map(void)
{
    g_manager.construct();
}

void custom_bitmap_manager_dispose_from_old_map(void)
{
    g_manager.destruct();
}

c_custom_bitmap_manager * custom_bitmap_manager_get(void)
{
    return g_manager.try_and_get();
}

c_custom_bitmap * custom_bitmap_acquire(c_custom_bitmap_key const & key, c_custom_bitmap_size const & request_size)
{
    c_custom_bitmap_manager * manager = g_manager.try_and_get();
    return manager ? manager->acquire(key, request_size) : NULL;
}

c_custom_bitmap * custom_bitmap_allocate(c_custom_bitmap_key const & key, c_custom_bitmap_size const & request_size)
{
    c_custom_bitmap_manager * manager = g_manager.try_and_get();
    return manager ? manager->allocate(key, request_size) : NULL;
}

void custom_bitmap_acquire(c_custom_bitmap * custom_bitmap)
{
    c_custom_bitmap_manager * manager = g_manager.try_and_get();
    if (manager)
        manager->acquire(custom_bitmap);
}

void custom_bitmap_release(c_custom_bitmap * custom_bitmap)
{
    c_custom_bitmap_manager * manager = g_manager.try_and_get();
    if (manager)
        manager->release(custom_bitmap);
}

void custom_bitmap_release_rendererd(c_custom_bitmap * custom_bitmap)
{
    c_custom_bitmap_manager * manager = g_manager.try_and_get();
    if (manager)
        manager->release_rendererd(custom_bitmap);
}
