#pragma once
#ifndef __CRATE_SCENARIO_DEFINITIONS_H__
#define __CRATE_SCENARIO_DEFINITIONS_H__

#include "omaha\objects\scenery_group.h"
#include "omaha\scenario\scenario_object_definitions.h"

enum e_scenario_crate_pathfinding_policy
{
    _scenario_crate_pathfinding_policy_default = 0,
    _scenario_crate_pathfinding_policy_dynamic,
    _scenario_crate_pathfinding_policy_cut_out,
    _scenario_crate_pathfinding_policy_static,
    _scenario_crate_pathfinding_policy_none,
    k_scenario_crate_pathfinding_policy_count,
};

struct s_scenario_crate_datum
{
    unsigned short pathfinding_policy;
};

struct s_scenario_crate
{
    short palette_index;
    short name_index;
    s_scenario_object_datum object;
    unsigned char pad_58[0x70 - 0x58];
    s_scenario_crate_datum crate; // 0x70
};

#endif // __CRATE_SCENARIO_DEFINITIONS_H__
