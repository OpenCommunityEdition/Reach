#pragma once
#ifndef __SCENARIO_ZONE_SETS_H__
#define __SCENARIO_ZONE_SETS_H__

/* ---------- headers */

#include "omaha\scenario\scenario.h"

/* ---------- constants */

/* ---------- definitions */

struct s_scenario_game_state
{
    unsigned long flags;
    long zone_set_index;
    unsigned long designer_zone_mask;
    unsigned long active_bsp_mask;
    unsigned long touched_bsp_mask;
    unsigned long cinematic_zone_mask;
    unsigned long touched_cinematic_zone_mask;
};

struct s_scenario_designer_zone
{
    long name;
    unsigned char pad_004[0xBC - 0x4];
};

struct s_cinematic_reference
{
    unsigned char pad_000[0x4];
    s_tag_reference cinematic_reference;
};

/* ---------- prototypes */

extern unsigned long scenario_zone_set_bsp_active_mask_get(long zone_set_index);
extern unsigned long scenario_zone_set_designer_zone_required_mask_get(long zone_set_index);
extern unsigned long scenario_zone_set_designer_zone_forbidden_mask_get(long zone_set_index);
extern unsigned long scenario_zone_set_cinematic_zone_required_mask_get(long zone_set_index);
extern unsigned long scenario_zone_set_get_valid_designer_zones(long zone_set_index, unsigned long designer_zone_mask);
extern unsigned long scenario_zone_set_compute_new_designer_zone_mask(unsigned long active_designer_zone_mask, unsigned long designer_zones_to_activate, unsigned long designer_zones_to_deactivate);
extern bool scenario_zone_set_switch_loads_anything(s_scenario_game_state const * scenario_game_state, long pending_zone_set_index);
extern long scenario_get_designer_zone_index_by_name(scenario const * scenario, char const * designer_zone_name);
extern char const * scenario_get_designer_zone_name(scenario const * scenario, long designer_zone_index);
extern char const * scenario_get_cinematic_zone_name(scenario const * scenario, long cinematic_zone_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_ZONE_SETS_H__
