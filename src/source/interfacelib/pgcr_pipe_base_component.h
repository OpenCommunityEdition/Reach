#pragma once
#ifndef __PGCR_PIPE_BASE_COMPONENT_H__
#define __PGCR_PIPE_BASE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\pgcr_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_pgcr_pipe;

class c_pgcr_pipe_base_component :
    public c_screen_pipe_client_component
{
public:
    c_pgcr_pipe_base_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_pgcr_pipe_base_component(c_pgcr_pipe_base_component const & other);

    long get_page_index(void) const;
    void set_page_index(long page_index)
    {
        c_pgcr_pipe * pipe = get_pgcr_pipe();
        if (pipe != NULL)
        {
            pipe->set_page_index(page_index);
        }
        m_page_index = page_index;
    }

    long get_row_index(void) const;
    void set_row_index(long row_index)
    {
        c_pgcr_pipe * pipe = get_pgcr_pipe();
        if (pipe != NULL)
        {
            pipe->set_row_index(row_index);
        }
        m_row_index = row_index;
    }

protected:
    c_pgcr_pipe * get_pgcr_pipe(void) const;

private:
    long m_page_index;
    long m_row_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_pgcr_pipe_base_component::c_pgcr_pipe_base_component(c_pgcr_pipe_base_component const & other) :
    c_screen_pipe_client_component(other),
    m_page_index(other.m_page_index),
    m_row_index(other.m_row_index)
{
}

inline c_pgcr_pipe * c_pgcr_pipe_base_component::get_pgcr_pipe(void) const
{
    c_pgcr_pipe * pipe;
    {
        c_pgcr_pipe_component * pipe_component = cui_dynamic_cast<c_pgcr_pipe_component *>(get_pipe_component());
        pipe = pipe_component != NULL ? pipe_component->get_pipe() : NULL;
    }
    return pipe;
}

inline long c_pgcr_pipe_base_component::get_page_index(void) const
{
    long result = m_page_index;
    c_pgcr_pipe * pipe = get_pgcr_pipe();
    if (pipe != NULL)
    {
        result = pipe->get_page_index();
    }
    return result;
}

inline long c_pgcr_pipe_base_component::get_row_index(void) const
{
    long result = m_row_index;
    c_pgcr_pipe * pipe = get_pgcr_pipe();
    if (pipe != NULL)
    {
        result = pipe->get_row_index();
    }
    return result;
}

#endif // __PGCR_PIPE_BASE_COMPONENT_H__

