/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <stddef.h>
#include "havok/hkpcollide/hkpExtendedMeshShapeClass.h"

/* ---------- globals */

static hkInternalClassEnumItem const hkpExtendedMeshShapeIndexStridingTypeItems[] =
{
    { hkpExtendedMeshShape::INDICES_INVALID, "INDICES_INVALID" },
    { hkpExtendedMeshShape::INDICES_INT8, "INDICES_INT8" },
    { hkpExtendedMeshShape::INDICES_INT16, "INDICES_INT16" },
    { hkpExtendedMeshShape::INDICES_INT32, "INDICES_INT32" },
    { hkpExtendedMeshShape::INDICES_MAX_ID, "INDICES_MAX_ID" },
};

static hkInternalClassEnumItem const hkpExtendedMeshShapeMaterialIndexStridingTypeItems[] =
{
    { hkpExtendedMeshShape::MATERIAL_INDICES_INVALID, "MATERIAL_INDICES_INVALID" },
    { hkpExtendedMeshShape::MATERIAL_INDICES_INT8, "MATERIAL_INDICES_INT8" },
    { hkpExtendedMeshShape::MATERIAL_INDICES_INT16, "MATERIAL_INDICES_INT16" },
    { hkpExtendedMeshShape::MATERIAL_INDICES_MAX_ID, "MATERIAL_INDICES_MAX_ID" },
};

static hkInternalClassEnumItem const hkpExtendedMeshShapeSubpartTypeItems[] =
{
    { hkpExtendedMeshShape::SUBPART_TRIANGLES, "SUBPART_TRIANGLES" },
    { hkpExtendedMeshShape::SUBPART_SHAPE, "SUBPART_SHAPE" },
};

static hkInternalClassEnum const hkpExtendedMeshShapeEnums[] =
{
    { "IndexStridingType", hkpExtendedMeshShapeIndexStridingTypeItems, 5, 0, 0 },
    { "MaterialIndexStridingType", hkpExtendedMeshShapeMaterialIndexStridingTypeItems, 4, 0, 0 },
    { "SubpartType", hkpExtendedMeshShapeSubpartTypeItems, 2, 0, 0 },
};

hkClassEnum const * const hkpExtendedMeshShapeIndexStridingTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpExtendedMeshShapeEnums[0]);
hkClassEnum const * const hkpExtendedMeshShapeMaterialIndexStridingTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpExtendedMeshShapeEnums[1]);
hkClassEnum const * const hkpExtendedMeshShapeSubpartTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpExtendedMeshShapeEnums[2]);

static hkpExtendedMeshShapeTrianglesSubpartDefaults const trianglesSubpartDefaults =
{
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, offsetof(hkpExtendedMeshShapeTrianglesSubpartDefaults, triangleOffset), -1 },
    -1
};

static hkInternalClassMember const hkpExtendedMeshShape_SubpartClass_Members[] =
{
    { "type", 0, hkpExtendedMeshShapeSubpartTypeEnum, 24, 3, 0, 0, offsetof(hkpExtendedMeshShape::Subpart, m_type), 0 },
    { "materialIndexStridingType", 0, hkpExtendedMeshShapeMaterialIndexStridingTypeEnum, 24, 3, 0, 0, offsetof(hkpExtendedMeshShape::Subpart, m_materialIndexStridingType), 0 },
    { "materialStriding", 0, 0, 5, 0, 0, 0, offsetof(hkpExtendedMeshShape::Subpart, m_materialStriding), 0 },
    { "materialIndexBase", 0, 0, 20, 0, 0, 1024, offsetof(hkpExtendedMeshShape::Subpart, m_materialIndexBase), 0 },
    { "materialIndexStriding", 0, 0, 6, 0, 0, 0, offsetof(hkpExtendedMeshShape::Subpart, m_materialIndexStriding), 0 },
    { "numMaterials", 0, 0, 6, 0, 0, 0, offsetof(hkpExtendedMeshShape::Subpart, m_numMaterials), 0 },
    { "materialBase", 0, 0, 20, 0, 0, 1024, offsetof(hkpExtendedMeshShape::Subpart, m_materialBase), 0 },
    { "materialClass", 0, 0, 20, 0, 0, 1024, offsetof(hkpExtendedMeshShape::Subpart, m_materialClass), 0 },
};

hkClass const hkpExtendedMeshShapeSubpartClass(
    "hkpExtendedMeshShapeSubpart", 0, sizeof(hkpExtendedMeshShape::Subpart), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpExtendedMeshShape_SubpartClass_Members), 8, 0, 0, 0, 0);

hkClass const & hkpExtendedMeshShape::Subpart::staticClass()
{
    return hkpExtendedMeshShapeSubpartClass;
}

void finishLoadedObjecthkpExtendedMeshShapeSubpart(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpExtendedMeshShape::Subpart(flag);
}

