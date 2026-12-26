/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "blamlib\megalogamengine_player_filter.h"

#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- public code */

void c_player_filter::initialize(e_player_filter_type type)
{
    m_type = type;
    switch (m_type)
    {
    case _player_filter_type_none:
    case _player_filter_type_2:
    case _player_filter_type_3:
    case _player_filter_type_specific_player:
    case _player_filter_type_5:
        m_player_mask.clear();
        break;
    case _player_filter_type_everyone:
        m_player_mask.set_all();
        break;
    }
}

bool c_player_filter::operator==(c_player_filter const & other) const
{
    return m_type == other.m_type && m_player_mask == other.m_player_mask;
}

bool c_player_filter::operator!=(c_player_filter const & other) const
{
    return !(*this == other);
}

c_string_builder c_player_filter::describe(void) const
{
    switch (m_type)
    {
    case _player_filter_type_none:
        return c_string_builder("no_one");
    case _player_filter_type_everyone:
        return c_string_builder("everyone");
    case _player_filter_type_2:
        return c_string_builder("allies");
    case _player_filter_type_3:
        return c_string_builder("enemies");
    case _player_filter_type_specific_player:
        return c_string_builder(m_player_mask.to_string().get_string());
    case _player_filter_type_5:
        return c_string_builder("default");
    }
    return c_string_builder("INVALID");
}

void c_player_filter::encode(c_bitstream * packet) const
{
    packet->write_enum("type", m_type);
    if (m_type == _player_filter_type_specific_player)
        packet->write_flags("player-mask", m_player_mask);
}

void c_player_filter::decode(c_bitstream * packet)
{
    packet->read_enum("type", &m_type);
    if (m_type == _player_filter_type_specific_player)
        packet->read_flags("player-mask", &m_player_mask);
}

void c_player_filter_modifier::encode(c_bitstream * packet) const
{
    packet->write_enum("type", m_type);
    if (m_type == _player_filter_type_specific_player)
    {
        m_player.encode(packet);
        m_included.encode(packet);
    }
}

void c_player_filter_modifier::decode(c_bitstream * packet)
{
    packet->read_enum("type", &m_type);
    if (m_type == _player_filter_type_specific_player)
    {
        m_player.decode(packet);
        m_included.decode(packet);
    }
}

bool c_player_filter::player_matches_filter(long player_index, e_multiplayer_team_designator team_designator) const
{
    bool result = false;
    switch (m_type)
    {
    case _player_filter_type_none:
    case _player_filter_type_5:
        result = false;
        break;
    case _player_filter_type_everyone:
        result = true;
        break;
    case _player_filter_type_2:
        result = get_disposition_between_team_designators(current_game_engine()->get_player_team_designator(player_index), team_designator) == _disposition_ally;
        break;
    case _player_filter_type_3:
        result = get_disposition_between_team_designators(current_game_engine()->get_player_team_designator(player_index), team_designator) == _disposition_enemy;
        break;
    case _player_filter_type_specific_player:
        if (player_index != NONE)
            result = m_player_mask.test(DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));
        break;
    }
    return result;
}

bool c_player_filter::team_matches_filter(e_multiplayer_team_designator our_team_designator, e_multiplayer_team_designator other_team_designator) const
{
    bool result = false;
    switch (m_type)
    {
    case _player_filter_type_none:
    case _player_filter_type_5:
        result = false;
        break;
    case _player_filter_type_everyone:
        result = true;
        break;
    case _player_filter_type_2:
        result = get_disposition_between_team_designators(our_team_designator, other_team_designator) == _disposition_ally;
        break;
    case _player_filter_type_3:
        result = get_disposition_between_team_designators(our_team_designator, other_team_designator) == _disposition_enemy;
        break;
    case _player_filter_type_specific_player:
        result = false;
        break;
    }
    return result;
}

void c_player_filter_modifier::apply_to(c_player_filter * filter) const
{
    switch (filter->m_type)
    {
    case _player_filter_type_none:
    case _player_filter_type_2:
    case _player_filter_type_3:
    case _player_filter_type_5:
        filter->m_player_mask.clear();
        break;
    case _player_filter_type_everyone:
        filter->m_player_mask.set_all();
        break;
    case _player_filter_type_specific_player:
        break;
    }

    switch (m_type)
    {
    case _player_filter_type_none:
    case _player_filter_type_2:
    case _player_filter_type_3:
    case _player_filter_type_5:
        filter->m_player_mask.clear();
        break;
    case _player_filter_type_everyone:
        filter->m_player_mask.set_all();
        break;
    case _player_filter_type_specific_player:
        {
            long absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(m_player.get_player_index());
            filter->m_player_mask.set(absolute_player_index, m_included.evaluate() != 0);
            break;
        }
    }

    filter->m_type = m_type;
}
