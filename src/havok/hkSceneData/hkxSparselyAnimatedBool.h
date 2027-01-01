#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"

class hkxSparselyAnimatedBool : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxSparselyAnimatedBool * object = static_cast<hkxSparselyAnimatedBool *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxSparselyAnimatedBool(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_bools(flag), m_times(flag)
    {
    }

    hkArray<hkBool> m_bools;
    hkArray<float> m_times;
};
