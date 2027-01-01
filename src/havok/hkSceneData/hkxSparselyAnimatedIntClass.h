#pragma once
#ifndef __HKXSPARSELYANIMATEDINTCLASS_H__
#define __HKXSPARSELYANIMATEDINTCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkxSparselyAnimatedInt : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxSparselyAnimatedInt * object = static_cast<hkxSparselyAnimatedInt *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxSparselyAnimatedInt(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_ints(flag), m_times(flag)
    {
    }

    hkArray<int> m_ints;
    hkArray<float> m_times;
};

extern hkClass const hkxSparselyAnimatedIntClass;

extern hkClass const hkReferencedObjectClass;
extern hkTypeInfo const hkxSparselyAnimatedIntTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXSPARSELYANIMATEDINTCLASS_H__

