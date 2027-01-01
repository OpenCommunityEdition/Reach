#pragma once
#ifndef __HKIARCHIVE_H__
#define __HKIARCHIVE_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkIArchive : public hkReferencedObject
{
public:
    unsigned char read8u();
    hkBool isOk() const;
    void readArrayGeneric(void * buffer, int elementSize, int count);

    unsigned __int64 read64u()
    {
        unsigned __int64 value;
        readArrayGeneric(&value, sizeof(value), 1);
        return value;
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKIARCHIVE_H__

