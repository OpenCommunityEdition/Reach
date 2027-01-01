/* ---------- headers */

#include "havok\hkpcollide\hkpListShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const ListShapeFlagsItems[] =
{
    { hkpListShape::ALL_FLAGS_CLEAR, "ALL_FLAGS_CLEAR" },
    { hkpListShape::DISABLE_SPU_CACHE_FOR_LIST_CHILD_INFO, "DISABLE_SPU_CACHE_FOR_LIST_CHILD_INFO" },
};

static hkInternalClassEnum const hkpListShapeEnums[] =
{
    { "ListShapeFlags", ListShapeFlagsItems, 2, 0, 0 }
};

hkClassEnum const * hkpListShapeListShapeFlagsEnum = reinterpret_cast<hkClassEnum const *>(hkpListShapeEnums);

static hkInternalClassMember const hkpListShapeChildInfoClass_Members[] =
{
    { "shape", &hkpShapeClass, 0, 20, 25, 0, 256, offsetof(hkpListShape::ChildInfo, m_shape), 0 },
    { "collisionFilterInfo", 0, 0, 8, 0, 0, 0, offsetof(hkpListShape::ChildInfo, m_collisionFilterInfo), 0 },
    { "shapeSize", 0, 0, 7, 0, 0, 1024, offsetof(hkpListShape::ChildInfo, m_shapeSize), 0 },
    { "numChildShapes", 0, 0, 7, 0, 0, 1024, offsetof(hkpListShape::ChildInfo, m_numChildShapes), 0 },
};

hkClass const hkpListShapeChildInfoClass(
    "hkpListShapeChildInfo", 0, sizeof(hkpListShape::ChildInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpListShapeChildInfoClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpListShape::ChildInfo::staticClass()
{
    return hkpListShapeChildInfoClass;
}

void cleanupLoadedObjecthkpListShapeChildInfo(void * object)
{
    static_cast<hkpListShape::ChildInfo *>(object)->~ChildInfo();
}

hkTypeInfo const hkpListShapeChildInfoTypeInfo(
    "hkpListShapeChildInfo", 0, cleanupLoadedObjecthkpListShapeChildInfo, 0);

static hkInternalClassMember const hkpListShapeClass_Members[] =
{
    { "childInfo", &hkpListShapeChildInfoClass, 0, 22, 25, 0, 0, offsetof(hkpListShape, m_childInfo), 0 },
    { "flags", 0, 0, 6, 0, 0, 0, offsetof(hkpListShape, m_flags), 0 },
    { "numDisabledChildren", 0, 0, 6, 0, 0, 0, offsetof(hkpListShape, m_numDisabledChildren), 0 },
    { "aabbHalfExtents", 0, 0, 12, 0, 0, 0, offsetof(hkpListShape, m_aabbHalfExtents), 0 },
    { "aabbCenter", 0, 0, 12, 0, 0, 0, offsetof(hkpListShape, m_aabbCenter), 0 },
    { "enabledChildren", 0, 0, 8, 0, 8, 0, offsetof(hkpListShape, m_enabledChildren), 0 },
};

hkClass const hkpListShapeClass(
    "hkpListShape", &hkpShapeCollectionClass, sizeof(hkpListShape), 0, 0, reinterpret_cast<hkClassEnum const *>(hkpListShapeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpListShapeClass_Members), 6,
    0, 0, 0, 0);

hkClass const & hkpListShape::staticClass()
{
    return hkpListShapeClass;
}

void finishLoadedObjecthkpListShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpListShape(flag);
}

void cleanupLoadedObjecthkpListShape(void * object)
{
    static_cast<hkpListShape *>(object)->~hkpListShape();
}

void const * getVtablehkpListShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpListShape)];
    } storage;
    new (storage.bytes) hkpListShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpListShapeTypeInfo(
    "hkpListShape", finishLoadedObjecthkpListShape, cleanupLoadedObjecthkpListShape, getVtablehkpListShape());

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClassEnum const *const hkpListShapeListShapeFlagsEnum; // "?hkpListShapeListShapeFlagsEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpListShapeChildInfoClass; // "?hkpListShapeChildInfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkpListShapeChildInfoTypeInfo; // "?hkpListShapeChildInfoTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpListShapeClass; // "?hkpListShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpListShapeTypeInfo; // "?hkpListShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpListShape::ChildInfo::staticClass(void);
// public: static class hkClass const & hkpListShape::staticClass(void);
// void cleanupLoadedObjecthkpListShapeChildInfo(void *);
// void finishLoadedObjecthkpListShape(void *, int);
// void cleanupLoadedObjecthkpListShape(void *);
// void const * getVtablehkpListShape(void);

//public: static class hkClass const & hkpListShape::ChildInfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@ChildInfo@hkpListShape@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpListShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpListShape@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpListShapeChildInfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpListShapeChildInfo@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpListShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpListShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpListShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpListShape@@YAXPAX@Z");
//};

//void const * getVtablehkpListShape(void)
//{
//    mangled_ppc("?getVtablehkpListShape@@YAPBXXZ");
//};

