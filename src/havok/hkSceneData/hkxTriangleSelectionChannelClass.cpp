#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkSceneData\hkxTriangleSelectionChannelClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkxTriangleSelectionChannelClass_Members[] =
{
    { "selectedTriangles", 0, 0, 22, 7, 0, 0, offsetof(hkxTriangleSelectionChannel, m_selectedTriangles), 0 }
};

hkClass const hkxTriangleSelectionChannelClass(
    "hkxTriangleSelectionChannel", &hkReferencedObjectClass, sizeof(hkxTriangleSelectionChannel), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxTriangleSelectionChannelClass_Members), 1,
    0, 0, 0, 1);

hkClass const & hkxTriangleSelectionChannel::staticClass()
{
    return hkxTriangleSelectionChannelClass;
}

void finishLoadedObjecthkxTriangleSelectionChannel(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxTriangleSelectionChannel(flag);
}

void cleanupLoadedObjecthkxTriangleSelectionChannel(void * object)
{
    static_cast<hkxTriangleSelectionChannel *>(object)->~hkxTriangleSelectionChannel();
}

void const * getVtablehkxTriangleSelectionChannel()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxTriangleSelectionChannel)];
    } storage;
    new (storage.bytes) hkxTriangleSelectionChannel(flag);
    return storage.vtable;
}

hkTypeInfo const hkxTriangleSelectionChannelTypeInfo("hkxTriangleSelectionChannel", finishLoadedObjecthkxTriangleSelectionChannel, cleanupLoadedObjecthkxTriangleSelectionChannel, getVtablehkxTriangleSelectionChannel());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxTriangleSelectionChannel::`RTTI Complete Object Locator'; // "??_R4hkxTriangleSelectionChannel@@6B@"
// hkxTriangleSelectionChannel::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxTriangleSelectionChannel@@8"
// hkxTriangleSelectionChannel::`RTTI Base Class Array'; // "??_R2hkxTriangleSelectionChannel@@8"
// hkxTriangleSelectionChannel::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxTriangleSelectionChannel@@8"
// class hkxTriangleSelectionChannel::`RTTI Type Descriptor'; // "??_R0?AVhkxTriangleSelectionChannel@@@8"
// class hkClass const hkxTriangleSelectionChannelClass; // "?hkxTriangleSelectionChannelClass@@3VhkClass@@B"
// class hkTypeInfo const hkxTriangleSelectionChannelTypeInfo; // "?hkxTriangleSelectionChannelTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkxTriangleSelectionChannel::staticClass(void);
// void finishLoadedObjecthkxTriangleSelectionChannel(void *, int);
// void cleanupLoadedObjecthkxTriangleSelectionChannel(void *);
// void const * getVtablehkxTriangleSelectionChannel(void);
// public: static void * hkxTriangleSelectionChannel::operator new(unsigned int, void *);
// public: hkxTriangleSelectionChannel::hkxTriangleSelectionChannel(class hkFinishLoadedObjectFlag);
// merged_84847428;
// public: static void hkxTriangleSelectionChannel::operator delete(void *);
// public: virtual hkxTriangleSelectionChannel::~hkxTriangleSelectionChannel(void);

//public: static class hkClass const & hkxTriangleSelectionChannel::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkxTriangleSelectionChannel@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkxTriangleSelectionChannel(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkxTriangleSelectionChannel@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkxTriangleSelectionChannel(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkxTriangleSelectionChannel@@YAXPAX@Z");
//};

//void const * getVtablehkxTriangleSelectionChannel(void)
//{
//    mangled_ppc("?getVtablehkxTriangleSelectionChannel@@YAPBXXZ");
//};

//public: static void * hkxTriangleSelectionChannel::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkxTriangleSelectionChannel@@SAPAXIPAX@Z");
//};

//public: hkxTriangleSelectionChannel::hkxTriangleSelectionChannel(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxTriangleSelectionChannel@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84847428
//{
//    mangled_ppc("merged_84847428");
//};

//public: static void hkxTriangleSelectionChannel::operator delete(void *)
//{
//    mangled_ppc("??3hkxTriangleSelectionChannel@@SAXPAX@Z");
//};

//public: virtual hkxTriangleSelectionChannel::~hkxTriangleSelectionChannel(void)
//{
//    mangled_ppc("??1hkxTriangleSelectionChannel@@UAA@XZ");
//};

