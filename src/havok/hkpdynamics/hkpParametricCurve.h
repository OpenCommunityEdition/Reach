#pragma once

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkpParametricCurve : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpParametricCurve * object = static_cast<hkpParametricCurve *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpParametricCurve(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }
};
