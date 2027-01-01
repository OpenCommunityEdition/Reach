#pragma once
#ifndef __HKPSTORAGEEXTENDEDMESHSHAPE_H__
#define __HKPSTORAGEEXTENDEDMESHSHAPE_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpExtendedMeshShape.h"

/* ---------- constants */

/* ---------- definitions */

class hkpNamedMeshMaterial;

class hkpStorageExtendedMeshShape : public hkpExtendedMeshShape
{
public:
    struct Material : public hkpMeshMaterial
    {
        static hkClass const & staticClass();
        static void * operator new(unsigned int n, void * p);
        hkHalf m_restitution;
        hkHalf m_friction;
        unsigned long m_userData;
    };

    struct MeshSubpartStorage : public hkReferencedObject
    {
        static hkClass const & staticClass();
        static void * operator new(unsigned int, void * storage) { return storage; }
        static void * operator new(unsigned int size);
        static void operator delete(void * p);
        MeshSubpartStorage();
        explicit MeshSubpartStorage(hkFinishLoadedObjectFlag flag);
        virtual ~MeshSubpartStorage();

        hkArray<hkVector4> m_vertices;
        hkArray<hkUint8> m_indices8;
        hkArray<hkUint16> m_indices16;
        hkArray<unsigned int> m_indices32;
        hkArray<hkUint8> m_materialIndices;
        hkArray<Material> m_materials;
        hkArray<hkpNamedMeshMaterial> m_namedMaterials;
        hkArray<hkUint16> m_materialIndices16;
    };

    struct ShapeSubpartStorage : public hkReferencedObject
    {
        static hkClass const & staticClass();
        static void * operator new(unsigned int, void * storage) { return storage; }
        static void * operator new(unsigned int size);
        static void operator delete(void * p);
        ShapeSubpartStorage();
        explicit ShapeSubpartStorage(hkFinishLoadedObjectFlag flag);
        virtual ~ShapeSubpartStorage();

        hkArray<hkUint8> m_materialIndices;
        hkArray<Material> m_materials;
        hkArray<hkUint16> m_materialIndices16;
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    hkpStorageExtendedMeshShape(float radius, int numBitsForSubpartIndex);
    explicit hkpStorageExtendedMeshShape(hkpExtendedMeshShape const * original);
    virtual void addTrianglesSubpart(TrianglesSubpart const & partIn);
    virtual int addShapesSubpart(ShapesSubpart const & partIn);
    explicit hkpStorageExtendedMeshShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpStorageExtendedMeshShape();

    hkArray<MeshSubpartStorage *> m_meshstorage;
    hkArray<ShapeSubpartStorage *> m_shapestorage;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSTORAGEEXTENDEDMESHSHAPE_H__

