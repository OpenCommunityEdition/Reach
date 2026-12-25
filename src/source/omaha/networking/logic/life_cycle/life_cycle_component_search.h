#pragma once
#ifndef __LIFE_CYCLE_COMPONENT_SEARCH_H__
#define __LIFE_CYCLE_COMPONENT_SEARCH_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_life_cycle.h"

/* ---------- constants */

enum e_life_cycle_component_search_update_flags
{
    _life_cycle_component_search_update_gathering_bit = 0,
    k_life_cycle_component_search_update_flags_count = 1
};

enum e_life_cycle_component_search_flags
{
    _life_cycle_component_search_searching_bit = 1,
    k_life_cycle_component_search_flags_count = 6
};

/* ---------- definitions */

class c_matchmaking_quality;
class c_network_session;

typedef c_flags<e_life_cycle_component_search_update_flags, unsigned char, k_life_cycle_component_search_update_flags_count> t_life_cycle_component_search_update_flags;

class c_life_cycle_component_search
{
public:
    c_life_cycle_component_search(void);
    void start_search(c_matchmaking_quality * matchmaking_quality);
    void stop_search(void);
    void update(c_flags<e_life_cycle_component_search_update_flags, unsigned char, k_life_cycle_component_search_update_flags_count> update_flags, c_network_session * session, e_life_cycle_session_type session_type);
    bool searching(void) const;
    bool searching_in_desperation(void) const;
    unsigned long get_desperation_start_time(void) const;
    bool is_waiting_for_join_to_complete(void) const;

private:
    unsigned __int64 m_unknown_0000[0x82E8 / sizeof(unsigned __int64)]; // 0x0
    unsigned long m_desperation_start_time; // 0x82E8
    c_flags<e_life_cycle_component_search_flags, unsigned char, k_life_cycle_component_search_flags_count> m_flags; // 0x82EC
    long m_unknown_82F0; // 0x82F0
}; // 0x82F8

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_COMPONENT_SEARCH_H__

