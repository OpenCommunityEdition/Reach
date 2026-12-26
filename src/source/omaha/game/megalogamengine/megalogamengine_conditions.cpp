#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_conditions.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_conditions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_condition::c_condition(void)
{
    initialize();
}

void c_condition::initialize(void)
{
    m_negated = false;
    m_execute_before_action = 0;
    m_union_group = NONE;
    m_condition_type = _condition_type_none;
    memset(m_parameters, 0, sizeof(m_parameters));
}

bool c_condition::is_valid(s_custom_game_engine_definition const * definition) const
{
    bool valid = m_condition_type.in_range();
    return valid;
}

bool c_condition::evaluate(void) const
{
#line 58
    assert_tag_debug_untracked_jul_11_2011(58, VALID_INDEX(m_condition_type, k_number_of_condition_types));
    bool result = true;
    if (m_condition_type != _condition_type_none)
    {
        switch (m_condition_type)
        {
            case _condition_type_if:
                result = reinterpret_cast<s_condition_if_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_object_in_area:
                result = reinterpret_cast<s_condition_object_in_area_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_player_died:
                result = reinterpret_cast<s_condition_player_died_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_team_disposition:
                result = reinterpret_cast<s_condition_team_disposition_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_timer_expired:
                result = reinterpret_cast<s_condition_timer_expired_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_object_is_type:
                result = reinterpret_cast<s_condition_object_is_type_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_team_is_active:
                result = reinterpret_cast<s_condition_team_is_active_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_object_out_of_bounds:
                result = reinterpret_cast<s_condition_object_out_of_bounds_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_player_is_fire_team_leader:
                result = reinterpret_cast<s_condition_player_is_fire_team_leader_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_player_assisted_with_kill:
                result = reinterpret_cast<s_condition_player_assisted_with_kill_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_object_matches_filter:
                result = reinterpret_cast<s_condition_object_matches_filter_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_player_is_active:
                result = reinterpret_cast<s_condition_player_is_active_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_equipment_is_active:
                result = reinterpret_cast<s_condition_equipment_is_active_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_player_is_spartan:
                result = reinterpret_cast<s_condition_player_is_spartan_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_player_is_elite:
                result = reinterpret_cast<s_condition_player_is_elite_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_player_is_editor:
                result = reinterpret_cast<s_condition_player_is_editor_parameters const *>(m_parameters)->evaluate();
                break;
            case _condition_type_game_is_forge:
                result = reinterpret_cast<s_condition_game_is_forge_parameters const *>(m_parameters)->evaluate();
                break;
        }
    }
    if (m_negated)
    {
        result = !result;
    }
    return result;
}

void c_condition::encode(c_bitstream * packet) const
{
    packet->write_enum("condition-type", m_condition_type);
    if (!is_empty())
    {
        packet->write_bool("negated", m_negated);
        packet->write_integer("union-group", m_union_group, 9);
        packet->write_integer("execute-before-action", m_execute_before_action, 10);
        switch (m_condition_type)
        {
        case _condition_type_if:
            reinterpret_cast<s_condition_if_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_object_in_area:
            reinterpret_cast<s_condition_object_in_area_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_player_died:
            reinterpret_cast<s_condition_player_died_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_team_disposition:
            reinterpret_cast<s_condition_team_disposition_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_timer_expired:
            reinterpret_cast<s_condition_timer_expired_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_object_is_type:
            reinterpret_cast<s_condition_object_is_type_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_team_is_active:
            reinterpret_cast<s_condition_team_is_active_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_object_out_of_bounds:
            reinterpret_cast<s_condition_object_out_of_bounds_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_player_is_fire_team_leader:
            reinterpret_cast<s_condition_player_is_fire_team_leader_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_player_assisted_with_kill:
            reinterpret_cast<s_condition_player_assisted_with_kill_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_object_matches_filter:
            reinterpret_cast<s_condition_object_matches_filter_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_player_is_active:
            reinterpret_cast<s_condition_player_is_active_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_equipment_is_active:
            reinterpret_cast<s_condition_equipment_is_active_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_player_is_spartan:
            reinterpret_cast<s_condition_player_is_spartan_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_player_is_elite:
            reinterpret_cast<s_condition_player_is_elite_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_player_is_editor:
            reinterpret_cast<s_condition_player_is_editor_parameters const *>(m_parameters)->encode(packet);
            break;
        case _condition_type_game_is_forge:
            reinterpret_cast<s_condition_game_is_forge_parameters const *>(m_parameters)->encode(packet);
            break;
        }
    }
}

bool c_condition::is_empty(void) const
{
    return m_condition_type == _condition_type_none;
}

