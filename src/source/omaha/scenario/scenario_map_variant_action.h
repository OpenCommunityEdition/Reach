#pragma once
#ifndef __SCENARIO_MAP_VARIANT_ACTION_H__
#define __SCENARIO_MAP_VARIANT_ACTION_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\scenario\scenario_map_variant.h"

/* ---------- constants */

enum e_sandbox_action_type
{
    _sandbox_action_type_create_object = 0,
    _sandbox_action_type_delete_object,
    _sandbox_action_type_switch_player_mode,
    _sandbox_action_type_grab_object,
    _sandbox_action_type_drop_object,
    _sandbox_action_type_edit_object_properties,
    _sandbox_action_type_edit_object_quota,
    _sandbox_action_type_start_new_round,
    _sandbox_action_type_delete_all_of_type,
    _sandbox_action_type_set_desired_transform,
    _sandbox_action_type_set_rotation_snap,
    _sandbox_action_type_set_megalo_running,

    k_sandbox_action_type_count = 12
};

enum
{
    k_maximum_map_variant_palettes = 16,
    k_maximum_map_variant_palette_entries = 256,
    k_maximum_map_variant_object_variants = 32,
    k_maximum_map_variant_quotas = 256,
    k_maximum_map_variant_labels = 256,
    k_maximum_map_variant_quota_count = 255
};

enum
{
    k_sandbox_action_position_bits = 16,
    k_sandbox_action_transform_position_bits = 21,
    k_sandbox_action_forward_bits = 14,
    k_sandbox_action_up_bits = 20
};

/* ---------- definitions */

class c_bitstream;

typedef c_enum_no_init<e_sandbox_rotation_snap, unsigned char, 0, k_sandbox_rotation_snap_count, s_sandbox_rotation_snap_string_resolver> c_sandbox_rotation_snap;

struct s_sandbox_action_create_object
{
    long palette_index; // 0x0
    long palette_entry_index; // 0x4
    long variant_index; // 0x8
    real_point3d position; // 0xC
};

struct s_sandbox_action_object
{
    long object_index; // 0x0
};

struct s_sandbox_action_switch_player_mode
{
    bool in_edit_mode; // 0x0
};

struct s_sandbox_action_drop_object
{
    long object_index; // 0x0
    bool fix_in_place; // 0x4
};

struct s_sandbox_action_edit_object_properties
{
    long object_index; // 0x0
    c_opaque_data<s_variant_multiplayer_object_properties_definition, 32, 4> properties; // 0x4
};

struct s_sandbox_action_edit_object_quota
{
    long object_definition_index; // 0x0
    long minimum_count; // 0x4
    long maximum_count; // 0x8
};

struct s_sandbox_action_delete_all_of_type
{
    long quota_index; // 0x0
    long variant_index; // 0x4
    long label_index; // 0x8
};

struct s_sandbox_action_set_desired_transform
{
    long object_index; // 0x0
    real_matrix4x3 transform; // 0x4
};

struct s_sandbox_action_set_rotation_snap
{
    c_sandbox_rotation_snap rotation_snap; // 0x0
};

struct s_sandbox_action_set_megalo_running
{
    bool running; // 0x0
};

union u_sandbox_action_payload
{
    s_sandbox_action_create_object create_object;
    s_sandbox_action_object delete_object;
    s_sandbox_action_switch_player_mode switch_player_mode;
    s_sandbox_action_object grab_object;
    s_sandbox_action_drop_object drop_object;
    s_sandbox_action_edit_object_properties edit_object_properties;
    s_sandbox_action_edit_object_quota edit_object_quota;
    s_sandbox_action_delete_all_of_type delete_all_of_type;
    s_sandbox_action_set_desired_transform set_desired_transform;
    s_sandbox_action_set_rotation_snap set_rotation_snap;
    s_sandbox_action_set_megalo_running set_megalo_running;
};

class c_sandbox_action
{
public:
    void execute(void) const;
    void apply_to_world(void) const;
    bool applied_predictively(void) const;
    bool sends_request_to_host(void) const;
    void construct_create_object(long player_index, long palette_index, long palette_entry_index, long variant_index, real_point3d const * position);
    void construct_delete_object(long player_index, long object_index);
    void construct_switch_player_mode(long player_index, bool in_edit_mode);
    void construct_grab_object(long player_index, long object_index);
    void construct_drop_object(long player_index, long object_index, bool fix_in_place);
    void construct_edit_object_properties(long player_index, long object_index, s_variant_multiplayer_object_properties_definition const * properties);
    void construct_edit_object_quota(long player_index, long object_definition_index, long minimum_count, long maximum_count);
    void construct_start_new_round(long player_index);
    void construct_delete_all_of_type(long player_index, long quota_index, long variant_index, long label_index);
    void construct_set_desired_transform(long player_index, long object_index, real_matrix4x3 const * transform);
    void construct_set_rotation_snap(long player_index, e_sandbox_rotation_snap rotation_snap);
    void construct_set_megalo_running(long player_index, bool running);
    long extract_object_index(void) const;
    void replace_object_index(long object_index);
    void encode(c_bitstream * bitstream) const;
    void decode(c_bitstream * bitstream);

    friend void game_engine_sandbox_apply_action(c_sandbox_action const * action);

private:
    u_sandbox_action_payload m_payload; // 0x0
    long m_weak_player_absolute_index; // 0x38
    c_enum<e_sandbox_action_type, unsigned short, 0, k_sandbox_action_type_count> m_type; // 0x3C
};

/* ---------- prototypes */

extern void encode_object_variant(c_bitstream * bitstream, long palette_index, long palette_entry_index, long variant_index);
extern void decode_object_variant(c_bitstream * bitstream, long * palette_index, long * palette_entry_index, long * variant_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_MAP_VARIANT_ACTION_H__
