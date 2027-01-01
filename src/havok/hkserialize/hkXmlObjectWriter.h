#pragma once
#ifndef __HKXMLOBJECTWRITER_H__
#define __HKXMLOBJECTWRITER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkStreamWriter.h"

class hkRelocationInfo;

class hkObjectWriter : public hkReferencedObject
{
public:
    hkObjectWriter();
    virtual ~hkObjectWriter();
    static void operator delete(void * ptr);

    virtual hkResult writeObject(hkStreamWriter * writer, void const * object, hkClass const & klass, hkRelocationInfo & relocations) = 0;
    virtual hkResult writeRaw(hkStreamWriter * writer, void const * data, int size) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMLOBJECTWRITER_H__

