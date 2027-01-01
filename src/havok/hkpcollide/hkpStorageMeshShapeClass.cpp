/* ---------- headers */

#include <stddef.h>

#include "havok\hkpcollide\hkpStorageMeshShapeClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpStorageMeshShape_SubpartStorageClass_Members[] =
{
    { "vertices", 0, 0, 22, 11, 0, 0, offsetof(hkpStorageMeshShape::SubpartStorage, m_vertices), 0 },
    { "indices16", 0, 0, 22, 6, 0, 0, offsetof(hkpStorageMeshShape::SubpartStorage, m_indices16), 0 },
    { "indices32", 0, 0, 22, 8, 0, 0, offsetof(hkpStorageMeshShape::SubpartStorage, m_indices32), 0 },
    { "materialIndices", 0, 0, 22, 4, 0, 0, offsetof(hkpStorageMeshShape::SubpartStorage, m_materialIndices), 0 },
    { "materials", 0, 0, 22, 8, 0, 0, offsetof(hkpStorageMeshShape::SubpartStorage, m_materials), 0 },
    { "materialIndices16", 0, 0, 22, 6, 0, 0, offsetof(hkpStorageMeshShape::SubpartStorage, m_materialIndices16), 0 },
};

hkClass const hkpStorageMeshShapeSubpartStorageClass(
    "hkpStorageMeshShapeSubpartStorage", &hkReferencedObjectClass, sizeof(hkpStorageMeshShape::SubpartStorage), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStorageMeshShape_SubpartStorageClass_Members), 6, 0, 0, 0, 0);

hkClass const & hkpStorageMeshShape::SubpartStorage::staticClass()
{
    return hkpStorageMeshShapeSubpartStorageClass;
}

void finishLoadedObjecthkpStorageMeshShapeSubpartStorage(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpStorageMeshShape::SubpartStorage(flag);
}

void cleanupLoadedObjecthkpStorageMeshShapeSubpartStorage(void * object)
{
    static_cast<hkpStorageMeshShape::SubpartStorage *>(object)->~SubpartStorage();
}

void const * getVtablehkpStorageMeshShapeSubpartStorage()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        __declspec(align(16)) char bytes[sizeof(hkpStorageMeshShape::SubpartStorage)];
    } storage;
    new (storage.bytes) hkpStorageMeshShape::SubpartStorage(flag);
    return storage.vtable;
}

hkTypeInfo const hkpStorageMeshShapeSubpartStorageTypeInfo("hkpStorageMeshShapeSubpartStorage", finishLoadedObjecthkpStorageMeshShapeSubpartStorage, cleanupLoadedObjecthkpStorageMeshShapeSubpartStorage, getVtablehkpStorageMeshShapeSubpartStorage());

hkInternalClassMember const hkpStorageMeshShape::Members[] =
{
    { "storage", &hkpStorageMeshShapeSubpartStorageClass, 0, 22, 20, 0, 0, offsetof(hkpStorageMeshShape, m_storage), 0 },
};

hkClass const hkpStorageMeshShapeClass(
    "hkpStorageMeshShape", &hkpMeshShapeClass, sizeof(hkpStorageMeshShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStorageMeshShape::Members), 1, 0, 0, 0, 0);

hkClass const & hkpStorageMeshShape::staticClass()
{
    return hkpStorageMeshShapeClass;
}

void finishLoadedObjecthkpStorageMeshShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpStorageMeshShape(flag);
}

void cleanupLoadedObjecthkpStorageMeshShape(void * object)
{
    static_cast<hkpStorageMeshShape *>(object)->~hkpStorageMeshShape();
}

void const * getVtablehkpStorageMeshShape()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        __declspec(align(16)) char bytes[sizeof(hkpStorageMeshShape)];
    } storage;
    new (storage.bytes) hkpStorageMeshShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpStorageMeshShapeTypeInfo("hkpStorageMeshShape", finishLoadedObjecthkpStorageMeshShape, cleanupLoadedObjecthkpStorageMeshShape, getVtablehkpStorageMeshShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpStorageMeshShape::Members; // "?Members@hkpStorageMeshShape@@2QBUhkInternalClassMember@@B"
// class hkClass const hkpStorageMeshShapeSubpartStorageClass; // "?hkpStorageMeshShapeSubpartStorageClass@@3VhkClass@@B"
// class hkTypeInfo const hkpStorageMeshShapeSubpartStorageTypeInfo; // "?hkpStorageMeshShapeSubpartStorageTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpStorageMeshShapeClass; // "?hkpStorageMeshShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpStorageMeshShapeTypeInfo; // "?hkpStorageMeshShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpStorageMeshShape::SubpartStorage::staticClass(void);
// public: static class hkClass const & hkpStorageMeshShape::staticClass(void);
// void finishLoadedObjecthkpStorageMeshShapeSubpartStorage(void *, int);
// void cleanupLoadedObjecthkpStorageMeshShapeSubpartStorage(void *);
// void const * getVtablehkpStorageMeshShapeSubpartStorage(void);
// void finishLoadedObjecthkpStorageMeshShape(void *, int);
// void cleanupLoadedObjecthkpStorageMeshShape(void *);
// void const * getVtablehkpStorageMeshShape(void);
// public: static void * hkpStorageMeshShape::SubpartStorage::operator new(unsigned int, void *);

//public: static class hkClass const & hkpStorageMeshShape::SubpartStorage::staticClass(void)
//{
//    mangled_ppc("?staticClass@SubpartStorage@hkpStorageMeshShape@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpStorageMeshShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpStorageMeshShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpStorageMeshShapeSubpartStorage(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpStorageMeshShapeSubpartStorage@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpStorageMeshShapeSubpartStorage(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpStorageMeshShapeSubpartStorage@@YAXPAX@Z");
//};

//void const * getVtablehkpStorageMeshShapeSubpartStorage(void)
//{
//    mangled_ppc("?getVtablehkpStorageMeshShapeSubpartStorage@@YAPBXXZ");
//};

//void finishLoadedObjecthkpStorageMeshShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpStorageMeshShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpStorageMeshShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpStorageMeshShape@@YAXPAX@Z");
//};

//void const * getVtablehkpStorageMeshShape(void)
//{
//    mangled_ppc("?getVtablehkpStorageMeshShape@@YAPBXXZ");
//};

//public: static void * hkpStorageMeshShape::SubpartStorage::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2SubpartStorage@hkpStorageMeshShape@@SAPAXIPAX@Z");
//};

