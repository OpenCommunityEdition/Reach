#pragma once
#ifndef __JPEG_MEMORY_H__
#define __JPEG_MEMORY_H__

/* ---------- headers */

#include <stddef.h>
#include "libjpeg\jpeglib.h"
#include "libjpeg\jerror.h"
#include "libjpeg\jmemsys.h"

/* ---------- constants */

/* ---------- definitions */

class c_jpeg_allocator
{
public:
    virtual ~c_jpeg_allocator();
    virtual long initialize(void) = 0;
    virtual void dispose(void) = 0;
    virtual void * allocate_small(unsigned int size) = 0;
    virtual void free_small(void * buffer, unsigned int size) = 0;
    virtual void * allocate_large(unsigned int size) = 0;
    virtual void free_large(void * buffer, unsigned int size) = 0;
    virtual long get_available_memory(long minimum_bytes_needed, long maximum_bytes_needed, long bytes_already_allocated) = 0;
};

class c_jpeg_operator
{
public:
    c_jpeg_operator(c_jpeg_allocator * allocator)
        : m_allocator(allocator)
    {
    }

    c_jpeg_allocator * get_allocator(void) const
    {
        return m_allocator;
    }

protected:
    c_jpeg_allocator * m_allocator;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __JPEG_MEMORY_H__
