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

struct s_scenario_cluster_property
{
    short type;
    unsigned char pad[2];
};

struct s_scenario_cluster_data
{
    s_tag_reference bsp;
    long bsp_checksum;
    s_tag_block cluster_centroids;
    long default_acoustic_palette;
    s_tag_block acoustics;
    s_tag_block atmospheric_properties;
    s_tag_block camera_fx_properties;
    s_tag_block weather_properties;
};

/* ---------- prototypes */

extern long scenario_structure_bsp_tag_index_get(struct scenario const * scenario, long structure_bsp_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_DEFINITIONS_H__

