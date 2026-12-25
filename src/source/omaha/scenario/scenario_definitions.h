#pragma once
#ifndef __SCENARIO_DEFINITIONS_H__
#define __SCENARIO_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_structure_portal_device_map
{
    s_tag_block device_portal_associations;
    s_tag_block game_portal_to_portal_map;
    s_tag_block occluding_portal_to_portal_map;
};

struct s_scenario_zone_set_pvs
{
    unsigned long structure_bsp_mask;
    unsigned char pad_04[0x20 - 0x04];
    s_tag_block structure_portal_device_mapping_block;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_DEFINITIONS_H__

