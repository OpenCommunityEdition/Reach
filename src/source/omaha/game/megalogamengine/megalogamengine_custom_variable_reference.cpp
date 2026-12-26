#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_custom_variable_reference.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_custom_variable_reference.h"
#include "blamlib\megalogamengine.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "networkinglib\simulation_game_action_megalo.h"
#include "omaha\game\game.h"
#include "omaha\game\game_currency.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_statborg.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\megalogamengine\megalogamengine_object_data.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\objects\objects.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long c_custom_variable_reference::evaluate(void) const
{
    long value = 0;
    switch (m_type)
    {
    case _custom_variable_type_immediate:
        value = m_immediate_value;
        break;
    case _custom_variable_type_player_variable:
        {
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                value = get_custom_game_engine_globals()->get_player_data(player_index)->m_variables.m_numeric_variables[m_variable_index];
            }
        }
        break;
    case _custom_variable_type_object_variable:
        {
            long object_index = m_explicit_object.get_object_index();
            s_megalo_object_datum * megalo_object = megalo_object_datum_get(object_index, false);
            if (megalo_object)
            {
                value = megalo_object->m_variables.m_numeric_variables[m_variable_index];
            }
            else if (object_index != NONE)
            {
                value = get_custom_game_engine_variant()->get_game_engine()->m_object_variables.m_numeric_variables[m_variable_index].evaluate();
            }
        }
        break;
    case _custom_variable_type_team_variable:
        {
            e_multiplayer_team_designator team_designator = m_explicit_team.get_team_designator();
            if (team_designator != _multiplayer_team_designator_none)
            {
                value = get_custom_game_engine_globals()->get_team_data(team_designator)->m_variables.m_numeric_variables[m_variable_index];
            }
        }
        break;
    case _custom_variable_type_global_variable:
        value = get_custom_game_engine_globals()->m_global_variables.m_numeric_variables[m_variable_index];
        break;
    case _custom_variable_type_user_defined_option:
        value = get_custom_game_engine_variant()->get_user_defined_option_value(m_variable_index);
        break;
    case _custom_variable_type_object_spawn_order:
        {
            long object_index = m_explicit_object.get_object_index();
            s_multiplayer_object_properties const * multiplayer_properties = object_try_and_get_multiplayer(object_index);
            if (multiplayer_properties)
            {
                value = multiplayer_properties->spawn_order;
            }
        }
        break;
    case _custom_variable_type_team_score:
        {
            e_multiplayer_team_designator team_designator = m_explicit_team.get_team_designator();
            e_multiplayer_team team_index = game_engine_team_designator_to_team_index(team_designator);
            if (team_index != _multiplayer_team_none)
            {
                value = game_engine_get_team_score(team_index);
            }
        }
        break;
    case _custom_variable_type_player_score:
        {
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                value = game_engine_get_player_score(player_index);
            }
        }
        break;
    case _custom_variable_type_player_money:
        {
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                value = game_currency_get_player_balance(player_index);
            }
        }
        break;
    case _custom_variable_type_player_rating:
        {
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                c_game_results const * results = game_results_get_current_results();
                value = game_engine_get_player_rating(player_index, results, false);
            }
        }
        break;
    case _custom_variable_type_player_statistic:
        {
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
                e_game_results_statistic statistic_index = static_cast<e_game_results_statistic>(_game_results_statistic_custom_first + m_variable_index);
                assert_tag_debug_untracked_jul_11_2011(167, statistic_index>=_game_results_statistic_custom_first && statistic_index<=_game_results_statistic_custom_last);
                value = game_results_statistic_get_current(absolute_player_index, _multiplayer_team_none, statistic_index);
            }
        }
        break;
    case _custom_variable_type_team_statistic:
        {
            e_multiplayer_team team_index = game_engine_team_designator_to_team_index(m_explicit_team.get_team_designator());
            if (team_index != NONE)
            {
                e_game_results_statistic statistic_index = static_cast<e_game_results_statistic>(_game_results_statistic_custom_first + m_variable_index);
                assert_tag_debug_untracked_jul_11_2011(181, statistic_index>=_game_results_statistic_custom_first && statistic_index<=_game_results_statistic_custom_last);
                value = game_results_statistic_get_current(NONE, team_index, statistic_index);
            }
        }
        break;
    case _custom_variable_type_round_index:
        value = game_engine_get_round();
        break;
    case _custom_variable_type_symmetric_gametype:
    case _custom_variable_type_symmetric_gametype_writeable:
        value = get_custom_game_engine_variant()->get_rules_are_symmetric();
        break;
    case _custom_variable_type_score_to_win_round:
        value = get_custom_game_engine_variant()->get_score_to_win_round();
        break;
    case _custom_variable_type_fire_teams_enabled:
        value = get_custom_game_engine_variant()->fire_teams_enabled();
        break;
    case _custom_variable_type_teams_enabled:
        value = get_custom_game_engine_variant()->get_miscellaneous_options()->get_teams_enabled();
        break;
    case _custom_variable_type_perfection_enabled:
        value = get_custom_game_engine_variant()->get_miscellaneous_options()->get_perfection_enabled();
        break;
    case _custom_variable_type_round_time_limit:
        value = get_custom_game_engine_variant()->get_miscellaneous_options()->get_round_time_limit_seconds();
        break;
    case _custom_variable_type_round_limit:
        value = get_custom_game_engine_variant()->get_miscellaneous_options()->get_round_limit();
        break;
    case _custom_variable_type_early_victory_win_count:
        value = get_custom_game_engine_variant()->get_miscellaneous_options()->get_early_victory_win_count();
        break;
    case _custom_variable_type_sudden_death_time_limit:
        value = get_custom_game_engine_variant()->get_miscellaneous_options()->get_sudden_death_time_limit_option()->get_value();
        break;
    case _custom_variable_type_grace_period_time_limit:
        value = get_custom_game_engine_variant()->get_miscellaneous_options()->get_grace_period_time_limit_option()->get_value();
        break;
    case _custom_variable_type_lives_per_round:
        value = get_custom_game_engine_variant()->get_respawn_options()->get_lives_per_round();
        break;
    case _custom_variable_type_team_lives_per_round:
        value = get_custom_game_engine_variant()->get_respawn_options()->get_team_lives_per_round();
        break;
    case _custom_variable_type_respawn_time:
        value = get_custom_game_engine_variant()->get_respawn_options()->get_respawn_time_seconds_setting();
        break;
    case _custom_variable_type_suicide_penalty:
        value = get_custom_game_engine_variant()->get_respawn_options()->get_suicide_penalty_seconds();
        break;
    case _custom_variable_type_betrayal_penalty:
        value = get_custom_game_engine_variant()->get_respawn_options()->get_betrayal_penalty_seconds();
        break;
    case _custom_variable_type_respawn_growth:
        value = get_custom_game_engine_variant()->get_respawn_options()->get_respawn_growth_seconds();
        break;
    case _custom_variable_type_initial_loadout_selection_time:
        value = get_custom_game_engine_variant()->get_respawn_options()->get_initial_loadout_selection_time_seconds();
        break;
    case _custom_variable_type_respawn_player_traits_duration:
        value = get_custom_game_engine_variant()->get_respawn_options()->get_respawn_player_traits_duration_seconds();
        break;
    case _custom_variable_type_friendly_fire_enabled:
        value = get_custom_game_engine_variant()->get_social_options()->get_friendly_fire_enabled();
        break;
    case _custom_variable_type_betrayal_booting_enabled:
        value = get_custom_game_engine_variant()->get_social_options()->get_betrayal_booting_enabled();
        break;
    case _custom_variable_type_enemy_voice_enabled:
        value = get_custom_game_engine_variant()->get_social_options()->get_enemy_voice_enabled();
        break;
    case _custom_variable_type_open_channel_voice_enabled:
        value = get_custom_game_engine_variant()->get_social_options()->get_open_channel_voice_enabled();
        break;
    case _custom_variable_type_dead_player_voice_enabled:
        value = get_custom_game_engine_variant()->get_social_options()->get_dead_player_voice_enabled();
        break;
    case _custom_variable_type_grenades_on_map_enabled:
        value = get_custom_game_engine_variant()->get_map_override_options()->get_grenades_on_map_enabled();
        break;
    case _custom_variable_type_indestructible_vehicles_enabled:
        value = get_custom_game_engine_variant()->get_map_override_options()->get_indestructible_vehicles_enabled();
        break;
    case _custom_variable_type_red_powerup_duration:
        value = get_custom_game_engine_variant()->get_map_override_options()->get_red_powerup_duration_seconds();
        break;
    case _custom_variable_type_blue_powerup_duration:
        value = get_custom_game_engine_variant()->get_map_override_options()->get_blue_powerup_duration_seconds();
        break;
    case _custom_variable_type_yellow_powerup_duration:
        value = get_custom_game_engine_variant()->get_map_override_options()->get_yellow_powerup_duration_seconds();
        break;
    case _custom_variable_type_object_death_damage_type:
        value = get_custom_game_engine_globals()->m_object_death_info.m_damage_reporting_type;
        break;
    }
    return value;
}

