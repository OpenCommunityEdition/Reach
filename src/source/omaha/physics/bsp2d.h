#pragma once
#ifndef __BSP2D_H__
#define __BSP2D_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct bsp2d_node
{
    plane2d plane;
    short child_indices[2];
};

struct large_bsp2d_node
{
    plane2d plane;
    long child_indices[2];
};

struct bsp2d
{
    s_tag_block nodes;
};

struct large_bsp2d
{
    s_tag_block nodes;
};

struct bsp2d_reference
{
    short plane_designator;
    short root_index;
};

struct large_bsp2d_reference
{
    long plane_designator;
    long root_index;
};

struct s_small_bsp2d_types
{
    typedef bsp2d t_bsp;
    typedef bsp2d_node t_node;

    static bsp2d_node const * bsp2d_get_node(bsp2d const * bsp, long node_index);
    static bool bsp2d_child_index_is_node(long child_index);
    static long bsp2d_node_index_from_child_index(long child_index);
    static long bsp2d_leaf_index_from_child_index(long child_index);
};

struct s_large_bsp2d_types
{
    typedef large_bsp2d t_bsp;
    typedef large_bsp2d_node t_node;

    static large_bsp2d_node const * bsp2d_get_node(large_bsp2d const * bsp, long node_index);
    static bool bsp2d_child_index_is_node(long child_index);
    static long bsp2d_node_index_from_child_index(long child_index);
    static long bsp2d_leaf_index_from_child_index(long child_index);
};

/* ---------- prototypes */

extern long bsp2d_test_point_node_offset(bsp2d const * bsp, real_point2d const * point, long root_index);
extern long bsp2d_test_point_node_offset(large_bsp2d const * bsp, real_point2d const * point, long root_index);
extern long bsp2d_test_point(bsp2d const * bsp, real_point2d const * point, long child_index);
extern long bsp2d_test_point(large_bsp2d const * bsp, real_point2d const * point, long child_index);

// external helpers declared in canonical headers (not yet filled in Reach)
extern float plane2d_distance_to_point(plane2d const * plane, real_point2d const * point);

/* ---------- globals */

/* ---------- public code */

#endif // __BSP2D_H__
