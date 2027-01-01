#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"

class hkxEdgeSelectionChannel : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxEdgeSelectionChannel * object = static_cast<hkxEdgeSelectionChannel *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxEdgeSelectionChannel(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_selectedEdges(flag)
    {
    }

    hkArray<int> m_selectedEdges;
};