void c_custom_variable_reference::set_value(long value) const
{
    assert_tag_debug_untracked_jul_11_2011(324, is_writeable());
    assert_tag_debug_untracked_jul_11_2011(325, game_is_authoritative() || !is_networked(get_custom_game_engine_definition()));
    switch (m_type)
    {
    case _custom_variable_type_player_variable:
        {
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                get_custom_game_engine_globals()->get_player_data(player_index)->m_variables.m_numeric_variables[m_variable_index] = static_cast<short>(value);
                simulation_update_game_engine_player_megalo_variable(player_index, _variable_type_numeric, m_variable_index);
            }
        }
        break;
    case _custom_variable_type_object_variable:
        {
            long object_index = m_explicit_object.get_object_index();
            s_megalo_object_datum * megalo_object = megalo_object_datum_get(object_index, true);
            if (megalo_object)
            {
                megalo_object->m_variables.m_numeric_variables[m_variable_index] = static_cast<short>(value);
                simulation_update_object_megalo_variable(object_index, megalo_object, _variable_type_numeric, m_variable_index);
            }
        }
        break;
    case _custom_variable_type_team_variable:
        {
            e_multiplayer_team_designator team_designator = m_explicit_team.get_team_designator();
            if (team_designator != _multiplayer_team_designator_none)
            {
                get_custom_game_engine_globals()->get_team_data(team_designator)->m_variables.m_numeric_variables[m_variable_index] = static_cast<short>(value);
                simulation_update_team_megalo_variable(team_designator, _variable_type_numeric, m_variable_index);
            }
        }
        break;
    case _custom_variable_type_global_variable:
        get_custom_game_engine_globals()->m_global_variables.m_numeric_variables[m_variable_index] = static_cast<short>(value);
        simulation_update_global_megalo_variable(_variable_type_numeric, m_variable_index);
        break;
    case _custom_variable_type_player_score:
        if (game_engine_in_round())
        {
            c_game_statborg * statborg = game_engine_get_statborg();
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                long current_score = statborg->get_player_stat(player_index, _statborg_entry_round_score);
                game_engine_adjust_player_score(player_index, value - current_score);
            }
        }
        break;
    case _custom_variable_type_team_score:
        if (game_engine_in_round())
        {
            c_game_statborg * statborg = game_engine_get_statborg();
            e_multiplayer_team team_index = game_engine_team_designator_to_team_index(m_explicit_team.get_team_designator());
            if (team_index != NONE)
            {
                long current_score = statborg->get_team_stat(team_index, _statborg_entry_round_score);
                statborg->adjust_team_stat(team_index, _statborg_entry_round_score, static_cast<short>(value - current_score), 6);
            }
        }
        break;
    case _custom_variable_type_player_money:
        {
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                long balance = game_currency_get_player_balance(player_index);
                long adjustment = value - balance;
                game_currency_issue_player_adjustment_direct(player_index, adjustment, _game_currency_award_policy_0);
            }
        }
        break;
    case _custom_variable_type_player_statistic:
        {
            long player_index = m_explicit_player.get_player_index();
            if (player_index != NONE)
            {
                long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
                e_game_results_statistic statistic_index = static_cast<e_game_results_statistic>(_game_results_statistic_custom_first + m_variable_index);
                assert_tag_debug_untracked_jul_11_2011(427, statistic_index>=_game_results_statistic_custom_first && statistic_index<=_game_results_statistic_custom_last);
                game_results_statistic_set(absolute_player_index, _multiplayer_team_none, statistic_index, value);
            }
        }
        break;
    case _custom_variable_type_team_statistic:
        {
            e_multiplayer_team team_index = game_engine_team_designator_to_team_index(m_explicit_team.get_team_designator());
            if (team_index != NONE)
            {
                e_game_results_statistic statistic_index = static_cast<e_game_results_statistic>(_game_results_statistic_custom_first + m_variable_index);
                assert_tag_debug_untracked_jul_11_2011(441, statistic_index>=_game_results_statistic_custom_first && statistic_index<=_game_results_statistic_custom_last);
                game_results_statistic_set(NONE, team_index, statistic_index, value);
            }
        }
        break;
    case _custom_variable_type_symmetric_gametype_writeable:
        generate_event(_event_error, "Setting symmetry to %csymmetric.", value ? ' ' : 'a');
        get_custom_game_engine_globals()->symmetric = value != 0;
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(454, "unreachable");
        break;
    }
}

