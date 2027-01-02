#pragma once
#ifndef __HKOBJECTINSPECTOR_H__
#define __HKOBJECTINSPECTOR_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkResult.h"

/* ---------- constants */

/* ---------- definitions */

class hkClass;

namespace hkObjectInspector
{
    struct Pointer
    {
        void ** location;
        hkClass const * klass;
    };

    class ObjectListener
    {
    public:
        virtual ~ObjectListener() {}
        virtual hkResult objectCallback(void const * objP, hkClass const & klass, hkArray<Pointer, hkContainerTempAllocator> & containedPointers) = 0;
    };
}

/* ---------- prototypes */

namespace hkObjectInspector
{
    hkResult getPointers(void const * object, hkClass const & klass, hkArray<Pointer, hkContainerTempAllocator> & outContainedPointers);
    hkResult walkPointers(void const * object, hkClass const & klass, ObjectListener * listener);
}

/* ---------- globals */

/* ---------- public code */

#endif // __HKOBJECTINSPECTOR_H__

