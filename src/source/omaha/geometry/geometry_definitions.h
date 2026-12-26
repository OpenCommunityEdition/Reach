#pragma once
#ifndef __GEOMETRY_DEFINITIONS_H__
#define __GEOMETRY_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct geometry_block_info
{
    long block_offset;
    long block_size;
    long section_data_size;
    long resource_data_size;
    s_tag_block resources;
    long runtime_owner_tag_index;
    short owner_tag_section_offset;
    bool runtime_section_valid;
    unsigned char pad;
    long runtime_cache_block_index;
};

struct s_instance_bucket
{
    short mesh_index;
    short definition_index;
    s_tag_block instances;
};

struct s_mesh
{
    unsigned char unknown_00[0x34];
    s_tag_block instance_buckets;
    unsigned char unknown_40[0x5C - 0x40];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GEOMETRY_DEFINITIONS_H__

