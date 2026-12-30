#ifndef __CUSTOM_BITMAP_MANAGER_H__
#define __CUSTOM_BITMAP_MANAGER_H__
#pragma once

/* ---------- headers */

#include <xtl.h>
#include <d3d9.h>
#include "baselib/synchronized_value_windows.h"
#include "core/corelib/cseries/cseries_asserts.h"
#include "omaha/rasterizer/rasterizer_textures.h"
#include "omaha/saved_games/content/content.h"
#include "omaha/tag_files/files.h"

/* ---------- constants */

/* ---------- definitions */

class c_custom_bitmap;
template<long k_maximum_count> class c_static_string;

class c_custom_bitmap_storage
{
public:
    c_custom_bitmap_storage(void);
    c_custom_bitmap_storage(unsigned char * buffer, unsigned char * texture_buffer, unsigned int texture_size);
    ~c_custom_bitmap_storage(void);
    void swap(c_custom_bitmap_storage & other);
    bool is_valid(void) const;
    unsigned char * get_texture_buffer(void) const;

private:
    unsigned char * m_buffer;
    unsigned char * m_texture_buffer;
    unsigned int m_texture_size;
};

class c_custom_bitmap_size
{
public:
    c_custom_bitmap_size(unsigned int width, unsigned int height);
    c_custom_bitmap_size(void);
    bool is_valid(void) const;
    unsigned int get_width(void) const;
    unsigned int get_height(void) const;

private:
    unsigned int m_width;
    unsigned int m_height;
};

class __declspec(align(8)) c_custom_bitmap_source
{
    friend class c_user_image_widget;

public:
    c_custom_bitmap_source(void);
    c_custom_bitmap_source(s_file_reference const & file_reference);
    c_custom_bitmap_source(s_content_item_platform_handle const & content_handle);
    c_custom_bitmap_source(unsigned __int64 file_id);
    c_custom_bitmap_source(s_static_string<256> const & url);
    c_custom_bitmap_source(c_static_string<256> const & url);
    bool is_valid(void) const;
    bool operator==(c_custom_bitmap_source const & other) const;

private:
    enum e_type
    {
        _type_invalid = -1,
        _type_file,
        _type_content,
        _type_file_id,
        _type_url,
        _type_user_image = 4
    };

    e_type m_type;
    union
    {
        s_file_reference m_file;
        c_opaque_data<s_content_item_platform_handle, 308, 4> m_content;
        unsigned __int64 m_file_id;
        s_static_string<256> m_url;
    };

public:
    c_custom_bitmap_source(e_type type) :
        m_type(type)
    {
        assert_decomp(m_type == _type_user_image, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/custom_bitmaps/custom_bitmap_manager.h", 156);
    }
};

class __declspec(align(8)) c_custom_bitmap_key
{
public:
    c_custom_bitmap_key(void) {}
    c_custom_bitmap_key(c_custom_bitmap_source const & source);
    c_custom_bitmap_key(c_custom_bitmap_source const & source, c_custom_bitmap_size const & size);
    void set_size(c_custom_bitmap_size const & size);
    c_custom_bitmap_size const & get_size(void) const;
    c_custom_bitmap_source const & get_source(void) const;
    unsigned int get_width(void) const;
    unsigned int get_height(void) const;
    bool is_valid(void) const;

private:
    c_custom_bitmap_source m_source;
    c_custom_bitmap_size m_size;
};

struct s_jpeg_argb_image;

class c_custom_bitmap
{
    friend class c_custom_bitmap_manager;

public:
    c_custom_bitmap(void);
    ~c_custom_bitmap(void);
    bool is_valid(void) const;
    void get_jpeg_argb_image(s_jpeg_argb_image * out_jpeg_argb_image) const;
    c_custom_bitmap_key const & get_key(void) const;
    long get_reference_count(void) const;
    void set_ready(bool ready);
    bool is_ready(void) const;
    unsigned int get_width(void) const;
    unsigned int get_height(void) const;
    c_rasterizer_texture_ref get_texture_ref(void) const
    {
        return m_texture_ref;
    }
    D3DTexture * get_texture(void)
    {
        return &m_texture;
    }

private:
    void acquire(void);
    void release(void);
    void release_rendered(void);

    long m_reference_count;
    c_rasterizer_texture_ref m_texture_ref;
    D3DTexture m_texture;
    c_custom_bitmap_key m_key;
    c_custom_bitmap_storage m_storage;
    c_synchronized_int32 m_ready;
    unsigned int m_min_width;
    unsigned int m_max_width;
    unsigned int m_min_height;
    unsigned int m_max_height;
};

class c_custom_bitmap_manager
{
public:
    c_custom_bitmap * acquire(c_custom_bitmap_key const & key, c_custom_bitmap_size const & request_size);
    c_custom_bitmap * allocate(c_custom_bitmap_key const & key, c_custom_bitmap_size const & request_size);
    void acquire(c_custom_bitmap * custom_bitmap);
    void release(c_custom_bitmap * custom_bitmap);
    void release_rendererd(c_custom_bitmap * custom_bitmap);

private:
    c_custom_bitmap * find(c_custom_bitmap_key const & key, c_custom_bitmap_size const & request_size);