void c_custom_variable_reference::print_to(c_static_string<256> * string) const
{
    switch (m_type)
    {
    case _custom_variable_type_immediate:
        string->print("immediate: %i", evaluate());
        break;
    case _custom_variable_type_team_variable:
        string->print("team[%i].variable[%i]: %i", m_explicit_team.get_team_designator(), m_variable_index, evaluate());
        break;
    case _custom_variable_type_player_variable:
        string->print("player[0x%08X].variable[%i]: %i", m_explicit_player.get_player_index(), m_variable_index, evaluate());
        break;
    case _custom_variable_type_object_variable:
        string->print("object[0x%08X (%s)].variable[%i]: %i", m_explicit_object.get_object_index(), object_describe(m_explicit_object.get_object_index()), m_variable_index, evaluate());
        // no break in the retail build: the global variable text replaces the object text
    case _custom_variable_type_global_variable:
        string->print("global_variable[%i]: %i", m_variable_index, evaluate());
        break;
    case _custom_variable_type_user_defined_option:
        string->print("user_option[%i]: %i", m_variable_index, evaluate());
        break;
    case _custom_variable_type_object_spawn_order:
        string->print("object[0x%08X (%s)].spawn_order: %i", m_explicit_object.get_object_index(), object_describe(m_explicit_object.get_object_index()), evaluate());
        break;
    case _custom_variable_type_player_money:
        string->print("player[0x%08X].money: %i", m_explicit_player.get_player_index(), evaluate());
        break;
    case _custom_variable_type_player_rating:
        string->print("player[0x%08X].rating: %i", m_explicit_player.get_player_index(), evaluate());
        break;
    case _custom_variable_type_object_death_damage_type:
        string->print("object_death.damage_type: %i", evaluate());
        break;
    case _custom_variable_type_player_statistic:
        string->print("player[0x%08X].statistic[%i]: %i", m_explicit_player.get_player_index(), m_variable_index, evaluate());
        break;
    case _custom_variable_type_team_statistic:
        string->print("team[%i].statistic[%i]: %i", m_explicit_team.get_team_designator(), m_variable_index, evaluate());
        break;
    case _custom_variable_type_round_index:
        string->print("round_index: %i", evaluate());
        break;
    case _custom_variable_type_symmetric_gametype:
    case _custom_variable_type_symmetric_gametype_writeable:
        string->print("symmetric_gametype: %i", evaluate());
        break;
    }
}

