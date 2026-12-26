#pragma once
#ifndef __MEGALOGAMENGINE_INTERNAL_H__
#define __MEGALOGAMENGINE_INTERNAL_H__

/* ---------- headers */

#include "blamlib\megalogamengine_boundary_state.h"
#include "blamlib\megalogamengine_navpoint_state.h"
#include "blamlib\megalogamengine_player_objective_data.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\game\megalogamengine\megalogamengine_hud_widgets.h"
#include "omaha\game\megalogamengine\megalogamengine_variable_metadata.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\multiplayer_game_objects_boundary.h"

/* ---------- constants */

enum e_math_operation
{
    _math_operation_add = 0,
    _math_operation_subtract = 1,
    _math_operation_multiply = 2,
    _math_operation_divide = 3,
    _math_operation_set = 4,
    _math_operation_modulo = 5,
    _math_operation_bitwise_and = 6,
    _math_operation_bitwise_or = 7,
    _math_operation_bitwise_xor = 8,
    _math_operation_bitwise_not = 9,
    _math_operation_absolute_value = 10,
    k_math_operation_count
};

enum e_player_purchase_mode
{
    _player_purchase_mode_0_bit = 0,
    _player_purchase_mode_1_bit = 1,
    _player_purchase_mode_2_bit = 2,
    _player_purchase_mode_3_bit = 3,
    _player_purchase_mode_4_bit = 4,
    k_player_purchase_mode_count
};

enum e_requisition_palette_type
{
    _requisition_palette_type_0 = 0,
    k_requisition_palette_type_count = 13
};

enum e_special_death_type
{
    _special_death_type_none = 0,
    _special_death_type_melee = 1,
    _special_death_type_assassination = 2,
    _special_death_type_splatter = 3,
    _special_death_type_sticky = 4,
    _special_death_type_headshot = 5,
    k_special_death_type_count
};

enum e_player_death_killer_type
{
    _player_death_killer_type_none = -1,
    _player_death_killer_type_guardians = 0,
    _player_death_killer_type_suicide = 1,
    _player_death_killer_type_player = 2,
    _player_death_killer_type_betrayal = 3,
    _player_death_killer_type_quit = 4,
    k_player_death_killer_type_count
};

enum e_disposition
{
    _disposition_neutral = 0,
    _disposition_ally = 1,
    _disposition_enemy = 2,
    k_disposition_count
};

/* ---------- definitions */

struct s_custom_game_engine_definition;
struct s_megalogamengine_player_misc_state_data;
struct s_megalogamengine_player_navpoint_and_boundary_state_data;
struct s_megalogamengine_player_objective_state_data;
struct s_megalogamengine_respawn_state_data;
struct s_megalogamengine_team_state_data;
struct s_multiplayer_object_properties;

struct s_respawn_data
{
    s_respawn_data(void)
    {
        initialize();
    }

    void initialize(void);
    bool build_update(s_megalogamengine_respawn_state_data * state_data) const;
    void apply_update(s_megalogamengine_respawn_state_data const * state_data);
    bool handle_deleted_object(long object_index);
    bool check_for_missing_objects(void);

    bool m_coop_spawning_enabled; // 0x0
};

struct s_player_data
{
    s_player_data(void);

    void initialize(s_custom_game_engine_definition const * definition);
    bool build_update_variables(s_variable_value_state_data<s_player_variable_traits> * state_data, e_megalo_variable_network_state network_state) const;
    void apply_update_variables(s_variable_value_state_data<s_player_variable_traits> const * state_data, e_megalo_variable_network_state network_state);
    bool build_update_nav_and_boundary(s_megalogamengine_player_navpoint_and_boundary_state_data * state_data) const;
    void apply_update_nav_and_boundary(s_megalogamengine_player_navpoint_and_boundary_state_data const * state_data);
    bool build_update_objective(s_megalogamengine_player_objective_state_data * state_data) const;
    void apply_update_objective(s_megalogamengine_player_objective_state_data const * state_data);
    bool build_update_misc(s_megalogamengine_player_misc_state_data * state_data) const;
    void apply_update_misc(s_megalogamengine_player_misc_state_data const * state_data);

    s_variable_values<s_player_variable_traits> m_variables; // 0x0
    s_megalogamengine_navpoint_state m_navpoint; // 0x3C
    s_multiplayer_object_boundary m_boundary; // 0x54
    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> m_team_designator; // 0x65
    c_flags<e_player_purchase_mode, unsigned char, k_player_purchase_mode_count> m_purchase_modes; // 0x66
    c_enum<e_requisition_palette_type, unsigned char, _requisition_palette_type_0, k_requisition_palette_type_count> m_requisition_palette; // 0x67
    s_player_objective_data m_objective; // 0x68
    s_respawn_data m_respawn; // 0x88
    s_megalo_object_boundary_state m_boundary_state; // 0x8C
    c_static_stack<long, 16> m_player_trait_indices; // 0x98
};

struct s_team_data
{
    void initialize(s_custom_game_engine_definition const * definition);
    void initialize_for_new_round(s_custom_game_engine_definition const * definition);
    bool build_update(s_megalogamengine_team_state_data * state_data, c_flags<long, unsigned __int64, 64> * update_mask) const;
    void apply_update(s_megalogamengine_team_state_data const * state_data, c_flags<long, unsigned __int64, 64> update_mask);

