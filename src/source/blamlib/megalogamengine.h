#pragma once
#ifndef __MEGALOGAMENGINE_H__
#define __MEGALOGAMENGINE_H__

/* ---------- headers */

#include "blamlib\megalogamengine_map_objects.h"
#include "blamlib\megalogamengine_statistics.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\megalogamengine\megalogamengine_actions.h"
#include "omaha\game\megalogamengine\megalogamengine_conditions.h"
#include "omaha\game\megalogamengine\megalogamengine_hud_widgets.h"
#include "omaha\game\megalogamengine\megalogamengine_trigger.h"
#include "omaha\game\megalogamengine\megalogamengine_variable_metadata.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

extern char const * const k_megalogamengine_directory;
extern char const * const k_megalogamengine_object_list_file_name;
extern char const * const k_megalogamengine_weapon_list_file_name;
extern char const * const k_megalogamengine_equipment_list_file_name;
extern char const * const k_megalogamengine_vehicle_list_file_name;
extern char const * const k_megalogamengine_grenade_list_file_name;
extern char const * const k_megalogamengine_weapon_set_list_file_name;
extern char const * const k_megalogamengine_vehicle_set_list_file_name;
extern char const * const k_megalogamengine_incident_list_file_name;
extern char const * const k_megalogamengine_loadout_list_file_name;
extern char const * const k_megalogamengine_loadout_palette_list_file_name;
extern char const * const k_megalogamengine_string_list_file_name;
extern char const * const k_megalogamengine_hud_widget_icon_list_file_name;

/* ---------- definitions */

class c_bitstream;

struct s_custom_game_engine_definition
{
    c_static_stack<c_trigger, 320> m_triggers;
    c_static_stack<c_condition, 512> m_conditions;
    c_static_stack<c_action, 1024> m_actions;
    c_static_stack<c_megalo_game_statistic, 4> m_statistics;
    s_variable_metadata<s_global_variable_traits> m_global_variables;
    s_variable_metadata<s_player_variable_traits> m_player_variables;
    s_variable_metadata<s_object_variable_traits> m_object_variables;
    s_variable_metadata<s_team_variable_traits> m_team_variables;
    c_static_stack<s_megalogamengine_widget_persistent_state, 4> m_widget_persistent_states;
    c_static_stack<c_object_filter, 16> m_object_filters;
    long m_initialization_trigger_index;
    long m_local_initialization_trigger_index;
    long m_host_migration_trigger_index;
    long m_double_migration_trigger_index;
    long m_object_death_event_trigger_index;
    long m_local_trigger_index;
    long m_pregame_trigger_index;
    c_big_flags_typed_no_init<long, 2048> m_object_types_used;

    void initialize(void);
    bool is_valid(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_H__
