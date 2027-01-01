/* ---------- headers */

#include <stddef.h>

#include "havok\hkpcollide\hkpStorageExtendedMeshShapeClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpStorageExtendedMeshShape_MaterialClass_Members[] =
{
    { "restitution", 0, 0, 32, 0, 0, 0, offsetof(hkpStorageExtendedMeshShape::Material, m_restitution), 0 },
    { "friction", 0, 0, 32, 0, 0, 0, offsetof(hkpStorageExtendedMeshShape::Material, m_friction), 0 },
    { "userData", 0, 0, 30, 0, 0, 0, offsetof(hkpStorageExtendedMeshShape::Material, m_userData), 0 },
};

hkClass const hkpStorageExtendedMeshShapeMaterialClass(
    "hkpStorageExtendedMeshShapeMaterial", &hkpMeshMaterialClass, sizeof(hkpStorageExtendedMeshShape::Material), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStorageExtendedMeshShape_MaterialClass_Members), 3, 0, 0, 0, 1);

hkClass const & hkpStorageExtendedMeshShape::Material::staticClass()
{
    return hkpStorageExtendedMeshShapeMaterialClass;
}

void cleanupLoadedObjecthkpStorageExtendedMeshShapeMaterial(void * object)
{
    static_cast<hkpStorageExtendedMeshShape::Material *>(object)->~Material();
}

hkTypeInfo const hkpStorageExtendedMeshShapeMaterialTypeInfo("hkpStorageExtendedMeshShapeMaterial", 0, cleanupLoadedObjecthkpStorageExtendedMeshShapeMaterial, 0);

static hkInternalClassMember const hkpStorageExtendedMeshShape_MeshSubpartStorageClass_Members[] =
{
    { "vertices", 0, 0, 22, 12, 0, 0, offsetof(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_vertices), 0 },
    { "indices8", 0, 0, 22, 4, 0, 0, offsetof(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_indices8), 0 },
    { "indices16", 0, 0, 22, 6, 0, 0, offsetof(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_indices16), 0 },
    { "indices32", 0, 0, 22, 8, 0, 0, offsetof(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_indices32), 0 },
    { "materialIndices", 0, 0, 22, 4, 0, 0, offsetof(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_materialIndices), 0 },
    { "materials", &hkpStorageExtendedMeshShapeMaterialClass, 0, 22, 25, 0, 0, offsetof(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_materials), 0 },
    { "namedMaterials", &hkpNamedMeshMaterialClass, 0, 22, 25, 0, 0, offsetof(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_namedMaterials), 0 },
    { "materialIndices16", 0, 0, 22, 6, 0, 0, offsetof(hkpStorageExtendedMeshShape::MeshSubpartStorage, m_materialIndices16), 0 },
};

hkClass const hkpStorageExtendedMeshShapeMeshSubpartStorageClass(
    "hkpStorageExtendedMeshShapeMeshSubpartStorage", &hkReferencedObjectClass, sizeof(hkpStorageExtendedMeshShape::MeshSubpartStorage), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStorageExtendedMeshShape_MeshSubpartStorageClass_Members), 8, 0, 0, 0, 3);

hkClass const & hkpStorageExtendedMeshShape::MeshSubpartStorage::staticClass()
{
    return hkpStorageExtendedMeshShapeMeshSubpartStorageClass;
}

void finishLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpStorageExtendedMeshShape::MeshSubpartStorage(flag);
}

void cleanupLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage(void * object)
{
    static_cast<hkpStorageExtendedMeshShape::MeshSubpartStorage *>(object)->~MeshSubpartStorage();
}

void const * getVtablehkpStorageExtendedMeshShapeMeshSubpartStorage()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        __declspec(align(16)) char bytes[sizeof(hkpStorageExtendedMeshShape::MeshSubpartStorage)];
    } storage;
    new (storage.bytes) hkpStorageExtendedMeshShape::MeshSubpartStorage(flag);
    return storage.vtable;
}

hkTypeInfo const hkpStorageExtendedMeshShapeMeshSubpartStorageTypeInfo("hkpStorageExtendedMeshShapeMeshSubpartStorage", finishLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage, cleanupLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage, getVtablehkpStorageExtendedMeshShapeMeshSubpartStorage());

