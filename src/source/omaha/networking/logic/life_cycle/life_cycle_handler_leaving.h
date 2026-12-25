#pragma once
#ifndef __LIFE_CYCLE_HANDLER_LEAVING_H__
#define __LIFE_CYCLE_HANDLER_LEAVING_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\life_cycle\life_cycle_state_handler.h"

/* ---------- constants */

enum e_leaving_flags
{
    _leaving_ready_for_state_transition_bit = 0,
    k_leaving_flags_count = 1
};

/* ---------- definitions */

class c_life_cycle_state_handler_leaving :
    public c_life_cycle_state_handler
{
public:
    void initialize(c_life_cycle_state_manager * manager);
    void dispose(void);
    bool is_leaving_and_disconnecting(void) const;

    virtual void update(void);
    virtual e_life_cycle_state_transition_type update_for_state_transition(long state_token);
    virtual void enter(c_life_cycle_state_handler * from, long entry_data_size, void * entry_data);
    virtual void exit(c_life_cycle_state_handler * to);
    virtual char const * get_state_string(void)
    {
        return "leaving";
    }

private:
    c_flags<e_leaving_flags, unsigned char, k_leaving_flags_count> m_flags; // 0x50
    bool m_leave_and_disconnect; // 0x51
    e_gui_game_mode m_failure_game_mode; // 0x54
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_HANDLER_LEAVING_H__
