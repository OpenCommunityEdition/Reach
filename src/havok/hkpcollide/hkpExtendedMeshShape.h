#pragma once
#ifndef __HKPEXTENDEDMESHSHAPE_H__
#define __HKPEXTENDEDMESHSHAPE_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkpcollide/hkpMeshMaterialClass.h"
#include "havok/hkpcollide/hkpShapeCollection.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"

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

    enum SubpartType { SUBPART_TRIANGLES, SUBPART_SHAPE };
    enum IndexStridingType { INDICES_INVALID, INDICES_INT8, INDICES_INT16, INDICES_INT32, INDICES_MAX_ID };
    enum MaterialIndexStridingType { MATERIAL_INDICES_INVALID, MATERIAL_INDICES_INT8, MATERIAL_INDICES_INT16, MATERIAL_INDICES_MAX_ID };

    struct Subpart
    {
        explicit Subpart(SubpartType type);
        explicit Subpart(hkFinishLoadedObjectFlag) {}

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpExtendedMeshShape::Subpart) &&
                hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                    "n == sizeof(hkpExtendedMeshShape::Subpart)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Shape/Compound/Collection/ExtendedMeshShape/hkpExtendedMeshShape.h", 70))
            {
                __debugbreak();
            }
            return storage;
        }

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
        TrianglesSubpart();
        explicit TrianglesSubpart(hkFinishLoadedObjectFlag flag) : Subpart(flag) {}

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpExtendedMeshShape::TrianglesSubpart) &&
                hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                    "n == sizeof(hkpExtendedMeshShape::TrianglesSubpart)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Shape/Compound/Collection/ExtendedMeshShape/hkpExtendedMeshShape.h", 119))
            {
                __debugbreak();
            }
            return storage;
        }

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
        ShapesSubpart();
        explicit ShapesSubpart(hkFinishLoadedObjectFlag flag);
        ~ShapesSubpart();

        static void operator delete(void * p)
        {
            if (p)
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(ShapesSubpart));
        }

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpExtendedMeshShape::ShapesSubpart) &&
                hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                    "n == sizeof(hkpExtendedMeshShape::ShapesSubpart)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Shape/Compound/Collection/ExtendedMeshShape/hkpExtendedMeshShape.h", 201))
            {
                __debugbreak();
            }
            return storage;
        }

        static hkClass const & staticClass();
        static hkInternalClassMember const Members[];
        hkArray<hkRefPtr<hkpConvexShape> > m_childShapes;
        __declspec(align(16)) hkQuaternion m_rotation;
        hkVector4 m_translation;
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    static void * operator new(unsigned int nbytes)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
        hkReferencedObject * b = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));
        b->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
        return b;
    }
    static void * operator new(unsigned int, void * storage) { return storage; }
    static void operator delete(void * p);
    hkpExtendedMeshShape(float radius, int numBitsForSubpartIndex);
    virtual void setWeldingInfo(hkpShapeKey key, short info);
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType type);
    virtual int getNumChildShapes() const;
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int sizeLeft) const;
    virtual void addTrianglesSubpart(TrianglesSubpart const & partIn);
    virtual int addShapesSubpart(ShapesSubpart const & partIn);
    int getNumTrianglesSubparts() const;
    int getNumShapesSubparts() const;
    TrianglesSubpart const & getTrianglesSubpartAt(int i) const;
    ShapesSubpart const & getShapesSubpartAt(int i) const;
    SubpartType getSubpartType(hkpShapeKey key) const;
    int getNumBitsForSubpartIndex() const;
    float getRadius() const;
    void recalcAabbExtents();

protected:
    void assertTrianglesSubpartValidity(TrianglesSubpart const & part);
    void assertShapesSubpartValidity(ShapesSubpart const & part);
    TrianglesSubpart * expandOneTriangleSubparts();
    ShapesSubpart * expandOneShapesSubparts();
    int _getNumChildShapesInTrianglesSubpart(TrianglesSubpart const & part, int index) const;
    int _getNumChildShapesInShapesSubpart(ShapesSubpart const & part) const;

public:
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
    hkEnum<hkpWeldingUtility::WeldingType, hkUint8> m_weldingType;
    unsigned int m_defaultCollisionFilterInfo;
    int m_cachedNumChildShapes;
    float m_triangleRadius;
    int m_padding[2];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPEXTENDEDMESHSHAPE_H__

