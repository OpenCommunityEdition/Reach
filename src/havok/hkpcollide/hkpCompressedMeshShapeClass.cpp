/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <stddef.h>
#include "havok/hkpcollide/hkpCompressedMeshShapeClass.h"

/* ---------- globals */

static hkInternalClassEnumItem const hkpCompressedMeshShapeMaterialTypeItems[] =
{
    { hkpCompressedMeshShape::MATERIAL_NONE, "MATERIAL_NONE" },
    { hkpCompressedMeshShape::MATERIAL_SINGLE_VALUE_PER_CHUNK, "MATERIAL_SINGLE_VALUE_PER_CHUNK" },
    { hkpCompressedMeshShape::MATERIAL_ONE_BYTE_PER_TRIANGLE, "MATERIAL_ONE_BYTE_PER_TRIANGLE" },
    { hkpCompressedMeshShape::MATERIAL_TWO_BYTES_PER_TRIANGLE, "MATERIAL_TWO_BYTES_PER_TRIANGLE" },
    { hkpCompressedMeshShape::MATERIAL_FOUR_BYTES_PER_TRIANGLE, "MATERIAL_FOUR_BYTES_PER_TRIANGLE" },
};

static hkInternalClassEnum const hkpCompressedMeshShapeEnums[] =
{
    { "MaterialType", hkpCompressedMeshShapeMaterialTypeItems, 5, 0, 0 },
};

hkClassEnum const * const hkpCompressedMeshShapeMaterialTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpCompressedMeshShapeEnums[0]);

static hkInternalClassMember const hkpCompressedMeshShape_ChunkClass_Members[] =
{
    { "offset", 0, 0, 12, 0, 0, 0, offsetof(hkpCompressedMeshShape::Chunk, m_offset), 0 },
    { "vertices", 0, 0, 22, 6, 0, 0, offsetof(hkpCompressedMeshShape::Chunk, m_vertices), 0 },
    { "indices", 0, 0, 22, 6, 0, 0, offsetof(hkpCompressedMeshShape::Chunk, m_indices), 0 },
    { "stripLengths", 0, 0, 22, 6, 0, 0, offsetof(hkpCompressedMeshShape::Chunk, m_stripLengths), 0 },
    { "weldingInfo", 0, 0, 22, 6, 0, 0, offsetof(hkpCompressedMeshShape::Chunk, m_weldingInfo), 0 },
    { "materialInfo", 0, 0, 8, 0, 0, 0, offsetof(hkpCompressedMeshShape::Chunk, m_materialInfo), 0 },
    { "reference", 0, 0, 6, 0, 0, 0, offsetof(hkpCompressedMeshShape::Chunk, m_reference), 0 },
    { "transformIndex", 0, 0, 6, 0, 0, 0, offsetof(hkpCompressedMeshShape::Chunk, m_transformIndex), 0 },
};

hkClass const hkpCompressedMeshShapeChunkClass(
    "hkpCompressedMeshShapeChunk", 0, sizeof(hkpCompressedMeshShape::Chunk), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpCompressedMeshShape_ChunkClass_Members), 8, 0, 0, 0, 4);

hkClass const & hkpCompressedMeshShape::Chunk::staticClass()
{
    return hkpCompressedMeshShapeChunkClass;
}

void finishLoadedObjecthkpCompressedMeshShapeChunk(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCompressedMeshShape::Chunk(flag);
}

void cleanupLoadedObjecthkpCompressedMeshShapeChunk(void * object)
{
    static_cast<hkpCompressedMeshShape::Chunk *>(object)->~Chunk();
}

hkTypeInfo const hkpCompressedMeshShapeChunkTypeInfo("hkpCompressedMeshShapeChunk", finishLoadedObjecthkpCompressedMeshShapeChunk, cleanupLoadedObjecthkpCompressedMeshShapeChunk, 0);

static hkInternalClassMember const hkpCompressedMeshShape_BigTriangleClass_Members[] =
{
    { "a", 0, 0, 6, 0, 0, 0, offsetof(hkpCompressedMeshShape::BigTriangle, m_a), 0 },
    { "b", 0, 0, 6, 0, 0, 0, offsetof(hkpCompressedMeshShape::BigTriangle, m_b), 0 },
    { "c", 0, 0, 6, 0, 0, 0, offsetof(hkpCompressedMeshShape::BigTriangle, m_c), 0 },
    { "material", 0, 0, 8, 0, 0, 0, offsetof(hkpCompressedMeshShape::BigTriangle, m_material), 0 },
    { "weldingInfo", 0, 0, 6, 0, 0, 0, offsetof(hkpCompressedMeshShape::BigTriangle, m_weldingInfo), 0 },
};

hkClass const hkpCompressedMeshShapeBigTriangleClass(
    "hkpCompressedMeshShapeBigTriangle", 0, sizeof(hkpCompressedMeshShape::BigTriangle), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpCompressedMeshShape_BigTriangleClass_Members), 5, 0, 0, 0, 1);

hkClass const & hkpCompressedMeshShape::BigTriangle::staticClass()
{
    return hkpCompressedMeshShapeBigTriangleClass;
}

void cleanupLoadedObjecthkpCompressedMeshShapeBigTriangle(void * object)
{
    static_cast<hkpCompressedMeshShape::BigTriangle *>(object)->~BigTriangle();
}

hkTypeInfo const hkpCompressedMeshShapeBigTriangleTypeInfo("hkpCompressedMeshShapeBigTriangle", 0, cleanupLoadedObjecthkpCompressedMeshShapeBigTriangle, 0);

static hkInternalClassMember const hkpCompressedMeshShape_ConvexPieceClass_Members[] =
{
    { "offset", 0, 0, 12, 0, 0, 0, offsetof(hkpCompressedMeshShape::ConvexPiece, m_offset), 0 },
    { "vertices", 0, 0, 22, 6, 0, 0, offsetof(hkpCompressedMeshShape::ConvexPiece, m_vertices), 0 },
    { "faceVertices", 0, 0, 22, 4, 0, 0, offsetof(hkpCompressedMeshShape::ConvexPiece, m_faceVertices), 0 },
    { "faceOffsets", 0, 0, 22, 6, 0, 0, offsetof(hkpCompressedMeshShape::ConvexPiece, m_faceOffsets), 0 },
    { "reference", 0, 0, 6, 0, 0, 0, offsetof(hkpCompressedMeshShape::ConvexPiece, m_reference), 0 },
    { "transformIndex", 0, 0, 6, 0, 0, 0, offsetof(hkpCompressedMeshShape::ConvexPiece, m_transformIndex), 0 },
};

hkClass const hkpCompressedMeshShapeConvexPieceClass(
    "hkpCompressedMeshShapeConvexPiece", 0, sizeof(hkpCompressedMeshShape::ConvexPiece), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpCompressedMeshShape_ConvexPieceClass_Members), 6, 0, 0, 0, 3);

hkClass const & hkpCompressedMeshShape::ConvexPiece::staticClass()
{
    return hkpCompressedMeshShapeConvexPieceClass;
}

void finishLoadedObjecthkpCompressedMeshShapeConvexPiece(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCompressedMeshShape::ConvexPiece(flag);
}

void cleanupLoadedObjecthkpCompressedMeshShapeConvexPiece(void * object)
{
    static_cast<hkpCompressedMeshShape::ConvexPiece *>(object)->~ConvexPiece();
}

hkTypeInfo const hkpCompressedMeshShapeConvexPieceTypeInfo("hkpCompressedMeshShapeConvexPiece", finishLoadedObjecthkpCompressedMeshShapeConvexPiece, cleanupLoadedObjecthkpCompressedMeshShapeConvexPiece, 0);

