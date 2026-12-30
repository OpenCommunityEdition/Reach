#pragma once
#ifndef __OBJECTS_H__
#define __OBJECTS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\cseries\location.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\model_customization.h"
#include "omaha\objects\object_types.h"
#include "omaha\tag_files\tag_groups.h"
#include "baselib\synchronized_value_windows.h"

struct s_damage_owner;
struct s_location;
struct s_aim_assist_targeting_result;
struct s_cluster_reference;
struct s_multiplayer_object_properties;

/* ---------- constants */

enum e_object_data_flags
{
    _object_created_above_ground_bit = 0,
    _object_deleted_when_deactivated_bit = 16,
    _object_in_limbo_bit = 6,
    _object_connected_to_map_bit = 7,
    _object_item_bit = 11,
    _object_static_pathfinding_bit = 21,
    _object_dynamic_pathfinding_disabled_bit = 22,
    _object_cinematic_lighting_bit = 23,
    _object_attached_to_early_mover_bit = 25,
    _object_hidden_bit = 0,
    _object_created_with_parent_bit = 25,
    _object_has_havok_component_bit = 29,
    _object_can_be_laser_designated_bit = 31,
    k_object_data_flag_count = 32,
};

enum e_object_damage_flags
{
    _object_passed_body_damage_threshold_bit = 0,
    _object_passed_shield_damage_threshold_bit,
    _object_dead_bit,
    _object_shield_depleted_bit = 3,
    _object_cannot_take_damage_bit = 7,
    k_object_damage_flag_count = 25,
};

enum e_object_physics_flags
{
    _object_is_early_mover_bit = 0,
    _object_was_in_local_physics_bit = 1,
    _object_in_local_physics_bit = 2,
    _object_accepted_local_physics_bit = 3,
    _object_is_early_mover_child_bit = 4,
    _object_physics_frozen_bit = 6,
    _object_physics_culled_bit = 6,
    _object_physics_predicted_culled_bit = 7,
    _object_connected_to_physics_bit = 8,
    _object_physics_in_soft_ceiling_bit = 20,
    _object_physics_manipulated_in_editor_bit = 21,
    _object_physics_phased_in_editor_bit = 22,
    _object_physics_at_rest_bit = 10,
    _object_physics_in_water_bit = 11,
    _object_physics_has_havok_shape_phantoms_bit = 14,
    _object_has_proxy_bit = 15,
    _object_physics_has_early_mover_local_space_bit = 27,
    k_object_physics_flag_count = 28,
};

enum e_object_serial_motion_task
{
    _object_serial_motion_task_early_mover = 7,
    k_object_serial_motion_task_count = 9,
};

enum e_object_ai_flags
{
    _object_ai_flag_reserved_bit = 3,
    k_object_ai_flag_count = 4,
};

enum e_object_simulation_flags
{
    _object_simulation_requires_interpolation_bit = 0,
    _object_simulation_is_respawned_object_bit = 1,
    _object_simulation_has_used_death_grenade_bit = 2,
    k_object_simulation_flag_count = 5,
};

enum e_object_header_flags
{
    _object_header_active_bit = 0,
    _object_header_connected_to_map_bit = 1,
    _object_header_post_update_bit = 4,
    _object_header_being_deleted_bit = 5,
};

enum e_object_recycling_flags
{
    _object_recycling_candidate_bit = 1,
    _object_recycling_garbage_bit = 1,
    _object_recycling_visited_bit = 3,
    _object_recycling_over_age_bit = 4,
    _object_recycling_visible_bit = 5,
    k_object_recycling_flag_count = 6
};

struct s_object_data_flags_string_resolver;

enum e_object_source
{
    _object_source_structure_object = 0,
};

/* ---------- definitions */

struct s_object_looping_sound
{
    unsigned char state;
    unsigned char pad01[3];
    long index;
};

struct object_header_block_reference
{
    short size;
    short offset;
};

struct s_object_damage_section
{
    unsigned char pad0[0x14];
    long m_unknown_14;
};

struct object_region_information
{
    union
    {
    unsigned char pad0[3];
        struct
        {
            char variant_permutation_index;
            char region_state;
            unsigned char region_state_properties;
        };
    };
    unsigned char m_unknown_03;
};

