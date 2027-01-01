#pragma once
#ifndef __HKDEEPCOPIER_H__
#define __HKDEEPCOPIER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkserialize/hkObjectCopier.h"

class hkVtableClassRegistry;
class hkTypeInfoRegistry;

namespace hkDeepCopier
{
    void * deepCopy(void const * object, hkClass const & klass, hkPointerMap<void const *, void *> * copies,
        hkVtableClassRegistry * vtables, hkTypeInfoRegistry * types, hkObjectCopier::Flags flags);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDEEPCOPIER_H__

