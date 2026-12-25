#include "blamlib\megalogamengine.h"
#include "omaha\memory\bitstream.h"

#include <string.h>

char const * const k_megalogamengine_directory = "maps\\megalo";
char const * const k_megalogamengine_object_list_file_name = "objects.txt";
char const * const k_megalogamengine_weapon_list_file_name = "weapons.txt";
char const * const k_megalogamengine_equipment_list_file_name = "equipment.txt";
char const * const k_megalogamengine_vehicle_list_file_name = "vehicles.txt";
char const * const k_megalogamengine_grenade_list_file_name = "grenades.txt";
char const * const k_megalogamengine_weapon_set_list_file_name = "weapon_sets.txt";
char const * const k_megalogamengine_vehicle_set_list_file_name = "vehicle_sets.txt";
char const * const k_megalogamengine_incident_list_file_name = "incidents.txt";
char const * const k_megalogamengine_loadout_list_file_name = "loadouts.txt";
char const * const k_megalogamengine_loadout_palette_list_file_name = "loadout_palettes.txt";
char const * const k_megalogamengine_string_list_file_name = "strings.txt";
char const * const k_megalogamengine_hud_widget_icon_list_file_name = "hud_widget_icons.txt";

void s_custom_game_engine_definition::initialize(void)
{
    memset(this, 0, sizeof(*this));
    m_triggers.clear();
    m_actions.clear();
    m_conditions.clear();
    m_statistics.clear();
    m_global_variables.initialize();
    m_player_variables.initialize();
    m_object_variables.initialize();
    m_team_variables.initialize();
    m_widget_persistent_states.clear();
    m_initialization_trigger_index = NONE;
    m_local_initialization_trigger_index = NONE;
    m_host_migration_trigger_index = NONE;
    m_double_migration_trigger_index = NONE;
    m_object_death_event_trigger_index = NONE;
    m_local_trigger_index = NONE;
    m_pregame_trigger_index = NONE;
    m_object_types_used.clear();
    m_object_filters.clear();
}

bool s_custom_game_engine_definition::is_valid(void) const
{
    bool valid = true;
    valid = valid && m_conditions.count() >= 0 && m_conditions.count() <= 512;
    for (long index = 0; valid && index < m_conditions.count(); index++)
    {
        valid = m_conditions[index].is_valid(this);
    }
    valid = valid && m_actions.count() >= 0 && m_actions.count() <= 1024;
    for (long index = 0; valid && index < m_actions.count(); index++)
    {
        valid = m_actions[index].is_valid(this);
    }
    valid = valid && m_triggers.count() >= 0 && m_triggers.count() <= 320;
    for (long index = 0; valid && index < m_triggers.count(); index++)
    {
        valid = m_triggers[index].is_valid(this);
    }
    valid = valid && m_statistics.count() >= 0 && m_statistics.count() <= 4;
    for (long index = 0; valid && index < m_statistics.count(); index++)
    {
        valid = m_statistics.get(index)->is_valid();
    }
    valid = valid && m_global_variables.is_valid();
    valid = valid && m_player_variables.is_valid();
    valid = valid && m_object_variables.is_valid();
    valid = valid && m_team_variables.is_valid();
    valid = valid && m_widget_persistent_states.count() >= 0 && m_widget_persistent_states.count() <= 4;
    for (long index = 0; valid && index < m_widget_persistent_states.count(); index++)
    {
        valid = m_widget_persistent_states[index].is_valid();
    }
    valid = valid && (m_initialization_trigger_index == NONE || (m_initialization_trigger_index >= 0 && m_initialization_trigger_index < m_triggers.count()));
    valid = valid && (m_local_initialization_trigger_index == NONE || (m_local_initialization_trigger_index >= 0 && m_local_initialization_trigger_index < m_triggers.count()));
    valid = valid && (m_host_migration_trigger_index == NONE || (m_host_migration_trigger_index >= 0 && m_host_migration_trigger_index < m_triggers.count()));
    valid = valid && (m_double_migration_trigger_index == NONE || (m_double_migration_trigger_index >= 0 && m_double_migration_trigger_index < m_triggers.count()));
    valid = valid && (m_object_death_event_trigger_index == NONE || (m_object_death_event_trigger_index >= 0 && m_object_death_event_trigger_index < m_triggers.count()));
    valid = valid && (m_local_trigger_index == NONE || (m_local_trigger_index >= 0 && m_local_trigger_index < m_triggers.count()));
    valid = valid && (m_pregame_trigger_index == NONE || (m_pregame_trigger_index >= 0 && m_pregame_trigger_index < m_triggers.count()));
    valid = valid && m_object_filters.count() >= 0 && m_object_filters.count() <= 16;
    return valid;
}