struct object_header_datum
{
    unsigned short identifier;
    union
    {
        unsigned short pad2;
        unsigned short flags;
    };
    unsigned char type;
    unsigned char pad5[3];
    long m_unknown_08;
    struct object_datum * datum;
};

struct s_object_data
{
    long definition_index;
    c_flags_no_init<e_object_data_flags, unsigned long, k_object_data_flag_count, s_object_data_flags_string_resolver> flags;
    union
    {
        unsigned char location[0x18];
        s_location current_location;
        struct
        {
            unsigned char pad_08[0x04];
            long next_object_index;
            long first_child_object_index;
            long parent_object_index;
            unsigned char parent_node_index; // 0x18
            unsigned char pad_19[0x1A - 0x19];
            short scenario_datum_index; // 0x1A
            short map_variant_index;
            unsigned char pad_1E[0x02];
        };
    };
    real_point3d position;
    float object_bounding_radius; // 0x2C
    real_point3d bounding_sphere_center; // 0x30
    float bounding_sphere_radius; // 0x3C
    unsigned char pad40[0x44 - 0x40];
    real_point3d relative_position; // 0x44
    vector3d forward; // 0x50
    vector3d up; // 0x5C
    vector3d linear_velocity;
    unsigned char pad74[0x88 - 0x74];
    c_object_identifier m_object_identifier;
    short name_index;
    unsigned char pad92[0x3A];
    long havok_component_index;
    long water_physics_cache_index;
    union
    {
    unsigned char padD4[0xDC - 0xD4];
        struct
        {
            unsigned char pad_D4[0xD8 - 0xD4];
            long last_motion_time; // 0xD8
        };
        long local_physics_space_object_index; // 0xD4
    };
    c_flags_no_init<e_object_physics_flags, unsigned long, k_object_physics_flag_count> physics_flags;
    union
    {
    unsigned char padE0[0xE4 - 0xE0];
        unsigned char high_frequency_physics_deactivation_count; // 0xE0
    };
    union
    {
        struct
        {
            unsigned char pad_E4_F4[0xF4 - 0xE4];
            long linked_object_index; // 0xF4
        };
        struct
        {
    short water_ticks;
    union
    {
    unsigned char padE6[0x100 - 0xE6];
        struct
        {
            unsigned char padE6_to_EA[0xEA - 0xE6];
            char model_variant_index; // 0xEA
        };
        struct
        {
            unsigned char padE6_to_EB[0xEB - 0xE6];
            c_flags_no_init<e_object_ai_flags, unsigned char, k_object_ai_flag_count> ai_flags;
        };
    };
        };
    };
    long simulation_object_glue_index; // 0x100
    c_flags_no_init<e_object_simulation_flags, unsigned char, k_object_simulation_flag_count, s_default_enum_string_resolver> simulation_flags; // 0x104
    unsigned char pad105[0x108 - 0x105];
    long m_unknown_108;
    unsigned char pad10C[0x04];
    float maximum_body_vitality; // 0x110
    float maximum_shield_vitality; // 0x114
    unsigned char pad118[0x13C - 0x118];
    c_flags_no_init<e_object_damage_flags, unsigned long, k_object_damage_flag_count> damage_flags;
    unsigned char pad140[0x147 - 0x140];
    c_flags_no_init<e_object_recycling_flags, unsigned char, k_object_recycling_flag_count> recycling_flags; // 0x147
    unsigned char pad148[0x164 - 0x148];
    long sync_action_name; // 0x164
    unsigned char pad168[0x0C];
    object_header_block_reference node_orientations;
    object_header_block_reference original_node_orientations;
    object_header_block_reference node_matrices;
    object_header_block_reference regions;
    union
    {
    unsigned char pad184[4];
        object_header_block_reference looping_sounds;
        object_header_block_reference attachments;
    };
    object_header_block_reference damage_sections;
    unsigned char pad18C[4];
    object_header_block_reference animation;
    object_header_block_reference multiplayer; // 0x194
    object_header_block_reference simulation_interpolation;
    union
    {
    unsigned char pad19C[0x10];
        struct
        {
            unsigned char unknown_19C[4];
            long air_probe_index;
            long stock_probe_index;
        };
    };
};

struct s_mover_datum_layout
{
    unsigned char pad0[0x1AC];
    object_header_block_reference motor_tasks;
    object_header_block_reference motor_state;
    object_header_block_reference action_state_storage;
};

