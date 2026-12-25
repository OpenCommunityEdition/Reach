#pragma once
#ifndef __STATIC_WCHAR_STRING_H__
#define __STATIC_WCHAR_STRING_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

/* ---------- definitions */

template<long k_maximum_count>
class c_static_wchar_string
{
public:
    c_static_wchar_string(void);
    void clear(void);
    void set_bounded(wchar_t const * string, long length);
    wchar_t const * get_string(void) const;
    wchar_t * copy_to(wchar_t * buffer, unsigned int buffer_size) const;
    operator wchar_t const *(void) const;
    unsigned int max_length(void) const
    {
        return k_maximum_count;
    }

private:
    wchar_t m_string[k_maximum_count];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<long k_maximum_count>
void c_static_wchar_string<k_maximum_count>::set_bounded(wchar_t const * string, long length)
{
    long bounded_count = MIN(length + 1, NUMBEROF(m_string));
    ustrnzcpy(m_string, string, bounded_count);
}

#endif // __STATIC_WCHAR_STRING_H__
