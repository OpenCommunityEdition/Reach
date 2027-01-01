/* ---------- headers */

#include "havok\hkputilities\hkpSerializedDisplayMarkerClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpSerializedDisplayMarkerClass_Members[] =
{
    { "transform", 0, 0, 18, 0, 0, 0, offsetof(hkpSerializedDisplayMarker, m_transform), 0 }
};

hkClass const hkpSerializedDisplayMarkerClass(
    "hkpSerializedDisplayMarker", &hkReferencedObjectClass, sizeof(hkpSerializedDisplayMarker), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSerializedDisplayMarkerClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpSerializedDisplayMarker::staticClass()
{
    return hkpSerializedDisplayMarkerClass;
}

void finishLoadedObjecthkpSerializedDisplayMarker(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSerializedDisplayMarker(flag);
}

void cleanupLoadedObjecthkpSerializedDisplayMarker(void * object)
{
    static_cast<hkpSerializedDisplayMarker *>(object)->~hkpSerializedDisplayMarker();
}

void const * getVtablehkpSerializedDisplayMarker()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpSerializedDisplayMarker)];
    } storage;
    new (storage.bytes) hkpSerializedDisplayMarker(flag);
    return storage.vtable;
}

hkTypeInfo const hkpSerializedDisplayMarkerTypeInfo(
    "hkpSerializedDisplayMarker", finishLoadedObjecthkpSerializedDisplayMarker,
    cleanupLoadedObjecthkpSerializedDisplayMarker, getVtablehkpSerializedDisplayMarker());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpSerializedDisplayMarker::`RTTI Complete Object Locator'; // "??_R4hkpSerializedDisplayMarker@@6B@"
// hkpSerializedDisplayMarker::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSerializedDisplayMarker@@8"
// hkpSerializedDisplayMarker::`RTTI Base Class Array'; // "??_R2hkpSerializedDisplayMarker@@8"
// hkpSerializedDisplayMarker::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSerializedDisplayMarker@@8"
// class hkpSerializedDisplayMarker::`RTTI Type Descriptor'; // "??_R0?AVhkpSerializedDisplayMarker@@@8"
// class hkTypeInfo const hkpSerializedDisplayMarkerTypeInfo; // "?hkpSerializedDisplayMarkerTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpSerializedDisplayMarkerClass; // "?hkpSerializedDisplayMarkerClass@@3VhkClass@@B"

// public: static class hkClass const & hkpSerializedDisplayMarker::staticClass(void);
// void finishLoadedObjecthkpSerializedDisplayMarker(void *, int);
// void cleanupLoadedObjecthkpSerializedDisplayMarker(void *);
// void const * getVtablehkpSerializedDisplayMarker(void);
// public: static void * hkpSerializedDisplayMarker::operator new(unsigned int, void *);
// public: hkpSerializedDisplayMarker::hkpSerializedDisplayMarker(class hkFinishLoadedObjectFlag);
// merged_83F15030;
// public: static void hkpSerializedDisplayMarker::operator delete(void *);
// public: virtual hkpSerializedDisplayMarker::~hkpSerializedDisplayMarker(void);

//public: static class hkClass const & hkpSerializedDisplayMarker::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpSerializedDisplayMarker@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpSerializedDisplayMarker(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpSerializedDisplayMarker@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpSerializedDisplayMarker(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpSerializedDisplayMarker@@YAXPAX@Z");
//};

//void const * getVtablehkpSerializedDisplayMarker(void)
//{
//    mangled_ppc("?getVtablehkpSerializedDisplayMarker@@YAPBXXZ");
//};

//public: static void * hkpSerializedDisplayMarker::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpSerializedDisplayMarker@@SAPAXIPAX@Z");
//};

//public: hkpSerializedDisplayMarker::hkpSerializedDisplayMarker(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpSerializedDisplayMarker@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F15030
//{
//    mangled_ppc("merged_83F15030");
//};

//public: static void hkpSerializedDisplayMarker::operator delete(void *)
//{
//    mangled_ppc("??3hkpSerializedDisplayMarker@@SAXPAX@Z");
//};

//public: virtual hkpSerializedDisplayMarker::~hkpSerializedDisplayMarker(void)
//{
//    mangled_ppc("??1hkpSerializedDisplayMarker@@UAA@XZ");
//};

