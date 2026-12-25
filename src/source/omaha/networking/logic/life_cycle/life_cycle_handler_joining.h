#pragma once
#ifndef __LIFE_CYCLE_HANDLER_JOINING_H__
#define __LIFE_CYCLE_HANDLER_JOINING_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

enum e_joining_flags
{
    _joining_can_exit_bit = 0,
    k_joining_flags_count = 1
};

/* ---------- definitions */

class c_life_cycle_state_handler_joining :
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
        return "joining";
    }

private:
    c_flags<e_joining_flags, unsigned char, k_joining_flags_count> m_flags; // 0x50
    e_gui_game_mode m_failure_game_mode; // 0x54
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_JOINING_H__
