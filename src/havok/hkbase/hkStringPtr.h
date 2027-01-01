#pragma once
#ifndef __HKSTRINGPTR_H__
#define __HKSTRINGPTR_H__

/* ---------- headers */

#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(char const * s);
    hkStringPtr(char const * s, int length);
    hkStringPtr(hkStringPtr const & other);
    explicit hkStringPtr(hkFinishLoadedObjectFlag flag);
    ~hkStringPtr();
    hkStringPtr & operator=(char const * string);

    int compareTo(char const * s) const;
    int operator!=(char const * str) const { return compareTo(str) != 0; }
    int operator==(char const * str) const;
    hkStringPtr & operator=(hkStringPtr const & other);
    int getLength() const;
    void printf(char const * format, ...);
    void set(char const * s, int length);
    char const * cString() const;
    operator char const *() const { return cString(); }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkStringPtr));
        }
    }

private:
    char const * m_stringAndFlag;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTRINGPTR_H__

