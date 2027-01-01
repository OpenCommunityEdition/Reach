#pragma once
#ifndef __HKPCONVEXVERTICESCONNECTIVITY_H__
#define __HKPCONVEXVERTICESCONNECTIVITY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkpConvexVerticesConnectivity : public hkReferencedObject
{
public:
    virtual void clear();
    void addFace(int * indices, int numIndices);
    hkBool isClosed() const;
    int getNumFaces() const;

    static hkClass const & staticClass();
    static void * operator new(unsigned int size, void * storage) { return storage; }
    static void operator delete(void * memory)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(memory);
        hkMemoryRouter::getInstance().heap().blockFree(memory, object->m_memSizeAndFlags);
    }

    explicit hkpConvexVerticesConnectivity(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_vertexIndices(flag), m_numVerticesPerFace(flag)
    {
    }

    hkArray<unsigned short> m_vertexIndices;
    hkArray<unsigned char> m_numVerticesPerFace;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONVEXVERTICESCONNECTIVITY_H__

