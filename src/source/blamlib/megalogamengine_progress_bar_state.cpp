/* ---------- headers */

#include "blamlib\megalogamengine_progress_bar_state.h"

#include "omaha\memory\bitstream.h"

/* ---------- public code */

s_progress_bar_state::s_progress_bar_state(void)
{
    initialize();
}

void s_progress_bar_state::initialize(void)
{
    m_visibility_filter.initialize(_player_filter_type_none);
    m_timer_index = NONE;
}

bool s_progress_bar_state::operator==(s_progress_bar_state const & other) const
{
    return m_visibility_filter == other.m_visibility_filter && m_timer_index == other.m_timer_index;
}

bool s_progress_bar_state::operator!=(s_progress_bar_state const & other) const
{
    return !(*this == other);
}

void s_progress_bar_state::encode(c_bitstream * packet) const
{
    m_visibility_filter.encode(packet);
    packet->write_index<4>("timer-index", m_timer_index);
}

void s_progress_bar_state::decode(c_bitstream * packet)
{
    m_visibility_filter.decode(packet);
    m_timer_index = static_cast<char>(packet->read_index<4>("timer-index"));
}
