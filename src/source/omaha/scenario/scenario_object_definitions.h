#pragma once
#ifndef __SCENARIO_OBJECT_DEFINITIONS_H__
#define __SCENARIO_OBJECT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\object_types.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\game\game_constants.h"
#include "omaha\objects\multiplayer_game_objects_boundary.h"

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

enum e_game_engine_type;
enum e_multiplayer_object_remapping_policy;
enum e_teleporter_channel;
enum e_teleporter_passability;
struct s_game_engine_type_string_resolver;

enum e_multiplayer_object_placement_spawn_flags
{
    _placement_unique_spawn_bit = 0,
    _placement_not_initially_placed_bit = 1,
    _placement_spawn_flag_2 = 2,
    _placement_spawn_flag_3 = 3,
    k_multiplayer_object_placement_spawn_flag_count = 4,
};

struct s_scenario_multiplayer_object_properties
{
#pragma pack(push, 1)
    union
    {
    unsigned char pad_00[0x25];
        char megalo_label[32];
        struct
        {
            unsigned char pad_00_to_20[0x20];
            long symmetric_placement; // 0x20
            c_flags_no_init<e_game_engine_type, unsigned char, 5, s_game_engine_type_string_resolver> game_engine_flags; // 0x24
        };
    };
#pragma pack(pop)
    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> team_designator; // 0x25
    union
    {
    unsigned char pad_26[0x2E - 0x26];
        struct
        {
            unsigned char data_26[0x28 - 0x26];
            char spawn_order; // 0x28
            char quota_minimum;
            char quota_maximum;
            c_flags_no_init<e_multiplayer_object_placement_spawn_flags, unsigned char, k_multiplayer_object_placement_spawn_flag_count> spawn_flags;
            short spawn_time_seconds; // 0x2C
        };
    };
    short abandoned_time_seconds; // 0x2E
    s_multiplayer_object_boundary boundary; // 0x30
#pragma pack(push, 1)
    union
    {
    unsigned char pad_41[0x58 - 0x41];
        struct
        {
            c_enum_no_init<e_multiplayer_object_remapping_policy, char, 0, 3> remapping_policy;
            c_enum_no_init<e_teleporter_channel, unsigned char, 0, 26> teleporter_channel;
            c_flags_no_init<e_teleporter_passability, unsigned char, 5> teleporter_passability;
            long location_name; // 0x44
            unsigned char pad_48[0x54 - 0x48];
            float respawn_weight; // 0x54
        };
    };
#pragma pack(pop)
};

struct s_scenario_device
{
    short palette_index;
    short name_index;
    s_scenario_object_datum object;
    unsigned char pad_58[0x70 - 0x58];
    s_scenario_device_datum device; // 0x70
};

/* ---------- prototypes */

/* ---------- globals */

extern struct s_string_list_definition object_type_enum_definition;

extern struct s_tag_block_definition scenario_light_block;

/* ---------- public code */

#endif // __SCENARIO_OBJECT_DEFINITIONS_H__
