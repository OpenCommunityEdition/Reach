/* ---------- headers */

#include "havok\hkpcollide\hkpTypedBroadPhaseHandleClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpBroadPhaseHandle::hkpBroadPhaseHandle(hkFinishLoadedObjectFlag)
{
    // Preserve the serialized ID.
}

hkInternalClassMember const hkpTypedBroadPhaseHandle::Members[] =
{
    { "type", 0, 0, 3, 0, 0, 0, offsetof(hkpTypedBroadPhaseHandle, m_type), 0 },
    { "ownerOffset", 0, 0, 3, 0, 0, 1024, offsetof(hkpTypedBroadPhaseHandle, m_ownerOffset), 0 },
    { "objectQualityType", 0, 0, 3, 0, 0, 0, offsetof(hkpTypedBroadPhaseHandle, m_objectQualityType), 0 },
    { "collisionFilterInfo", 0, 0, 8, 0, 0, 0, offsetof(hkpTypedBroadPhaseHandle, m_collisionFilterInfo), 0 }
};

hkClass const hkpTypedBroadPhaseHandleClass(
    "hkpTypedBroadPhaseHandle", &hkpBroadPhaseHandleClass, sizeof(hkpTypedBroadPhaseHandle), 0, 0,
    0, 0, reinterpret_cast<hkClassMember const *>(hkpTypedBroadPhaseHandle::Members), 4,
    0, 0, 0, 0);

hkClass const & hkpTypedBroadPhaseHandle::staticClass()
{
    return hkpTypedBroadPhaseHandleClass;
}

void finishLoadedObjecthkpTypedBroadPhaseHandle(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpTypedBroadPhaseHandle(flag);
}

void cleanupLoadedObjecthkpTypedBroadPhaseHandle(void * object)
{
    static_cast<hkpTypedBroadPhaseHandle *>(object)->~hkpTypedBroadPhaseHandle();
}

hkTypeInfo const hkpTypedBroadPhaseHandleTypeInfo("hkpTypedBroadPhaseHandle", finishLoadedObjecthkpTypedBroadPhaseHandle, cleanupLoadedObjecthkpTypedBroadPhaseHandle, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpTypedBroadPhaseHandle::Members; // "?Members@hkpTypedBroadPhaseHandle@@2QBUhkInternalClassMember@@B"
// class hkClass const hkpTypedBroadPhaseHandleClass; // "?hkpTypedBroadPhaseHandleClass@@3VhkClass@@B"
// class hkTypeInfo const hkpTypedBroadPhaseHandleTypeInfo; // "?hkpTypedBroadPhaseHandleTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpTypedBroadPhaseHandle::staticClass(void);
// void finishLoadedObjecthkpTypedBroadPhaseHandle(void *, int);
// void cleanupLoadedObjecthkpTypedBroadPhaseHandle(void *);
// public: static void * hkpTypedBroadPhaseHandle::operator new(unsigned int, void *);
// public: hkpTypedBroadPhaseHandle::hkpTypedBroadPhaseHandle(class hkFinishLoadedObjectFlag);
// public: hkpBroadPhaseHandle::hkpBroadPhaseHandle(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpTypedBroadPhaseHandle::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpTypedBroadPhaseHandle@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpTypedBroadPhaseHandle(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpTypedBroadPhaseHandle@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpTypedBroadPhaseHandle(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpTypedBroadPhaseHandle@@YAXPAX@Z");
//};

//public: static void * hkpTypedBroadPhaseHandle::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpTypedBroadPhaseHandle@@SAPAXIPAX@Z");
//};

//public: hkpTypedBroadPhaseHandle::hkpTypedBroadPhaseHandle(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpTypedBroadPhaseHandle@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpBroadPhaseHandle::hkpBroadPhaseHandle(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpBroadPhaseHandle@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