    static unsigned int const k_maximum_bitmap_count = 32;
    s_static_array<c_custom_bitmap, k_maximum_bitmap_count> m_custom_bitmaps;
};

class c_custom_bitmap_ptr
{
public:
    typedef c_custom_bitmap * c_custom_bitmap_ptr::*t_unspecified_bool;

    c_custom_bitmap_ptr(void);
    c_custom_bitmap_ptr(c_custom_bitmap * custom_bitmap);
    c_custom_bitmap_ptr(c_custom_bitmap_ptr const & other);
    ~c_custom_bitmap_ptr(void);
    c_custom_bitmap_ptr & operator=(c_custom_bitmap_ptr const & other);
    c_custom_bitmap * get(void) const;
    bool is_valid(void) const;
    void reset(void);
    void swap(c_custom_bitmap_ptr & other);
    c_custom_bitmap * operator->(void) const;
    operator t_unspecified_bool(void) const;

private:
    void acquire(void);
    void release(void);

    c_custom_bitmap * m_custom_bitmap;
};

extern void custom_bitmap_manager_initialize_for_new_map(void);
extern void custom_bitmap_manager_dispose_from_old_map(void);
extern c_custom_bitmap_manager * custom_bitmap_manager_get(void);
extern c_custom_bitmap * custom_bitmap_acquire(c_custom_bitmap_key const & key, c_custom_bitmap_size const & request_size);
extern c_custom_bitmap * custom_bitmap_acquire(c_custom_bitmap_key const & key);
extern c_custom_bitmap * custom_bitmap_allocate(c_custom_bitmap_key const & key, c_custom_bitmap_size const & request_size);
extern void custom_bitmap_release_rendererd(c_custom_bitmap * custom_bitmap);

/* ---------- prototypes */

extern void custom_bitmap_acquire(c_custom_bitmap *bitmap);
extern void custom_bitmap_release(c_custom_bitmap *bitmap);
extern bool operator!=(c_custom_bitmap_ptr const & lhs, c_custom_bitmap_ptr const & rhs);

/* ---------- globals */

/* ---------- public code */


inline c_custom_bitmap_size::c_custom_bitmap_size(unsigned int width, unsigned int height) :
    m_width(width),
    m_height(height)
{
}

inline c_custom_bitmap_key::c_custom_bitmap_key(c_custom_bitmap_source const & source, c_custom_bitmap_size const & size) :
    m_source(source),
    m_size(size)
{
}

inline c_custom_bitmap * custom_bitmap_allocate(c_custom_bitmap_key const & key)
{
    return custom_bitmap_allocate(key, key.get_size());
}

inline unsigned int c_custom_bitmap_size::get_width(void) const
{
    return m_width;
}

inline unsigned int c_custom_bitmap_size::get_height(void) const
{
    return m_height;
}

inline unsigned int c_custom_bitmap_key::get_width(void) const
{
    return m_size.get_width();
}

inline unsigned int c_custom_bitmap_key::get_height(void) const
{
    return m_size.get_height();
}

inline unsigned int c_custom_bitmap::get_width(void) const
{
    return m_key.get_width();
}

inline unsigned int c_custom_bitmap::get_height(void) const
{
    return m_key.get_height();
}

inline bool c_custom_bitmap::is_ready(void) const
{
    return m_ready.peek() ? true : false;
}

inline void c_custom_bitmap::set_ready(bool ready)
{
    m_ready.set(ready ? 1 : 0);
}


inline c_custom_bitmap_size const & c_custom_bitmap_key::get_size(void) const
{
    return m_size;
}

inline c_custom_bitmap_ptr::c_custom_bitmap_ptr(void) :
    m_custom_bitmap(0)
{
}

inline c_custom_bitmap_ptr::c_custom_bitmap_ptr(c_custom_bitmap_ptr const & other) :
    m_custom_bitmap(other.m_custom_bitmap)
{
    acquire();
}

inline c_custom_bitmap_ptr::c_custom_bitmap_ptr(c_custom_bitmap * custom_bitmap) :
    m_custom_bitmap(custom_bitmap)
{
}

inline c_custom_bitmap_ptr::~c_custom_bitmap_ptr(void)
{
    release();
}

inline c_custom_bitmap * c_custom_bitmap_ptr::get(void) const
{
    return m_custom_bitmap;
}

inline bool c_custom_bitmap_ptr::is_valid(void) const
{
    return m_custom_bitmap != 0;
}

inline c_custom_bitmap * c_custom_bitmap_ptr::operator->(void) const
{
    return get();
}

inline c_custom_bitmap_ptr::operator t_unspecified_bool(void) const
{
    return is_valid() ? &c_custom_bitmap_ptr::m_custom_bitmap : 0;
}

inline c_custom_bitmap * custom_bitmap_acquire(c_custom_bitmap_key const & key)
{
    return custom_bitmap_acquire(key, key.get_size());
}

#endif // __CUSTOM_BITMAP_MANAGER_H__
