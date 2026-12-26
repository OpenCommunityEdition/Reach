#pragma once
#ifndef __SCENARIO_CUBEMAP_DEFINITIONS_H__
#define __SCENARIO_CUBEMAP_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct scenario;
struct structure_bsp;

struct s_cubemap_reference_point
{
    real_point3d reference_point;
    long point_index;
};

struct s_scenario_cubemap
{
    long name;
    real_point3d cubemap_position;
    short cubemap_resolution;
    unsigned short occlusion_bsp_flags;
    s_tag_block reference_points;
};

struct s_structure_cluster_cubemap_info
{
    s_cubemap_reference_point * get_reference(long reference_index);
    s_cubemap_reference_point const * get_reference(long reference_index) const;

    short scenario_cubemap_index;
    short cubemap_bitmap_index;
    s_tag_block reference_points;
};

/* ---------- prototypes */

extern char * format_scenario_cubemap_name(long tag_index, __int64 block_identifier, s_tag_block * block, long element_index, char * buffer, long buffer_size);
extern s_structure_cluster_cubemap_info * structure_cluster_try_and_get_cubemap_info(s_cluster_reference cluster_reference, long cluster_cubemap_index);
extern int16_point2d build_cubemap_position_checksum(real_point3d const * position);
extern void structure_bsp_build_cubemaps_from_scenario(scenario * current_scenario, structure_bsp * current_bsp, short structure_bsp_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_CUBEMAP_DEFINITIONS_H__
