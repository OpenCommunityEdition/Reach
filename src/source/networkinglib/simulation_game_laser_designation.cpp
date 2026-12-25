/* ---------- headers */

#include "networkinglib\simulation_game_laser_designation.h"

#include "omaha\game\game_laser_designation.h"
#include "omaha\memory\bitstream.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_simulation_biped_laser_designation::build_simulation_baseline(void)
{
    m_is_lasing = false;
}

bool c_simulation_biped_laser_designation::build_update(long unit_index)
{
    bool was_lasing = m_is_lasing;
    m_is_lasing = laser_designation_is_lasing_button_pressed(unit_index);
    return m_is_lasing != was_lasing;
}

bool c_simulation_biped_laser_designation::apply_update(long unit_index) const
{
    bool was_lasing = laser_designation_is_lasing_button_pressed(unit_index);
    laser_designation_enable_laser(unit_index, m_is_lasing);
    return was_lasing != m_is_lasing;
}

void c_simulation_biped_laser_designation::prepare_state_data_for_gameworld(void)
{
}

void c_simulation_biped_laser_designation::rotate_entity_index(void)
{
}

bool c_simulation_biped_laser_designation::update_possible(s_simulation_view_telemetry_data const * telemetry_data, bool force_update) const
{
    return true;
}

void c_simulation_biped_laser_designation::encode(c_bitstream * packet, bool initial_update) const
{
    packet->write_bool("is_lasing", m_is_lasing);
}

void c_simulation_biped_laser_designation::decode(c_bitstream * packet, bool initial_update)
{
    m_is_lasing = packet->read_bool("is_lasing");
}

/* ---------- private code */
