#pragma once
#ifndef __ALERT_PIPE_CLIENT_COMPONENT_H__
#define __ALERT_PIPE_CLIENT_COMPONENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


#include "omaha\interface\components\screen_pipe_component.h"

class c_alert_pipe_client_component :
    public c_screen_pipe_client_component
{
protected:
    c_alert_pipe_client_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
};

#endif // __ALERT_PIPE_CLIENT_COMPONENT_H__

