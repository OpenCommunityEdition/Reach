#pragma once
#ifndef __FILM_CONTROL_PAD_STOP_RECORDING_EVENT_HANDLER_COMPONENT_H__
#define __FILM_CONTROL_PAD_STOP_RECORDING_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_film_control_pad_stop_recording_event_handler_component : public c_event_handler_component
{
public:
    c_film_control_pad_stop_recording_event_handler_component(void);
    c_film_control_pad_stop_recording_event_handler_component(
        c_film_control_pad_stop_recording_event_handler_component const & other);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILM_CONTROL_PAD_STOP_RECORDING_EVENT_HANDLER_COMPONENT_H__