static hkInternalClassMember const hkpStorageExtendedMeshShape_ShapeSubpartStorageClass_Members[] =
{
    { "materialIndices", 0, 0, 22, 4, 0, 0, offsetof(hkpStorageExtendedMeshShape::ShapeSubpartStorage, m_materialIndices), 0 },
    { "materials", &hkpStorageExtendedMeshShapeMaterialClass, 0, 22, 25, 0, 0, offsetof(hkpStorageExtendedMeshShape::ShapeSubpartStorage, m_materials), 0 },
    { "materialIndices16", 0, 0, 22, 6, 0, 0, offsetof(hkpStorageExtendedMeshShape::ShapeSubpartStorage, m_materialIndices16), 0 },
};

hkClass const hkpStorageExtendedMeshShapeShapeSubpartStorageClass(
    "hkpStorageExtendedMeshShapeShapeSubpartStorage", &hkReferencedObjectClass, sizeof(hkpStorageExtendedMeshShape::ShapeSubpartStorage), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStorageExtendedMeshShape_ShapeSubpartStorageClass_Members), 3, 0, 0, 0, 2);

hkClass const & hkpStorageExtendedMeshShape::ShapeSubpartStorage::staticClass()
{
    return hkpStorageExtendedMeshShapeShapeSubpartStorageClass;
}

void finishLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpStorageExtendedMeshShape::ShapeSubpartStorage(flag);
}

void cleanupLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage(void * object)
{
    static_cast<hkpStorageExtendedMeshShape::ShapeSubpartStorage *>(object)->~ShapeSubpartStorage();
}

void const * getVtablehkpStorageExtendedMeshShapeShapeSubpartStorage()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        __declspec(align(16)) char bytes[sizeof(hkpStorageExtendedMeshShape::ShapeSubpartStorage)];
    } storage;
    new (storage.bytes) hkpStorageExtendedMeshShape::ShapeSubpartStorage(flag);
    return storage.vtable;
}

hkTypeInfo const hkpStorageExtendedMeshShapeShapeSubpartStorageTypeInfo("hkpStorageExtendedMeshShapeShapeSubpartStorage", finishLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage, cleanupLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage, getVtablehkpStorageExtendedMeshShapeShapeSubpartStorage());

hkInternalClassMember const hkpStorageExtendedMeshShape::Members[] =
{
    { "meshstorage", &hkpStorageExtendedMeshShapeMeshSubpartStorageClass, 0, 22, 20, 0, 0, offsetof(hkpStorageExtendedMeshShape, m_meshstorage), 0 },
    { "shapestorage", &hkpStorageExtendedMeshShapeShapeSubpartStorageClass, 0, 22, 20, 0, 0, offsetof(hkpStorageExtendedMeshShape, m_shapestorage), 0 },
};

hkClass const hkpStorageExtendedMeshShapeClass(
    "hkpStorageExtendedMeshShape", &hkpExtendedMeshShapeClass, sizeof(hkpStorageExtendedMeshShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStorageExtendedMeshShape::Members), 2, 0, 0, 0, 0);

hkClass const & hkpStorageExtendedMeshShape::staticClass()
{
    return hkpStorageExtendedMeshShapeClass;
}

void finishLoadedObjecthkpStorageExtendedMeshShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpStorageExtendedMeshShape(flag);
}

void cleanupLoadedObjecthkpStorageExtendedMeshShape(void * object)
{
    static_cast<hkpStorageExtendedMeshShape *>(object)->~hkpStorageExtendedMeshShape();
}

