/* ---------- headers */

#include "blamlib\megalogamengine_player_objective_data.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\memory\bitstream.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void s_player_objective_data::initialize(void)
{
    m_title.initialize();
    m_allegiance_icon_index = NONE;
    m_description.initialize();
    m_last_changed_time = NONE;
}

bool s_player_objective_data::build_update(s_player_objective_data *update) const
{
    bool changed = false;
    if (update->m_title != m_title ||
        update->m_allegiance_icon_index != m_allegiance_icon_index ||
        update->m_description != m_description)
    {
        changed = true;
        update->m_title = m_title;
        update->m_allegiance_icon_index = m_allegiance_icon_index;
        update->m_description = m_description;
    }
    return changed;
}

void s_player_objective_data::apply_update(s_player_objective_data const *update)
{
    if (update->m_title != m_title ||
        update->m_allegiance_icon_index != m_allegiance_icon_index ||
        update->m_description != m_description)
    {
        m_last_changed_time = game_time_get();
        m_title = update->m_title;
        m_allegiance_icon_index = update->m_allegiance_icon_index;
        m_description = update->m_description;
    }
}

void s_player_objective_data::encode(c_bitstream *packet) const
{
    m_title.encode(packet);
    packet->write_index<128>("allegiance-icon-index", m_allegiance_icon_index);
    m_description.encode(packet);
}

void s_player_objective_data::decode(c_bitstream *packet)
{
    m_title.decode(packet);
    m_allegiance_icon_index = packet->read_index<128>("allegiance-icon-index");
    m_description.decode(packet);
}

/* ---------- private code */
