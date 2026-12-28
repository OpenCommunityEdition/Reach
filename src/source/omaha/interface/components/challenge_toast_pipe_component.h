#pragma once
#ifndef __CHALLENGE_TOAST_PIPE_COMPONENT_H__
#define __CHALLENGE_TOAST_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_challenge_toast.h"
#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

/* ---------- definitions */

class c_challenge_toast_pipe_component :
    public c_screen_pipe_component
{
public:
    c_challenge_toast_pipe_component(void);
    c_challenge_toast_pipe_component(c_challenge_toast_pipe_component const & other);

    c_cui_challenge_toast_pipe * get_pipe(void) const
    {
        return static_cast<c_cui_challenge_toast_pipe *>(c_screen_pipe_component::get_pipe());
    }

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CHALLENGE_TOAST_PIPE_COMPONENT_H__

