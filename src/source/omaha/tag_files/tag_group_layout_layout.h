#pragma once
#ifndef __TAG_GROUP_LAYOUT_LAYOUT_H__
#define __TAG_GROUP_LAYOUT_LAYOUT_H__

/* ---------- headers */

#include "omaha\tag_files\tag_group_layout.h"

/* ---------- constants */

enum e_tag_persist_layout_traversal_type
{
    _tag_persist_layout_traversal_load = 0,
    _tag_persist_layout_traversal_calculate_sizes = 1,
    _tag_persist_layout_traversal_initialize_storage = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool traverse_tag_persist_layout(c_persist_archiver_visitor * visitor, e_tag_persist_layout_traversal_type traversal_type, e_tag_persist_layout_version layout_version);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_LAYOUT_LAYOUT_H__

