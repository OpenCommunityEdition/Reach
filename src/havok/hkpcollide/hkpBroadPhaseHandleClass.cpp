/* ---------- headers */

#include "havok\hkpcollide\hkpBroadPhaseHandleClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpBroadPhaseHandleClass_Members[] =
{
    { "id", 0, 0, 8, 0, 0, 1024, offsetof(hkpBroadPhaseHandle, m_id), 0 }
};

hkClass const hkpBroadPhaseHandleClass(
    "hkpBroadPhaseHandle", 0, sizeof(hkpBroadPhaseHandle), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBroadPhaseHandleClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpBroadPhaseHandle::staticClass()
{
    return hkpBroadPhaseHandleClass;
}

void finishLoadedObjecthkpBroadPhaseHandle(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBroadPhaseHandle(flag);
}

void cleanupLoadedObjecthkpBroadPhaseHandle(void * object)
{
    static_cast<hkpBroadPhaseHandle *>(object)->~hkpBroadPhaseHandle();
}

hkTypeInfo const hkpBroadPhaseHandleTypeInfo("hkpBroadPhaseHandle", finishLoadedObjecthkpBroadPhaseHandle, cleanupLoadedObjecthkpBroadPhaseHandle, 0);


/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpBroadPhaseHandleClass; // "?hkpBroadPhaseHandleClass@@3VhkClass@@B"
// class hkTypeInfo const hkpBroadPhaseHandleTypeInfo; // "?hkpBroadPhaseHandleTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpBroadPhaseHandle::staticClass(void);
// void finishLoadedObjecthkpBroadPhaseHandle(void *, int);
// void cleanupLoadedObjecthkpBroadPhaseHandle(void *);
// public: static void * hkpBroadPhaseHandle::operator new(unsigned int, void *);

//public: static class hkClass const & hkpBroadPhaseHandle::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpBroadPhaseHandle@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpBroadPhaseHandle(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpBroadPhaseHandle@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpBroadPhaseHandle(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpBroadPhaseHandle@@YAXPAX@Z");
//};

//public: static void * hkpBroadPhaseHandle::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpBroadPhaseHandle@@SAPAXIPAX@Z");
//};

