#pragma once
#ifndef __DIALOG_PIPE_WRITER_COMPONENT_H__
#define __DIALOG_PIPE_WRITER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\dialog_pipe_client_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_input_event_component;

class c_dialog_pipe_writer_component :
    public c_dialog_pipe_client_component
{
public:
    c_dialog_pipe_writer_component(void);
    c_dialog_pipe_writer_component(c_dialog_pipe_writer_component const & other);

    c_input_event_component * get_input_event_component(void) const;
    bool set_input_event_component(c_input_event_component * input_event_component);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DIALOG_PIPE_WRITER_COMPONENT_H__

