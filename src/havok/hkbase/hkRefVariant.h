#pragma once
#ifndef __HKREFVARIANT_H__
#define __HKREFVARIANT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkClass;
class hkReferencedObject;

class hkRefVariant
{
public:
    hkRefVariant();
    explicit hkRefVariant(hkFinishLoadedObjectFlag flag);
    ~hkRefVariant();
    void set(void * object, hkClass const * klass);

private:
    hkReferencedObject * m_object;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKREFVARIANT_H__