    s_variable_values<s_team_variable_traits> m_variables; // 0x0
    long m_simulation_object_glue_index; // 0x44
};

struct s_player_death_info
{
    long m_dead_player_index; // 0x0
    long m_killer_player_index; // 0x4
    c_enum_no_init<e_damage_reporting_type, unsigned char, 0, k_damage_reporting_type_count> m_damage_reporting_type; // 0x8
    c_enum<e_special_death_type, unsigned char, _special_death_type_none, k_special_death_type_count> m_special_death_type; // 0x9
    c_enum<e_player_death_killer_type, char, _player_death_killer_type_none, k_player_death_killer_type_count> m_killer_type; // 0xA
    c_flags_no_init<long, unsigned long, 16> m_assisting_players; // 0xC
};

struct s_object_death_info
{
    long m_dead_object_index; // 0x0
    long m_killer_object_index; // 0x4
    long m_killer_player_index; // 0x8
    c_enum_no_init<e_damage_reporting_type, unsigned char, 0, k_damage_reporting_type_count> m_damage_reporting_type; // 0xC
};

struct s_custom_game_engine_globals
{
    s_custom_game_engine_globals(void);

    void initialize(void);
    bool initialize_for_new_script(s_custom_game_engine_definition const * definition);
    void initialize_for_new_round(s_custom_game_engine_definition const * definition);
    void make_simulation_state_dirty_for_new_round(void);
    void promote_to_simulation_authority(void);
    void update_before_engine(void);
    void update_after_engine(void);
    void update_timers(void);
    void handle_new_multiplayer_object(long object_index);
    void handle_deleted_object(long object_index);
    void multiplayer_object_before_team_change(long object_index);
    void multiplayer_object_after_team_change(long object_index);
    void refresh_object_attachment_to_filter_lists(long object_index);
    void player_changed_indices(long player_old_index, long player_new_index);
    void player_added(long player_index);
    s_player_data * get_player_data(long player_index);
    s_player_data const * get_player_data(long player_index) const;
    s_team_data * get_team_data(e_multiplayer_team_designator team_designator);
    s_team_data const * get_team_data(e_multiplayer_team_designator team_designator) const;
    e_multiplayer_team_designator find_team_designator_by_simulation_object_glue_index(long simulation_object_glue_index) const;
    void create_team_simulation_entities(void);
    void detach_team_simulation_entities(void);
    long get_first_filtered_object_index(long object_filter_index) const;
    s_player_death_info const * get_player_death_info(long player_index) const;
    void add_player_assist(long assisting_player_index, long dead_player_index);
    void add_player_special_death_type(long player_index, e_special_death_type special_death_type);

    void add_player_death_info(s_player_death_info const * player_death_info)
    {
        m_player_death_infos.push_back(*player_death_info);
    }

    long current_object; // 0x0
    long current_player; // 0x4
    long current_team; // 0x8
    bool symmetric; // 0xC
    long current_local_player; // 0x10
    long current_target_player; // 0x14
    long current_target_object; // 0x18
    s_object_death_info m_object_death_info; // 0x1C
    s_player_death_info m_incident_death_info; // 0x2C
    s_variable_values<s_global_variable_traits> m_global_variables; // 0x3C
    c_static_stack<c_megalogamengine_widget, 4> m_widgets; // 0xC8
    s_static_array<s_player_data, 16> m_player_data; // 0x16C
    s_static_array<s_team_data, k_multiplayer_team_designator_count> m_team_data; // 0xF2C
    s_static_array<long, 16> m_first_filtered_object_indices; // 0x11B4
    c_static_stack<s_player_death_info, 16> m_player_death_infos; // 0x11F4

private:
    s_player_death_info * find_player_death_info(long player_index);
    bool remove_multiplayer_object_from_filter_list(long object_index, s_multiplayer_object_properties * multiplayer_properties, long object_filter_index);
    void add_multiplayer_object_to_filter_list(long object_index, s_multiplayer_object_properties * multiplayer_properties, long object_filter_index);
};

/* ---------- prototypes */

extern long compute_math_operation(long left, long right, e_math_operation operation);

extern long unit_index_from_player_index(long player_index);
extern e_multiplayer_team_designator get_object_team_designator(long object_index);
extern e_disposition get_disposition_between_team_designators(e_multiplayer_team_designator team_designator0, e_multiplayer_team_designator team_designator1);
extern void set_team_for_object(long object_index, e_multiplayer_team_designator team_designator);
extern void set_team_for_player(long player_index, e_multiplayer_team_designator team_designator);
extern void get_team_designator_color(e_multiplayer_team_designator team_designator, union rgb_color * color);
extern e_multiplayer_team_designator team_index_to_team_designator(e_multiplayer_team team_index);
extern bool megalogamengine_initialize_for_new_script(void);
extern long get_device_index_from_object_reference(class c_object_reference const * object_reference);
extern void execute_megalo_chud_message(struct s_simulation_event_megalo_chud_message_data const * message_data);

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_INTERNAL_H__

