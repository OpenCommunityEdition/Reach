#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkSceneData\hkxVertexIntDataChannelClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkxVertexIntDataChannelClass_Members[] =
{
    { "perVertexInts", 0, 0, 22, 7, 0, 0, offsetof(hkxVertexIntDataChannel, m_perVertexInts), 0 }
};

hkClass const hkxVertexIntDataChannelClass(
    "hkxVertexIntDataChannel", &hkReferencedObjectClass, sizeof(hkxVertexIntDataChannel), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxVertexIntDataChannelClass_Members), 1,
    0, 0, 0, 1);

hkClass const & hkxVertexIntDataChannel::staticClass()
{
    return hkxVertexIntDataChannelClass;
}

void finishLoadedObjecthkxVertexIntDataChannel(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxVertexIntDataChannel(flag);
}

void cleanupLoadedObjecthkxVertexIntDataChannel(void * object)
{
    static_cast<hkxVertexIntDataChannel *>(object)->~hkxVertexIntDataChannel();
}

void const * getVtablehkxVertexIntDataChannel()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxVertexIntDataChannel)];
    } storage;
    new (storage.bytes) hkxVertexIntDataChannel(flag);
    return storage.vtable;
}

hkTypeInfo const hkxVertexIntDataChannelTypeInfo("hkxVertexIntDataChannel", finishLoadedObjecthkxVertexIntDataChannel, cleanupLoadedObjecthkxVertexIntDataChannel, getVtablehkxVertexIntDataChannel());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxVertexIntDataChannel::`RTTI Complete Object Locator'; // "??_R4hkxVertexIntDataChannel@@6B@"
// hkxVertexIntDataChannel::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxVertexIntDataChannel@@8"
// hkxVertexIntDataChannel::`RTTI Base Class Array'; // "??_R2hkxVertexIntDataChannel@@8"
// hkxVertexIntDataChannel::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxVertexIntDataChannel@@8"
// class hkxVertexIntDataChannel::`RTTI Type Descriptor'; // "??_R0?AVhkxVertexIntDataChannel@@@8"
// class hkClass const hkxVertexIntDataChannelClass; // "?hkxVertexIntDataChannelClass@@3VhkClass@@B"
// class hkTypeInfo const hkxVertexIntDataChannelTypeInfo; // "?hkxVertexIntDataChannelTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkxVertexIntDataChannel::staticClass(void);
// void finishLoadedObjecthkxVertexIntDataChannel(void *, int);
// void cleanupLoadedObjecthkxVertexIntDataChannel(void *);
// void const * getVtablehkxVertexIntDataChannel(void);
// public: static void * hkxVertexIntDataChannel::operator new(unsigned int, void *);
// public: hkxVertexIntDataChannel::hkxVertexIntDataChannel(class hkFinishLoadedObjectFlag);
// merged_84846F50;
// public: static void hkxVertexIntDataChannel::operator delete(void *);
// public: virtual hkxVertexIntDataChannel::~hkxVertexIntDataChannel(void);

//public: static class hkClass const & hkxVertexIntDataChannel::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkxVertexIntDataChannel@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkxVertexIntDataChannel(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkxVertexIntDataChannel@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkxVertexIntDataChannel(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkxVertexIntDataChannel@@YAXPAX@Z");
//};

//void const * getVtablehkxVertexIntDataChannel(void)
//{
//    mangled_ppc("?getVtablehkxVertexIntDataChannel@@YAPBXXZ");
//};

//public: static void * hkxVertexIntDataChannel::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkxVertexIntDataChannel@@SAPAXIPAX@Z");
//};

//public: hkxVertexIntDataChannel::hkxVertexIntDataChannel(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxVertexIntDataChannel@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84846F50
//{
//    mangled_ppc("merged_84846F50");
//};

//public: static void hkxVertexIntDataChannel::operator delete(void *)
//{
//    mangled_ppc("??3hkxVertexIntDataChannel@@SAXPAX@Z");
//};

//public: virtual hkxVertexIntDataChannel::~hkxVertexIntDataChannel(void)
//{
//    mangled_ppc("??1hkxVertexIntDataChannel@@UAA@XZ");
//};

