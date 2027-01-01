#pragma once
#ifndef __HKSUBSTRING_H__
#define __HKSUBSTRING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct hkSubString
{
    hkSubString(char const * str);

    char const * m_start;
    char const * m_end;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSUBSTRING_H__