enum e_item_inventory_state
{
    _item_inventory_state_free,
    _item_inventory_state_readied,
    _item_inventory_state_hidden,
    _item_inventory_state_stowed
};

enum e_item_datum_flags
{
    _item_has_been_in_inventory_bit,
    _item_in_player_inventory_bit,
    _item_does_not_accelerate_bit,
    _item_fix_position_bit,
    _item_garbage_override_bit,
    k_item_datum_flag_count
};

struct s_item_datum_layout
{
    union
    {
        struct
        {
            unsigned char object_data[0x1A8];
            c_flags_no_init<e_item_datum_flags, unsigned char, k_item_datum_flag_count> flags;
            unsigned char inventory_state;
            short detonation_ticks;
            long ignore_object_index;
            long last_relevant_time;
        };
        struct
        {
    unsigned char pad0[0x1A9];
    bool in_unit_inventory; // 0x1A9
    unsigned char pad1AA[0x1B4 - 0x1AA];
        };
    };
    long inventory_unit_index; // 0x1B4
};

struct s_equipment_datum_layout
{
    unsigned char pad0[0x1E4];
    long m_unknown_1E4;
    long m_unknown_1E8;
};

struct s_weapon_slot_unknown_240
{
    unsigned char pad[0x2C];
    long m_unknown_2C;
    unsigned char pad30[4];
};

struct s_weapon_slot_unknown_2A8
{
    unsigned char pad[0x08];
    long m_unknown_08;
};

struct s_weapon_datum_layout
{
    union
    {
        unsigned char pad0[0x240];
        struct
        {
            unsigned char pad_to_age[0x1E0];
            float age;
        };
    };
    s_weapon_slot_unknown_240 m_unknown_240[2];
    s_weapon_slot_unknown_2A8 m_unknown_2A8[2];
    unsigned char pad2C0[0x34];
    long m_unknown_2F4;
    unsigned char pad2F8[0x30];
    long m_unknown_328;
    long m_unknown_32C;
};

struct s_unit_recent_damage
{
    long m_unknown_00;
    unsigned char pad_04[0x0C - 0x04];
    long m_unknown_0C;
    unsigned char pad_10[0x18 - 0x10];
};

struct s_unit_data_offsets
{
    unsigned char pad0[0x1BC];
    union
    {
        long m_unknown_1BC;
        long actor_index;               // 0x1BC
    };
    unsigned char pad1C0[0x08];
    unsigned char team[2];
    unsigned char pad1CA[0x02];
    union
    {
        long m_unknown_1CC;
        long player_index;
        long parent_seat_unit_index;    // 0x1CC
    };
    long last_player_index; // 0x1D0
    unsigned char pad1D4[0x1D8 - 0x1D4];
    c_flags_no_init<enum e_unit_control_flags, unsigned __int64, 47> control_flags; // 0x1D8
    unsigned char pad1E0[0x1E4 - 0x1E0];
    vector3d throttle; // 0x1E4
    unsigned char pad1F0[0x208 - 0x1F0];
    vector3d desired_aiming_vector; // 0x208
    union
    {
    unsigned char pad214[0x260 - 0x214];
        vector3d aiming_vector; // 0x214
    };
    vector3d control_direction; // 0x260
    unsigned char pad26C[0x2B4 - 0x26C];
#ifdef __WRAPPED_ARRAYS_H__
    c_opaque_data<s_aim_assist_targeting_result, 40, 4> aim_assist_targeting_result; // 0x2B4
#else
    unsigned char aim_assist_targeting_result[40]; // 0x2B4, typed for units that include wrapped_arrays.h before this header
#endif
    unsigned char pad2DC[0x32E - 0x2DC];
    union
    {
        short m_unknown_32E;
        short parent_seat_index;
    };
    unsigned char pad330[0x338 - 0x330];
    union
    {
        float m_unknown_338;
        float mouth_aperture;           // 0x338
    };
    float m_unknown_33C;
    unsigned char pad340[0x342 - 0x340];
    union
    {
        struct
        {
            char current_weapon_index; // 0x342
            unsigned char pad343[0x348 - 0x343];
        };
        signed char weapon_indices[2];
    };
    long weapon_object_indices[4]; // 0x348
    unsigned char pad358[0x378 - 0x358];
    union
    {
        struct
        {
            char grenade_counts[2]; // 0x378
            unsigned char pad37A[0x37E - 0x37A];
        };
        signed char grenade_counts_all[4];
    };
    char desired_zoom_level; // 0x37E
    unsigned char pad37F[0x388 - 0x37F];
    long motion_control_unit_index;
    union
    {
    unsigned char pad38C[0x4AC - 0x38C];
        long weapon_control_unit_index; // 0x38C
    };
    c_flags_no_init<enum e_unit_map_editor_helper_flags, unsigned char, 1> map_editor_helper_flags; // 0x4AC
    unsigned char pad4AD[0x4E4 - 0x4AD];
    s_unit_recent_damage recent_damage[4];
    float boost; // 0x544
    unsigned char pad548[0x560 - 0x548];
    object_header_block_reference animation_storage;
    object_header_block_reference speech_storage;
};

