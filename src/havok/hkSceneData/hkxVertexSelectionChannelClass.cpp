#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkSceneData\hkxVertexSelectionChannelClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkxVertexSelectionChannelClass_Members[] =
{
    { "selectedVertices", 0, 0, 22, 7, 0, 0, offsetof(hkxVertexSelectionChannel, m_selectedVertices), 0 }
};

hkClass const hkxVertexSelectionChannelClass(
    "hkxVertexSelectionChannel", &hkReferencedObjectClass, sizeof(hkxVertexSelectionChannel), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxVertexSelectionChannelClass_Members), 1,
    0, 0, 0, 1);

hkClass const & hkxVertexSelectionChannel::staticClass()
{
    return hkxVertexSelectionChannelClass;
}

void finishLoadedObjecthkxVertexSelectionChannel(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxVertexSelectionChannel(flag);
}

void cleanupLoadedObjecthkxVertexSelectionChannel(void * object)
{
    static_cast<hkxVertexSelectionChannel *>(object)->~hkxVertexSelectionChannel();
}

void const * getVtablehkxVertexSelectionChannel()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxVertexSelectionChannel)];
    } storage;
    new (storage.bytes) hkxVertexSelectionChannel(flag);
    return storage.vtable;
}

hkTypeInfo const hkxVertexSelectionChannelTypeInfo("hkxVertexSelectionChannel", finishLoadedObjecthkxVertexSelectionChannel, cleanupLoadedObjecthkxVertexSelectionChannel, getVtablehkxVertexSelectionChannel());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxVertexSelectionChannel::`RTTI Complete Object Locator'; // "??_R4hkxVertexSelectionChannel@@6B@"
// hkxVertexSelectionChannel::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxVertexSelectionChannel@@8"
// hkxVertexSelectionChannel::`RTTI Base Class Array'; // "??_R2hkxVertexSelectionChannel@@8"
// hkxVertexSelectionChannel::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxVertexSelectionChannel@@8"
// class hkxVertexSelectionChannel::`RTTI Type Descriptor'; // "??_R0?AVhkxVertexSelectionChannel@@@8"
// class hkClass const hkxVertexSelectionChannelClass; // "?hkxVertexSelectionChannelClass@@3VhkClass@@B"
// class hkTypeInfo const hkxVertexSelectionChannelTypeInfo; // "?hkxVertexSelectionChannelTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkxVertexSelectionChannel::staticClass(void);
// void finishLoadedObjecthkxVertexSelectionChannel(void *, int);
// void cleanupLoadedObjecthkxVertexSelectionChannel(void *);
// void const * getVtablehkxVertexSelectionChannel(void);
// public: static void * hkxVertexSelectionChannel::operator new(unsigned int, void *);
// public: hkxVertexSelectionChannel::hkxVertexSelectionChannel(class hkFinishLoadedObjectFlag);
// merged_84846CF0;
// public: static void hkxVertexSelectionChannel::operator delete(void *);
// public: virtual hkxVertexSelectionChannel::~hkxVertexSelectionChannel(void);

//public: static class hkClass const & hkxVertexSelectionChannel::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkxVertexSelectionChannel@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkxVertexSelectionChannel(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkxVertexSelectionChannel@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkxVertexSelectionChannel(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkxVertexSelectionChannel@@YAXPAX@Z");
//};

//void const * getVtablehkxVertexSelectionChannel(void)
//{
//    mangled_ppc("?getVtablehkxVertexSelectionChannel@@YAPBXXZ");
//};

//public: static void * hkxVertexSelectionChannel::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkxVertexSelectionChannel@@SAPAXIPAX@Z");
//};

//public: hkxVertexSelectionChannel::hkxVertexSelectionChannel(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxVertexSelectionChannel@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84846CF0
//{
//    mangled_ppc("merged_84846CF0");
//};

//public: static void hkxVertexSelectionChannel::operator delete(void *)
//{
//    mangled_ppc("??3hkxVertexSelectionChannel@@SAXPAX@Z");
//};

//public: virtual hkxVertexSelectionChannel::~hkxVertexSelectionChannel(void)
//{
//    mangled_ppc("??1hkxVertexSelectionChannel@@UAA@XZ");
//};

