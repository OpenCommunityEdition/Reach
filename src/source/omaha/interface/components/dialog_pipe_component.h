#pragma once
#ifndef __DIALOG_PIPE_COMPONENT_H__
#define __DIALOG_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_input_event.h"

/* ---------- constants */

/* ---------- definitions */

class c_dialog_pipe_component :
    public c_screen_pipe_component
{
public:
    c_dialog_pipe_component(void);
    c_dialog_pipe_component(c_dialog_pipe_component const & other);

    c_cui_dialog_pipe * get_pipe(void) const
    {
        return static_cast<c_cui_dialog_pipe *>(c_screen_pipe_component::get_pipe());
    }

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DIALOG_PIPE_COMPONENT_H__
