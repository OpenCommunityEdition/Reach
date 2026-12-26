#pragma once
#ifndef __MULTIPLAYER_GAME_OBJECTS_H__
#define __MULTIPLAYER_GAME_OBJECTS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_constants.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\multiplayer_game_objects_boundary.h"
#include "omaha\objects\object_types.h"

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_multiplayer_object_type_mask =
        FLAG(_object_type_biped) |
        FLAG(_object_type_vehicle) |
        FLAG(_object_type_weapon) |
        FLAG(_object_type_equipment) |
        FLAG(_object_type_scenery) |
        FLAG(_object_type_machine) |
        FLAG(_object_type_control) |
        FLAG(_object_type_crate)
};

enum e_multiplayer_object_type
{
    _multiplayer_object_type_ordinary = 0,
    _multiplayer_object_type_weapon,
    _multiplayer_object_type_grenade,
    _multiplayer_object_type_projectile,
    _multiplayer_object_type_powerup,
    _multiplayer_object_type_equipment,
    _multiplayer_object_type_ammo_pack,
    _multiplayer_object_type_light_land_vehicle,
    _multiplayer_object_type_heavy_land_vehicle,
    _multiplayer_object_type_flying_vehicle,
    _multiplayer_object_type_turret,
    _multiplayer_object_type_device,
    _multiplayer_object_type_teleporter_2way,
    _multiplayer_object_type_teleporter_sender,
    _multiplayer_object_type_teleporter_receiver,
    _multiplayer_object_type_player_spawn_location,
    _multiplayer_object_type_player_respawn_zone,
    _multiplayer_object_type_secondary_objective,
    _multiplayer_object_type_primary_objective,
    _multiplayer_object_type_named_location_area,
    _multiplayer_object_type_danger_zone,
    _multiplayer_object_type_fireteam_1_respawn_zone,
    _multiplayer_object_type_fireteam_2_respawn_zone,
    _multiplayer_object_type_fireteam_3_respawn_zone,
    _multiplayer_object_type_fireteam_4_respawn_zone,
    _multiplayer_object_type_safe_volume,
    _multiplayer_object_type_kill_volume,
    _multiplayer_object_type_cinematic_camera_position,
    k_multiplayer_object_type_count = 28
};

enum e_game_engine_type;

enum e_multiplayer_object_data_flags
{
    _multiplayer_object_achievement_oddball_bit = 0,
    _multiplayer_object_only_visible_to_editor_bit = 1,
    _multiplayer_object_valid_initial_player_spawn_bit = 2,
    _multiplayer_object_fixed_boundary_orientation_bit = 3,
    _candy_monitor_should_ignore_bit = 4,
    _multiplayer_object_data_soft_volume_bit = 6,
    _unique_spawn_bit = 7,
    _not_initially_placed_bit = 8,
    _multiplayer_object_data_flag_9 = 9,
    _multiplayer_object_data_flag_10 = 10,
    _object_tracked_in_sandbox = 13,
    _multiplayer_object_respawn_zone_disabled_bit = 14,
    k_multiplayer_object_data_flag_count = 15,
};

enum e_multiplayer_object_remapping_policy
{
    _object_remapping_default = 0,
    k_multiplayer_object_remapping_policy_count = 3,
};

enum e_teleporter_channel
{
    _channel_first = 0,
    k_teleporter_channel_count = 26,
};

enum e_teleporter_passability
{
    k_teleporter_passability_count = 5,
};

enum e_game_engine_symmetric_placement
{
    _game_engine_disregard_symmetry_for_placement = 0,
    k_game_engine_symmetric_placement_count = 3,
};

enum e_multiplayer_object_spawn_timer_type
{
    _timer_starts_on_death = 0,
    _timer_starts_on_disturbance = 1,
    k_multiplayer_object_spawn_timer_type_count = 2,
};

/* ---------- definitions */

struct s_multiplayer_object_properties_definition;
struct s_scenario_multiplayer_object_properties;
struct s_multiplayer_object_type_string_resolver;
struct s_game_engine_type_string_resolver;

struct s_multiplayer_object_boundary_geometry_data :
    public s_multiplayer_object_boundary
{
    long shader_definition_index; // 0x14
    real_matrix4x3 boundary_transform; // 0x18
    float bounding_sphere_radius; // 0x4C
};

struct s_multiplayer_object_properties
{
    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> get_team_designator(void) const
    {
        return team_designator;
    }

    void set_team_designator(long object_index, e_multiplayer_team_designator team_designator);
    void initialize_from_object_definition_and_scenario_placement(
        long definition_index,
        s_multiplayer_object_properties_definition const * object_definition,
        s_scenario_multiplayer_object_properties const * placement_data);
    void validate_and_report(long object_definition_index);

