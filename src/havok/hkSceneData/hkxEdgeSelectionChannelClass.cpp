#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkSceneData\hkxEdgeSelectionChannelClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkxEdgeSelectionChannelClass_Members[] =
{
    { "selectedEdges", 0, 0, 22, 7, 0, 0, offsetof(hkxEdgeSelectionChannel, m_selectedEdges), 0 }
};

hkClass const hkxEdgeSelectionChannelClass(
    "hkxEdgeSelectionChannel", &hkReferencedObjectClass, sizeof(hkxEdgeSelectionChannel), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxEdgeSelectionChannelClass_Members), 1,
    0, 0, 0, 1);

hkClass const & hkxEdgeSelectionChannel::staticClass()
{
    return hkxEdgeSelectionChannelClass;
}

void finishLoadedObjecthkxEdgeSelectionChannel(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxEdgeSelectionChannel(flag);
}

void cleanupLoadedObjecthkxEdgeSelectionChannel(void * object)
{
    static_cast<hkxEdgeSelectionChannel *>(object)->~hkxEdgeSelectionChannel();
}

void const * getVtablehkxEdgeSelectionChannel()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxEdgeSelectionChannel)];
    } storage;
    new (storage.bytes) hkxEdgeSelectionChannel(flag);
    return storage.vtable;
}

hkTypeInfo const hkxEdgeSelectionChannelTypeInfo("hkxEdgeSelectionChannel", finishLoadedObjecthkxEdgeSelectionChannel, cleanupLoadedObjecthkxEdgeSelectionChannel, getVtablehkxEdgeSelectionChannel());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxEdgeSelectionChannel::`RTTI Complete Object Locator'; // "??_R4hkxEdgeSelectionChannel@@6B@"
// hkxEdgeSelectionChannel::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxEdgeSelectionChannel@@8"
// hkxEdgeSelectionChannel::`RTTI Base Class Array'; // "??_R2hkxEdgeSelectionChannel@@8"
// hkxEdgeSelectionChannel::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxEdgeSelectionChannel@@8"
// class hkxEdgeSelectionChannel::`RTTI Type Descriptor'; // "??_R0?AVhkxEdgeSelectionChannel@@@8"
// class hkClass const hkxEdgeSelectionChannelClass; // "?hkxEdgeSelectionChannelClass@@3VhkClass@@B"
// class hkTypeInfo const hkxEdgeSelectionChannelTypeInfo; // "?hkxEdgeSelectionChannelTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkxEdgeSelectionChannel::staticClass(void);
// void finishLoadedObjecthkxEdgeSelectionChannel(void *, int);
// void cleanupLoadedObjecthkxEdgeSelectionChannel(void *);
// void const * getVtablehkxEdgeSelectionChannel(void);
// public: static void * hkxEdgeSelectionChannel::operator new(unsigned int, void *);
// public: hkxEdgeSelectionChannel::hkxEdgeSelectionChannel(class hkFinishLoadedObjectFlag);
// merged_8484B148;
// public: static void hkxEdgeSelectionChannel::operator delete(void *);
// public: virtual hkxEdgeSelectionChannel::~hkxEdgeSelectionChannel(void);

//public: static class hkClass const & hkxEdgeSelectionChannel::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkxEdgeSelectionChannel@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkxEdgeSelectionChannel(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkxEdgeSelectionChannel@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkxEdgeSelectionChannel(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkxEdgeSelectionChannel@@YAXPAX@Z");
//};

//void const * getVtablehkxEdgeSelectionChannel(void)
//{
//    mangled_ppc("?getVtablehkxEdgeSelectionChannel@@YAPBXXZ");
//};

//public: static void * hkxEdgeSelectionChannel::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkxEdgeSelectionChannel@@SAPAXIPAX@Z");
//};

//public: hkxEdgeSelectionChannel::hkxEdgeSelectionChannel(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxEdgeSelectionChannel@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8484B148
//{
//    mangled_ppc("merged_8484B148");
//};

//public: static void hkxEdgeSelectionChannel::operator delete(void *)
//{
//    mangled_ppc("??3hkxEdgeSelectionChannel@@SAXPAX@Z");
//};

//public: virtual hkxEdgeSelectionChannel::~hkxEdgeSelectionChannel(void)
//{
//    mangled_ppc("??1hkxEdgeSelectionChannel@@UAA@XZ");
//};

