#pragma once
#ifndef __SCENARIO_NAMED_LOCATION_VOLUMES_H__
#define __SCENARIO_NAMED_LOCATION_VOLUMES_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum { k_maximum_named_location_volume_points = 32 };

/* ---------- definitions */

struct s_scenario_named_location_volume
{
    s_tag_block points;
    real height;
    real sink;
    long location_name;
};

class c_scenario_named_location_volume_block_vtable
{
public:
    static bool on_new_proc(void * address);
};

/* ---------- prototypes */

extern bool point_in_named_location_volume(s_scenario_named_location_volume const * named_location_volume, real_point3d const * point);
extern long named_location_volumes_get_location_name_index_for_point(real_point3d const * point);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_NAMED_LOCATION_VOLUMES_H__