    s_multiplayer_object_boundary boundary; // 0x0
    c_enum<e_multiplayer_object_type, char, 0, k_multiplayer_object_type_count, s_multiplayer_object_type_string_resolver> type; // 0x11
    c_flags<e_multiplayer_object_data_flags, unsigned short, k_multiplayer_object_data_flag_count> flags; // 0x12
    c_enum<e_multiplayer_object_remapping_policy, char, 0, k_multiplayer_object_remapping_policy_count> remapping_policy; // 0x14
    c_enum_no_init<e_teleporter_channel, unsigned char, 0, k_teleporter_channel_count> teleporter_channel; // 0x15
    c_flags_no_init<e_teleporter_passability, unsigned char, k_teleporter_passability_count> teleporter_passability; // 0x16
    c_enum<e_game_engine_symmetric_placement, unsigned char, 0, k_game_engine_symmetric_placement_count> symmetric_placement; // 0x17
    c_flags<e_game_engine_type, unsigned char, 5, s_game_engine_type_string_resolver> game_engine_flags; // 0x18
    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> team_designator; // 0x19
    char spawn_order; // 0x1A
    char quota_minimum; // 0x1B
    char quota_maximum; // 0x1C
    unsigned char location_name_index; // 0x1D
    c_enum<e_multiplayer_object_spawn_timer_type, char, 0, k_multiplayer_object_spawn_timer_type_count> spawn_timer_type; // 0x1E
    unsigned char pad_1F; // 0x1F
    short spawn_time; // 0x20
    short abandonment_time; // 0x22
    float respawn_weight; // 0x24
    float respawn_weight_randomness; // 0x28
    long boundary_center_marker_name; // 0x2C
    long spawned_object_marker_name; // 0x30
    union
    {
    unsigned char data_34[0x3C - 0x34]; // 0x34
        struct
        {
            long spawned_object_definition_index; // 0x34
            long boundary_material_name; // 0x38
        };
    };
    long boundary_shader_definition_index; // 0x3C
    long opaque_boundary_shader_definition_index; // 0x40
    s_static_array<long, 16> next_filtered_object_indices; // 0x44
    long megalo_label_index; // 0x84
};

struct s_multiplayer_object_properties_definition
{
    union
    {
    unsigned char data_00[0x16];
        struct
        {
            c_flags_no_init<e_game_engine_type, unsigned char, 5, s_game_engine_type_string_resolver> game_engine_flags;
            c_enum_no_init<e_multiplayer_object_type, char, 0, k_multiplayer_object_type_count, s_multiplayer_object_type_string_resolver> type;
            c_flags_no_init<e_teleporter_passability, unsigned char, k_teleporter_passability_count> teleporter_passability;
            unsigned char pad_03;
            unsigned char boundary_data[sizeof(s_multiplayer_object_boundary)]; // 0x04
            c_enum_no_init<e_multiplayer_object_spawn_timer_type, char, 0, k_multiplayer_object_spawn_timer_type_count> default_spawn_timer_type; // 0x15
        };
    };
    short default_spawn_time_seconds; // 0x16
    short default_abandoned_time_seconds; // 0x18
    c_flags<e_multiplayer_object_data_flags, unsigned short, k_multiplayer_object_data_flag_count> flags; // 0x1A
    union
    {
    unsigned char data_1C[0xBC - 0x1C];
        struct
        {
            float respawn_weight; // 0x1C
            long boundary_center_marker_name;
            long spawned_object_marker_name;
            s_tag_reference spawned_object_reference; // 0x28
            long boundary_material_name;
            s_tag_reference boundary_standard_shader_reference; // 0x3C
            s_tag_reference boundary_opaque_shader_reference;
            s_tag_reference sphere_boundary_standard_shader_reference;
            s_tag_reference sphere_boundary_opaque_shader_reference;
            s_tag_reference cylinder_boundary_standard_shader_reference;
            s_tag_reference cylinder_boundary_opaque_shader_reference;
            s_tag_reference box_boundary_standard_shader_reference;
            s_tag_reference box_boundary_opaque_shader_reference;
        };
    };
};

/* ---------- prototypes */

extern void multiplayer_get_spawn_object_position_and_facing(long object_index, real_point3d * position, float * facing);
extern void multiplayer_get_spawn_object_position_and_facing_vectors(long object_index, real_point3d * position, vector3d * forward, vector3d * up);
extern void multiplayer_object_render_debug_boundary(s_multiplayer_object_boundary_geometry_data const * geometry_data, argb_color const * color);
extern long multiplayer_object_boundary_get_root_object(long object_index);
extern void debug_multiplayer_object_boundary_geometry(bool enable);
extern long location_names_get_name_index_from_string_id(long string_id);
extern void matrix4x3_rotation_to_angles(real_matrix4x3 const * matrix, euler_angles3d * angles);
extern bool object_has_multiplayer_properties(long object_index);
extern s_multiplayer_object_properties * object_get_multiplayer(long object_index);
extern s_multiplayer_object_properties * object_try_and_get_multiplayer(long object_index);
extern bool point_in_multiplayer_object_boundary(real_point3d const * point, s_multiplayer_object_boundary_geometry_data const * geometry_data);
extern bool player_in_multiplayer_object_boundary(long player_index, s_multiplayer_object_boundary_geometry_data const * geometry_data);
extern void multiplayer_object_submit_boundary(s_multiplayer_object_boundary_geometry_data const * geometry_data, argb_color const * color, long object_index, unsigned long player_mask);
extern void multiplayer_object_calculate_boundary_geometry(long object_index, s_multiplayer_object_boundary_geometry_data * geometry_data, bool use_opaque_shader);

extern void multiplayer_object_calculate_boundary_geometry_from_properties(long object_index, s_multiplayer_object_properties const * properties, s_multiplayer_object_boundary_geometry_data * geometry_data, bool use_opaque_shader);
enum e_multiplayer_team;
extern bool multiplayer_object_can_be_used_by_designator(e_multiplayer_team_designator object_team_designator, e_multiplayer_team_designator team_designator);
extern bool multiplayer_object_can_be_used_by_team(e_multiplayer_team_designator object_team_designator, char spawn_order, e_multiplayer_team team, long fireteam_index);

/* ---------- globals */

/* ---------- public code */

#endif // __MULTIPLAYER_GAME_OBJECTS_H__
