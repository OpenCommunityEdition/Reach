#ifndef __SCENARIO_TRIGGER_VOLUMES_H__
#define __SCENARIO_TRIGGER_VOLUMES_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

struct scenario_trigger_volume
{
    long name;
    short object_name_index;
    short runtime_node_index;
    long node_name;
    short type;
    unsigned char pad_0E[2];
    vector3d forward;
    vector3d up;
    real_point3d position;
    real_point3d extents;
    float z_sink;
    s_tag_block sector_points;
    s_tag_block runtime_triangles;
    real_rectangle3d runtime_sector_bounds;
    float c;
    short kill_trigger_volume_index;
    short editor_folder_index;
};

/* ---------- prototypes */

extern bool scenario_trigger_volume_test_point(long volume_index, union real_point3d const * point);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_TRIGGER_VOLUMES_H__

