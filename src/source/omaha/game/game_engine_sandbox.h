#pragma once
#ifndef __GAME_ENGINE_SANDBOX_H__
#define __GAME_ENGINE_SANDBOX_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\camera\camera_obstruction.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum
{
    k_maximum_tracked_sandbox_objects = 32,
};

enum e_sandbox_edit_mode
{
    _sandbox_edit_mode_normal = 0,
    _sandbox_edit_mode_editing = 1,
    k_number_of_sandbox_edit_modes
};

enum e_sandbox_object_physics_mode
{
    _sandbox_object_physics_mode_normal = 0,
    _sandbox_object_physics_mode_manipulated,
    _sandbox_object_physics_mode_phased_manipulated,
    _sandbox_object_physics_mode_fixed,
    k_number_of_sandbox_object_physics_modes
};

/* ---------- definitions */

class c_sandbox_action;

template<long k_maximum_count>
class c_static_string;

enum e_sandbox_rotation_snap
{
    _sandbox_rotation_snap_none = 0,
    k_sandbox_rotation_snap_count = 6
};

struct s_sandbox_rotation_snap_string_resolver
{
    static void to_string(e_sandbox_rotation_snap rotation_snap, c_static_string<64> * buffer);
};

struct s_sandbox_player_data
{
    void initialize(void);
    long get_edited_object_index(void) const;
    void set_edited_object_index(long object_index);

    e_sandbox_edit_mode edit_mode; // 0x0
    long edited_object_index; // 0x4
    long object_index_under_cursor; // 0x8
    float cursor_distance_from_camera; // 0xC
    real_point3d cursor_position; // 0x10
    vector3d cursor_offset; // 0x1C
    real_point3d last_soft_ceiling_position; // 0x28
    bool rotating_object; // 0x34
    real_matrix4x3 desired_transform; // 0x38
    matrix3x3 snapped_rotation; // 0x6C
    real_matrix4x3 current_transform; // 0x90
    e_sandbox_rotation_snap rotation_snap; // 0xC4
    s_camera_obstruction_state camera_obstruction_state; // 0xC8
    long last_rendered_boundary_object_index; // 0xEC
    bool last_predicted_transform_valid; // 0xF0
    real_matrix4x3 last_predicted_transform; // 0xF4
};

struct s_sandbox_globals :
    public s_custom_game_engine_globals
{
    s_static_array<s_sandbox_player_data, 16> player_data; // 0x12F8
    s_static_array<long, k_maximum_tracked_sandbox_objects> tracked_objects; // 0x2578
    s_static_array<real_point3d, k_maximum_tracked_sandbox_objects> tracked_objects_last_soft_ceiling_position; // 0x25F8
    long number_of_tracked_objects; // 0x2778
    bool legal_accepted; // 0x277C
    bool megalo_running; // 0x277D
};

