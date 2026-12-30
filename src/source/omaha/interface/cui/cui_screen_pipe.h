#ifndef __CUI_SCREEN_PIPE_H__
#define __CUI_SCREEN_PIPE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_screen_pipe;

class c_cui_screen_pipe_endpoint
{
public:
    c_cui_screen_pipe_endpoint(void);
    c_cui_screen_pipe_endpoint(c_cui_screen_pipe_endpoint const & other);
    ~c_cui_screen_pipe_endpoint(void);
    static bool connect(c_cui_screen_pipe_endpoint * left_endpoint, c_cui_screen_pipe_endpoint * right_endpoint);
    void connect(c_cui_screen_pipe * pipe);
    void disconnect(void);
    bool is_open(void) const;
    bool is_connected(void) const;

    c_cui_screen_pipe * get_pipe(void) const
    {
        return m_pipe;
    }

private:
    void acquire_pipe(void);
    void release_pipe(void);

    c_cui_screen_pipe * m_pipe;
};

class c_cui_screen_pipe
{
    friend class c_cui_screen_pipe_endpoint;

public:
    c_cui_screen_pipe(void);
    virtual ~c_cui_screen_pipe(void);

private:
    long get_reference_count(void) const;
    long increment_reference_count(void);
    long decrement_reference_count(void);

    long m_reference_count;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline long c_cui_screen_pipe::increment_reference_count(void)
{
    long reference_count = m_reference_count + 1;
    m_reference_count = reference_count;
    return reference_count;
}

inline long c_cui_screen_pipe::decrement_reference_count(void)
{
    long reference_count = m_reference_count - 1;
    m_reference_count = reference_count;
    return reference_count;
}

inline c_cui_screen_pipe::c_cui_screen_pipe(void)
    : m_reference_count(0)
{
}

inline c_cui_screen_pipe::~c_cui_screen_pipe(void)
{
}

inline void c_cui_screen_pipe_endpoint::connect(c_cui_screen_pipe * pipe)
{
    assert_decomp(pipe, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_screen_pipe.h", 94);
    release_pipe();
    m_pipe = pipe;
    acquire_pipe();
}

inline c_cui_screen_pipe_endpoint::c_cui_screen_pipe_endpoint(c_cui_screen_pipe_endpoint const & other) :
    m_pipe(other.m_pipe)
{
    acquire_pipe();
}

inline long c_cui_screen_pipe::get_reference_count(void) const
{
    return m_reference_count;
}

inline bool c_cui_screen_pipe_endpoint::is_open(void) const
{
    return m_pipe != 0;
}

inline bool c_cui_screen_pipe_endpoint::is_connected(void) const
{
    return is_open() && m_pipe->get_reference_count() > 1;
}

#endif // __CUI_SCREEN_PIPE_H__

