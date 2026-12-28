#pragma once
#ifndef __PGCR_PIPE_READER_COMPONENT_H__
#define __PGCR_PIPE_READER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\pgcr_pipe_base_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_pgcr_pipe_reader_component :
    public c_pgcr_pipe_base_component
{
public:
    c_pgcr_pipe_reader_component(void);
    c_pgcr_pipe_reader_component(c_pgcr_pipe_reader_component const & other);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PGCR_PIPE_READER_COMPONENT_H__


