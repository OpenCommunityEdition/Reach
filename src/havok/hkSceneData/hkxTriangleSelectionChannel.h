#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"

class hkxTriangleSelectionChannel : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxTriangleSelectionChannel * object = static_cast<hkxTriangleSelectionChannel *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxTriangleSelectionChannel(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_selectedTriangles(flag)
    {
    }

    hkArray<int> m_selectedTriangles;
};
