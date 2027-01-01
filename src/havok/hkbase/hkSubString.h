#pragma once
#ifndef __HKSUBSTRING_H__
#define __HKSUBSTRING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct hkSubString
{
    hkSubString(char const * str);

    void empty()
    {
        m_start = 0;
        m_end = 0;
    }

    char const * m_start;
    char const * m_end;
};

/* ---------- prototypes */

class hkOstream;
hkOstream & operator<<(hkOstream & stream, hkSubString const & str);

/* ---------- globals */

/* ---------- public code */

#endif // __HKSUBSTRING_H__

