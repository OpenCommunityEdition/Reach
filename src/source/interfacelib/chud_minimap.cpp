#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\chud_minimap.cpp"

/* ---------- headers */

#include "interfacelib\chud_minimap.h"

#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_interface_state.h"
#include "omaha\game\players.h"
#include "omaha\interface\chud\chud.h"
#include "omaha\interface\chud\chud_globals_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_chud_minimap::c_chud_minimap(void)
{
}

void c_chud_minimap::initialize(e_output_user_index output_user_index)
{
    memset(this, 0, sizeof(*this));
    m_output_user_index = output_user_index;
}

void c_chud_minimap::reset(void)
{
    m_objective_status_valid = false;
}

void c_chud_minimap::activate(real duration)
{
    m_activation_timer = (duration >= 0.0f) ? duration : chud_globals->minimap_activation_duration;
}

void c_chud_minimap::toggle_activation(void)
{
    if (m_activation_timer > 0.0f)
    {
        m_activation_timer = 0.0f;
    }
    else
    {
        m_activation_timer = k_real_max;
    }
}

bool c_chud_minimap::is_active(void)
{
    return m_activation_timer > 0.0f;
}

void c_chud_minimap::update(real dt)
{
    m_activation_timer -= dt;
    m_objective_status_valid = game_engine_get_objective_status(m_output_user_index, &m_objective_status);

    for (long ping_index = 0; ping_index < k_maximum_minimap_pings; ping_index++)
    {
        if (m_pings[ping_index].active)
        {
            update_ping(ping_index, dt);
        }
    }
}

real c_chud_minimap::get_ping_duration(e_minimap_ping_cause cause)
{
    return chud_globals->minimap_pings[cause].duration;
}

void c_chud_minimap::update_ping(long ping_index, real dt)
{
    m_pings[ping_index].time += dt;

    real duration = get_ping_duration(m_pings[ping_index].cause);
    if (duration > 0.0f && m_pings[ping_index].time > duration)
    {
        m_pings[ping_index].active = false;
    }
}

void c_chud_minimap::add_ping(real_point3d const * point, e_minimap_ping_cause cause, long identifier)
{
    long ping_index = NONE;
    for (long index = 0; index < k_maximum_minimap_pings; index++)
    {
        if (!m_pings[index].active)
        {
            ping_index = index;
            break;
        }
    }

    if (ping_index != NONE)
    {
        m_pings[ping_index].active = true;
        m_pings[ping_index].time = 0.0f;
        m_pings[ping_index].position = *point;
        m_pings[ping_index].cause = cause;
        m_pings[ping_index].identifier = identifier;
    }
}

void c_chud_minimap::kill_matching_pings(e_minimap_ping_cause cause, long identifier)
{
    for (long ping_index = 0; ping_index < k_maximum_minimap_pings; ping_index++)
    {
        if (m_pings[ping_index].active && m_pings[ping_index].cause == cause)
        {
            if (identifier == NONE || m_pings[ping_index].identifier == identifier)
            {
                m_pings[ping_index].active = false;
            }
        }
    }
}

void c_chud_minimap::ping_spotted_players(c_flags<long, unsigned long, k_network_maximum_players_per_session> spotted_players, long player_index)
{
    c_player_in_game_iterator iterator;
    iterator.begin();
    while (iterator.next())
    {
        if (spotted_players.test(iterator.get_absolute_index()) && iterator.get_datum()->unit_index != NONE)
        {
            add_ping(&static_cast<object_datum *>(object_get_and_verify_type(iterator.get_datum()->unit_index, _object_type_mask_unit))->object.position, _minimap_ping_cause_spotted_player, player_index);
        }
    }

    if (player_index != NONE && static_cast<player_datum *>(datum_get(player_data, player_index))->unit_index != NONE)
    {
        add_ping(&static_cast<object_datum *>(object_get_and_verify_type(static_cast<player_datum *>(datum_get(player_data, player_index))->unit_index, _object_type_mask_unit))->object.position, _minimap_ping_cause_spotting_player, player_index);
    }
}

/* ---------- private code */
