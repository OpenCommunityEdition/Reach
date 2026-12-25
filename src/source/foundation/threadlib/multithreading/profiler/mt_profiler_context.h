#pragma once
#ifndef __MT_PROFILER_CONTEXT_H__
#define __MT_PROFILER_CONTEXT_H__

/* ---------- headers */

/* ---------- constants */

enum e_mt_color
{
    _mt_color_10 = 10,
    _mt_color_12 = 12,
};

/* ---------- definitions */

namespace mt_profiler_internal
{
    void start_frame(void);
    void start_context(unsigned short);
    void end_context(unsigned short);
}

class c_mtp_profiler_context
{
public:
    c_mtp_profiler_context(unsigned short index) :
        m_index(index)
    {
        mt_profiler_internal::start_context(index);
    }

    ~c_mtp_profiler_context(void)
    {
        mt_profiler_internal::end_context(m_index);
    }

private:
    unsigned short m_index;
};

/* ---------- prototypes */

unsigned short profiler_get_index(char const *, char const *, e_mt_color);

/* ---------- globals */

/* ---------- public code */

#endif // __MT_PROFILER_CONTEXT_H__
