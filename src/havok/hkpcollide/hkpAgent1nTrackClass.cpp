/* ---------- headers */

#include "havok\hkpcollide\hkpAgent1nTrackClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpAgent1nSectorClass_Members[] =
{
    { "bytesAllocated", 0, 0, 8, 0, 0, 0, offsetof(hkpAgent1nSector, m_bytesAllocated), 0 },
    { "pad0", 0, 0, 8, 0, 0, 0, offsetof(hkpAgent1nSector, m_pad0), 0 },
    { "pad1", 0, 0, 8, 0, 0, 0, offsetof(hkpAgent1nSector, m_pad1), 0 },
    { "pad2", 0, 0, 8, 0, 0, 0, offsetof(hkpAgent1nSector, m_pad2), 0 },
    { "data", 0, 0, 4, 0, 496, 0, offsetof(hkpAgent1nSector, m_data), 0 }
};

hkClass const hkpAgent1nSectorClass(
    "hkpAgent1nSector", 0, sizeof(hkpAgent1nSector), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpAgent1nSectorClass_Members), 5,
    0, 0, 0, 0);

hkClass const & hkpAgent1nSector::staticClass()
{
    return hkpAgent1nSectorClass;
}

void finishLoadedObjecthkpAgent1nSector(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpAgent1nSector(flag);
}

void cleanupLoadedObjecthkpAgent1nSector(void * object)
{
    static_cast<hkpAgent1nSector *>(object)->~hkpAgent1nSector();
}

hkTypeInfo const hkpAgent1nSectorTypeInfo("hkpAgent1nSector", finishLoadedObjecthkpAgent1nSector, cleanupLoadedObjecthkpAgent1nSector, 0);


/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpAgent1nSectorClass; // "?hkpAgent1nSectorClass@@3VhkClass@@B"
// class hkTypeInfo const hkpAgent1nSectorTypeInfo; // "?hkpAgent1nSectorTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpAgent1nSector::staticClass(void);
// void finishLoadedObjecthkpAgent1nSector(void *, int);
// void cleanupLoadedObjecthkpAgent1nSector(void *);
// public: static void * hkpAgent1nSector::operator new(unsigned int, void *);
// public: hkpAgent1nSector::hkpAgent1nSector(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpAgent1nSector::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpAgent1nSector@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpAgent1nSector(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpAgent1nSector@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpAgent1nSector(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpAgent1nSector@@YAXPAX@Z");
//};

//public: static void * hkpAgent1nSector::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpAgent1nSector@@SAPAXIPAX@Z");
//};

//public: hkpAgent1nSector::hkpAgent1nSector(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpAgent1nSector@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

