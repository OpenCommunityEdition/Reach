#pragma once
#ifndef __PGCR_PIPE_COMPONENT_H__
#define __PGCR_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_pgcr_pipe :
    public c_cui_screen_pipe
{
public:
    c_pgcr_pipe(void);

    long get_page_index(void) const;
    void set_page_index(long page_index);
    long get_row_index(void) const;
    void set_row_index(long row_index);

private:
    long m_page_index;
    long m_row_index;
};

class c_pgcr_pipe_component :
    public c_screen_pipe_component
{
public:
    c_pgcr_pipe_component(void);
    c_pgcr_pipe_component(c_pgcr_pipe_component const & other);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PGCR_PIPE_COMPONENT_H__