void s_custom_game_engine_definition::encode(c_bitstream * packet) const
{
    packet->write_integer("condition-count", m_conditions.count(), 10);
    for (long index = 0; index < m_conditions.count(); index++)
    {
        m_conditions[index].encode(packet);
    }
    packet->write_integer("action-count", m_actions.count(), 11);
    for (long index = 0; index < m_actions.count(); index++)
    {
        m_actions[index].encode(packet);
    }
    packet->write_integer("trigger-count", m_triggers.count(), 9);
    for (long index = 0; index < m_triggers.count(); index++)
    {
        m_triggers[index].encode(packet);
    }
    packet->write_integer("game-statistic-count", m_statistics.count(), 3);
    for (long index = 0; index < m_statistics.count(); index++)
    {
        m_statistics[index].encode(packet);
    }
    m_global_variables.encode(packet);
    m_player_variables.encode(packet);
    m_object_variables.encode(packet);
    m_team_variables.encode(packet);
    packet->write_integer("hud-widget-count", m_widget_persistent_states.count(), 3);
    for (long index = 0; index < m_widget_persistent_states.count(); index++)
    {
        m_widget_persistent_states[index].encode(packet);
    }
    packet->write_index<320>("initialization-trigger-index", m_initialization_trigger_index);
    packet->write_index<320>("local-initialization-trigger-index", m_local_initialization_trigger_index);
    packet->write_index<320>("host-migration-trigger-index", m_host_migration_trigger_index);
    packet->write_index<320>("double-migration-trigger-index", m_double_migration_trigger_index);
    packet->write_index<320>("object-death-event-trigger-index", m_object_death_event_trigger_index);
    packet->write_index<320>("local-trigger-index", m_local_trigger_index);
    packet->write_index<320>("pregame-trigger-index", m_pregame_trigger_index);
    packet->write_big_flags("object-types-used", &m_object_types_used);
    packet->write_integer("object-filter-count", m_object_filters.count(), 5);
    for (long index = 0; index < m_object_filters.count(); index++)
    {
        m_object_filters[index].encode(packet);
    }
}

void s_custom_game_engine_definition::decode(c_bitstream * packet)
{
    long condition_count = packet->read_integer("condition-count", 10);
    for (long index = 0; index < condition_count; index++)
    {
        m_conditions.push();
        m_conditions.get_top()->decode(packet);
    }
    long action_count = packet->read_integer("action-count", 11);
    for (long index = 0; index < action_count; index++)
    {
        m_actions.push();
        m_actions.get_top()->decode(packet);
    }
    long trigger_item_count = packet->read_integer("trigger-count", 9);
    for (long index = 0; index < trigger_item_count; index++)
    {
        m_triggers.push();
        m_triggers.get_top()->decode(packet);
    }
    long statistic_count = packet->read_integer("game-statistic-count", 3);
    for (long index = 0; index < statistic_count; index++)
    {
        m_statistics.push();
        m_statistics.get_top()->decode(packet);
    }
    m_global_variables.decode(packet);
    m_player_variables.decode(packet);
    m_object_variables.decode(packet);
    m_team_variables.decode(packet);
    long hud_widget_count = packet->read_integer("hud-widget-count", 3);
    for (long index = 0; index < hud_widget_count; index++)
    {
        m_widget_persistent_states.push();
        m_widget_persistent_states.get_top()->decode(packet);
    }
    m_initialization_trigger_index = packet->read_index<320>("initialization-trigger-index");
    m_local_initialization_trigger_index = packet->read_index<320>("local-initialization-trigger-index");
    m_host_migration_trigger_index = packet->read_index<320>("host-migration-trigger-index");
    m_double_migration_trigger_index = packet->read_index<320>("double-migration-trigger-index");
    m_object_death_event_trigger_index = packet->read_index<320>("object-death-event-trigger-index");
    m_local_trigger_index = packet->read_index<320>("local-trigger-index");
    m_pregame_trigger_index = packet->read_index<320>("pregame-trigger-index");
    packet->read_big_flags("object-types-used", &m_object_types_used);
    long object_filter_count = packet->read_integer("object-filter-count", 5);
    for (long index = 0; index < object_filter_count; index++)
    {
        m_object_filters.push();
        m_object_filters.get_top()->decode(packet);
    }
}

bool s_megalogamengine_widget_persistent_state::is_valid(void) const
{
    return m_position.in_range();
}

void s_megalogamengine_widget_persistent_state::encode(c_bitstream * packet) const
{
    packet->write_enum("position", m_position);
}

void s_megalogamengine_widget_persistent_state::decode(c_bitstream * packet)
{
    packet->read_enum("position", &m_position);
}

template<typename t_traits>
void s_variable_metadata<t_traits>::initialize(void)
{
    m_numeric_variables.clear();
    m_timer_variables.clear();
    m_team_variables.clear();
    m_player_variable_count = 0;
    m_object_variable_count = 0;
    m_numeric_variable_network_states.set_all(_megalo_variable_network_state_0);
    m_player_variable_network_states.set_all(_megalo_variable_network_state_0);
    m_object_variable_network_states.set_all(_megalo_variable_network_state_0);
    m_team_variable_network_states.set_all(_megalo_variable_network_state_0);
}

