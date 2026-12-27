#pragma once
#ifndef __ARENA_PIPE_COMPONENT_H__
#define __ARENA_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_arena_message.h"
#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

/* ---------- definitions */

class c_arena_pipe_component :
    public c_screen_pipe_component
{
public:
    c_arena_pipe_component(void);
    c_arena_pipe_component(c_arena_pipe_component const & other);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ARENA_PIPE_COMPONENT_H__

