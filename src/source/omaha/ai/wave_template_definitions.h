#pragma once
#ifndef __WAVE_TEMPLATE_DEFINITIONS_H__
#define __WAVE_TEMPLATE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\ai\ai.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_maximum_squad_specifications_per_wave = 16,
    k_maximum_spawn_squads_per_wave = 256,
};

/* ---------- definitions */

struct s_ai_wave_template_definition
{
    s_tag_block squad_specifications;
};

struct s_ai_wave_squad_definition
{
    s_tag_reference squad_template;
    s_ai_spawn_conditions spawn_conditions;
    short spawn_weight;
    char min_spawn_count;
    char max_spawn_count;
    long placement_filter;
};

/* ---------- prototypes */

extern void ai_place_wave(long wave_template_index, long squad_group_index);
extern void ai_place_wave2(long wave_template_index, long squad_group_index, long max_squad_count);
extern void ai_place_wave_in_limbo(long wave_template_index, long squad_group_index);
extern void ai_place_wave_in_limbo2(long wave_template_index, long squad_group_index, long max_squad_count);

/* ---------- globals */

struct s_string_list_definition;
extern char const * global_wave_placement_filter_strings[];
extern s_string_list_definition wave_placement_filter_enum;
extern s_tag_group wave_template_group;

/* ---------- public code */

#endif // __WAVE_TEMPLATE_DEFINITIONS_H__

