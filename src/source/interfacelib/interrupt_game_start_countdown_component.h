#pragma once
#ifndef __INTERRUPT_GAME_START_COUNTDOWN_COMPONENT_H__
#define __INTERRUPT_GAME_START_COUNTDOWN_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_interrupt_game_start_countdown_component : public c_event_handler_component
{
public:
    c_interrupt_game_start_countdown_component(void);
    c_interrupt_game_start_countdown_component(c_interrupt_game_start_countdown_component const & other);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __INTERRUPT_GAME_START_COUNTDOWN_COMPONENT_H__