bool c_custom_variable_reference::resolve_references(void)
{
    long immediate_value = evaluate();
    bool changed = m_type != _custom_variable_type_immediate;
    m_type = _custom_variable_type_immediate;
    m_immediate_value = static_cast<short>(immediate_value);
    return changed;
}

bool c_custom_variable_reference::is_writeable(void) const
{
    bool writeable;
    switch (m_type)
    {
    case _custom_variable_type_player_variable:
    case _custom_variable_type_object_variable:
    case _custom_variable_type_team_variable:
    case _custom_variable_type_global_variable:
    case _custom_variable_type_team_score:
    case _custom_variable_type_player_score:
    case _custom_variable_type_player_money:
    case _custom_variable_type_player_statistic:
    case _custom_variable_type_team_statistic:
    case _custom_variable_type_symmetric_gametype_writeable:
        writeable = true;
        break;
    default:
        writeable = false;
        break;
    }
    return writeable;
}

bool c_custom_variable_reference::is_networked(s_custom_game_engine_definition const * definition) const
{
    bool networked = false;
    switch (m_type)
    {
    case _custom_variable_type_immediate:
        networked = false;
        break;
    case _custom_variable_type_player_variable:
        networked = definition->m_player_variables.get_variable_network_state(_variable_type_numeric, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _custom_variable_type_object_variable:
        networked = definition->m_object_variables.get_variable_network_state(_variable_type_numeric, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _custom_variable_type_team_variable:
        networked = definition->m_team_variables.get_variable_network_state(_variable_type_numeric, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _custom_variable_type_global_variable:
        networked = definition->m_global_variables.get_variable_network_state(_variable_type_numeric, m_variable_index) != _megalo_variable_network_state_0;
        break;
    case _custom_variable_type_user_defined_option:
    case _custom_variable_type_object_spawn_order:
    case _custom_variable_type_team_score:
    case _custom_variable_type_player_score:
    case _custom_variable_type_player_money:
    case _custom_variable_type_player_rating:
        networked = true;
        break;
    case _custom_variable_type_player_statistic:
    case _custom_variable_type_team_statistic:
        networked = true;
        break;
    case _custom_variable_type_object_death_damage_type:
        networked = false;
        break;
    case _custom_variable_type_round_index:
        networked = true;
        break;
    case _custom_variable_type_symmetric_gametype:
    case _custom_variable_type_symmetric_gametype_writeable:
        networked = false;
        break;
    }
    if (IN_RANGE_INCLUSIVE(m_type, _custom_variable_type_first_game_option, _custom_variable_type_last_game_option))
    {
        networked = true;
    }
    return networked;
}

void c_custom_variable_reference::initialize_from_global_variable(long variable_index)
{
    m_type = _custom_variable_type_global_variable;
    m_immediate_value = 0;
    m_variable_index = static_cast<unsigned char>(variable_index);
}

bool c_custom_variable_reference::operator==(c_custom_variable_reference const & other) const
{
    bool equal = m_type == other.m_type;
    if (equal)
    {
        switch (m_type)
        {
        case _custom_variable_type_immediate:
            equal = m_immediate_value == other.m_immediate_value;
            break;
        case _custom_variable_type_team_variable:
            equal = m_explicit_team == other.m_explicit_team && m_variable_index == other.m_variable_index;
            break;
        case _custom_variable_type_player_variable:
            equal = m_explicit_player == other.m_explicit_player && m_variable_index == other.m_variable_index;
            break;
        case _custom_variable_type_object_variable:
            equal = m_explicit_object == other.m_explicit_object && m_variable_index == other.m_variable_index;
            break;
        case _custom_variable_type_global_variable:
            equal = m_variable_index == other.m_variable_index;
            break;
        case _custom_variable_type_user_defined_option:
            equal = m_variable_index == other.m_variable_index;
            break;
        case _custom_variable_type_object_spawn_order:
            equal = m_explicit_object == other.m_explicit_object;
            break;
        case _custom_variable_type_team_score:
            equal = m_explicit_team == other.m_explicit_team;
            break;
        case _custom_variable_type_player_score:
        case _custom_variable_type_player_money:
        case _custom_variable_type_player_rating:
            equal = m_explicit_player == other.m_explicit_player;
            break;
        case _custom_variable_type_player_statistic:
            equal = m_explicit_player == other.m_explicit_player && m_variable_index == other.m_variable_index;
            break;
        case _custom_variable_type_team_statistic:
            equal = m_explicit_team == other.m_explicit_team && m_variable_index == other.m_variable_index;
            break;
        }
    }
    return equal;
}

bool c_custom_variable_reference::operator!=(c_custom_variable_reference const & other) const
{
    return !(*this == other);
}

void c_custom_variable_reference::encode(c_bitstream * packet) const
{
    packet->write_enum("type", m_type);
    switch (m_type)
    {
    case _custom_variable_type_immediate:
        packet->write_signed_integer("immediate-value", m_immediate_value, 16);
        break;
    case _custom_variable_type_team_variable:
        m_explicit_team.encode(packet);
        packet->write_integer("variable-index", m_variable_index, 3);
        break;
    case _custom_variable_type_player_variable:
        m_explicit_player.encode(packet);
        packet->write_integer("variable-index", m_variable_index, 3);
        break;
    case _custom_variable_type_object_variable:
        m_explicit_object.encode(packet);
        packet->write_integer("variable-index", m_variable_index, 3);
        break;
    case _custom_variable_type_global_variable:
        packet->write_integer("variable-index", m_variable_index, 4);
        break;
    case _custom_variable_type_user_defined_option:
        packet->write_integer("option-index", m_variable_index, 4);
        break;
    case _custom_variable_type_object_spawn_order:
        m_explicit_object.encode(packet);
        break;
    case _custom_variable_type_team_score:
        m_explicit_team.encode(packet);
        break;
    case _custom_variable_type_player_score:
    case _custom_variable_type_player_money:
    case _custom_variable_type_player_rating:
        m_explicit_player.encode(packet);
        break;
    case _custom_variable_type_player_statistic:
        m_explicit_player.encode(packet);
        packet->write_integer("statistic-index", m_variable_index, 2);
        break;
    case _custom_variable_type_team_statistic:
        m_explicit_team.encode(packet);
        packet->write_integer("statistic-index", m_variable_index, 2);
        break;
    }
}

void c_custom_variable_reference::decode(c_bitstream * packet)
{
    initialize();
    packet->read_enum("type", &m_type);
    switch (m_type)
    {
    case _custom_variable_type_immediate:
        m_immediate_value = static_cast<short>(packet->read_signed_integer("immediate-value", 16));
        break;
    case _custom_variable_type_team_variable:
        m_explicit_team.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", 3));
        break;
    case _custom_variable_type_player_variable:
        m_explicit_player.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", 3));
        break;
    case _custom_variable_type_object_variable:
        m_explicit_object.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", 3));
        break;
    case _custom_variable_type_global_variable:
        m_variable_index = static_cast<unsigned char>(packet->read_integer("variable-index", 4));
        break;
    case _custom_variable_type_user_defined_option:
        m_variable_index = static_cast<unsigned char>(packet->read_integer("option-index", 4));
        break;
    case _custom_variable_type_object_spawn_order:
        m_explicit_object.decode(packet);
        break;
    case _custom_variable_type_team_score:
        m_explicit_team.decode(packet);
        break;
    case _custom_variable_type_player_score:
    case _custom_variable_type_player_money:
    case _custom_variable_type_player_rating:
        m_explicit_player.decode(packet);
        break;
    case _custom_variable_type_player_statistic:
        m_explicit_player.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("statistic-index", 2));
        break;
    case _custom_variable_type_team_statistic:
        m_explicit_team.decode(packet);
        m_variable_index = static_cast<unsigned char>(packet->read_integer("statistic-index", 2));
        break;
    }
}

void c_custom_variable_reference::initialize(void)
{
    m_type = _custom_variable_type_immediate;
    m_immediate_value = 0;
}
