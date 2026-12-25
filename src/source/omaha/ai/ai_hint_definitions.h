#pragma once
#ifndef __AI_HINT_DEFINITIONS_H__
#define __AI_HINT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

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

/* ---------- prototypes */

extern void render_sector_hint(s_tag_block const * points, argb_color const * color, argb_color const * floor_color, real offset, real height, real sink, real floor_offset, c_sector_accessor_base * accessor);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_HINT_DEFINITIONS_H__

