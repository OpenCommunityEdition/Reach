#pragma once
#ifndef __RASTERIZER_TEXTURES_H__
#define __RASTERIZER_TEXTURES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_bitmap_type;
struct bitmap_data;
struct D3DBaseTexture;

class c_rasterizer_texture_ref
{
public:
    c_rasterizer_texture_ref(void);
    explicit c_rasterizer_texture_ref(long datum_index);
    c_rasterizer_texture_ref(c_rasterizer_texture_ref const & other);
    c_rasterizer_texture_ref(long datum_index, unsigned long format, D3DBaseTexture * d3d_texture);
    c_rasterizer_texture_ref & operator=(c_rasterizer_texture_ref other);

    static c_rasterizer_texture_ref allocate(bitmap_data const * bitmap);
    static c_rasterizer_texture_ref allocate(
        long width,
        long height,
        long mipmaps,
        long d3d_format,
        long multisample_type,
        bool use_srgb_curve,
        e_bitmap_type type,
        bool render_surface,
        void * base_address);
    static void release(c_rasterizer_texture_ref & texture);
    static void force_release_unsafe(c_rasterizer_texture_ref & texture);
    static void initialize_xenon_texture_header(bitmap_data const * bitmap, struct D3DBaseTexture * texture);
    static void initialize_xenon_texture_header_with_data(bitmap_data const * tag_bitmap_data, struct D3DBaseTexture * texture_header, void * base_pixels);
    static void update_xenon_texture_header_with_high_res_data(bitmap_data const * tag_bitmap_data, struct D3DBaseTexture * texture_header, void * high_res_pixels);
    static void initialize_xenon_high_res_texture_header(bitmap_data const * tag_bitmap_data, struct D3DBaseTexture * texture_header);
    static void initialize_xenon_high_res_texture_header_with_data(bitmap_data const * tag_bitmap_data, struct D3DBaseTexture * texture_header, void * base_pixels, void * high_res_pixels);
    static long get_high_res_mipmap_size(bitmap_data const * tag_bitmap_data);
    static long get_base_pixels_size(bitmap_data const * tag_bitmap_data);
    static unsigned long get_xenon_d3d_format(bitmap_data const * bitmap);

    void clear(void);
    long const get_datum_ref(void) const;
    bool valid(void) const;
    void copy_from_bitmap(bitmap_data const * bitmap);
    D3DBaseTexture * get_d3d_texture(void) const;
    void * lock(long * pitch);
    void unlock(void);
    bool get_width_height(long mipmap_level, long * width, long * height);

private:
    long m_datum_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_TEXTURES_H__
