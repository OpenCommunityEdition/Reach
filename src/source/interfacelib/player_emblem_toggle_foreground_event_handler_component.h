#pragma once
#ifndef __PLAYER_EMBLEM_TOGGLE_FOREGROUND_EVENT_HANDLER_COMPONENT_H__
#define __PLAYER_EMBLEM_TOGGLE_FOREGROUND_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_emblem_toggle_foreground_event_handler_component :
    public c_event_handler_component
{
public:
    c_player_emblem_toggle_foreground_event_handler_component(void);
    c_player_emblem_toggle_foreground_event_handler_component(c_player_emblem_toggle_foreground_event_handler_component const & other);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_EMBLEM_TOGGLE_FOREGROUND_EVENT_HANDLER_COMPONENT_H__