struct s_biped_data_offsets
{
    unsigned char pad0[0x9B8];
    c_flags_no_init<enum e_biped_flag, unsigned long, 17, s_default_enum_string_resolver> flags;
    union
    {
        unsigned char pad9BC[0x114];
        struct
        {
            unsigned char pad_9BC_to_A50[0xA50 - 0x9BC];
            unsigned char physics_storage[0x10];
        };
    };
    object_header_block_reference last_node_matrices_storage;
};

struct s_vehicle_data_offsets
{
    union
    {
    unsigned char pad0[0xD90];
        struct
        {
            unsigned char pad_to_vehicle_flags[0x9B8];
            c_flags_no_init<enum e_vehicle_flags, unsigned short, 11, s_default_enum_string_resolver> flags; // 0x9B8
        };
    };
    long m_unknown_D90;
    union
    {
    unsigned char padD94[0x2C];
        struct
        {
            unsigned char pad_to_auto_turret_aiming_vector[0xDA8 - 0xD94];
            vector3d auto_turret_aiming_vector; // 0xDA8
        };
    };
    object_header_block_reference vehicle_physics_cache;
};

struct s_object_recycling_data_offsets
{
    unsigned char pad_to_recycling_time[0x14C];
    long recycling_time;
    long parent_recycling_group;
    long next_recycling_group_member;
};

struct object_datum
{
    union
    {
        s_object_recycling_data_offsets recycling;
        s_object_data object;
        s_mover_datum_layout mover;
        s_equipment_datum_layout equipment;
        s_item_datum_layout item;
        s_weapon_datum_layout weapon;
        s_unit_data_offsets unit;
        s_biped_data_offsets biped;
        s_vehicle_data_offsets vehicle;
        s_object_data giant;
    };
};

struct s_object_definition
{
    short object_type; // 0x0
    unsigned char pad2[0x08 - 0x02];
    float bounding_radius; // 0x8
    vector3d bounding_offset; // 0xC
    float acceleration_scale; // 0x18
    float acceleration_scale_horizontal; // 0x1C
    float acceleration_scale_vertical; // 0x20
    unsigned char pad24[0x60 - 0x24];
    long default_variant_name; // 0x60
    unsigned char pad64[0x70 - 0x64];
    long model_definition_index;
    unsigned char pad74[0x150 - 0x74];
    s_tag_block multiplayer_object; // 0x150
};

enum e_object_placement_flags
{
    _object_placement_flag_unknown2_bit = 2,
    _object_placement_flag_unknown3_bit = 3,
    _object_placement_flag_unknown6_bit = 6,
    _object_placement_flag_play_creation_effect_bit = 9,
    _object_placement_flag_unknown10_bit = 10,
    _object_placement_flag_unknown11_bit = 11,
    k_object_placement_flag_count = 12,
};

struct s_scenario_multiplayer_object_properties;

struct s_object_placement_data
{
    s_object_placement_data(void);
    ~s_object_placement_data(void);

