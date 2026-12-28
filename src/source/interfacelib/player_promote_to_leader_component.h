#pragma once
#ifndef __PLAYER_PROMOTE_TO_LEADER_COMPONENT_H__
#define __PLAYER_PROMOTE_TO_LEADER_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_promote_to_leader_component : public c_event_handler_component
{
public:
    c_player_promote_to_leader_component(void);
    c_player_promote_to_leader_component(c_player_promote_to_leader_component const & other);

    s_player_identifier get_player_identifier(void) const;
    void set_player_identifier(s_player_identifier const & player_identifier);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    s_player_identifier m_player_identifier;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_PROMOTE_TO_LEADER_COMPONENT_H__