void cleanupLoadedObjecthkpExtendedMeshShapeSubpart(void * object)
{
    static_cast<hkpExtendedMeshShape::Subpart *>(object)->~Subpart();
}

hkTypeInfo const hkpExtendedMeshShapeSubpartTypeInfo("hkpExtendedMeshShapeSubpart", finishLoadedObjecthkpExtendedMeshShapeSubpart, cleanupLoadedObjecthkpExtendedMeshShapeSubpart, 0);

static hkInternalClassMember const hkpExtendedMeshShape_TrianglesSubpartClass_Members[] =
{
    { "numTriangleShapes", 0, 0, 7, 0, 0, 0, offsetof(hkpExtendedMeshShape::TrianglesSubpart, m_numTriangleShapes), 0 },
    { "vertexBase", 0, 0, 20, 0, 0, 1024, offsetof(hkpExtendedMeshShape::TrianglesSubpart, m_vertexBase), 0 },
    { "vertexStriding", 0, 0, 7, 0, 0, 0, offsetof(hkpExtendedMeshShape::TrianglesSubpart, m_vertexStriding), 0 },
    { "numVertices", 0, 0, 7, 0, 0, 0, offsetof(hkpExtendedMeshShape::TrianglesSubpart, m_numVertices), 0 },
    { "extrusion", 0, 0, 12, 0, 0, 0, offsetof(hkpExtendedMeshShape::TrianglesSubpart, m_extrusion), 0 },
    { "indexBase", 0, 0, 20, 0, 0, 1024, offsetof(hkpExtendedMeshShape::TrianglesSubpart, m_indexBase), 0 },
    { "indexStriding", 0, 0, 7, 0, 0, 0, offsetof(hkpExtendedMeshShape::TrianglesSubpart, m_indexStriding), 0 },
    { "stridingType", 0, hkpExtendedMeshShapeIndexStridingTypeEnum, 24, 3, 0, 0, offsetof(hkpExtendedMeshShape::TrianglesSubpart, m_stridingType), 0 },
    { "flipAlternateTriangles", 0, 0, 3, 0, 0, 0, offsetof(hkpExtendedMeshShape::TrianglesSubpart, m_flipAlternateTriangles), 0 },
    { "triangleOffset", 0, 0, 7, 0, 0, 0, offsetof(hkpExtendedMeshShape::TrianglesSubpart, m_triangleOffset), 0 },
    { "userData", 0, 0, 30, 0, 0, 0, offsetof(hkpExtendedMeshShape::TrianglesSubpart, m_userData), 0 },
};

hkClass const hkpExtendedMeshShapeTrianglesSubpartClass(
    "hkpExtendedMeshShapeTrianglesSubpart", &hkpExtendedMeshShapeSubpartClass, sizeof(hkpExtendedMeshShape::TrianglesSubpart), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpExtendedMeshShape_TrianglesSubpartClass_Members), 11, &trianglesSubpartDefaults, 0, 0, 2);

hkClass const & hkpExtendedMeshShape::TrianglesSubpart::staticClass()
{
    return hkpExtendedMeshShapeTrianglesSubpartClass;
}

void finishLoadedObjecthkpExtendedMeshShapeTrianglesSubpart(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpExtendedMeshShape::TrianglesSubpart(flag);
}

void cleanupLoadedObjecthkpExtendedMeshShapeTrianglesSubpart(void * object)
{
    static_cast<hkpExtendedMeshShape::TrianglesSubpart *>(object)->~TrianglesSubpart();
}

hkTypeInfo const hkpExtendedMeshShapeTrianglesSubpartTypeInfo("hkpExtendedMeshShapeTrianglesSubpart", finishLoadedObjecthkpExtendedMeshShapeTrianglesSubpart, cleanupLoadedObjecthkpExtendedMeshShapeTrianglesSubpart, 0);

hkInternalClassMember const hkpExtendedMeshShape::ShapesSubpart::Members[] =
{
    { "childShapes", &hkpConvexShapeClass, 0, 22, 20, 0, 0, offsetof(hkpExtendedMeshShape::ShapesSubpart, m_childShapes), 0 },
    { "rotation", 0, 0, 13, 0, 0, 0, offsetof(hkpExtendedMeshShape::ShapesSubpart, m_rotation), 0 },
    { "translation", 0, 0, 12, 0, 0, 0, offsetof(hkpExtendedMeshShape::ShapesSubpart, m_translation), 0 },
};

hkClass const hkpExtendedMeshShapeShapesSubpartClass(
    "hkpExtendedMeshShapeShapesSubpart", &hkpExtendedMeshShapeSubpartClass, sizeof(hkpExtendedMeshShape::ShapesSubpart), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpExtendedMeshShape::ShapesSubpart::Members), 3, 0, 0, 0, 1);

hkClass const & hkpExtendedMeshShape::ShapesSubpart::staticClass()
{
    return hkpExtendedMeshShapeShapesSubpartClass;
}

