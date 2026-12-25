#pragma once
#ifndef __ANTENNA_DEFINITIONS_H__
#define __ANTENNA_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    ANTENNA_DEFINITION_TAG = 'ant!',
};

/* ---------- definitions */

struct antenna_vertex
{
    euler_angles2d angles;
    float length;
    short sequence_index;
    short reserved_0e;
    argb_color color;
    argb_color lod_color;
    float hermite_t;
    float offset_scale;
    float width_scale;
    float reserved_3c;
};

struct antenna_definition
{
    long attachment_marker_id;
    s_tag_reference texture;
    s_tag_reference physics;
    float spring_coefficient;
    float vertex_height;
    float texel_to_world_scale;
    float runtime_unknown_30;
    float point_of_bend;
    float render_starting_bend;
    float render_ending_bend;
    float runtime_total_length;
    s_tag_block vertices;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANTENNA_DEFINITIONS_H__
