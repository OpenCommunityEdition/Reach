#pragma once
#ifndef __HKPSTORAGEMESHSHAPE_H__
#define __HKPSTORAGEMESHSHAPE_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpMeshShape.h"

/* ---------- constants */

/* ---------- definitions */

class hkpStorageMeshShape : public hkpMeshShape
{
public:
    struct SubpartStorage : public hkReferencedObject
    {
    public:
        static hkClass const & staticClass();
        static void * operator new(unsigned int, void * storage) { return storage; }
        static void * operator new(unsigned int size);
        static void operator delete(void * p);
        SubpartStorage();
        explicit SubpartStorage(hkFinishLoadedObjectFlag flag);
        virtual ~SubpartStorage();

        hkArray<float> m_vertices;
        hkArray<unsigned short> m_indices16;
        hkArray<unsigned int> m_indices32;
        hkArray<unsigned char> m_materialIndices;
        hkArray<unsigned int> m_materials;
        hkArray<unsigned short> m_materialIndices16;
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    hkpStorageMeshShape(float radius, int numBitsForSubpartIndex);
    explicit hkpStorageMeshShape(hkpMeshShape const * original);
    virtual void addSubpart(Subpart const & partIn);
    explicit hkpStorageMeshShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpStorageMeshShape();

    hkArray<SubpartStorage *> m_storage;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSTORAGEMESHSHAPE_H__

