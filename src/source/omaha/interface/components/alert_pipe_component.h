#pragma once
#ifndef __ALERT_PIPE_COMPONENT_H__
#define __ALERT_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_alert.h"

/* ---------- constants */

/* ---------- definitions */

class c_alert_pipe_component :
    public c_screen_pipe_component
{
public:
    c_alert_pipe_component(void);
    c_alert_pipe_component(c_alert_pipe_component const & other);
    virtual ~c_alert_pipe_component(void);

    c_cui_alert_pipe * get_pipe(void) const;

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_cui_alert_pipe * c_alert_pipe_component::get_pipe(void) const
{
    return static_cast<c_cui_alert_pipe *>(c_screen_pipe_component::get_pipe());
}

#endif // __ALERT_PIPE_COMPONENT_H__

