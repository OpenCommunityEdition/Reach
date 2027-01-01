#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"

class hkxVertexVectorDataChannel : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxVertexVectorDataChannel * object = static_cast<hkxVertexVectorDataChannel *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxVertexVectorDataChannel(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_perVertexVectors(flag)
    {
    }

    hkArray<hkVector4> m_perVertexVectors;
};
