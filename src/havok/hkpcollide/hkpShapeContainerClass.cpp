/* ---------- headers */

#include "havok\hkpcollide\hkpShapeContainerClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const hkpShapeContainerClass(
    "hkpShapeContainer", 0, sizeof(hkpShapeContainer), 0, 1, 0, 0,
    0, 0,
    0, 0, 0, 0);

hkInternalClassMember const hkpSingleShapeContainer::Members[] =
{
    { "childShape", &hkpShapeClass, 0, 20, 25, 0, 0, offsetof(hkpSingleShapeContainer, m_childShape), 0 },
};

hkClass const hkpSingleShapeContainerClass(
    "hkpSingleShapeContainer", &hkpShapeContainerClass, sizeof(hkpSingleShapeContainer), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSingleShapeContainer::Members), 1,
    0, 0, 0, 0);

hkClass const & hkpSingleShapeContainer::staticClass()
{
    return hkpSingleShapeContainerClass;
}

void finishLoadedObjecthkpSingleShapeContainer(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSingleShapeContainer(flag);
}

void cleanupLoadedObjecthkpSingleShapeContainer(void * object)
{
    static_cast<hkpSingleShapeContainer *>(object)->~hkpSingleShapeContainer();
}

void const * getVtablehkpSingleShapeContainer()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpSingleShapeContainer)];
    } storage;
    new (storage.bytes) hkpSingleShapeContainer(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSingleShapeContainerTypeInfo(
    "hkpSingleShapeContainer", finishLoadedObjecthkpSingleShapeContainer, cleanupLoadedObjecthkpSingleShapeContainer, getVtablehkpSingleShapeContainer());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpSingleShapeContainer::Members; // "?Members@hkpSingleShapeContainer@@2QBUhkInternalClassMember@@B"
// class hkClass const hkpShapeContainerClass; // "?hkpShapeContainerClass@@3VhkClass@@B"
// class hkClass const hkpSingleShapeContainerClass; // "?hkpSingleShapeContainerClass@@3VhkClass@@B"
// class hkTypeInfo const hkpSingleShapeContainerTypeInfo; // "?hkpSingleShapeContainerTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpSingleShapeContainer::staticClass(void);
// void finishLoadedObjecthkpSingleShapeContainer(void *, int);
// void cleanupLoadedObjecthkpSingleShapeContainer(void *);
// void const * getVtablehkpSingleShapeContainer(void);

//public: static class hkClass const & hkpSingleShapeContainer::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpSingleShapeContainer@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpSingleShapeContainer(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpSingleShapeContainer@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpSingleShapeContainer(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSingleShapeContainer@@YAXPAX@Z");
//};

//void const * getVtablehkpSingleShapeContainer(void)
//{
//    mangled_ppc("?getVtablehkpSingleShapeContainer@@YAPBXXZ");
//};

