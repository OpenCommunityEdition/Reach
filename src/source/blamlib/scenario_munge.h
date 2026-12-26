#pragma once
#ifndef __SCENARIO_MUNGE_H__
#define __SCENARIO_MUNGE_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_scenario_prune_flags
{
    _scenario_prune_split_resources_bit = 0,
    _scenario_prune_all_bit,
    _scenario_prune_keep_objects_bit,
    _scenario_prune_keep_cutscenes_bit,
    _scenario_prune_keep_object_names_bit,
    _scenario_prune_keep_ai_bit,
    _scenario_prune_keep_hs_bit,
    _scenario_prune_generate_single_bsp_zone_sets_bit,
    k_number_of_scenario_prune_flags,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool scenario_prune(
    long scenario_index,
    c_flags<e_scenario_prune_flags, unsigned long, k_number_of_scenario_prune_flags> flags);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_MUNGE_H__

