#pragma once
#ifndef __HKSTRINGPTR_H__
#define __HKSTRINGPTR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkStringPtr
{
public:
    hkStringPtr();
    explicit hkStringPtr(hkFinishLoadedObjectFlag flag);
    ~hkStringPtr();
    char const * cString() const;
    operator char const *() const { return cString(); }

private:
    char const * m_stringAndFlag;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTRINGPTR_H__

