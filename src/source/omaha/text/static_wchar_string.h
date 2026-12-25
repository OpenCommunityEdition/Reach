#pragma once
#ifndef __STATIC_WCHAR_STRING_H__
#define __STATIC_WCHAR_STRING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<long k_maximum_count>
class c_static_wchar_string
{
public:
    c_static_wchar_string(void);
    void clear(void);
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

#endif // __STATIC_WCHAR_STRING_H__
