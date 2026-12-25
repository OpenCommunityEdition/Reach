#pragma once
#ifndef __LIFE_CYCLE_HANDLER_START_GAME_H__
#define __LIFE_CYCLE_HANDLER_START_GAME_H__

/* ---------- headers */

#include "networkinglib\life_cycle_state_handler.h"

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

/* ---------- definitions */

class c_network_session;

class c_life_cycle_state_handler_start_game :
    public c_life_cycle_state_handler
{
    friend class c_life_cycle_state_handler_matchmaking_select_host;

public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    bool is_waiting_for_session_parameters(void);
    static void setup_initial_participants_fireteams(c_network_session * session, bool a2);

    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual char const * get_state_string(void)
    {
        return "start-game";
    }

private:
    void set_unique_game_parameters(void);
    static bool check_host(c_network_session * session, bool allow_delegation, bool * attempted_delegation);

    bool m_allow_delegation; // 0x050
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_START_GAME_H__