void const * getVtablehkpStorageExtendedMeshShape()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        __declspec(align(16)) char bytes[sizeof(hkpStorageExtendedMeshShape)];
    } storage;
    new (storage.bytes) hkpStorageExtendedMeshShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpStorageExtendedMeshShapeTypeInfo("hkpStorageExtendedMeshShape", finishLoadedObjecthkpStorageExtendedMeshShape, cleanupLoadedObjecthkpStorageExtendedMeshShape, getVtablehkpStorageExtendedMeshShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpStorageExtendedMeshShape::Members; // "?Members@hkpStorageExtendedMeshShape@@2QBUhkInternalClassMember@@B"
// class hkClass const hkpStorageExtendedMeshShapeMaterialClass; // "?hkpStorageExtendedMeshShapeMaterialClass@@3VhkClass@@B"
// class hkTypeInfo const hkpStorageExtendedMeshShapeMaterialTypeInfo; // "?hkpStorageExtendedMeshShapeMaterialTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpStorageExtendedMeshShapeMeshSubpartStorageClass; // "?hkpStorageExtendedMeshShapeMeshSubpartStorageClass@@3VhkClass@@B"
// class hkTypeInfo const hkpStorageExtendedMeshShapeMeshSubpartStorageTypeInfo; // "?hkpStorageExtendedMeshShapeMeshSubpartStorageTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpStorageExtendedMeshShapeShapeSubpartStorageClass; // "?hkpStorageExtendedMeshShapeShapeSubpartStorageClass@@3VhkClass@@B"
// class hkTypeInfo const hkpStorageExtendedMeshShapeShapeSubpartStorageTypeInfo; // "?hkpStorageExtendedMeshShapeShapeSubpartStorageTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpStorageExtendedMeshShapeClass; // "?hkpStorageExtendedMeshShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpStorageExtendedMeshShapeTypeInfo; // "?hkpStorageExtendedMeshShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpStorageExtendedMeshShape::Material::staticClass(void);
// public: static class hkClass const & hkpStorageExtendedMeshShape::MeshSubpartStorage::staticClass(void);
// public: static class hkClass const & hkpStorageExtendedMeshShape::ShapeSubpartStorage::staticClass(void);
// public: static class hkClass const & hkpStorageExtendedMeshShape::staticClass(void);
// void cleanupLoadedObjecthkpStorageExtendedMeshShapeMaterial(void *);
// void finishLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage(void *, int);
// void cleanupLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage(void *);
// void const * getVtablehkpStorageExtendedMeshShapeMeshSubpartStorage(void);
// void finishLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage(void *, int);
// void cleanupLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage(void *);
// void const * getVtablehkpStorageExtendedMeshShapeShapeSubpartStorage(void);
// void finishLoadedObjecthkpStorageExtendedMeshShape(void *, int);
// void cleanupLoadedObjecthkpStorageExtendedMeshShape(void *);
// void const * getVtablehkpStorageExtendedMeshShape(void);
// public: static void * hkpStorageExtendedMeshShape::MeshSubpartStorage::operator new(unsigned int, void *);
// public: static void * hkpStorageExtendedMeshShape::ShapeSubpartStorage::operator new(unsigned int, void *);
// public: static void * hkpExtendedMeshShape::operator new(unsigned int, void *);

//public: static class hkClass const & hkpStorageExtendedMeshShape::Material::staticClass(void)
//{
//    mangled_ppc("?staticClass@Material@hkpStorageExtendedMeshShape@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpStorageExtendedMeshShape::MeshSubpartStorage::staticClass(void)
//{
//    mangled_ppc("?staticClass@MeshSubpartStorage@hkpStorageExtendedMeshShape@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpStorageExtendedMeshShape::ShapeSubpartStorage::staticClass(void)
//{
//    mangled_ppc("?staticClass@ShapeSubpartStorage@hkpStorageExtendedMeshShape@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpStorageExtendedMeshShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpStorageExtendedMeshShape@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpStorageExtendedMeshShapeMaterial(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpStorageExtendedMeshShapeMaterial@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpStorageExtendedMeshShapeMeshSubpartStorage@@YAXPAX@Z");
//};

//void const * getVtablehkpStorageExtendedMeshShapeMeshSubpartStorage(void)
//{
//    mangled_ppc("?getVtablehkpStorageExtendedMeshShapeMeshSubpartStorage@@YAPBXXZ");
//};

//void finishLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpStorageExtendedMeshShapeShapeSubpartStorage@@YAXPAX@Z");
//};

//void const * getVtablehkpStorageExtendedMeshShapeShapeSubpartStorage(void)
//{
//    mangled_ppc("?getVtablehkpStorageExtendedMeshShapeShapeSubpartStorage@@YAPBXXZ");
//};

//void finishLoadedObjecthkpStorageExtendedMeshShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpStorageExtendedMeshShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpStorageExtendedMeshShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpStorageExtendedMeshShape@@YAXPAX@Z");
//};

//void const * getVtablehkpStorageExtendedMeshShape(void)
//{
//    mangled_ppc("?getVtablehkpStorageExtendedMeshShape@@YAPBXXZ");
//};

//public: static void * hkpStorageExtendedMeshShape::MeshSubpartStorage::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2MeshSubpartStorage@hkpStorageExtendedMeshShape@@SAPAXIPAX@Z");
//};

//public: static void * hkpStorageExtendedMeshShape::ShapeSubpartStorage::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2ShapeSubpartStorage@hkpStorageExtendedMeshShape@@SAPAXIPAX@Z");
//};

//public: static void * hkpExtendedMeshShape::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpExtendedMeshShape@@SAPAXIPAX@Z");
//};

