#pragma once
#ifndef __BITMAP_GROUP_H__
#define __BITMAP_GROUP_H__

/* ---------- headers */

#include "omaha\bitmaps\bitmap_tag_definition.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    BITMAP_GROUP_TAG = 'bitm',
};

/* ---------- definitions */

struct bitmap_group_sprite
{
    short bitmap_index;
    short reserved_02;
    long reserved_04;
    real_rectangle2d bounds;
    real_point2d registration_point;
};

struct bitmap_group_sequence
{
    char name[32];
    short first_bitmap_index;
    short bitmap_count;
    long reserved_24[4];
    s_tag_block sprites;
};

struct bitmap_group
{
    short type;
    short format;
    short usage;
    short sprite_spacing;
    unsigned char bitmap_group_data[0x68];
    s_tag_block sequences;
    s_tag_block bitmaps;
};

/* ---------- prototypes */

extern bitmap_data * bitmap_group_try_and_get_bitmap(long bitmap_group_index, short bitmap_index);

extern bool bitmap_group_get_bitmap_hardware_format(long bitmap_group_index, long bitmap_index, c_rasterizer_texture_ref * out_hardware_format);
extern long bitmap_group_get_bitmap_index_from_sequence(long bitmap_group_index, short sequence_index, short frame_index);
extern real_rectangle2d const * bitmap_group_get_bounding_rect_from_sequence(long bitmap_group_index, short sequence_index, short frame_index);
extern bool bitmap_group_try_to_get_on_demand_bitmap_hardware_format(long bitmap_group_index, long bitmap_index, c_rasterizer_texture_ref * out_hardware_format);

/* ---------- globals */

/* ---------- public code */

#endif // __BITMAP_GROUP_H__
