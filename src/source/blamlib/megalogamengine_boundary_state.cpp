/* ---------- headers */

#include "blamlib\megalogamengine_boundary_state.h"
#include "omaha\memory\bitstream.h"

/* ---------- public code */

void s_megalo_object_boundary_state::initialize(e_player_filter_type filter_type)
{
    m_visibility_filter.initialize(filter_type);
    m_color_player_variable_index = NONE;
}

void s_megalo_object_boundary_state::encode(c_bitstream * packet) const
{
    m_visibility_filter.encode(packet);
    packet->write_index<4>("variable-index", m_color_player_variable_index);
}

void s_megalo_object_boundary_state::decode(c_bitstream * packet)
{
    m_visibility_filter.decode(packet);
    m_color_player_variable_index = static_cast<char>(packet->read_index<4>("variable-index"));
}

bool s_megalo_object_boundary_state::build_update(s_megalo_object_boundary_state * update) const
{
    bool changed = false;
    if (m_visibility_filter != update->m_visibility_filter ||
        m_color_player_variable_index != update->m_color_player_variable_index)
    {
        update->m_visibility_filter = m_visibility_filter;
        update->m_color_player_variable_index = m_color_player_variable_index;
        changed = true;
    }
    return changed;
}

void s_megalo_object_boundary_state::apply_update(s_megalo_object_boundary_state const * update)
{
    m_visibility_filter = update->m_visibility_filter;
    m_color_player_variable_index = update->m_color_player_variable_index;
}
