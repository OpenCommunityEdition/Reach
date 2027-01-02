#pragma once
#ifndef __HKPCOMPRESSEDMESHSHAPE_H__
#define __HKPCOMPRESSEDMESHSHAPE_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpNamedMeshMaterialClass.h"
#include "havok/hkpcollide/hkpShapeCollection.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCompressedMeshShape : public hkpShapeCollection
{
public:
    enum MaterialType
    {
        MATERIAL_NONE,
        MATERIAL_SINGLE_VALUE_PER_CHUNK,
        MATERIAL_ONE_BYTE_PER_TRIANGLE,
        MATERIAL_TWO_BYTES_PER_TRIANGLE,
        MATERIAL_FOUR_BYTES_PER_TRIANGLE
    };

    class Chunk
    {
    public:
        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpCompressedMeshShape::Chunk) &&
                hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                    "n == sizeof(hkpCompressedMeshShape::Chunk)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Shape/Compound/Collection/CompressedMesh/hkpCompressedMeshShape.h", 153))
            {
                __debugbreak();
            }
            return storage;
        }

        static void operator delete(void * p)
        {
            if (p)
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Chunk));
        }

        explicit Chunk(hkFinishLoadedObjectFlag flag)
            : m_vertices(flag)
            , m_indices(flag)
            , m_stripLengths(flag)
            , m_weldingInfo(flag)
        {
        }

        void getTriangle(int index, float error, hkVector4 & v1, hkVector4 & v2, hkVector4 & v3) const;
        void getTriangle(int a, int b, int c, float error, hkVector4 & v1, hkVector4 & v2, hkVector4 & v3) const;
        int getNextIndex(int index, int & winding) const;
        void calcAabb(float error, hkAabb & out) const;
        int getNumTriangles();

        hkVector4 m_offset;
        hkArray<hkUint16> m_vertices;
        hkArray<hkUint16> m_indices;
        hkArray<hkUint16> m_stripLengths;
        hkArray<hkUint16> m_weldingInfo;
        hkUint32 m_materialInfo;
        hkUint16 m_reference;
        hkUint16 m_transformIndex;
    };

    struct BigTriangle
    {
        static hkClass const & staticClass();

        hkUint16 m_a;
        hkUint16 m_b;
        hkUint16 m_c;
        hkUint32 m_material;
        hkUint16 m_weldingInfo;
    };

    struct ConvexPiece;

    struct ConvexPiece
    {
        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpCompressedMeshShape::ConvexPiece) &&
                hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                    "n == sizeof(hkpCompressedMeshShape::ConvexPiece)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Shape/Compound/Collection/CompressedMesh/hkpCompressedMeshShape.h", 257))
            {
                __debugbreak();
            }
            return storage;
        }

        static void operator delete(void * p)
        {
            if (p)
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(ConvexPiece));
        }

        explicit ConvexPiece(hkFinishLoadedObjectFlag flag)
            : m_vertices(flag)
            , m_faceVertices(flag)
            , m_faceOffsets(flag)
        {
        }

        void getVertices(float quantization, hkTransform const & transform, hkArray<hkVector4> & vertices) const;

        hkVector4 m_offset;
        hkArray<hkUint16> m_vertices;
        hkArray<hkUint8> m_faceVertices;
        hkArray<hkUint16> m_faceOffsets;
        hkUint16 m_reference;
        hkUint16 m_transformIndex;
    };

    static hkClass const & staticClass();

    hkpCompressedMeshShape(float radius);
    explicit hkpCompressedMeshShape(hkFinishLoadedObjectFlag flag);
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;
    virtual void setWeldingInfo(hkpShapeKey key, short weldingInfo);
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType weldingType);
    hkpMeshMaterial const * getMaterial(hkpShapeKey childShapeKey);
    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;
    void recalcAabb(hkAabb & out);
    void getChunkAabb(Chunk const & chunk, hkAabb & bounds);
    int isValidShapeKey(hkpShapeKey key);

    static int const MAX_CONVEX_VERTICES = 32;
    static int const MAX_CONVEX_FACES = 64;

    int m_bitsPerIndex;
    int m_bitsPerWIndex;
    int m_wIndexMask;
    int m_indexMask;
    float m_radius;
    hkEnum<hkpWeldingUtility::WeldingType, hkUint8> m_weldingType;
    hkEnum<MaterialType, hkUint8> m_materialType;
    hkArray<hkUint32> m_materials;
    hkArray<hkUint16> m_materials16;
    hkArray<hkUint8> m_materials8;
    hkArray<hkTransform> m_transforms;
    hkArray<hkVector4> m_bigVertices;
    hkArray<BigTriangle> m_bigTriangles;
    hkArray<Chunk> m_chunks;
    hkArray<ConvexPiece> m_convexPieces;
    float m_error;
    hkAabb m_bounds;
    hkpMeshMaterial const * m_meshMaterials;
    hkUint16 m_materialStriding;
    hkUint16 m_numMaterials;
    hkArray<hkpNamedMeshMaterial> m_namedMaterials;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOMPRESSEDMESHSHAPE_H__

