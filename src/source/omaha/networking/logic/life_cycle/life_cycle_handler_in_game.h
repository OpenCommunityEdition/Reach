#pragma once
#ifndef __LIFE_CYCLE_HANDLER_IN_GAME_H__
#define __LIFE_CYCLE_HANDLER_IN_GAME_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

enum e_life_cycle_state_handler_in_game_flags
{
    _life_cycle_state_handler_in_game_map_load_pending_bit = 0,
    _life_cycle_state_handler_in_game_core_load_pending_bit = 1,
    k_life_cycle_state_handler_in_game_flags_count = 2
};

/* ---------- definitions */

class c_network_session;

class c_life_cycle_state_handler_in_game :
    public c_life_cycle_state_handler
{
    friend class c_life_cycle_state_handler_in_match;

public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    void notify_core_load(void);
    bool is_map_load_pending(void) const
    {
        return m_flags.test(_life_cycle_state_handler_in_game_map_load_pending_bit);
    }

    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from_handler, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to_handler);
    virtual char const * get_state_string(void)
    {
        return "in-game";
    }

private:
    static bool begin_load_map(c_network_session * session, bool is_matchmaking);
    static unsigned __int64 end_load_map(c_network_session * session);
    bool squad_has_required_session_parameters(void);
    void validate_host_session_parameters(c_network_session * session);

    c_flags<e_life_cycle_state_handler_in_game_flags, unsigned char, k_life_cycle_state_handler_in_game_flags_count> m_flags;
    unsigned char m_pad_51[0x68 - 0x51];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_IN_GAME_H__
