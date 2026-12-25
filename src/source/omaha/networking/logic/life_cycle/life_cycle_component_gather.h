#pragma once
#ifndef __LIFE_CYCLE_COMPONENT_GATHER_H__
#define __LIFE_CYCLE_COMPONENT_GATHER_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_manager.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"

/* ---------- constants */

enum e_life_cycle_component_gather_start_flags
{
    _life_cycle_component_gather_start_team_matchmaking_bit = 0,
    _life_cycle_component_gather_start_process_joins_immediately_bit = 1,
    k_life_cycle_component_gather_start_flags_count = 2
};

enum e_life_cycle_component_gather_flags
{
    _life_cycle_component_gather_gathering_bit = 0,
    _life_cycle_component_gather_gathering_desired_bit = 1,
    _life_cycle_component_gather_qos_reply_block_set_bit = 2,
    _life_cycle_component_gather_session_slots_set_bit = 3,
    _life_cycle_component_gather_process_joins_immediately_bit = 4,
    _life_cycle_component_gather_team_matchmaking_bit = 5,
    k_life_cycle_component_gather_flags_count = 6
};

/* ---------- definitions */

class c_network_session;

typedef c_flags<e_life_cycle_component_gather_start_flags, unsigned char, k_life_cycle_component_gather_start_flags_count> t_life_cycle_component_gather_start_flags;

class c_life_cycle_component_gather
{
public:
    c_life_cycle_component_gather(void);
    void start_gather(c_flags<e_life_cycle_component_gather_start_flags, unsigned char, k_life_cycle_component_gather_start_flags_count> start_flags);
    void stop_gather(c_network_session * session);
    void update(c_network_session * session);
    bool gathering(void) const;
    unsigned long get_gather_start_time(void) const;

private:
    void clear_state(void);

    c_flags<e_life_cycle_component_gather_flags, unsigned char, k_life_cycle_component_gather_flags_count> m_flags; // 0x0
    unsigned long m_gather_start_time; // 0x4
    unsigned long m_session_slots_set_time; // 0x8
    s_matchmaking_session_properties m_advertised_session_properties; // 0xC
    s_qos_listener_data m_qos_listener_data; // 0x1E0
}; // 0x204

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_COMPONENT_GATHER_H__