class c_sandbox_engine :
    public c_custom_game_engine
{
public:
    virtual e_game_engine_type get_type(void) const;
    virtual void get_hud_interface_state(long player_index, game_engine_interface_state * interface_state) const;
    virtual bool team_mapping_is_valid(void) const;
    virtual bool initialize_for_new_map(void) const;
    virtual void dispose_from_old_map(void) const;
    virtual void initialize_for_new_round(void) const;
    virtual void player_activated(long player_index) const;
    virtual void player_left(long player_index) const;
    virtual void player_changed_teams(long player_index) const;
    virtual void player_just_spawned(long player_index) const;
    virtual void game_starting(void) const;
    virtual void render(long player_index) const;
    virtual void update(void) const;
    virtual void player_update(long player_index) const;
    virtual void apply_game_engine_traits_for_player(long player_index, c_player_traits * traits) const;
    virtual bool allow_weapon_pickup(long player_index, long weapon_index) const;
    virtual bool requires_scenario_object(long object_definition_index, e_object_type object_type, long scenario_object_index, s_scenario_object const * scenario_object, s_scenario_multiplayer_object_properties const * multiplayer_properties) const;
    virtual bool requires_unplaced_object(s_object_placement_data const * placement_data) const;
    virtual void handle_deleted_object(long object_index) const;
    virtual void score_header_string(c_static_wchar_string<256> * text) const;
    virtual void handle_incident(long incident_index, long cause_player_index, long effect_player_index, s_damage_reporting_info const & damage_reporting_info) const;
    virtual void object_killed(long dead_object_index, long killing_object_index, long killing_player_index, c_game_team const & killing_team, s_damage_reporting_info const & damage_reporting_info) const;
    virtual void adjust_object_gravity(long object_index, float * in_out_gravity) const;
    virtual void prepare_for_new_state(long new_state) const;
    virtual bool should_end_round(long * winner_index) const;
    virtual bool should_update_round_timer(void) const;
    virtual e_game_engine_status get_player_state_index(long player_index, bool * state_is_overridable) const;
    virtual void close_any_custom_ui(e_output_user_index user_index) const;
    virtual e_simulation_entity_type get_simulation_entity_type(void) const;
    virtual void promote_to_simulation_authority(c_bitstream * snapshot, e_game_engine_restoration_type restoration_type) const;
    virtual void build_simulation_baseline(long state_data_size, void * state_data) const;
    virtual void build_simulation_update(c_flags<long, unsigned __int64, 64> * update_mask, long state_data_size, void * state_data) const;
    virtual bool apply_simulation_update(c_flags<long, unsigned __int64, 64> update_mask, long state_data_size, void const * state_data) const;
    virtual bool competitive_game_in_progress(void) const;

    void rotate_object(long player_index, long object_index, float yaw, float pitch, float roll) const;
    void manipulate_object(long player_index, long object_index) const;
    void set_player_mode(long player_index, e_sandbox_edit_mode mode) const;
    bool shoot_probe_for_player(long player_index, long * object_index) const;
    void update_local_player(long player_index) const;
    void update_player(long player_index) const;

protected:
    virtual void execute_triggers(void) const;
};

/* ---------- prototypes */

