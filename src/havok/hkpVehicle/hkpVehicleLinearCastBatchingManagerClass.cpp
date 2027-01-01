/* ---------- headers */

#include "havok\hkpVehicle\hkpVehicleLinearCastBatchingManagerClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

hkClass const hkpVehicleLinearCastBatchingManagerClass(
    "hkpVehicleLinearCastBatchingManager", &hkpVehicleCastBatchingManagerClass, sizeof(hkpVehicleLinearCastBatchingManager), 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0);

hkClass const & hkpVehicleLinearCastBatchingManager::staticClass()
{
    return hkpVehicleLinearCastBatchingManagerClass;
}

void finishLoadedObjecthkpVehicleLinearCastBatchingManager(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleLinearCastBatchingManager(flag);
}

void cleanupLoadedObjecthkpVehicleLinearCastBatchingManager(void * object)
{
    static_cast<hkpVehicleLinearCastBatchingManager *>(object)->~hkpVehicleLinearCastBatchingManager();
}

void const * getVtablehkpVehicleLinearCastBatchingManager()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleLinearCastBatchingManager)];
    } storage;
    new (storage.bytes) hkpVehicleLinearCastBatchingManager(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleLinearCastBatchingManagerTypeInfo("hkpVehicleLinearCastBatchingManager", finishLoadedObjecthkpVehicleLinearCastBatchingManager, cleanupLoadedObjecthkpVehicleLinearCastBatchingManager, getVtablehkpVehicleLinearCastBatchingManager());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleLinearCastBatchingManager::`RTTI Complete Object Locator'; // "??_R4hkpVehicleLinearCastBatchingManager@@6B@"
// hkpVehicleLinearCastBatchingManager::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleLinearCastBatchingManager@@8"
// hkpVehicleLinearCastBatchingManager::`RTTI Base Class Array'; // "??_R2hkpVehicleLinearCastBatchingManager@@8"
// hkpVehicleLinearCastBatchingManager::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleLinearCastBatchingManager@@8"
// class hkpVehicleLinearCastBatchingManager::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleLinearCastBatchingManager@@@8"
// class hkClass const hkpVehicleLinearCastBatchingManagerClass; // "?hkpVehicleLinearCastBatchingManagerClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleLinearCastBatchingManagerTypeInfo; // "?hkpVehicleLinearCastBatchingManagerTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleLinearCastBatchingManager::staticClass(void);
// void finishLoadedObjecthkpVehicleLinearCastBatchingManager(void *, int);
// void cleanupLoadedObjecthkpVehicleLinearCastBatchingManager(void *);
// void const * getVtablehkpVehicleLinearCastBatchingManager(void);
// public: static void * hkpVehicleLinearCastBatchingManager::operator new(unsigned int, void *);
// public: hkpVehicleLinearCastBatchingManager::hkpVehicleLinearCastBatchingManager(class hkFinishLoadedObjectFlag);
// merged_84830928;
// public: static void hkpVehicleLinearCastBatchingManager::operator delete(void *);
// public: virtual hkpVehicleLinearCastBatchingManager::~hkpVehicleLinearCastBatchingManager(void);

//public: static class hkClass const & hkpVehicleLinearCastBatchingManager::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleLinearCastBatchingManager@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpVehicleLinearCastBatchingManager(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleLinearCastBatchingManager@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleLinearCastBatchingManager(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleLinearCastBatchingManager@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleLinearCastBatchingManager(void)
//{
//    mangled_ppc("?getVtablehkpVehicleLinearCastBatchingManager@@YAPBXXZ");
//};

//public: static void * hkpVehicleLinearCastBatchingManager::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleLinearCastBatchingManager@@SAPAXIPAX@Z");
//};

//public: hkpVehicleLinearCastBatchingManager::hkpVehicleLinearCastBatchingManager(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleLinearCastBatchingManager@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84830928
//{
//    mangled_ppc("merged_84830928");
//};

//public: static void hkpVehicleLinearCastBatchingManager::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleLinearCastBatchingManager@@SAXPAX@Z");
//};

//public: virtual hkpVehicleLinearCastBatchingManager::~hkpVehicleLinearCastBatchingManager(void)
//{
//    mangled_ppc("??1hkpVehicleLinearCastBatchingManager@@UAA@XZ");
//};