template<typename t_traits>
bool s_variable_metadata<t_traits>::is_valid(void) const
{
    bool valid = true;
    for (long index = 0; valid && index < m_team_variables.count(); index++)
    {
        valid = m_team_variables[index].in_range();
    }
    valid = valid && m_player_variable_count >= 0 && m_player_variable_count <= t_traits::k_maximum_player_variables;
    valid = valid && m_object_variable_count >= 0 && m_object_variable_count <= t_traits::k_maximum_object_variables;
    return valid;
}

template<typename t_traits>
void s_variable_metadata<t_traits>::encode(c_bitstream * packet) const
{
    packet->write_integer("numeric-variable-count", m_numeric_variables.count(), BITSTREAM_BIT_COUNT_FOR_MAX(t_traits::k_maximum_numeric_variables + 1));
    for (long index = 0; index < m_numeric_variables.count(); index++)
    {
        m_numeric_variables[index].encode(packet);
        packet->write_enum("numeric-variable-network-state", m_numeric_variable_network_states[index]);
    }
    packet->write_integer("timer-count", m_timer_variables.count(), BITSTREAM_BIT_COUNT_FOR_MAX(t_traits::k_maximum_timer_variables + 1));
    for (long index = 0; index < m_timer_variables.count(); index++)
    {
        m_timer_variables[index].encode(packet);
    }
    packet->write_integer("team-variable-count", m_team_variables.count(), BITSTREAM_BIT_COUNT_FOR_MAX(t_traits::k_maximum_team_variables + 1));
    for (long index = 0; index < m_team_variables.count(); index++)
    {
        packet->write_enum("team-variable-value", m_team_variables[index]);
        packet->write_enum("team-variable-network-state", m_team_variable_network_states[index]);
    }
    packet->write_integer("player-variable-count", m_player_variable_count, BITSTREAM_BIT_COUNT_FOR_MAX(t_traits::k_maximum_player_variables + 1));
    for (long index = 0; index < m_player_variable_count; index++)
    {
        packet->write_enum("player-variable-network-state", m_player_variable_network_states[index]);
    }
    packet->write_integer("object-variable-count", m_object_variable_count, BITSTREAM_BIT_COUNT_FOR_MAX(t_traits::k_maximum_object_variables + 1));
    for (long index = 0; index < m_object_variable_count; index++)
    {
        packet->write_enum("object-variable-network-state", m_object_variable_network_states[index]);
    }
}

template<typename t_traits>
void s_variable_metadata<t_traits>::decode(c_bitstream * packet)
{
    long numeric_variable_count = packet->read_integer("numeric-variable-count", BITSTREAM_BIT_COUNT_FOR_MAX(t_traits::k_maximum_numeric_variables + 1));
    for (long index = 0; index < numeric_variable_count; index++)
    {
        m_numeric_variables.push();
        m_numeric_variables.get_top()->decode(packet);
        packet->read_enum("numeric-variable-network-state", &m_numeric_variable_network_states[index]);
    }
    long timer_variable_count = packet->read_integer("timer-count", BITSTREAM_BIT_COUNT_FOR_MAX(t_traits::k_maximum_timer_variables + 1));
    for (long index = 0; index < timer_variable_count; index++)
    {
        m_timer_variables.push();
        m_timer_variables.get_top()->decode(packet);
    }
    long team_variable_count = packet->read_integer("team-variable-count", BITSTREAM_BIT_COUNT_FOR_MAX(t_traits::k_maximum_team_variables + 1));
    for (long index = 0; index < team_variable_count; index++)
    {
        m_team_variables.push();
        packet->read_enum("team-variable-value", m_team_variables.get_top());
        packet->read_enum("team-variable-network-state", &m_team_variable_network_states[index]);
    }
    m_player_variable_count = packet->read_integer("player-variable-count", BITSTREAM_BIT_COUNT_FOR_MAX(t_traits::k_maximum_player_variables + 1));
    for (long index = 0; index < m_player_variable_count; index++)
    {
        packet->read_enum("player-variable-network-state", &m_player_variable_network_states[index]);
    }
    m_object_variable_count = packet->read_integer("object-variable-count", BITSTREAM_BIT_COUNT_FOR_MAX(t_traits::k_maximum_object_variables + 1));
    for (long index = 0; index < m_object_variable_count; index++)
    {
        packet->read_enum("object-variable-network-state", &m_object_variable_network_states[index]);
    }
}

template struct s_variable_metadata<s_global_variable_traits>;
template struct s_variable_metadata<s_player_variable_traits>;
template struct s_variable_metadata<s_object_variable_traits>;
template struct s_variable_metadata<s_team_variable_traits>;
