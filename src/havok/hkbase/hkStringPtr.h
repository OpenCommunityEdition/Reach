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
    explicit hkStringPtr(hkFinishLoadedObjectFlag flag);
    ~hkStringPtr();
    hkStringPtr & operator=(char const * string);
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

