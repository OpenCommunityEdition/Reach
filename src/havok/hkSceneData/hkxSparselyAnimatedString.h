#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkStringPtr.h"

class hkxSparselyAnimatedString : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxSparselyAnimatedString * object = static_cast<hkxSparselyAnimatedString *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxSparselyAnimatedString(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_strings(flag), m_times(flag)
    {
    }

    hkArray<hkStringPtr> m_strings;
    hkArray<float> m_times;
};