extern long game_engine_sandbox_get_rotation_snap_angle(e_sandbox_rotation_snap rotation_snap);
extern float game_engine_sandbox_get_player_cursor_distance(long player_index);
extern s_sandbox_player_data * get_player_sandbox_data(long player_index);
extern s_sandbox_globals * get_sandbox_globals(void);
extern bool game_engine_sandbox_is_player_in_edit_mode(long player_index);
extern bool game_engine_sandbox_can_place_object(long player_index, long object_definition_index);
extern void game_engine_sandbox_refresh_object_physics(long object_index);
extern void game_engine_sandbox_refresh_object_attachment_to_filter_lists(long object_index);
extern void game_engine_sandbox_record_last_predicted_edited_object_transform(long player_index, long object_index, real_point3d const * position, vector3d const * forward, vector3d const * up);
extern bool game_engine_sandbox_camera_should_apply_pitch_offset(long player_index);
extern long game_engine_sandbox_get_edited_object_index_for_player(long player_index);
extern long game_engine_sandbox_get_target_object_index_for_player(long player_index);
extern e_sandbox_object_physics_mode get_desired_sandbox_physics_mode_for_object(long object_index);
extern long get_player_who_is_editing_object(long object_index);
extern void change_object_physics_mode(long object_index, e_sandbox_object_physics_mode physics_mode);
extern void game_engine_sandbox_snapshot_object_position_to_variant(long object_index);
extern bool game_engine_sandbox_is_object_being_tracked(long object_index);
extern bool game_engine_is_object_being_edited(long object_index, long * player_index);
extern bool game_engine_is_player_in_edit_mode(long player_index, long * edited_object_index, long * object_index_under_cursor);
extern bool player_in_edit_mode(long player_index);
extern long get_edited_object_index_for_player(long player_index);
extern bool game_engine_object_is_device_machine(long object_index);
extern bool game_engine_object_is_fixed(long object_index);
extern void player_forge_cleanup_on_death(long player_index);
extern bool player_editing_object(long player_index);
extern bool sandbox_input_inhibited(e_controller_index controller_index);
extern float get_object_bounding_radius(long object_definition_index);
extern bool can_place_object_at(long object_definition_index, real_point3d * position, long unit_index);
extern void update_tracked_objects(void);
extern bool object_needs_soft_ceiling_check(long object_index);
extern void stop_tracking_object(long object_index, long tracking_index, bool object_deleted);
extern bool remove_object_from_tracking_queue(long object_index, long tracking_index);
extern void snapshot_object_position(bool apply_gravity, long object_index);
extern void sandbox_update_object_position(bool apply_gravity, long object_index, real_point3d const * position, vector3d const * forward, vector3d const * up);
extern void show_effect(long effect_definition_index, real_point3d const * position, vector3d const * forward);
extern bool player_can_switch_to_monitor(long player_index);
extern bool detach_biped_from_player(long player_index);
extern bool player_can_switch_to_biped(long player_index);
extern bool attach_biped_to_player(long player_index);
extern long game_engine_sandbox_get_player_chief_biped_unit_index(long player_index);
extern void game_engine_sandbox_recalculate_budget_for_newly_placed_object(long quota_index, long number_of_placed_objects);
extern void player_clear_cursor_offset(long player_index);
extern void player_update_cursor_offset(long player_index, long object_index);
extern void apply_create_object(long player_index, long palette_index, long palette_entry_index, long variant_index, real_point3d const * position);
extern void apply_delete_object(long player_index, long object_index);
extern void stop_editing_object(long object_index);
extern void editor_detach_from_object(long player_index, long object_index);
extern void apply_player_switch_mode(long player_index, e_sandbox_edit_mode mode);
extern void apply_grab_object_predicted(long player_index, long object_index);
extern void apply_grab_object_no_fail(long player_index, long object_index);
extern void apply_grab_object_authoritative(long player_index, long object_index);
extern void apply_drop_object_predicted(long player_index, long object_index, bool fix_in_place);
extern void apply_drop_object_no_fail(long player_index, long object_index, bool fix_in_place);
extern void start_tracking_object(long object_index);
extern void apply_drop_object_authoritative(long player_index, long object_index, bool fix_in_place);
extern void apply_edit_object_properties(long player_index, long object_index, struct s_variant_multiplayer_object_properties_definition const * properties);
extern void apply_edit_object_quota(long player_index, long object_definition_index, long minimum_count, long maximum_count);
extern void apply_start_new_round(long player_index);
extern void apply_delete_all_of_type(long player_index, long quota_index, long variant_index, long label_index);
extern void apply_set_desired_transform(long player_index, long object_index, real_matrix4x3 const * transform);
extern void apply_set_rotation_snap(long player_index, e_sandbox_rotation_snap rotation_snap);
extern void apply_set_megalo_running(long player_index, bool megalo_running);
extern bool player_can_edit_object(long player_index, long object_index);
extern void constrain_rotation_matrix(real_matrix4x3 * matrix, float angle);
extern bool object_is_outside_world(long object_index);
extern long get_editing_player_for_object(long object_index);
extern bool _realmatrix3x3cmp(matrix3x3 const * a, matrix3x3 const * b, float epsilon);

extern bool game_engine_sandbox_legal_status(bool display_errors);
extern void game_engine_sandbox_apply_action(c_sandbox_action const * action);
extern void game_engine_sandbox_get_player_object_creation_position(long player_index, real_point3d * position, long object_index);
extern void game_engine_sandbox_get_player_desired_object_transform(long player_index, real_matrix4x3 * transform);
extern bool game_engine_sandbox_is_player_editing_object(long player_index);
extern e_sandbox_rotation_snap game_engine_sandbox_get_player_rotation_snap(long player_index);
extern bool game_engine_sandbox_get_megalo_running(void);
extern bool game_engine_is_player_in_edit_mode(long player_index, long * out_grabbed_object_index, long * out_highlighted_object_index);

/* ---------- globals */

extern float g_editor_maximum_edited_object_speed;
extern float g_editor_edited_object_spring_constant;
extern float g_editor_default_object_distance;
extern float g_editor_maximum_rotation_speed;
extern c_game_engine * sandbox_engine;
extern c_sandbox_engine internal_sandbox_engine;

extern bool superforge;

/* ---------- public code */

#endif // __GAME_ENGINE_SANDBOX_H__

