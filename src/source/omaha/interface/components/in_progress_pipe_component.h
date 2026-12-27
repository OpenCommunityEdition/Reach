#pragma once
#ifndef __IN_PROGRESS_PIPE_COMPONENT_H__
#define __IN_PROGRESS_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_in_progress.h"

/* ---------- constants */

/* ---------- definitions */

class c_in_progress_pipe_component :
    public c_screen_pipe_component
{
public:
    c_in_progress_pipe_component(void);
    c_in_progress_pipe_component(c_in_progress_pipe_component const & other);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __IN_PROGRESS_PIPE_COMPONENT_H__

