/* ---------- headers */

#include "havok\hkpcollide\hkpSphereShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpSphereShapeClass_Members[] =
{
    { "pad16", 0, 0, 8, 0, 3, 1024, offsetof(hkpSphereShape, m_pad16), 0 },
};

hkClass const hkpSphereShapeClass(
    "hkpSphereShape", &hkpConvexShapeClass, sizeof(hkpSphereShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSphereShapeClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpSphereShape::staticClass()
{
    return hkpSphereShapeClass;
}

void finishLoadedObjecthkpSphereShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSphereShape(flag);
}

void cleanupLoadedObjecthkpSphereShape(void * object)
{
    static_cast<hkpSphereShape *>(object)->~hkpSphereShape();
}

void const * getVtablehkpSphereShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpSphereShape)];
    } storage;
    new (storage.bytes) hkpSphereShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSphereShapeTypeInfo(
    "hkpSphereShape", finishLoadedObjecthkpSphereShape, cleanupLoadedObjecthkpSphereShape, getVtablehkpSphereShape());

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpSphereShapeClass; // "?hkpSphereShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpSphereShapeTypeInfo; // "?hkpSphereShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpSphereShape::staticClass(void);
// void finishLoadedObjecthkpSphereShape(void *, int);
// void cleanupLoadedObjecthkpSphereShape(void *);
// void const * getVtablehkpSphereShape(void);

//public: static class hkClass const & hkpSphereShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpSphereShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpSphereShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpSphereShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpSphereShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSphereShape@@YAXPAX@Z");
//};

//void const * getVtablehkpSphereShape(void)
//{
//    mangled_ppc("?getVtablehkpSphereShape@@YAPBXXZ");
//};