    long definition_index;
    c_object_identifier object_identifier;
    long variant_name; // 0xC
    unsigned char pad_10[0x18 - 0x10];
    c_flags_no_init<e_object_placement_flags, unsigned long, k_object_placement_flag_count> flags;
    real_point3d position; // 0x1C
    vector3d forward; // 0x28
    vector3d up; // 0x34
    union
    {
        struct
        {
            unsigned char pad_40_to_64[0x64 - 0x40];
            c_game_team team; // 0x64
        };
    unsigned char pad_40[0xA8 - 0x40];
    };
    long region_permutation_count; // 0xA8
    s_model_customization_region_permutation region_permutations[k_maximum_model_customization_region_permutations]; // 0xAC
    unsigned char pad_12C[0x148 - 0x12C];
#ifdef __WRAPPED_ARRAYS_H__
    c_opaque_data<s_scenario_multiplayer_object_properties, 88, 4> multiplayer_properties; // 0x148
#else
    unsigned char multiplayer_properties[88]; // 0x148, typed for units that include wrapped_arrays.h before this header
#endif
    long megalo_label_index; // 0x1A0
};

struct object_cluster_iterator
{
    long storage[3];
};

extern s_location * object_get_location(long object_index, s_location * location);
extern void object_enable_damage_section_by_name(long object_index, long section_name, float delay);
extern void object_disable_damage_section_by_name(long object_index, long section_name);
extern long object_get_root_object(long object_index);

/* ---------- globals */

extern bool debug_objects_sound_spheres;

extern __declspec(thread) s_data_array * object_header_data;
extern bool debug_objects_sentinel_physics_ignore_lag;
extern c_synchronized_int32 g_objects_move_in_progress;
extern bool debug_objects;
extern bool debug_objects_vehicle_effects;
extern bool debug_objects_vehicle_engines;
extern bool debug_objects_vehicle_physics;

extern long debug_object_index;
extern bool debug_objects_early_movers;
extern void object_notify_in_local_physics_object(long object_index, long local_physics_object_index);
extern void object_set_serial_motion_task(long object_index, e_object_serial_motion_task task);
extern long debug_objects_type_mask;

enum e_object_garbage_type
{
    _object_garbage_none = -1,
    _object_garbage_default,
    _object_garbage_player_weapon,
    _object_garbage_multiplayer_item
};

/* ---------- prototypes */
extern void object_set_garbage(long object_index, e_object_garbage_type type);
extern long object_garbage_time_get(e_object_garbage_type type);
extern void object_adjust_garbage_timer(long object_index, long time);
extern bool object_node_orientations_frozen(long object_index);
extern void object_freeze_node_orientations(long object_index, bool frozen);
extern void object_set_in_limbo(long object_index, bool in_limbo);
extern bool object_definition_predict_low(long definition_index);
extern void object_attach_to_marker(long parent_index, long parent_marker, long child_index, long child_marker);


extern bool object_get_function_value(long object_index, long function_name, long object_definition_index, float * out_value);
extern bool object_is_or_contains_player(long object_index);
extern float object_get_function_value_simple(long object_index, long function_name, long owner_object_index);
extern void object_reset(long object_index);


extern void objects_handle_tag_changes(void);
extern void * object_header_block_get(long object_index, object_header_block_reference const * reference);
extern void * object_header_block_get_with_count(long object_index, object_header_block_reference const * reference, unsigned int element_size, long * out_count);
extern bool object_get_render_model_instance_bitfield_visible(long object_index, unsigned long ** out_bitfield);
extern void object_get_region_information(long object_index, long * out_count, char ** out_permutations, object_region_information ** out_information);
extern real_matrix4x3 const * object_compute_render_time_node_matrices(long object_index, long render_model_index, unsigned char const * region_mesh_indices, real_matrix4x3 const * input_object_node_matrices);
extern real_matrix4x3 const * object_get_node_matrices(long object_index, long * out_count);
extern void object_delete_immediately(long object_index);
extern bool object_get_game_engine_event_name(long object_index, wchar_t * buffer, long buffer_size);
extern char const * object_describe(long object_index);
extern struct s_multiplayer_object_properties * object_get_multiplayer(long object_index);
extern struct s_multiplayer_object_properties * object_try_and_get_multiplayer(long object_index);
extern long objects_in_sphere(unsigned long class_flags, unsigned long type_flags, s_location const * location, real_point3d const * center, float radius, long * object_indices, long maximum_object_count);
extern e_object_type object_get_type(long object_index);
extern void * object_get_and_verify_type(long object_index, unsigned long type_mask);
extern bool object_can_interpolate(long object_index);
extern void object_compute_node_orientations(long object_index, real_orientation ** orientations, long * count);
extern void object_compute_node_matrices(long object_index);
extern void * object_get_and_verify_type_const(long object_index, unsigned long type_mask);

