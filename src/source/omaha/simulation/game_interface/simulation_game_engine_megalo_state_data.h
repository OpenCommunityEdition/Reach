#ifndef __SIMULATION_GAME_ENGINE_MEGALO_STATE_DATA_H__
#define __SIMULATION_GAME_ENGINE_MEGALO_STATE_DATA_H__
#pragma once

/* ---------- headers */

#include "blamlib\megalogamengine_boundary_state.h"
#include "blamlib\megalogamengine_navpoint_state.h"
#include "blamlib\megalogamengine_player_objective_data.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "networkinglib\simulation_game_object_index_state_data.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\megalogamengine\megalogamengine_hud_widgets.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\megalogamengine\megalogamengine_variable_values.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\multiplayer_game_objects_boundary.h"
#include "omaha\simulation\game_interface\simulation_game_engine_globals.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_custom_game_engine_definition;
struct s_simulation_view_telemetry_data;

template<typename t_traits>
struct s_variable_value_state_data
{
    void build_simulation_baseline(s_variable_metadata<t_traits> const * metadata);
    void prepare_state_data_for_gameworld(void);
    void rotate_entity_indices(void);
    bool update_possible(s_variable_metadata<t_traits> const * metadata, s_simulation_view_telemetry_data const * telemetry_data, bool use_entity_index, e_megalo_variable_network_state network_state) const;
    void encode(c_bitstream * packet, s_variable_metadata<t_traits> const * metadata, bool use_entity_index, e_megalo_variable_network_state network_state) const;
    void decode(c_bitstream * packet, s_variable_metadata<t_traits> const * metadata, bool use_entity_index, e_megalo_variable_network_state network_state);

    s_static_array<c_simulation_object_index_state_data, t_traits::k_maximum_object_variables> m_object_variables;
    s_static_array<c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver>, t_traits::k_maximum_team_variables> m_team_variables;
    s_static_array<short, t_traits::k_maximum_numeric_variables> m_numeric_variables;
    s_static_array<char, t_traits::k_maximum_player_variables> m_player_variables;
    s_static_array<s_game_engine_timer_state_data, t_traits::k_maximum_timer_variables> m_timer_variables;
    unsigned char m_trailing_data[0x08];
};

struct s_megalogamengine_respawn_state_data
{
    void build_simulation_baseline(void);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    bool m_coop_spawning_enabled;
};

struct s_megalo_player_variable_state_data
{
    void build_simulation_baseline(s_custom_game_engine_definition const * definition);
    void prepare_state_data_for_gameworld(void);
    void rotate_entity_indices(void);
    bool update_possible(s_simulation_view_telemetry_data const * telemetry_data, bool use_entity_index, e_megalo_variable_network_state network_state) const;
    void encode(c_bitstream * packet, bool use_entity_index, e_megalo_variable_network_state network_state) const;
    void decode(c_bitstream * packet, bool use_entity_index, e_megalo_variable_network_state network_state);

    s_variable_value_state_data<s_player_variable_traits> m_variables;
};

struct s_megalogamengine_player_navpoint_and_boundary_state_data
{
    void build_simulation_baseline(s_custom_game_engine_definition const * definition);
    void prepare_state_data_for_gameworld(void);
    void rotate_entity_indices(void);
    bool update_possible(s_simulation_view_telemetry_data const * telemetry_data, bool use_entity_index) const;
    void encode(c_bitstream * packet, bool use_entity_index) const;
    void decode(c_bitstream * packet, bool use_entity_index);

    s_megalogamengine_navpoint_state m_navpoint; // 0x0
    s_multiplayer_object_boundary m_boundary; // 0x18
    s_megalo_object_boundary_state m_boundary_state; // 0x2C
};

struct s_megalogamengine_player_objective_state_data
{
    void build_simulation_baseline(s_custom_game_engine_definition const * definition);
    void prepare_state_data_for_gameworld(void);
    void rotate_entity_indices(void);
    bool update_possible(s_simulation_view_telemetry_data const * telemetry_data, bool use_entity_index) const;
    void encode(c_bitstream * packet, bool use_entity_index) const;
    void decode(c_bitstream * packet, bool use_entity_index);

    s_player_objective_data m_objective;
};

struct s_megalogamengine_player_misc_state_data
{
    void build_simulation_baseline(s_custom_game_engine_definition const * definition);
    void prepare_state_data_for_gameworld(void);
    void rotate_entity_indices(void);
    bool update_possible(s_simulation_view_telemetry_data const * telemetry_data, bool use_entity_index) const;
    void encode(c_bitstream * packet, bool use_entity_index) const;
    void decode(c_bitstream * packet, bool use_entity_index);

    c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> m_team_designator; // 0x0
    c_flags<e_player_purchase_mode, unsigned char, k_player_purchase_mode_count> m_purchase_modes; // 0x1
    c_enum<e_requisition_palette_type, unsigned char, _requisition_palette_type_0, k_requisition_palette_type_count> m_requisition_palette; // 0x2
    s_megalogamengine_respawn_state_data m_respawn; // 0x3
};

struct s_megalogamengine_team_state_data
{
    void build_simulation_baseline(s_custom_game_engine_definition const * definition);
    void prepare_state_data_for_gameworld(void);
    void rotate_entity_indices(void);
    bool low_priority_variable_update_possible(s_simulation_view_telemetry_data const * telemetry_data, bool use_entity_index) const;
    bool high_priority_variable_update_possible(s_simulation_view_telemetry_data const * telemetry_data, bool use_entity_index) const;

    s_variable_value_state_data<s_team_variable_traits> m_variables; // 0x0
    s_megalogamengine_respawn_state_data m_respawn; // 0x60
};

struct s_custom_engine_state_data
{
    void build_simulation_baseline(s_custom_game_engine_definition const * definition);
    void prepare_state_data_for_gameworld(void);
    void rotate_entity_indices(void);

    s_game_engine_state_data m_global_state; // 0x0
    s_variable_value_state_data<s_global_variable_traits> m_variables; // 0x2C
    s_static_array<c_megalogamengine_widget, 4> m_widgets; // 0xFC
};

struct s_simulation_event_megalo_chud_message_data
{
    bool combine(s_simulation_event_megalo_chud_message_data const * other);

    c_flags_no_init<long, unsigned long, 16> player_mask; // 0x0
    c_resolved_dynamic_string message; // 0x4
    long sound_index; // 0x18
    bool immediate; // 0x1C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ENGINE_MEGALO_STATE_DATA_H__

