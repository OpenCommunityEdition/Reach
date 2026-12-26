#pragma once
#ifndef __TEXTURE_PAGE_H__
#define __TEXTURE_PAGE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_allocation_interface;
struct s_data_array;

struct texture_page_texture
{
    short identifier;
    bool sorted;
    short x;
    short y;
    short width;
    short height;
};

struct texture_page_channel
{
    short x;
    short y;
    short height;
};

struct texture_page
{
    bool contains_unsorted_textures;
    unsigned long format;
    short width;
    short height;
    unsigned short spacing;
    long used_area;
    long sorted_area;
    s_data_array * textures;
    c_allocation_interface * allocation;
};

/* ---------- prototypes */

extern texture_page * texture_page_new(unsigned long format, short page_width, short page_height, short spacing, c_allocation_interface * allocation);
extern void texture_page_delete(texture_page * texture_page);
extern void texture_page_textures_begin(texture_page * texture_page);
extern long texture_page_texture_new(texture_page * texture_page, short width, short height, bool immediate);
extern void texture_page_textures_cancel(texture_page * texture_page);
extern bool texture_page_textures_end(texture_page * texture_page);
extern void texture_page_texture_delete(texture_page * texture_page, long texture_index);
extern texture_page_texture * texture_page_texture_get(texture_page * texture_page, long texture_index);
extern bool texture_page_resize(texture_page * texture_page, short width, short height);
extern void texture_page_shrink_to_used_size(texture_page * texture_page);
extern float texture_page_fraction_used(texture_page const * texture_page, bool sorted);
extern void texture_page_verify(texture_page const * texture_page);
extern bool texture_page_resort(texture_page * texture_page);

/* ---------- globals */

/* ---------- public code */

#endif // __TEXTURE_PAGE_H__