#define object_get(object_index) object_get_and_verify_type(object_index, NONE)
extern void object_placement_data_copy_change_colors(s_object_placement_data * data, long object_index);
extern void object_placement_data_new(s_object_placement_data * data, long definition_index, long owner_object_index, s_damage_owner const * damage_owner);
extern long object_new(s_object_placement_data * data);
extern void object_set_object_index_for_name_index(short name_index, long object_index);
extern void * object_try_and_get_and_verify_type(long object_index, unsigned long type_mask);
#define object_try_and_get(object_index) object_try_and_get_and_verify_type(object_index, NONE)
extern void object_get_damage_owner(long object_index, s_damage_owner * damage_owner);
extern e_object_source object_get_root_source(long object_index);
extern void object_get_velocities(long object_index, vector3d * linear_velocity, vector3d * angular_velocity);
extern void object_delete(long object_index);
extern bool object_force_inside_bsp(long object_index, real_point3d const * known_valid_point, long owner_object_index);
extern void object_override_set_shader(long object_index, long shader_definition_index);
extern void object_set_region_permutation_direct(long object_index, long region_name, long permutation_name, bool recursive);
extern void object_set_requires_motion(long object_index);
extern bool object_refresh_reference_frames(long object_index);
extern void object_update_collision_culling(long object_index);
extern void object_set_velocities(long object_index, vector3d const * linear_velocity, vector3d const * angular_velocity);
extern void object_set_desired_velocities(long object_index, vector3d const * linear_velocity, vector3d const * angular_velocity, bool remain_active);
extern long objects_in_sphere_attached(long object_index, unsigned long search_flags, unsigned long type_mask, s_location const * location, real_point3d const * center, float radius, long * object_indices, long maximum_object_count);
extern long unit_get_current_or_last_weak_player_index(long unit_index);

extern real_point3d * object_get_origin(long object_index, real_point3d * origin);
extern void object_get_orientation(long object_index, vector3d * forward, vector3d * up);
extern s_cluster_reference object_get_first_cluster(object_cluster_iterator * iterator, long object_index);
extern s_cluster_reference object_get_next_cluster(object_cluster_iterator * iterator, long object_index);
extern void object_get_bounding_sphere(long object_index, real_point3d * center, float * radius);
extern long object_get_ultimate_parent(long object_index);
extern void object_get_interpolated_version_of_world_space_position(long object_index, real_point3d const * world_space_position, real_point3d * interpolated_position);
extern real_point3d * object_get_origin_interpolated(long object_index, real_point3d * origin);
extern real_matrix4x3 * object_get_world_matrix_interpolated(long object_index, real_matrix4x3 * matrix);
extern real_matrix4x3 const * object_get_node_matrix(long object_index, short node_index);
extern void object_get_uninterpolated_version_of_node_or_marker_transform(long object_index, real_matrix4x3 const * transform, real_matrix4x3 * uninterpolated_transform);
extern real_point3d * object_get_center_of_mass(long object_index, real_point3d * center_of_mass);
extern bool object_get_localized_velocities(long object_index, vector3d * linear_velocity, vector3d * angular_velocity, vector3d * local_linear_velocity, vector3d * local_angular_velocity);
extern long object_get_visible_name_index(long object_index);
extern void unit_get_head_position(long unit_index, real_point3d * position);
extern bool unit_get_body_position(long unit_index, real_point3d * position);
extern void objects_initialize_for_saved_game(long game_state_proc_flags);
extern void game_state_after_load_objects_setup_structure_bsp_fake_lightprobes(long game_state_proc_flags);
extern void object_set_position(long object_index, real_point3d const * position, vector3d const * forward, vector3d const * up, s_location const * location);
extern bool object_is_running_sync_action(long object_index);
extern long object_index_from_name_index(short name_index);
extern void object_set_always_active(long object_index, bool always_active);
extern void object_set_shadowless(long object_index, bool shadowless);
extern void object_cinematic_visibility(long object_index, bool visible);

