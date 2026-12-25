#pragma once
#ifndef __LIFE_CYCLE_HANDLER_NONE_H__
#define __LIFE_CYCLE_HANDLER_NONE_H__

/* ---------- headers */

#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

/* ---------- definitions */

class c_life_cycle_state_handler_none :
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
        return "none";
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_NONE_H__
