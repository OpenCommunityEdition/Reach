/* ---------- headers */

#include "havok\hkpcollide\hkpMoppBvTreeShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkMoppBvTreeShapeBaseClass_Members[] =
{
    { "code", &hkpMoppCodeClass, 0, 20, 25, 0, 0, offsetof(hkMoppBvTreeShapeBase, m_code), 0 },
    { "moppData", 0, 0, 20, 0, 0, 1024, offsetof(hkMoppBvTreeShapeBase, m_moppData), 0 },
    { "moppDataSize", 0, 0, 8, 0, 0, 1024, offsetof(hkMoppBvTreeShapeBase, m_moppDataSize), 0 },
    { "codeInfoCopy", 0, 0, 12, 0, 0, 1024, offsetof(hkMoppBvTreeShapeBase, m_codeInfoCopy), 0 },
};

hkClass const hkMoppBvTreeShapeBaseClass(
    "hkMoppBvTreeShapeBase", &hkpBvTreeShapeClass, sizeof(hkMoppBvTreeShapeBase), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkMoppBvTreeShapeBaseClass_Members), 4,
    0, 0, 0, 0);

hkInternalClassMember const hkpMoppBvTreeShape::Members[] =
{
    { "child", &hkpSingleShapeContainerClass, 0, 25, 0, 0, 0, offsetof(hkpMoppBvTreeShape, m_child), 0 },
    { "childSize", 0, 0, 7, 0, 0, 1024, offsetof(hkpMoppBvTreeShape, m_childSize), 0 },
};

hkClass const hkpMoppBvTreeShapeClass(
    "hkpMoppBvTreeShape", &hkMoppBvTreeShapeBaseClass, sizeof(hkpMoppBvTreeShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMoppBvTreeShape::Members), 2,
    0, 0, 0, 0);

hkClass const & hkpMoppBvTreeShape::staticClass()
{
    return hkpMoppBvTreeShapeClass;
}

void finishLoadedObjecthkpMoppBvTreeShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMoppBvTreeShape(flag);
}

void cleanupLoadedObjecthkpMoppBvTreeShape(void * object)
{
    static_cast<hkpMoppBvTreeShape *>(object)->~hkpMoppBvTreeShape();
}

void const * getVtablehkpMoppBvTreeShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpMoppBvTreeShape)];
    } storage;
    new (storage.bytes) hkpMoppBvTreeShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpMoppBvTreeShapeTypeInfo(
    "hkpMoppBvTreeShape", finishLoadedObjecthkpMoppBvTreeShape, cleanupLoadedObjecthkpMoppBvTreeShape, getVtablehkpMoppBvTreeShape());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpMoppBvTreeShape::Members; // "?Members@hkpMoppBvTreeShape@@2QBUhkInternalClassMember@@B"
// class hkClass const hkMoppBvTreeShapeBaseClass; // "?hkMoppBvTreeShapeBaseClass@@3VhkClass@@B"
// class hkClass const hkpMoppBvTreeShapeClass; // "?hkpMoppBvTreeShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpMoppBvTreeShapeTypeInfo; // "?hkpMoppBvTreeShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpMoppBvTreeShape::staticClass(void);
// void finishLoadedObjecthkpMoppBvTreeShape(void *, int);
// void cleanupLoadedObjecthkpMoppBvTreeShape(void *);
// void const * getVtablehkpMoppBvTreeShape(void);

//public: static class hkClass const & hkpMoppBvTreeShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpMoppBvTreeShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpMoppBvTreeShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpMoppBvTreeShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpMoppBvTreeShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpMoppBvTreeShape@@YAXPAX@Z");
//};

//void const * getVtablehkpMoppBvTreeShape(void)
//{
//    mangled_ppc("?getVtablehkpMoppBvTreeShape@@YAPBXXZ");
//};

