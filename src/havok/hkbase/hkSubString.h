#pragma once
#ifndef __HKSUBSTRING_H__
#define __HKSUBSTRING_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"

/* ---------- constants */

/* ---------- definitions */

struct hkSubString
{
    hkSubString(char const * str);

    hkSubString() : m_start(HK_NULL), m_end(HK_NULL) {}
    hkSubString(char const * start, char const * end) : m_start(start), m_end(end) {}
    void operator=(hkSubString const & other)
    {
        m_start = other.m_start;
        m_end = other.m_end;
    }

    hkBool operator==(hkSubString const & other) const;
    unsigned int calcHash() const;
    hkBool operator==(char const * text) const;
    int length() const;
    void set(char const * start, int length);
    int getInt() const;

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

