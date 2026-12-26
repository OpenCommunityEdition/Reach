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
    _scenario_object_placement_keep_node_orientations_bit = 9,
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
    union
    {
    unsigned short can_attach_to_bsp_flags;
        c_flags_no_init<unsigned short, unsigned short, 16> bsp_attachment_flags;
    };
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

struct pathfinding_object_index_list
{
    short bsp_index;
    short pathfinding_object_index;
};

struct s_scenario_object_permutation
{
    long variant_name;
    unsigned char active_change_colors;
    unsigned char pad_05[3];
    unsigned long change_colors[4];
};

struct s_scenario_object_with_permutation :
    public s_scenario_object
{
    s_scenario_object_permutation permutation;
};

enum e_scenario_weapon_flags
{
    _scenario_weapon_initially_at_rest_bit,
    _scenario_weapon_obsolete_bit,
    _scenario_weapon_does_accelerate_bit,
    k_scenario_weapon_flags_count
};

struct s_scenario_scenery :
    public s_scenario_object_with_permutation
{
    short pathfinding_policy;
    short lightmapping_policy;
    s_tag_block pathfinding_references;
    short havok_mopp_index;
    short ai_spawning_squad_index;
    s_scenario_multiplayer_object_properties multiplayer;
};

struct s_scenario_equipment :
    public s_scenario_object
{
    unsigned long equipment_flags;
    s_scenario_multiplayer_object_properties multiplayer;
};

struct s_scenario_weapon :
    public s_scenario_object_with_permutation
{
    short rounds_left;
    short rounds_loaded;
    c_flags<e_scenario_weapon_flags, unsigned long, k_scenario_weapon_flags_count> weapon_flags;
    s_scenario_multiplayer_object_properties multiplayer;
};

struct s_scenario_unit_datum
{
    float body_vitality;
    unsigned long flags;
};

struct s_scenario_biped :
    public s_scenario_object_with_permutation
{
    s_scenario_unit_datum unit;
};

struct s_scenario_vehicle :
    public s_scenario_object_with_permutation
{
    s_scenario_unit_datum unit;
    s_scenario_multiplayer_object_properties multiplayer;
};

struct s_scenario_machine :
    public s_scenario_object_with_permutation
{
    s_scenario_device_datum device;
    unsigned long machine_flags;
    s_tag_block pathfinding_references;
    short pathfinding_policy;
    unsigned char pad_8A[2];
    s_scenario_multiplayer_object_properties multiplayer;
};

struct s_scenario_control :
    public s_scenario_object_with_permutation
{
    s_scenario_device_datum device;
    unsigned long control_flags;
    short control_value;
    short health_station_charges;
    short allowed_players;
    unsigned char pad_82[2];
    s_scenario_multiplayer_object_properties multiplayer;
};

// The original scenario placements precede the introduction of the common object datum.
struct s_old_scenario_object
{
    short palette_index;
    short name_index;
    unsigned short placement_flags;
    short desired_permutation;
    real_point3d position;
    euler_angles3d rotation;
    unsigned short pad_20;
    unsigned short equipment_flags;
    long environment_object_reference;
};

struct s_old_scenario_object_with_permutation :
    public s_old_scenario_object
{
    unsigned long change_colors[4];
    unsigned char pad_38[16];
};

struct s_old_scenario_scenery_datum :
    public s_old_scenario_object_with_permutation
{
    unsigned short pathfinding_flags;
    short pathfinding_object_index;
    long runtime_scenery_object;
    short pathfinding_policy;
    unsigned short lightmapping_policy;
};

struct s_old_scenario_equipment_datum :
    public s_old_scenario_object
{
};

struct s_old_scenario_weapon_datum :
    public s_old_scenario_object_with_permutation
{
    short rounds_left;
    short rounds_loaded;
    unsigned short weapon_flags;
    unsigned char pad_4E[14];
};

struct s_old_scenario_biped_datum :
    public s_old_scenario_object_with_permutation
{
    s_scenario_unit_datum unit;
    unsigned char pad_50[40];
};

struct s_old_scenario_vehicle_datum :
    public s_old_scenario_object_with_permutation
{
    s_scenario_unit_datum unit;
    unsigned char pad_50[40];
};

struct s_old_scenario_machine_datum :
    public s_old_scenario_object
{
    s_scenario_device_datum device;
    unsigned long machine_flags;
    unsigned char pad_34[12];
};

struct s_old_scenario_control_datum :
    public s_old_scenario_object
{
    s_scenario_device_datum device;
    unsigned long control_flags;
    short control_value;
    unsigned char pad_36[10];
};

struct s_old_scenario_sound_scenery_datum :
    public s_old_scenario_object
{
};

struct s_old_scenario_light :
    public s_old_scenario_object
{
    short type;
    unsigned short flags;
    short lightmap_type;
    unsigned short lightmap_flags;
    float lightmap_half_life;
    unsigned char pad_34[120];
    real_point3d target_point;
    float width;
    float height_scale;
    float field_of_view;
    unsigned char pad_C4[4];
    float falloff_distance;
    float cutoff_distance;
    unsigned char pad_D0[128];
};

struct s_scenario_scenery_datum_v3
{
    unsigned short pathfinding_flags;
    short pathfinding_object_index;
    long runtime_scenery_object;
    short pathfinding_policy;
    unsigned short lightmapping_policy;
};

struct s_scenario_scenery_v3 :
    public s_scenario_object_with_permutation
{
    s_scenario_scenery_datum_v3 scenery;
};

struct s_scenario_machine_datum_v2
{
    unsigned long flags;
    unsigned char pad_04[12];
    short pathfinding_object_reference;
    unsigned char pad_12[2];
};

struct s_scenario_machine_v2 :
    public s_scenario_object
{
    s_scenario_device_datum device;
    s_scenario_machine_datum_v2 machine;
};

template<long k_type, typename t_old, typename t_new, long k_old_version, long k_new_version, long k_version_count>
class c_tag_field_set_translator
{
public:
    static bool load_old_type(
        unsigned long version,
        s_tag_field const * old_fields, long old_count, long old_size, void * old_data,
        s_tag_field const * new_fields, long new_count, long new_size, void * new_data);
    static bool load_object_with_old_id_type(
        unsigned long version,
        s_tag_field const * old_fields, long old_count, long old_size, void * old_data,
        s_tag_field const * new_fields, long new_count, long new_size, void * new_data);
    static bool translate_old_to_new_type(t_old * old_data, t_new * new_data);
};

/* ---------- prototypes */

bool translate_scenario_object_datum_v1_v2(
    unsigned long old_version,
    s_tag_field const * old_fields,
    long old_field_count,
    long old_size,
    void * old_data,
    s_tag_field const * new_fields,
    long new_field_count,
    long new_size,
    void * new_data);
bool scenario_object_datum_postprocess(long tag_index, void * data, bool for_runtime);
bool translate_scenario_scenery_v3_v4(unsigned long, s_tag_field const *, long, long, void *, s_tag_field const *, long, long, void *);
bool translate_machines_v2_v3(unsigned long, s_tag_field const *, long, long, void *, s_tag_field const *, long, long, void *);
void fix_old_object_identifier(e_object_type object_type, s_scenario_object_datum * new_object);
s_tag_block * scenario_object_block_get_palette_block(long tag_index, s_tag_block * block);
char * scenario_object_format_proc(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size);

/* ---------- globals */

extern struct s_string_list_definition object_type_enum_definition;

extern struct s_tag_block_definition scenario_light_block;

/* ---------- public code */

#endif // __SCENARIO_OBJECT_DEFINITIONS_H__
