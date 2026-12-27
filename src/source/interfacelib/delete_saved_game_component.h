#pragma once
#ifndef __DELETE_SAVED_GAME_COMPONENT_H__
#define __DELETE_SAVED_GAME_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_delete_saved_game_component : public c_event_handler_component
{
public:
    c_delete_saved_game_component(void);
    c_delete_saved_game_component(c_delete_saved_game_component const & other);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DELETE_SAVED_GAME_COMPONENT_H__

