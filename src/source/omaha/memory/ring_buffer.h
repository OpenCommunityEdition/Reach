#ifndef __RING_BUFFER_H__
#define __RING_BUFFER_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

class c_ring_buffer
{
private:
    long m_size;
    long m_first_element;
    long m_count;
public:
    long size(void) const;
    long count(void) const;
    long first_element(void) const;
    void clear(void);
    long add_elements(long count);
    long remove_elements(long count);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RING_BUFFER_H__

