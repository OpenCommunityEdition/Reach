/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"

#include "havok\hkpVehicle\hkpVehicleManagerClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember hkpVehicleManagerClass_Members[] =
{
    { "registeredVehicles", &hkpVehicleInstanceClass, 0, 22, 20, 0, 0, offsetof(hkpVehicleManager, m_registeredVehicles), 0 },
};

hkClass const hkpVehicleManagerClass(
    "hkpVehicleManager", &hkReferencedObjectClass, sizeof(hkpVehicleManager), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleManagerClass_Members), 1, 0, 0, 0, 0);

hkClass const & hkpVehicleManager::staticClass()
{
    return hkpVehicleManagerClass;
}

void finishLoadedObjecthkpVehicleManager(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleManager(flag);
}

void cleanupLoadedObjecthkpVehicleManager(void * object)
{
    static_cast<hkpVehicleManager *>(object)->~hkpVehicleManager();
}

void const * getVtablehkpVehicleManager()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleManager)];
    } storage;
    new (storage.bytes) hkpVehicleManager(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleManagerTypeInfo(
    "hkpVehicleManager", finishLoadedObjecthkpVehicleManager,
    cleanupLoadedObjecthkpVehicleManager, getVtablehkpVehicleManager());

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpVehicleManagerClass; // "?hkpVehicleManagerClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleManagerTypeInfo; // "?hkpVehicleManagerTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleManager::staticClass(void);
// void finishLoadedObjecthkpVehicleManager(void *, int);
// void cleanupLoadedObjecthkpVehicleManager(void *);
// void const * getVtablehkpVehicleManager(void);
// public: static void * hkpVehicleManager::operator new(unsigned int, void *);

//public: static class hkClass const & hkpVehicleManager::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleManager@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpVehicleManager(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleManager@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleManager(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleManager@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleManager(void)
//{
//    mangled_ppc("?getVtablehkpVehicleManager@@YAPBXXZ");
//};

//public: static void * hkpVehicleManager::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleManager@@SAPAXIPAX@Z");
//};

