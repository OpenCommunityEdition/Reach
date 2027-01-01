#pragma once
#ifndef __HKPMESHSHAPE_H__
#define __HKPMESHSHAPE_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShapeCollection.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMeshMaterial;

class hkpMeshShape : public hkpShapeCollection
{
public:
    enum MeshShapeIndexStridingType
    {
        INDICES_INVALID, INDICES_INT16, INDICES_INT32, INDICES_MAX_ID
    };

    enum MeshShapeMaterialIndexStridingType
    {
        MATERIAL_INDICES_INVALID, MATERIAL_INDICES_INT8, MATERIAL_INDICES_INT16, MATERIAL_INDICES_MAX_ID
    };

    struct Subpart
    {
        static hkClass const & staticClass();

        float const * m_vertexBase;
        int m_vertexStriding;
        int m_numVertices;
        void const * m_indexBase;
        hkEnum<MeshShapeIndexStridingType, signed char> m_stridingType;
        hkEnum<MeshShapeMaterialIndexStridingType, signed char> m_materialIndexStridingType;
        int m_indexStriding;
        int m_flipAlternateTriangles;
        int m_numTriangles;
        void const * m_materialIndexBase;
        int m_materialIndexStriding;
        hkpMeshMaterial const * m_materialBase;
        int m_materialStriding;
        int m_numMaterials;
        int m_triangleOffset;
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    static void * operator new(unsigned int size, void * storage) { return storage; }

    hkpMeshShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpMeshShape();
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;

    __declspec(align(16)) hkVector4 m_scaling;
    int m_numBitsForSubpartIndex;
    hkArray<Subpart> m_subparts;
    hkArray<unsigned short> m_weldingInfo;
    unsigned char m_weldingType;
    float m_radius;
    int m_pad[3];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMESHSHAPE_H__

