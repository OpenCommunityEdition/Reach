#pragma once
#ifndef __PGCR_PIPE_WRITER_COMPONENT_H__
#define __PGCR_PIPE_WRITER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\pgcr_pipe_base_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_pgcr_pipe_writer_component :
    public c_pgcr_pipe_base_component
{
public:
    c_pgcr_pipe_writer_component(void);
    c_pgcr_pipe_writer_component(c_pgcr_pipe_writer_component const & other);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PGCR_PIPE_WRITER_COMPONENT_H__

