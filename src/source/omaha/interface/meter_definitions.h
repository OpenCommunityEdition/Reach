#pragma once
#ifndef __METER_DEFINITIONS_H__
#define __METER_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    METER_GROUP_TAG = 'metr',
    k_maximum_encoded_stencil_size = 65536,
    k_meter_stencil_bitmap_count = 2,
};

enum e_meter_color_interpolation_mode
{
    _meter_color_interpolation_linearly = 0,
    _meter_color_interpolation_faster_near_empty,
    _meter_color_interpolation_faster_near_full,
    _meter_color_interpolation_through_random_noise,
    k_meter_color_interpolation_mode_count,
};

enum e_meter_color_anchor
{
    _meter_color_anchor_at_both_ends = 0,
    _meter_color_anchor_at_empty,
    _meter_color_anchor_at_full,
    k_meter_color_anchor_count,
};

/* ---------- definitions */

struct bitmap_data;

struct meter_stencil_header
{
    short x;
    short y;
    short count;
};

struct meter_stencil_pixel
{
    unsigned char mask;
    unsigned char unused;
    unsigned short level;
};

struct meter_definition
{
    unsigned long flags;
    s_tag_reference stencil_bitmaps;
    s_tag_reference source_bitmap;
    short stencil_sequence_index;
    short source_sequence_index;
    unsigned char pad28[0x14];
    short interpolate_colors;
    short anchor_colors;
    unsigned char pad40[0x08];
    argb_color empty_color;
    argb_color full_color;
    unsigned char pad68[0x14];
    real unmask_distance;
    real mask_distance;
    unsigned char pad84[0x0C];
    int16_point2d stencil_anchor;
    short stencil_width;
    short stencil_height;
    s_tag_data encoded_stencil;
};

/* ---------- prototypes */

extern void byte_swap_meter_stencil_data(meter_definition * meter, void * data, long size);
extern bool meter_definition_postprocess(long tag_index, bool for_editor);
extern bool meter_encode_stencil(bitmap_data * mask_bitmap, bitmap_data * levels_bitmap, unsigned char * encoded_data, long * encoded_data_size);
extern void * texture_cache_bitmap_load(bitmap_data * bitmap, float priority);

/* ---------- globals */

/* ---------- public code */

#endif // __METER_DEFINITIONS_H__

