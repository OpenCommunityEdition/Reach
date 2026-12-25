#pragma once
#ifndef __SOUND_CLUSTERS_H__
#define __SOUND_CLUSTERS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_sound_cluster_portal_designator_index_mask = 0x7FFF,
    _sound_cluster_portal_designator_below_portal_bit = 15
};

/* ---------- definitions */

struct structure_cluster;

struct structure_bsp_sound_cluster
{
    short palette_index;
    short unknown_02;
    s_tag_block portal_designators;
    s_tag_block interior_cluster_indices;
};

/* ---------- prototypes */

extern void build_structure_bsp_sound_clusters(
    long structure_bsp_index,
    short const structure_cluster::* palette_index_offset,
    short structure_cluster::* sound_cluster_index_offset,
    s_tag_block * out_structure_sound_clusters);

/* ---------- globals */

extern s_tag_block_definition structure_bsp_sound_cluster_block;

/* ---------- public code */

#endif // __SOUND_CLUSTERS_H__

