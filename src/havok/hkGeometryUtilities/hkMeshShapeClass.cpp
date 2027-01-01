#include "havok/hkGeometryUtilities/hkMeshShapeClass.h"
#include <stddef.h>

hkClass const hkMeshMaterialClass(
    "hkMeshMaterial", &hkReferencedObjectClass, sizeof(hkMeshMaterial), 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0);

static hkInternalClassEnumItem const MeshSectionIndexTypeItems[] =
{
    { hkMeshSection::INDEX_TYPE_NONE, "INDEX_TYPE_NONE" },
    { hkMeshSection::INDEX_TYPE_UINT16, "INDEX_TYPE_UINT16" },
    { hkMeshSection::INDEX_TYPE_UINT32, "INDEX_TYPE_UINT32" }
};

static hkInternalClassEnumItem const PrimitiveTypeItems[] =
{
    { hkMeshSection::PRIMITIVE_TYPE_UNKNOWN, "PRIMITIVE_TYPE_UNKNOWN" },
    { hkMeshSection::PRIMITIVE_TYPE_POINT_LIST, "PRIMITIVE_TYPE_POINT_LIST" },
    { hkMeshSection::PRIMITIVE_TYPE_LINE_LIST, "PRIMITIVE_TYPE_LINE_LIST" },
    { hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST, "PRIMITIVE_TYPE_TRIANGLE_LIST" },
    { hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP, "PRIMITIVE_TYPE_TRIANGLE_STRIP" }
};

static hkInternalClassEnum const hkMeshSectionEnums[] =
{
    { "MeshSectionIndexType", MeshSectionIndexTypeItems, 3, 0, 0 },
    { "PrimitiveType", PrimitiveTypeItems, 5, 0, 0 }
};

hkClassEnum const * hkMeshSectionMeshSectionIndexTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkMeshSectionEnums[0]);
hkClassEnum const * hkMeshSectionPrimitiveTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkMeshSectionEnums[1]);

static hkInternalClassMember hkMeshSectionClass_Members[] =
{
    { "primitiveType", 0, hkMeshSectionPrimitiveTypeEnum, 24, 4, 0, 0, offsetof(hkMeshSection, m_primitiveType), 0 },
    { "numPrimitives", 0, 0, 7, 0, 0, 0, offsetof(hkMeshSection, m_numPrimitives), 0 },
    { "numIndices", 0, 0, 7, 0, 0, 0, offsetof(hkMeshSection, m_numIndices), 0 },
    { "vertexStartIndex", 0, 0, 7, 0, 0, 0, offsetof(hkMeshSection, m_vertexStartIndex), 0 },
    { "transformIndex", 0, 0, 7, 0, 0, 0, offsetof(hkMeshSection, m_transformIndex), 0 },
    { "indexType", 0, hkMeshSectionMeshSectionIndexTypeEnum, 24, 4, 0, 0, offsetof(hkMeshSection, m_indexType), 0 },
    { "indices", 0, 0, 20, 0, 0, 1024, offsetof(hkMeshSection, m_indices), 0 },
    { "vertexBuffer", &hkMeshVertexBufferClass, 0, 20, 25, 0, 0, offsetof(hkMeshSection, m_vertexBuffer), 0 },
    { "material", &hkMeshMaterialClass, 0, 20, 25, 0, 0, offsetof(hkMeshSection, m_material), 0 },
    { "sectionIndex", 0, 0, 7, 0, 0, 0, offsetof(hkMeshSection, m_sectionIndex), 0 },
};

hkClass const hkMeshSectionClass(
    "hkMeshSection", 0, sizeof(hkMeshSection), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkMeshSectionEnums), 2,
    reinterpret_cast<hkClassMember const *>(hkMeshSectionClass_Members), 10, 0, 0, 0, 1);

hkClass const & hkMeshSection::staticClass()
{
    return hkMeshSectionClass;
}

void cleanupLoadedObjecthkMeshSection(void * object)
{
    static_cast<hkMeshSection *>(object)->~hkMeshSection();
}

hkTypeInfo const hkMeshSectionTypeInfo("hkMeshSection", 0, cleanupLoadedObjecthkMeshSection, 0);

static hkInternalClassMember hkMeshSectionCinfoClass_Members[] =
{
    { "vertexBuffer", &hkMeshVertexBufferClass, 0, 20, 25, 0, 0, offsetof(hkMeshSectionCinfo, m_vertexBuffer), 0 },
    { "material", &hkMeshMaterialClass, 0, 20, 25, 0, 0, offsetof(hkMeshSectionCinfo, m_material), 0 },
    { "primitiveType", 0, hkMeshSectionPrimitiveTypeEnum, 24, 4, 0, 0, offsetof(hkMeshSectionCinfo, m_primitiveType), 0 },
    { "numPrimitives", 0, 0, 7, 0, 0, 0, offsetof(hkMeshSectionCinfo, m_numPrimitives), 0 },
    { "indexType", 0, hkMeshSectionMeshSectionIndexTypeEnum, 24, 4, 0, 0, offsetof(hkMeshSectionCinfo, m_indexType), 0 },
    { "indices", 0, 0, 20, 0, 0, 1024, offsetof(hkMeshSectionCinfo, m_indices), 0 },
    { "vertexStartIndex", 0, 0, 7, 0, 0, 0, offsetof(hkMeshSectionCinfo, m_vertexStartIndex), 0 },
    { "transformIndex", 0, 0, 7, 0, 0, 0, offsetof(hkMeshSectionCinfo, m_transformIndex), 0 },
};

hkClass const hkMeshSectionCinfoClass(
    "hkMeshSectionCinfo", 0, sizeof(hkMeshSectionCinfo), 0, 0,
    0, 0,
    reinterpret_cast<hkClassMember const *>(hkMeshSectionCinfoClass_Members), 8, 0, 0, 0, 1);

hkClass const & hkMeshSectionCinfo::staticClass()
{
    return hkMeshSectionCinfoClass;
}

void cleanupLoadedObjecthkMeshSectionCinfo(void * object)
{
    static_cast<hkMeshSectionCinfo *>(object)->~hkMeshSectionCinfo();
}

hkTypeInfo const hkMeshSectionCinfoTypeInfo("hkMeshSectionCinfo", 0, cleanupLoadedObjecthkMeshSectionCinfo, 0);

static hkInternalClassEnumItem const AccessFlagsItems[] =
{
    { hkMeshShape::ACCESS_INDICES, "ACCESS_INDICES" },
    { hkMeshShape::ACCESS_VERTEX_BUFFER, "ACCESS_VERTEX_BUFFER" }
};

static hkInternalClassEnum const hkMeshShapeEnums[] =
{
    { "AccessFlags", AccessFlagsItems, 2, 0, 0 }
};

hkClassEnum const * hkMeshShapeAccessFlagsEnum = reinterpret_cast<hkClassEnum const *>(hkMeshShapeEnums);

hkClass const hkMeshShapeClass(
    "hkMeshShape", &hkReferencedObjectClass, sizeof(hkMeshShape), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkMeshShapeEnums), 1, 0, 0, 0, 0, 0, 0);
