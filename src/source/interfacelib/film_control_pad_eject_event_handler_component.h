#pragma once
#ifndef __FILM_CONTROL_PAD_EJECT_EVENT_HANDLER_COMPONENT_H__
#define __FILM_CONTROL_PAD_EJECT_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\dialog_event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_film_control_pad_eject_event_handler_component : public c_dialog_event_handler_component
{
public:
    c_film_control_pad_eject_event_handler_component(void);
    c_film_control_pad_eject_event_handler_component(c_film_control_pad_eject_event_handler_component const & other);

protected:
    virtual void do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILM_CONTROL_PAD_EJECT_EVENT_HANDLER_COMPONENT_H__