void finishLoadedObjecthkpExtendedMeshShapeShapesSubpart(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpExtendedMeshShape::ShapesSubpart(flag);
}

void cleanupLoadedObjecthkpExtendedMeshShapeShapesSubpart(void * object)
{
    static_cast<hkpExtendedMeshShape::ShapesSubpart *>(object)->~ShapesSubpart();
}

hkTypeInfo const hkpExtendedMeshShapeShapesSubpartTypeInfo("hkpExtendedMeshShapeShapesSubpart", finishLoadedObjecthkpExtendedMeshShapeShapesSubpart, cleanupLoadedObjecthkpExtendedMeshShapeShapesSubpart, 0);

static hkpExtendedMeshShapeDefaults const extendedMeshShapeDefaults =
{
    { -1, -1, -1, -1, -1, -1, -1, -1, offsetof(hkpExtendedMeshShapeDefaults, weldingType), -1,
        offsetof(hkpExtendedMeshShapeDefaults, cachedNumChildShapes), -1, -1 },
    hkpWeldingUtility::WELDING_TYPE_NONE, -1
};

hkInternalClassMember const hkpExtendedMeshShape::Members[] =
{
    { "embeddedTrianglesSubpart", &hkpExtendedMeshShapeTrianglesSubpartClass, 0, 25, 0, 0, 0, offsetof(hkpExtendedMeshShape, m_embeddedTrianglesSubpart), 0 },
    { "scaling", 0, 0, 12, 0, 0, 0, offsetof(hkpExtendedMeshShape, m_scaling), 0 },
    { "aabbHalfExtents", 0, 0, 12, 0, 0, 0, offsetof(hkpExtendedMeshShape, m_aabbHalfExtents), 0 },
    { "aabbCenter", 0, 0, 12, 0, 0, 0, offsetof(hkpExtendedMeshShape, m_aabbCenter), 0 },
    { "numBitsForSubpartIndex", 0, 0, 7, 0, 0, 0, offsetof(hkpExtendedMeshShape, m_numBitsForSubpartIndex), 0 },
    { "trianglesSubparts", &hkpExtendedMeshShapeTrianglesSubpartClass, 0, 22, 25, 0, 0, offsetof(hkpExtendedMeshShape, m_trianglesSubparts), 0 },
    { "shapesSubparts", &hkpExtendedMeshShapeShapesSubpartClass, 0, 22, 25, 0, 0, offsetof(hkpExtendedMeshShape, m_shapesSubparts), 0 },
    { "weldingInfo", 0, 0, 22, 6, 0, 0, offsetof(hkpExtendedMeshShape, m_weldingInfo), 0 },
    { "weldingType", 0, hkpWeldingUtilityWeldingTypeEnum, 24, 4, 0, 0, offsetof(hkpExtendedMeshShape, m_weldingType), 0 },
    { "defaultCollisionFilterInfo", 0, 0, 8, 0, 0, 0, offsetof(hkpExtendedMeshShape, m_defaultCollisionFilterInfo), 0 },
    { "cachedNumChildShapes", 0, 0, 7, 0, 0, 0, offsetof(hkpExtendedMeshShape, m_cachedNumChildShapes), 0 },
    { "triangleRadius", 0, 0, 11, 0, 0, 0, offsetof(hkpExtendedMeshShape, m_triangleRadius), 0 },
    { "padding", 0, 0, 7, 0, 2, 1024, offsetof(hkpExtendedMeshShape, m_padding), 0 },
};

hkClass const hkpExtendedMeshShapeClass(
    "hkpExtendedMeshShape", &hkpShapeCollectionClass, sizeof(hkpExtendedMeshShape), 0, 0, reinterpret_cast<hkClassEnum const *>(hkpExtendedMeshShapeEnums), 3,
    reinterpret_cast<hkClassMember const *>(hkpExtendedMeshShape::Members), 13, &extendedMeshShapeDefaults, 0, 0, 2);

hkClass const & hkpExtendedMeshShape::staticClass()
{
    return hkpExtendedMeshShapeClass;
}

void finishLoadedObjecthkpExtendedMeshShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpExtendedMeshShape(flag);
}

void cleanupLoadedObjecthkpExtendedMeshShape(void * object)
{
    static_cast<hkpExtendedMeshShape *>(object)->~hkpExtendedMeshShape();
}

void const * getVtablehkpExtendedMeshShape()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        __declspec(align(16)) char bytes[sizeof(hkpExtendedMeshShape)];
    } storage;
    new (storage.bytes) hkpExtendedMeshShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpExtendedMeshShapeTypeInfo("hkpExtendedMeshShape", finishLoadedObjecthkpExtendedMeshShape, cleanupLoadedObjecthkpExtendedMeshShape, getVtablehkpExtendedMeshShape());
