#pragma once
#ifndef __DEBUG_ASYNC_LOG_H__
#define __DEBUG_ASYNC_LOG_H__

/* ---------- headers */

#include "omaha\cseries\async_buffer.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_async_log
{
public:
    void initialize(c_allocation_interface * allocator, unsigned long buffer_size);
    bool open(char const * filename);
    void write(char const * text);
    void close(void);
    void dispose(c_allocation_interface * allocator);

private:
    c_async_double_buffer<14, 6> m_buffer;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_ASYNC_LOG_H__

