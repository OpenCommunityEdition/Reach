#include "havok/hkpcollide/hkpMeshShapeClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const MeshShapeIndexStridingTypeItems[] =
{
    { hkpMeshShape::INDICES_INVALID, "INDICES_INVALID" },
    { hkpMeshShape::INDICES_INT16, "INDICES_INT16" },
    { hkpMeshShape::INDICES_INT32, "INDICES_INT32" },
    { hkpMeshShape::INDICES_MAX_ID, "INDICES_MAX_ID" },
};

static hkInternalClassEnumItem const MeshShapeMaterialIndexStridingTypeItems[] =
{
    { hkpMeshShape::MATERIAL_INDICES_INVALID, "MATERIAL_INDICES_INVALID" },
    { hkpMeshShape::MATERIAL_INDICES_INT8, "MATERIAL_INDICES_INT8" },
    { hkpMeshShape::MATERIAL_INDICES_INT16, "MATERIAL_INDICES_INT16" },
    { hkpMeshShape::MATERIAL_INDICES_MAX_ID, "MATERIAL_INDICES_MAX_ID" },
};

static hkInternalClassEnum const hkpMeshShapeEnums[] =
{
    { "MeshShapeIndexStridingType", MeshShapeIndexStridingTypeItems, 4, 0, 0 },
    { "MeshShapeMaterialIndexStridingType", MeshShapeMaterialIndexStridingTypeItems, 4, 0, 0 }
};

hkClassEnum const * hkpMeshShapeMeshShapeIndexStridingTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpMeshShapeEnums[0]);
hkClassEnum const * hkpMeshShapeMeshShapeMaterialIndexStridingTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpMeshShapeEnums[1]);

static hkInternalClassMember hkpMeshShape_SubpartClass_Members[] =
{
    { "vertexBase", 0, 0, 20, 0, 0, 1024, offsetof(hkpMeshShape::Subpart, m_vertexBase), 0 },
    { "vertexStriding", 0, 0, 7, 0, 0, 0, offsetof(hkpMeshShape::Subpart, m_vertexStriding), 0 },
    { "numVertices", 0, 0, 7, 0, 0, 0, offsetof(hkpMeshShape::Subpart, m_numVertices), 0 },
    { "indexBase", 0, 0, 20, 0, 0, 1024, offsetof(hkpMeshShape::Subpart, m_indexBase), 0 },
    { "stridingType", 0, hkpMeshShapeMeshShapeIndexStridingTypeEnum, 24, 3, 0, 0, offsetof(hkpMeshShape::Subpart, m_stridingType), 0 },
    { "materialIndexStridingType", 0, hkpMeshShapeMeshShapeMaterialIndexStridingTypeEnum, 24, 3, 0, 0, offsetof(hkpMeshShape::Subpart, m_materialIndexStridingType), 0 },
    { "indexStriding", 0, 0, 7, 0, 0, 0, offsetof(hkpMeshShape::Subpart, m_indexStriding), 0 },
    { "flipAlternateTriangles", 0, 0, 7, 0, 0, 0, offsetof(hkpMeshShape::Subpart, m_flipAlternateTriangles), 0 },
    { "numTriangles", 0, 0, 7, 0, 0, 0, offsetof(hkpMeshShape::Subpart, m_numTriangles), 0 },
    { "materialIndexBase", 0, 0, 20, 0, 0, 1024, offsetof(hkpMeshShape::Subpart, m_materialIndexBase), 0 },
    { "materialIndexStriding", 0, 0, 7, 0, 0, 0, offsetof(hkpMeshShape::Subpart, m_materialIndexStriding), 0 },
    { "materialBase", 0, 0, 20, 0, 0, 1024, offsetof(hkpMeshShape::Subpart, m_materialBase), 0 },
    { "materialStriding", 0, 0, 7, 0, 0, 0, offsetof(hkpMeshShape::Subpart, m_materialStriding), 0 },
    { "numMaterials", 0, 0, 7, 0, 0, 0, offsetof(hkpMeshShape::Subpart, m_numMaterials), 0 },
    { "triangleOffset", 0, 0, 7, 0, 0, 0, offsetof(hkpMeshShape::Subpart, m_triangleOffset), 0 },
};

static hkpMeshShapeSubpartDefaults const subpartDefaults =
{
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, offsetof(hkpMeshShapeSubpartDefaults, triangleOffset) },
    -1
};

hkClass const hkpMeshShapeSubpartClass(
    "hkpMeshShapeSubpart", 0, sizeof(hkpMeshShape::Subpart), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMeshShape_SubpartClass_Members), 15, &subpartDefaults, 0, 0, 0);

hkClass const & hkpMeshShape::Subpart::staticClass()
{
    return hkpMeshShapeSubpartClass;
}

void cleanupLoadedObjecthkpMeshShapeSubpart(void * object)
{
    static_cast<hkpMeshShape::Subpart *>(object)->~Subpart();
}

hkTypeInfo const hkpMeshShapeSubpartTypeInfo("hkpMeshShapeSubpart", 0, cleanupLoadedObjecthkpMeshShapeSubpart, 0);

hkInternalClassMember const hkpMeshShape::Members[] =
{
    { "scaling", 0, 0, 12, 0, 0, 0, offsetof(hkpMeshShape, m_scaling), 0 },
    { "numBitsForSubpartIndex", 0, 0, 7, 0, 0, 0, offsetof(hkpMeshShape, m_numBitsForSubpartIndex), 0 },
    { "subparts", &hkpMeshShapeSubpartClass, 0, 22, 25, 0, 0, offsetof(hkpMeshShape, m_subparts), 0 },
    { "weldingInfo", 0, 0, 22, 6, 0, 0, offsetof(hkpMeshShape, m_weldingInfo), 0 },
    { "weldingType", 0, hkpWeldingUtilityWeldingTypeEnum, 24, 4, 0, 0, offsetof(hkpMeshShape, m_weldingType), 0 },
    { "radius", 0, 0, 11, 0, 0, 0, offsetof(hkpMeshShape, m_radius), 0 },
    { "pad", 0, 0, 7, 0, 3, 0, offsetof(hkpMeshShape, m_pad), 0 }
};

static hkpMeshShapeDefaults const meshDefaults =
{
    { -1, -1, -1, -1, offsetof(hkpMeshShapeDefaults, weldingType), -1, -1 },
    6
};

hkClass const hkpMeshShapeClass(
    "hkpMeshShape", &hkpShapeCollectionClass, sizeof(hkpMeshShape), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpMeshShapeEnums), 2,
    reinterpret_cast<hkClassMember const *>(hkpMeshShape::Members), 7, &meshDefaults, 0, 0, 0);

hkClass const & hkpMeshShape::staticClass()
{
    return hkpMeshShapeClass;
}

void finishLoadedObjecthkpMeshShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMeshShape(flag);
}

void cleanupLoadedObjecthkpMeshShape(void * object)
{
    static_cast<hkpMeshShape *>(object)->~hkpMeshShape();
}

void const * getVtablehkpMeshShape()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        __declspec(align(16)) char bytes[sizeof(hkpMeshShape)];
    } storage;
    new (storage.bytes) hkpMeshShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpMeshShapeTypeInfo("hkpMeshShape", finishLoadedObjecthkpMeshShape, cleanupLoadedObjecthkpMeshShape, getVtablehkpMeshShape());