void c_condition::decode(c_bitstream * packet)
{
    packet->read_enum("condition-type", &m_condition_type);
    if (is_empty())
    {
        m_negated = false;
        m_union_group = 0;
        m_execute_before_action = 0;
        memset(m_parameters, 0, sizeof(m_parameters));
    }
    else
    {
        m_negated = packet->read_bool("negated");
        m_union_group = static_cast<unsigned char>(packet->read_integer("union-group", 9));
        m_execute_before_action = static_cast<unsigned char>(packet->read_integer("execute-before-action", 10));
        switch (m_condition_type)
        {
        case _condition_type_if:
            reinterpret_cast<s_condition_if_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_object_in_area:
            reinterpret_cast<s_condition_object_in_area_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_player_died:
            reinterpret_cast<s_condition_player_died_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_team_disposition:
            reinterpret_cast<s_condition_team_disposition_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_timer_expired:
            reinterpret_cast<s_condition_timer_expired_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_object_is_type:
            reinterpret_cast<s_condition_object_is_type_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_team_is_active:
            reinterpret_cast<s_condition_team_is_active_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_object_out_of_bounds:
            reinterpret_cast<s_condition_object_out_of_bounds_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_player_is_fire_team_leader:
            reinterpret_cast<s_condition_player_is_fire_team_leader_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_player_assisted_with_kill:
            reinterpret_cast<s_condition_player_assisted_with_kill_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_object_matches_filter:
            reinterpret_cast<s_condition_object_matches_filter_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_player_is_active:
            reinterpret_cast<s_condition_player_is_active_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_equipment_is_active:
            reinterpret_cast<s_condition_equipment_is_active_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_player_is_spartan:
            reinterpret_cast<s_condition_player_is_spartan_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_player_is_elite:
            reinterpret_cast<s_condition_player_is_elite_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_player_is_editor:
            reinterpret_cast<s_condition_player_is_editor_parameters *>(m_parameters)->decode(packet);
            break;
        case _condition_type_game_is_forge:
            reinterpret_cast<s_condition_game_is_forge_parameters *>(m_parameters)->decode(packet);
            break;
        }
    }
}

void s_condition_if_parameters::encode(c_bitstream * packet) const
{
    param_a.encode(packet);
    param_b.encode(packet);
    packet->write_enum("comparison", comparison);
}

void s_condition_if_parameters::decode(c_bitstream * packet)
{
    param_a.decode(packet);
    param_b.decode(packet);
    packet->read_enum("comparison", &comparison);
}

void s_condition_object_in_area_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    area.encode(packet);
}

void s_condition_object_in_area_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    area.decode(packet);
}

void s_condition_player_died_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    packet->write_flags("killer-type", killer_type);
}

void s_condition_player_died_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    packet->read_flags("killer-type", &killer_type);
}

void s_condition_team_disposition_parameters::encode(c_bitstream * packet) const
{
    team.encode(packet);
    other_team.encode(packet);
    packet->write_enum("disposition", disposition);
}

void s_condition_team_disposition_parameters::decode(c_bitstream * packet)
{
    team.decode(packet);
    other_team.decode(packet);
    packet->read_enum("disposition", &disposition);
}

void s_condition_timer_expired_parameters::encode(c_bitstream * packet) const
{
    timer.encode(packet);
}

void s_condition_timer_expired_parameters::decode(c_bitstream * packet)
{
    timer.decode(packet);
}

void s_condition_object_is_type_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    object_type.encode(packet);
}

void s_condition_object_is_type_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    object_type.decode(packet);
}

void s_condition_team_is_active_parameters::encode(c_bitstream * packet) const
{
    team.encode(packet);
}

void s_condition_team_is_active_parameters::decode(c_bitstream * packet)
{
    team.decode(packet);
}

void s_condition_object_out_of_bounds_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
}

void s_condition_object_out_of_bounds_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
}

void s_condition_player_is_fire_team_leader_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
}

void s_condition_player_is_fire_team_leader_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
}

void s_condition_player_assisted_with_kill_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
    dead_player.encode(packet);
}

void s_condition_player_assisted_with_kill_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
    dead_player.decode(packet);
}

void s_condition_player_is_active_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
}

void s_condition_player_is_active_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
}

void s_condition_object_matches_filter_parameters::encode(c_bitstream * packet) const
{
    object.encode(packet);
    packet->write_index<k_maximum_megalo_object_filters>("filter-index", filter_index);
}

void s_condition_object_matches_filter_parameters::decode(c_bitstream * packet)
{
    object.decode(packet);
    filter_index = packet->read_index<k_maximum_megalo_object_filters>("filter-index");
}

void s_condition_equipment_is_active_parameters::encode(c_bitstream * packet) const
{
    equipment.encode(packet);
}

void s_condition_equipment_is_active_parameters::decode(c_bitstream * packet)
{
    equipment.decode(packet);
}

void s_condition_player_is_spartan_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
}

void s_condition_player_is_spartan_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
}

void s_condition_player_is_elite_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
}

void s_condition_player_is_elite_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
}

void s_condition_player_is_editor_parameters::encode(c_bitstream * packet) const
{
    player.encode(packet);
}

void s_condition_player_is_editor_parameters::decode(c_bitstream * packet)
{
    player.decode(packet);
}

void s_condition_game_is_forge_parameters::encode(c_bitstream * packet) const
{
}

void s_condition_game_is_forge_parameters::decode(c_bitstream * packet)
{
}

/* ---------- private code */
