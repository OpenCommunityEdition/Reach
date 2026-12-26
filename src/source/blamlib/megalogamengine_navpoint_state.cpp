/* ---------- headers */

#include "blamlib\megalogamengine_navpoint_state.h"

#include "omaha\memory\bitstream.h"

/* ---------- constants */

enum
{
    k_maximum_navpoint_timer_count = 4,
    k_navpoint_distance_count = 101
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void s_megalogamengine_navpoint_state::initialize(void)
{
    m_text.initialize();
    m_visibility_filter.initialize(_player_filter_type_none);
    m_icon = _chud_navpoint_icon_type_none;
    m_priority = _navpoint_priority_1;
    m_timer_index = NONE;
    m_minimum_distance = 0xFF;
    m_maximum_distance = 0xFF;
}

bool s_megalogamengine_navpoint_state::operator==(s_megalogamengine_navpoint_state const &other) const
{
    return m_text == other.m_text &&
        m_visibility_filter == other.m_visibility_filter &&
        m_icon == other.m_icon &&
        m_priority == other.m_priority &&
        m_timer_index == other.m_timer_index &&
        m_minimum_distance == other.m_minimum_distance &&
        m_maximum_distance == other.m_maximum_distance;
}

bool s_megalogamengine_navpoint_state::operator!=(s_megalogamengine_navpoint_state const &other) const
{
    return !(*this == other);
}

void s_megalogamengine_navpoint_state::encode(c_bitstream *packet) const
{
    m_text.encode(packet);
    m_visibility_filter.encode(packet);
    packet->write_enum("icon", m_icon);
    packet->write_enum("priority", m_priority);
    packet->write_index<k_maximum_navpoint_timer_count>("timer-index", m_timer_index);
    packet->write_index<k_navpoint_distance_count>("min-distance", m_minimum_distance);
    packet->write_index<k_navpoint_distance_count>("max-distance", m_maximum_distance);
}

void s_megalogamengine_navpoint_state::decode(c_bitstream *packet)
{
    m_text.decode(packet);
    m_visibility_filter.decode(packet);
    packet->read_enum("icon", &m_icon);
    packet->read_enum("priority", &m_priority);
    m_timer_index = static_cast<char>(packet->read_index<k_maximum_navpoint_timer_count>("timer-index"));
    m_minimum_distance = static_cast<unsigned char>(packet->read_index<k_navpoint_distance_count>("min-distance"));
    m_maximum_distance = static_cast<unsigned char>(packet->read_index<k_navpoint_distance_count>("max-distance"));
}

/* ---------- private code */
