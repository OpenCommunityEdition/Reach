#pragma once
#ifndef __PARTICLE_EMITTER_BOAT_HULL_SHAPES_H__
#define __PARTICLE_EMITTER_BOAT_HULL_SHAPES_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    PARTICLE_EMITTER_BOAT_HULL_SHAPE_TAG = 'ebhd',
};

enum e_boat_hull_shape_distribution
{
    _boat_hull_shape_distribution_vertices = 0,
    _boat_hull_shape_distribution_midpoints,
    k_boat_hull_shape_distribution_count
};

/* ---------- definitions */

struct s_particle_emitter_boat_hull_shape_data
{
    struct s_marker_group
    {
        long marker_name;
    };

    static s_particle_emitter_boat_hull_shape_data * get(long definition_index);
    s_marker_group * get_marker_group(long marker_group_index);

    unsigned char distribution;
    unsigned char pad1[3];
    s_tag_block marker_groups;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_EMITTER_BOAT_HULL_SHAPES_H__

