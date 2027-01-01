#pragma once
#ifndef __HKPEXTENDEDMESHSHAPE_H__
#define __HKPEXTENDEDMESHSHAPE_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkpcollide/hkpMeshMaterialClass.h"
#include "havok/hkpcollide/hkpShapeCollection.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConvexShape;
template<typename T> class hkRefPtr;

class hkpExtendedMeshShape : public hkpShapeCollection
{
public:
    enum SubpartType;
    enum MaterialIndexStridingType;
    enum IndexStridingType;

    struct Subpart
    {
        static hkClass const & staticClass();
        hkEnum<SubpartType, hkInt8> m_type;
        hkEnum<MaterialIndexStridingType, hkInt8> m_materialIndexStridingType;
        hkInt16 m_materialStriding;
        void const * m_materialIndexBase;
        hkUint16 m_materialIndexStriding;
        hkUint16 m_numMaterials;
        hkpMeshMaterial const * m_materialBase;
        hkClass const * m_materialClass;
    };

    struct TrianglesSubpart : public Subpart
    {
        static hkClass const & staticClass();
        int m_numTriangleShapes;
        float const * m_vertexBase;
        int m_vertexStriding;
        int m_numVertices;
        __declspec(align(16)) hkVector4 m_extrusion;
        void const * m_indexBase;
        int m_indexStriding;
        hkEnum<IndexStridingType, hkInt8> m_stridingType;
        hkInt8 m_flipAlternateTriangles;
        int m_triangleOffset;
        unsigned long m_userData;
    };

    struct ShapesSubpart : public Subpart
    {
        static hkClass const & staticClass();
        static hkInternalClassMember const Members[];
        hkArray<hkRefPtr<hkpConvexShape> > m_childShapes;
        __declspec(align(16)) hkQuaternion m_rotation;
        hkVector4 m_translation;
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    static void * operator new(unsigned int, void * storage) { return storage; }
    explicit hkpExtendedMeshShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpExtendedMeshShape();
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;

    TrianglesSubpart m_embeddedTrianglesSubpart;
    hkVector4 m_scaling;
    hkVector4 m_aabbHalfExtents;
    hkVector4 m_aabbCenter;
    int m_numBitsForSubpartIndex;
    hkArray<TrianglesSubpart> m_trianglesSubparts;
    hkArray<ShapesSubpart> m_shapesSubparts;
    hkArray<hkUint16> m_weldingInfo;
    hkUint8 m_weldingType;
    unsigned int m_defaultCollisionFilterInfo;
    int m_cachedNumChildShapes;
    float m_triangleRadius;
    int m_padding[2];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPEXTENDEDMESHSHAPE_H__

