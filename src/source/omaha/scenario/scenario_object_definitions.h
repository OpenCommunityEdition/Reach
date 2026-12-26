#pragma once
#ifndef __SCENARIO_OBJECT_DEFINITIONS_H__
#define __SCENARIO_OBJECT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\object_types.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_scenario_object_placement_flags
{
    k_scenario_object_placement_flags_count = 12,
};

enum e_scenario_object_bsp_placement_policy
{
    _scenario_object_bsp_placement_default = 0,
    _scenario_object_bsp_placement_always,
    _scenario_object_bsp_placement_manual_flags,
    k_number_of_scenario_object_bsp_placement_policies,
};

/* ---------- definitions */

struct scenario_object_palette_entry
{
    s_tag_reference definition;
};

struct s_scenario_object_parent
{
    unsigned char pad_00[0x2];
    short parent_object_name_index;
    long parent_marker;
    long connection_marker;
};

struct s_scenario_object_datum
{
    s_scenario_object_datum(void);
    ~s_scenario_object_datum(void);

    c_flags<e_scenario_object_placement_flags, unsigned long, k_scenario_object_placement_flags_count, s_default_enum_string_resolver> placement_flags;
    real_point3d position;
    euler_angles3d rotation;
    float scale;
    s_tag_block node_orientations;
    unsigned char pad_2C[0x2F - 0x2C];
    c_enum<e_scenario_object_bsp_placement_policy, char, _scenario_object_bsp_placement_default, k_number_of_scenario_object_bsp_placement_policies, s_default_enum_string_resolver> bsp_policy;
    unsigned short manual_bsp_flags;
    unsigned short transform_flags;
    long light_airprobe_name;
    c_object_identifier object_id;
    short editor_folder_index;
    unsigned char pad_42[0x44 - 0x42];
    s_scenario_object_parent parent_id;
    unsigned short can_attach_to_bsp_flags;
    unsigned char pad_52[0x54 - 0x52];
};

struct s_scenario_object
{
    short palette_index;
    short name_index;
    s_scenario_object_datum object;
};

struct s_scenario_device_datum
{
    short power_group_index;
    short position_group_index;
    unsigned long flags;
};

struct s_scenario_light_datum
{
    short type;
    unsigned short flags;
    short lightmap_type;
    unsigned short lightmap_flags;
    float lightmap_half_life;
    float lightmap_light_scale;
    real_point3d target_point;
    float width;
    float height_scale;
    float field_of_view;
    float falloff_distance;
    float cutoff_distance;
};

struct s_scenario_light
{
    short palette_index;
    short name_index;
    s_scenario_object_datum object;
    s_scenario_device_datum device;
    s_scenario_light_datum light;
};

/* ---------- prototypes */

/* ---------- globals */

extern struct s_string_list_definition object_type_enum_definition;

extern struct s_tag_block_definition scenario_light_block;

/* ---------- public code */

#endif // __SCENARIO_OBJECT_DEFINITIONS_H__
