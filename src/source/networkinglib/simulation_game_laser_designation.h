#pragma once
#ifndef __SIMULATION_GAME_LASER_DESIGNATION_H__
#define __SIMULATION_GAME_LASER_DESIGNATION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_simulation_view_telemetry_data;

class c_simulation_biped_laser_designation
{
public:
    void build_simulation_baseline(void);
    bool build_update(long unit_index);
    bool apply_update(long unit_index) const;
    void prepare_state_data_for_gameworld(void);
    void rotate_entity_index(void);
    bool update_possible(s_simulation_view_telemetry_data const * telemetry_data, bool force_update) const;
    void encode(c_bitstream * packet, bool initial_update) const;
    void decode(c_bitstream * packet, bool initial_update);

private:
    bool m_is_lasing; // 0x0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_LASER_DESIGNATION_H__

