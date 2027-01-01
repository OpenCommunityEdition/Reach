#pragma once
#ifndef __HKXMESHSECTION_H__
#define __HKXMESHSECTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkRefVariant.h"

class hkVector4;
struct hkGeometry;
class hkxVertexBuffer;
class hkxIndexBuffer;
class hkxMaterial;

class hkxMeshSection : public hkReferencedObject
{
public:
    hkxMeshSection(hkxMeshSection const & other);
    unsigned int getNumTriangles() const;
    void getTriangleIndices(unsigned int triangle, unsigned int & a, unsigned int & b, unsigned int & c) const;
    void collectVertexPositions(hkArray<hkVector4> & vertices) const;
    void appendGeometry(hkGeometry & geometry, int materialIndex);

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxMeshSection * object = static_cast<hkxMeshSection *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxMeshSection(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_vertexBuffer(flag), m_indexBuffers(flag), m_material(flag), m_userChannels(flag)
    {
    }

    hkRefPtr<hkxVertexBuffer> m_vertexBuffer;
    hkArray<hkRefPtr<hkxIndexBuffer> > m_indexBuffers;
    hkRefPtr<hkxMaterial> m_material;
    hkArray<hkRefVariant> m_userChannels;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMESHSECTION_H__

