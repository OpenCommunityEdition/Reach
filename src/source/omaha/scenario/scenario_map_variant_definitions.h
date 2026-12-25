#pragma once
#ifndef __SCENARIO_MAP_VARIANT_DEFINITIONS_H__
#define __SCENARIO_MAP_VARIANT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_map_variant_object_variant
{
    long name;
    s_tag_reference object;
};

/* ---------- prototypes */

bool postprocess_map_variant_object_variant(long tag_index, void * data, bool for_editor);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_MAP_VARIANT_DEFINITIONS_H__
