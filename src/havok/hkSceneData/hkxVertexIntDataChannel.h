#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"

class hkxVertexIntDataChannel : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxVertexIntDataChannel * object = static_cast<hkxVertexIntDataChannel *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxVertexIntDataChannel(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_perVertexInts(flag)
    {
    }

    hkArray<int> m_perVertexInts;
};
