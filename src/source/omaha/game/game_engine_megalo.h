#pragma once
#ifndef __GAME_ENGINE_MEGALO_H__
#define __GAME_ENGINE_MEGALO_H__

/* ---------- headers */

#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\main\console.h"

/* ---------- constants */

enum e_game_engine_restoration_type
{
    _game_engine_restoration_type_none = 0,
    _game_engine_restoration_type_from_snapshot = 1
};

/* ---------- definitions */

class c_object_filter;
class c_player_filter;
class c_game_engine_custom_variant;
struct s_custom_game_engine_definition;
struct s_custom_game_engine_globals;
struct s_megalogamengine_navpoint_state;
union rgb_color;

class c_custom_game_engine :
    public c_game_engine
{
public:
    virtual e_game_engine_type get_type(void) const
    {
        return _game_engine_type_custom;
    }
    virtual void get_hud_interface_state(long player_index, game_engine_interface_state * interface_state) const;
    virtual bool initialize_for_new_map(void) const;
    virtual void dispose_from_old_map(void) const;
    virtual void initialize_for_new_round(void) const;
    virtual bool validate_team_designator_for_new_map(e_multiplayer_team_designator team_designator) const
    {
        return true;
    }
    virtual void build_valid_team_mapping(c_multiplayer_team_designator_flags * out_valid_team_designators, c_multiplayer_team_flags * out_valid_teams, c_multiplayer_team_designator_flags * out_active_team_designators, s_multiplayer_team_designator_mapping * out_team_index_to_team_designator_mapping) const;
    virtual void player_added(long player_index) const;
    virtual void player_changed_indices(long player_old_index, long player_new_index) const;
    virtual void render_debug(long player_index) const;
    virtual void submit_navpoints(e_output_user_index user_index, long named_player_index) const;
    virtual bool build_player_navpoint(e_output_user_index user_index, long target_player_index, long named_player_index, bool name_only, c_chud_navpoint * navpoint) const;
    virtual bool should_draw_navpoint(e_output_user_index user_index, long target_player_index) const;
    virtual void update(void) const;
    virtual void apply_game_engine_traits_for_player(long player_index, c_player_traits * traits) const;
    virtual bool coop_spawning_enabled(long player_index) const;
    virtual bool allow_weapon_pickup(long player_index, long weapon_index) const;
    virtual bool should_auto_pickup_weapon(long player_index, long weapon_index) const;
    virtual bool does_weapon_have_pickup_priority(long weapon_index) const;
    virtual bool requires_scenario_object(long object_definition_index, e_object_type object_type, long scenario_object_index, s_scenario_object const * scenario_object, s_scenario_multiplayer_object_properties const * multiplayer_properties) const;
    virtual bool requires_unplaced_object(s_object_placement_data const * placement_data) const;
    virtual void handle_new_multiplayer_object(long object_index) const;
    virtual void handle_deleted_object(long object_index) const;
    virtual void multiplayer_object_before_team_change(long object_index, e_multiplayer_team_designator team_designator) const;
    virtual void multiplayer_object_after_team_change(long object_index, e_multiplayer_team_designator team_designator) const;
    virtual e_multiplayer_team_designator get_player_team_designator(long player_index) const;
    virtual bool player_is_enemy(long player_index, long other_player_index) const;
    virtual bool team_is_enemy(e_multiplayer_team our_team, e_multiplayer_team other_team) const;
    virtual void player_damaged_player(long killing_player_index, long killing_object_index, long dead_player_index, bool friendly_fire) const;
    virtual void player_assisted_with_kill(long assisting_player_index, long dead_player_index) const;
    virtual void handle_incident_begin(void) const;
    virtual void handle_incident(long incident_index, long cause_player_index, long effect_player_index, s_damage_reporting_info const & damage_reporting_info) const;
    virtual void handle_incident_end(void) const;
    virtual void object_killed(long dead_object_index, long killing_object_index, long killing_player_index, c_game_team const & killing_team, s_damage_reporting_info const & damage_reporting_info) const;
    virtual e_simulation_entity_type get_simulation_entity_type(void) const;
    virtual void detach_from_simulation(void) const;
    virtual void promote_to_simulation_authority(c_bitstream * snapshot, e_game_engine_restoration_type restoration_type) const;
    virtual void build_snapshot_state(c_bitstream * snapshot) const;
    virtual void notify_authority_that_client_reset_game_engine_state(void) const;
    virtual void build_simulation_baseline(long state_data_size, void * state_data) const;
    virtual void build_simulation_update(c_flags<long, unsigned __int64, 64> * update_mask, long state_data_size, void * state_data) const;
    virtual bool apply_simulation_update(c_flags<long, unsigned __int64, 64> update_mask, long state_data_size, void const * state_data) const;
    virtual void build_player_baseline(long state_data_size, void * state_data) const;
    virtual void build_player_update(short player_absolute_index, c_flags<long, unsigned __int64, 64> * update_mask, long state_data_size, void * state_data) const;
    virtual bool apply_player_update(short player_absolute_index, c_flags<long, unsigned __int64, 64> update_mask, long state_data_size, void const * state_data) const;
    virtual void submit_hud_widgets(void) const;

    void refresh_object_attachment_to_filter_lists(long object_index) const;

protected:
    virtual void execute_triggers(void) const;
    void restore_from_snapshot_state(c_bitstream * snapshot, e_game_engine_restoration_type restoration_type) const;
};

struct s_status_line_printer
{
    s_status_line_printer(rgb_color const * color, bool left_justify) :
        m_color(color),
        m_left_justify(left_justify)
    {
    }

    void print_line(char const * format, ...);

    rgb_color const * m_color;
    bool m_left_justify;
};

/* ---------- prototypes */

extern s_custom_game_engine_globals * get_custom_game_engine_globals(void);
extern s_custom_game_engine_definition const * get_custom_game_engine_definition(void);
extern c_game_engine_custom_variant const * get_custom_game_engine_variant(void);
extern void enable_persistent_respawn_equipment(bool enable);

/* ---------- globals */

extern c_game_engine * custom_engine;
extern bool megalo_debug;
extern bool megalo_debug_filter_lists;

/* ---------- public code */

#endif // __GAME_ENGINE_MEGALO_H__
