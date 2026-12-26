#pragma once
#ifndef __AI_HINT_DEFINITIONS_H__
#define __AI_HINT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_tag_block;
union argb_color;

template<typename t_point_type>
struct s_sector_point_template
{
    t_point_type point;
    euler_angles2d normal;
};

class c_sector_accessor_base
{
public:
    virtual bool get_sector_position_value(s_tag_block const * block, long point_index, real_point3d * position) = 0;
    virtual bool get_sector_orientation_value(s_tag_block const * block, long point_index, euler_angles2d * orientation) = 0;
    virtual bool set_sector_position_value(s_tag_block * block, long point_index, real_point3d const & position) = 0;
};

class c_real_sector_accessor :
    public c_sector_accessor_base
{
public:
    c_real_sector_accessor(void);

    virtual bool get_sector_position_value(s_tag_block const * block, long point_index, real_point3d * position);
    virtual bool get_sector_orientation_value(s_tag_block const * block, long point_index, euler_angles2d * orientation);
    virtual bool set_sector_position_value(s_tag_block * block, long point_index, real_point3d const & position);
};

struct s_user_hint_spline
{
    long name;
    unsigned char m_data_04[0x28 - 0x04];
};

struct user_hint_data
{
    unsigned char pad_00[0x18];
    s_tag_block jump_hints;
    union
    {
    unsigned char pad_24[0x84 - 0x24];
        struct
        {
            unsigned char m_data_24[0x54 - 0x24];
            s_tag_block splines;
        };
    };
};

/* ---------- prototypes */

extern void render_sector_hint(s_tag_block const * points, argb_color const * color, argb_color const * floor_color, real offset, real height, real sink, real floor_offset, c_sector_accessor_base * accessor);

/* ---------- globals */

extern s_tag_block_definition user_hint_jump_block;

/* ---------- public code */

#endif // __AI_HINT_DEFINITIONS_H__

