#pragma once
#ifndef __SCENARIO_MAP_VARIANT_DEFINITIONS_H__
#define __SCENARIO_MAP_VARIANT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_map_variant_object_variant
{
    long name;
    s_tag_reference object;
};

enum e_map_variant_palette_flags
{
    _map_variant_palette_superforge_only_bit = 0,

    k_map_variant_palette_flags_count
};

struct s_map_variant_palette_entry
{
    long name;
    s_tag_block variants;
    long maximum_allowed; // 0x10
    long price_per_instance; // 0x14

    s_map_variant_object_variant const * get_variant(long variant_index) const;
};

struct s_map_variant_palette
{
    long name;
    c_flags_no_init<e_map_variant_palette_flags, unsigned char, k_map_variant_palette_flags_count> flags;
    unsigned char pad_05[3];
    s_tag_block entries;

    s_map_variant_palette_entry const * get_entry(long entry_index) const;
};

/* ---------- prototypes */

bool postprocess_map_variant_object_variant(long tag_index, void * data, bool for_editor);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_MAP_VARIANT_DEFINITIONS_H__
