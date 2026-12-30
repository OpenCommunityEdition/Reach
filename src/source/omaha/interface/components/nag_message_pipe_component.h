#pragma once
#ifndef __NAG_MESSAGE_PIPE_COMPONENT_H__
#define __NAG_MESSAGE_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_nag_message.h"

/* ---------- constants */

/* ---------- definitions */

class c_nag_message_pipe_component :
    public c_screen_pipe_component
{
public:
    c_nag_message_pipe_component(void);
    c_nag_message_pipe_component(c_nag_message_pipe_component const & other);

    c_cui_nag_message_pipe * get_pipe(void) const;

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_cui_nag_message_pipe * c_nag_message_pipe_component::get_pipe(void) const
{
    return static_cast<c_cui_nag_message_pipe *>(c_screen_pipe_component::get_pipe());
}

#endif // __NAG_MESSAGE_PIPE_COMPONENT_H__

