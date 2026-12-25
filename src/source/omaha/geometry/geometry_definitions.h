#pragma once
#ifndef __GEOMETRY_DEFINITIONS_H__
#define __GEOMETRY_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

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

