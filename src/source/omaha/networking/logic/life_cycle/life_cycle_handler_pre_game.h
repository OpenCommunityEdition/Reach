#pragma once
#ifndef __LIFE_CYCLE_HANDLER_PRE_GAME_H__
#define __LIFE_CYCLE_HANDLER_PRE_GAME_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

/* ---------- definitions */

class c_network_session;
struct s_network_session_parameter_game_start_status;
struct s_saved_film_reference;

class c_life_cycle_state_handler_pre_game :
    public c_life_cycle_state_handler
{
public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual char const * get_state_string(void)
    {
        return "pre-game";
    }

private:
    void leader_update_countdown(void);
    void host_update_countdown(void);
    void matchmaking_host_update(void);
    void squad_game_start_status_update(void);
    void squad_game_start_warning_update(c_network_session const * squad_session, s_network_session_parameter_game_start_status * status);
    void clean_disallowed_parameters(void);

    unsigned long m_last_countdown_timestamp; // 0x50
    long m_last_countdown_timer; // 0x54
    unsigned long m_game_start_timestamp; // 0x58
};

/* ---------- prototypes */

extern void cache_file_map_clear_all_failures(void);
extern bool saved_film_manager_film_valid(s_saved_film_reference const * reference);

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_PRE_GAME_H__