extern real_matrix4x3 * object_get_world_matrix(long object_index, real_matrix4x3 * matrix);
struct s_multiplayer_object_properties;
extern void object_activate(long object_index);
extern void object_deactivate(long object_index);
extern void object_delete(long object_index);
extern void object_detach(long object_index);
extern void object_disconnect_from_physics(long object_index);
extern void object_reconnect_to_physics(long object_index);
extern real_point3d * object_get_center_of_mass_interpolated(long object_index, real_point3d * center_of_mass);
extern bool object_has_multiplayer_properties(long object_index);
extern bool object_is_at_rest(long object_index);
extern bool object_is_hidden(long object_index);
extern bool object_is_hidden_non_recursive(long object_index);
extern bool object_has_animation_manager(long object_index);
extern long object_local_physics_object_get(long object_index);
extern void object_set_at_rest(long object_index, bool at_rest);
extern void object_set_damage_owner(long object_index, s_damage_owner const * damage_owner, bool recursive);
extern void object_set_hidden(long object_index, bool hidden);
extern void object_set_position_in_sandbox_editor(long object_index, real_point3d const * position, vector3d const * forward, vector3d const * up, s_location const * location);
extern s_multiplayer_object_properties * object_try_and_get_multiplayer(long object_index);
struct object_definition;
extern bool object_definition_has_multiplayer_properties(object_definition const * definition);
extern s_location object_get_location(long object_index);

extern struct s_multiplayer_object_properties * object_try_and_get_multiplayer(long object_index);
extern real_point3d * object_get_center_of_mass_interpolated(long object_index, real_point3d * center_of_mass);

extern void object_get_orientation_interpolated(long object_index, vector3d * forward, vector3d * up);
extern void object_set_invalid_for_recycling(long object_index, bool invalid_for_recycling);
extern bool object_is_being_deleted(long object_index);
extern void object_attach_to_node(long parent_object_index, long object_index, short node_index);
extern void object_attach_to_node_immediate(long parent_object_index, long object_index, short node_index);
extern void object_set_scale(long object_index, float scale, float interpolation_time);
extern void object_scale_acceleration(long object_index, vector3d * linear_acceleration, vector3d * angular_acceleration);
extern void object_apply_acceleration(long object_index, long node_index, real_point3d const * point, vector3d const * linear_acceleration, vector3d const * angular_acceleration);
extern void object_shield_stun(long object_index, long stun_ticks);

/* ---------- public code */

inline bool objects_move_in_progress(void)
{
    return g_objects_move_in_progress.peek() > 0;
}

extern void object_wake(long object_index);
extern float object_get_body_vitality(long object_index);
extern float object_get_shield_vitality(long object_index);
extern float object_get_maximum_shield_vitality(long object_index, bool ignore_scaling);
extern short object_get_shield_stun_ticks(long object_index);
extern float object_get_damage_points(long object_index, float body_damage, float shield_damage, bool ignore_scaling);
extern void object_attach_simulation_object_glue(long object_index, long simulation_object_glue_index);
extern void object_detach_simulation_object_glue(long object_index, long simulation_object_glue_index);
extern void object_debug_teleport(long object_index, real_point3d const * position);
extern void object_multiplayer_properties_updated_for_networking(long object_index, bool * properties_updated);

template<typename t_functor>
void object_functor_apply_recursive(t_functor functor, long object_index)
{
    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    long child_object_index = object->object.first_child_object_index;
    functor(object_index);
    while (child_object_index != NONE)
    {
        object_datum const * child_object = static_cast<object_datum const *>(object_get_and_verify_type(child_object_index, NONE));
        object_functor_apply_recursive(functor, child_object_index);
        child_object_index = child_object->object.next_object_index;
    }
}

extern void object_reinitialize_from_placement(long object_index, s_object_placement_data * placement_data, bool unknown);
extern void object_destroy_children(long object_index);
extern bool object_is_vehicle(long object_index);
extern void object_reset_interpolation(long object_index);
extern bool object_start_interpolation(long object_index, float interpolation_time);
extern bool should_render_debug_object(long object_index);
extern float object_get_function_value_simple(long object_index, long input_variable, long range_variable);

enum e_object_change_color_index
{
    _object_change_color_primary = 0,
    _object_change_color_secondary = 1,
    _object_change_color_tertiary = 2,
    _object_change_color_quaternary = 3,
    k_object_change_color_count = 4,
};

extern bool object_set_base_change_color_by_index(long object_index, e_object_change_color_index color_index, rgb_color const * color);

#endif // __OBJECTS_H__
