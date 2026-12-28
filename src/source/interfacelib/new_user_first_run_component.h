#pragma once
#ifndef __NEW_USER_FIRST_RUN_COMPONENT_H__
#define __NEW_USER_FIRST_RUN_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_input_event_component;

class c_new_user_first_run_component :
    public c_cui_object_component
{
public:
    c_new_user_first_run_component(void);
    c_new_user_first_run_component(c_new_user_first_run_component const & other);
    virtual ~c_new_user_first_run_component(void);

    c_input_event_component * get_launch_new_user_event(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_input_event_component * m_launch_new_user_event; // +0x38
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NEW_USER_FIRST_RUN_COMPONENT_H__


