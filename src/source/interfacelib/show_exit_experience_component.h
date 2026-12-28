#pragma once
#ifndef __SHOW_EXIT_EXPERIENCE_COMPONENT_H__
#define __SHOW_EXIT_EXPERIENCE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_show_exit_experience_component : public c_event_handler_component
{
public:
    c_show_exit_experience_component(void);
    c_show_exit_experience_component(c_show_exit_experience_component const & other);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SHOW_EXIT_EXPERIENCE_COMPONENT_H__

