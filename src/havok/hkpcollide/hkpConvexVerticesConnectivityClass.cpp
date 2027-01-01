/* ---------- headers */

#include "havok\hkpcollide\hkpConvexVerticesConnectivityClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpConvexVerticesConnectivityClass_Members[] =
{
    { "vertexIndices", 0, 0, 22, 6, 0, 0, offsetof(hkpConvexVerticesConnectivity, m_vertexIndices), 0 },
    { "numVerticesPerFace", 0, 0, 22, 4, 0, 0, offsetof(hkpConvexVerticesConnectivity, m_numVerticesPerFace), 0 }
};

hkClass const hkpConvexVerticesConnectivityClass(
    "hkpConvexVerticesConnectivity", &hkReferencedObjectClass, sizeof(hkpConvexVerticesConnectivity), 0, 0,
    0, 0, reinterpret_cast<hkClassMember const *>(hkpConvexVerticesConnectivityClass_Members), 2, 0, 0, 0, 0);

hkClass const & hkpConvexVerticesConnectivity::staticClass()
{
    return hkpConvexVerticesConnectivityClass;
}

void finishLoadedObjecthkpConvexVerticesConnectivity(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConvexVerticesConnectivity(flag);
}

void cleanupLoadedObjecthkpConvexVerticesConnectivity(void * object)
{
    static_cast<hkpConvexVerticesConnectivity *>(object)->~hkpConvexVerticesConnectivity();
}

void const * getVtablehkpConvexVerticesConnectivity()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        __declspec(align(16)) char bytes[sizeof(hkpConvexVerticesConnectivity)];
    } storage;
    new (storage.bytes) hkpConvexVerticesConnectivity(flag);
    return storage.vtable;
}

hkTypeInfo const hkpConvexVerticesConnectivityTypeInfo("hkpConvexVerticesConnectivity", finishLoadedObjecthkpConvexVerticesConnectivity, cleanupLoadedObjecthkpConvexVerticesConnectivity, getVtablehkpConvexVerticesConnectivity());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpConvexVerticesConnectivity::`RTTI Complete Object Locator'; // "??_R4hkpConvexVerticesConnectivity@@6B@"
// hkpConvexVerticesConnectivity::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConvexVerticesConnectivity@@8"
// hkpConvexVerticesConnectivity::`RTTI Base Class Array'; // "??_R2hkpConvexVerticesConnectivity@@8"
// hkpConvexVerticesConnectivity::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConvexVerticesConnectivity@@8"
// class hkpConvexVerticesConnectivity::`RTTI Type Descriptor'; // "??_R0?AVhkpConvexVerticesConnectivity@@@8"
// class hkClass const hkpConvexVerticesConnectivityClass; // "?hkpConvexVerticesConnectivityClass@@3VhkClass@@B"
// class hkTypeInfo const hkpConvexVerticesConnectivityTypeInfo; // "?hkpConvexVerticesConnectivityTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpConvexVerticesConnectivity::staticClass(void);
// void finishLoadedObjecthkpConvexVerticesConnectivity(void *, int);
// void cleanupLoadedObjecthkpConvexVerticesConnectivity(void *);
// void const * getVtablehkpConvexVerticesConnectivity(void);
// public: static void * hkpConvexVerticesConnectivity::operator new(unsigned int, void *);
// public: hkpConvexVerticesConnectivity::hkpConvexVerticesConnectivity(class hkFinishLoadedObjectFlag);
// merged_83F780C0;
// public: static void hkpConvexVerticesConnectivity::operator delete(void *);
// public: virtual hkpConvexVerticesConnectivity::~hkpConvexVerticesConnectivity(void);

//public: static class hkClass const & hkpConvexVerticesConnectivity::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpConvexVerticesConnectivity@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpConvexVerticesConnectivity(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpConvexVerticesConnectivity@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpConvexVerticesConnectivity(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConvexVerticesConnectivity@@YAXPAX@Z");
//};

//void const * getVtablehkpConvexVerticesConnectivity(void)
//{
//    mangled_ppc("?getVtablehkpConvexVerticesConnectivity@@YAPBXXZ");
//};

//public: static void * hkpConvexVerticesConnectivity::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpConvexVerticesConnectivity@@SAPAXIPAX@Z");
//};

//public: hkpConvexVerticesConnectivity::hkpConvexVerticesConnectivity(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpConvexVerticesConnectivity@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F780C0
//{
//    mangled_ppc("merged_83F780C0");
//};

//public: static void hkpConvexVerticesConnectivity::operator delete(void *)
//{
//    mangled_ppc("??3hkpConvexVerticesConnectivity@@SAXPAX@Z");
//};

//public: virtual hkpConvexVerticesConnectivity::~hkpConvexVerticesConnectivity(void)
//{
//    mangled_ppc("??1hkpConvexVerticesConnectivity@@UAA@XZ");
//};

