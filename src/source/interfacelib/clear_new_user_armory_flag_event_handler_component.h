#pragma once
#ifndef __CLEAR_NEW_USER_ARMORY_FLAG_EVENT_HANDLER_COMPONENT_H__
#define __CLEAR_NEW_USER_ARMORY_FLAG_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_clear_new_user_armory_flag_event_handler_component : public c_event_handler_component
{
public:
    c_clear_new_user_armory_flag_event_handler_component(void);
    c_clear_new_user_armory_flag_event_handler_component(c_clear_new_user_armory_flag_event_handler_component const & other);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CLEAR_NEW_USER_ARMORY_FLAG_EVENT_HANDLER_COMPONENT_H__

