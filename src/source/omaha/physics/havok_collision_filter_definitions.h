#pragma once
#ifndef __HAVOK_COLLISION_FILTER_DEFINITIONS_H__
#define __HAVOK_COLLISION_FILTER_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    HAVOK_COLLISION_FILTER_DEFINITION_TAG = 'hcfd',
    k_havok_group_count = 27,
};

/* ---------- definitions */

struct s_havok_collision_filter_group
{
    unsigned long flags;
};

struct s_havok_collision_filter_definition
{
    s_tag_block groups;
    __declspec(align(16)) unsigned char group_filter[0x100];
};

/* ---------- prototypes */

extern bool havok_collision_filter_postprocess(long tag_index, bool for_editor);
extern char * havok_collision_filter_group_format(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size);
extern void havok_collision_filter_fixup(long tag_index);

/* ---------- globals */

extern char const * collision_filter_enum_strings[k_havok_group_count];

/* ---------- public code */

#endif // __HAVOK_COLLISION_FILTER_DEFINITIONS_H__

