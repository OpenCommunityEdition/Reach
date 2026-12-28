#pragma once
#ifndef __SYSTEM_LINK_JOIN_GAME_COMPONENT_H__
#define __SYSTEM_LINK_JOIN_GAME_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_system_link_join_game_component : public c_event_handler_component
{
public:
    c_system_link_join_game_component(void);
    c_system_link_join_game_component(c_system_link_join_game_component const & other);

    long get_available_squad_index(void) const;
    void set_available_squad_index(long available_squad_index);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    long m_available_squad_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SYSTEM_LINK_JOIN_GAME_COMPONENT_H__

