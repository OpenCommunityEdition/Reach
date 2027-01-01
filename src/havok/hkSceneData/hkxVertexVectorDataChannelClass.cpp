#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkSceneData\hkxVertexVectorDataChannelClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkxVertexVectorDataChannelClass_Members[] =
{
    { "perVertexVectors", 0, 0, 22, 12, 0, 0, offsetof(hkxVertexVectorDataChannel, m_perVertexVectors), 0 }
};

hkClass const hkxVertexVectorDataChannelClass(
    "hkxVertexVectorDataChannel", &hkReferencedObjectClass, sizeof(hkxVertexVectorDataChannel), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxVertexVectorDataChannelClass_Members), 1,
    0, 0, 0, 1);

hkClass const & hkxVertexVectorDataChannel::staticClass()
{
    return hkxVertexVectorDataChannelClass;
}

void finishLoadedObjecthkxVertexVectorDataChannel(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxVertexVectorDataChannel(flag);
}

void cleanupLoadedObjecthkxVertexVectorDataChannel(void * object)
{
    static_cast<hkxVertexVectorDataChannel *>(object)->~hkxVertexVectorDataChannel();
}

void const * getVtablehkxVertexVectorDataChannel()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxVertexVectorDataChannel)];
    } storage;
    new (storage.bytes) hkxVertexVectorDataChannel(flag);
    return storage.vtable;
}

hkTypeInfo const hkxVertexVectorDataChannelTypeInfo("hkxVertexVectorDataChannel", finishLoadedObjecthkxVertexVectorDataChannel, cleanupLoadedObjecthkxVertexVectorDataChannel, getVtablehkxVertexVectorDataChannel());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxVertexVectorDataChannel::`RTTI Complete Object Locator'; // "??_R4hkxVertexVectorDataChannel@@6B@"
// hkxVertexVectorDataChannel::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxVertexVectorDataChannel@@8"
// hkxVertexVectorDataChannel::`RTTI Base Class Array'; // "??_R2hkxVertexVectorDataChannel@@8"
// hkxVertexVectorDataChannel::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxVertexVectorDataChannel@@8"
// class hkxVertexVectorDataChannel::`RTTI Type Descriptor'; // "??_R0?AVhkxVertexVectorDataChannel@@@8"
// class hkClass const hkxVertexVectorDataChannelClass; // "?hkxVertexVectorDataChannelClass@@3VhkClass@@B"
// class hkTypeInfo const hkxVertexVectorDataChannelTypeInfo; // "?hkxVertexVectorDataChannelTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkxVertexVectorDataChannel::staticClass(void);
// void finishLoadedObjecthkxVertexVectorDataChannel(void *, int);
// void cleanupLoadedObjecthkxVertexVectorDataChannel(void *);
// void const * getVtablehkxVertexVectorDataChannel(void);
// public: static void * hkxVertexVectorDataChannel::operator new(unsigned int, void *);
// public: hkxVertexVectorDataChannel::hkxVertexVectorDataChannel(class hkFinishLoadedObjectFlag);
// merged_84846A90;
// public: static void hkxVertexVectorDataChannel::operator delete(void *);
// public: virtual hkxVertexVectorDataChannel::~hkxVertexVectorDataChannel(void);

//public: static class hkClass const & hkxVertexVectorDataChannel::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkxVertexVectorDataChannel@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkxVertexVectorDataChannel(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkxVertexVectorDataChannel@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkxVertexVectorDataChannel(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkxVertexVectorDataChannel@@YAXPAX@Z");
//};

//void const * getVtablehkxVertexVectorDataChannel(void)
//{
//    mangled_ppc("?getVtablehkxVertexVectorDataChannel@@YAPBXXZ");
//};

//public: static void * hkxVertexVectorDataChannel::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkxVertexVectorDataChannel@@SAPAXIPAX@Z");
//};

//public: hkxVertexVectorDataChannel::hkxVertexVectorDataChannel(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxVertexVectorDataChannel@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84846A90
//{
//    mangled_ppc("merged_84846A90");
//};

//public: static void hkxVertexVectorDataChannel::operator delete(void *)
//{
//    mangled_ppc("??3hkxVertexVectorDataChannel@@SAXPAX@Z");
//};

//public: virtual hkxVertexVectorDataChannel::~hkxVertexVectorDataChannel(void)
//{
//    mangled_ppc("??1hkxVertexVectorDataChannel@@UAA@XZ");
//};

