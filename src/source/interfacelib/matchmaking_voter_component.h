#pragma once
#ifndef __MATCHMAKING_VOTER_COMPONENT_H__
#define __MATCHMAKING_VOTER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_matchmaking_voter_component :
    public c_event_handler_component
{
public:
    c_matchmaking_voter_component(void);
    c_matchmaking_voter_component(c_matchmaking_voter_component const & other);

    long get_current_option_index(void) const;
    void set_current_option_index(long option_index);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    long m_current_option_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MATCHMAKING_VOTER_COMPONENT_H__