static hkpCompressedMeshShapeDefaults const compressedMeshShapeDefaults =
{
    { -1, -1, -1, -1, -1, offsetof(hkpCompressedMeshShapeDefaults, weldingType), -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    hkpWeldingUtility::WELDING_TYPE_NONE
};

static hkInternalClassMember const hkpCompressedMeshShapeClass_Members[] =
{
    { "bitsPerIndex", 0, 0, 7, 0, 0, 0, offsetof(hkpCompressedMeshShape, m_bitsPerIndex), 0 },
    { "bitsPerWIndex", 0, 0, 7, 0, 0, 0, offsetof(hkpCompressedMeshShape, m_bitsPerWIndex), 0 },
    { "wIndexMask", 0, 0, 7, 0, 0, 0, offsetof(hkpCompressedMeshShape, m_wIndexMask), 0 },
    { "indexMask", 0, 0, 7, 0, 0, 0, offsetof(hkpCompressedMeshShape, m_indexMask), 0 },
    { "radius", 0, 0, 11, 0, 0, 0, offsetof(hkpCompressedMeshShape, m_radius), 0 },
    { "weldingType", 0, hkpWeldingUtilityWeldingTypeEnum, 24, 4, 0, 0, offsetof(hkpCompressedMeshShape, m_weldingType), 0 },
    { "materialType", 0, hkpCompressedMeshShapeMaterialTypeEnum, 24, 4, 0, 0, offsetof(hkpCompressedMeshShape, m_materialType), 0 },
    { "materials", 0, 0, 22, 8, 0, 0, offsetof(hkpCompressedMeshShape, m_materials), 0 },
    { "materials16", 0, 0, 22, 6, 0, 0, offsetof(hkpCompressedMeshShape, m_materials16), 0 },
    { "materials8", 0, 0, 22, 4, 0, 0, offsetof(hkpCompressedMeshShape, m_materials8), 0 },
    { "transforms", 0, 0, 22, 18, 0, 0, offsetof(hkpCompressedMeshShape, m_transforms), 0 },
    { "bigVertices", 0, 0, 22, 12, 0, 0, offsetof(hkpCompressedMeshShape, m_bigVertices), 0 },
    { "bigTriangles", &hkpCompressedMeshShapeBigTriangleClass, 0, 22, 25, 0, 0, offsetof(hkpCompressedMeshShape, m_bigTriangles), 0 },
    { "chunks", &hkpCompressedMeshShapeChunkClass, 0, 22, 25, 0, 0, offsetof(hkpCompressedMeshShape, m_chunks), 0 },
    { "convexPieces", &hkpCompressedMeshShapeConvexPieceClass, 0, 22, 25, 0, 0, offsetof(hkpCompressedMeshShape, m_convexPieces), 0 },
    { "error", 0, 0, 11, 0, 0, 0, offsetof(hkpCompressedMeshShape, m_error), 0 },
    { "bounds", &hkAabbClass, 0, 25, 0, 0, 0, offsetof(hkpCompressedMeshShape, m_bounds), 0 },
    { "meshMaterials", 0, 0, 20, 0, 0, 1024, offsetof(hkpCompressedMeshShape, m_meshMaterials), 0 },
    { "materialStriding", 0, 0, 6, 0, 0, 0, offsetof(hkpCompressedMeshShape, m_materialStriding), 0 },
    { "numMaterials", 0, 0, 6, 0, 0, 0, offsetof(hkpCompressedMeshShape, m_numMaterials), 0 },
    { "namedMaterials", &hkpNamedMeshMaterialClass, 0, 22, 25, 0, 0, offsetof(hkpCompressedMeshShape, m_namedMaterials), 0 },
};

hkClass const hkpCompressedMeshShapeClass(
    "hkpCompressedMeshShape", &hkpShapeCollectionClass, sizeof(hkpCompressedMeshShape), 0, 0, reinterpret_cast<hkClassEnum const *>(hkpCompressedMeshShapeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpCompressedMeshShapeClass_Members), 21, &compressedMeshShapeDefaults, 0, 0, 8);

hkClass const & hkpCompressedMeshShape::staticClass()
{
    return hkpCompressedMeshShapeClass;
}

void finishLoadedObjecthkpCompressedMeshShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCompressedMeshShape(flag);
}

void cleanupLoadedObjecthkpCompressedMeshShape(void * object)
{
    static_cast<hkpCompressedMeshShape *>(object)->~hkpCompressedMeshShape();
}

void const * getVtablehkpCompressedMeshShape()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        __declspec(align(16)) char bytes[sizeof(hkpCompressedMeshShape)];
    } storage;
    new (storage.bytes) hkpCompressedMeshShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpCompressedMeshShapeTypeInfo("hkpCompressedMeshShape", finishLoadedObjecthkpCompressedMeshShape, cleanupLoadedObjecthkpCompressedMeshShape, getVtablehkpCompressedMeshShape());
