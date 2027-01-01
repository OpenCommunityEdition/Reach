#pragma once
#ifndef __HKVTABLECLASSREGISTRY_H__
#define __HKVTABLECLASSREGISTRY_H__

/* ---------- headers */
#include "havok\hkbase\hkReferencedObject.h"


/* ---------- constants */

/* ---------- definitions */
class hkVtableClassRegistry : public hkReferencedObject
{
public:
    virtual ~hkVtableClassRegistry();
    virtual void registerVtable(void const * vtable, hkClass const * cls);
    virtual hkClass const * getClassFromVirtualInstance(void const * object) const;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKVTABLECLASSREGISTRY_H__

