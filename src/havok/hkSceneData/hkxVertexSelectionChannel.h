#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"

class hkxVertexSelectionChannel : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxVertexSelectionChannel * object = static_cast<hkxVertexSelectionChannel *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxVertexSelectionChannel(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_selectedVertices(flag)
    {
    }

    hkArray<int> m_selectedVertices;
};
