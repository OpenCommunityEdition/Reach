/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok\hkpVehicle\hkpVehicleRayCastBatchingManagerClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

hkClass const hkpVehicleRayCastBatchingManagerClass(
    "hkpVehicleRayCastBatchingManager", &hkpVehicleCastBatchingManagerClass, sizeof(hkpVehicleRayCastBatchingManager), 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0);

hkClass const & hkpVehicleRayCastBatchingManager::staticClass()
{
    return hkpVehicleRayCastBatchingManagerClass;
}

void finishLoadedObjecthkpVehicleRayCastBatchingManager(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleRayCastBatchingManager(flag);
}

void cleanupLoadedObjecthkpVehicleRayCastBatchingManager(void * object)
{
    static_cast<hkpVehicleRayCastBatchingManager *>(object)->~hkpVehicleRayCastBatchingManager();
}

void const * getVtablehkpVehicleRayCastBatchingManager()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleRayCastBatchingManager)];
    } storage;
    new (storage.bytes) hkpVehicleRayCastBatchingManager(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleRayCastBatchingManagerTypeInfo("hkpVehicleRayCastBatchingManager", finishLoadedObjecthkpVehicleRayCastBatchingManager, cleanupLoadedObjecthkpVehicleRayCastBatchingManager, getVtablehkpVehicleRayCastBatchingManager());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleRayCastBatchingManager::`RTTI Complete Object Locator'; // "??_R4hkpVehicleRayCastBatchingManager@@6B@"
// hkpVehicleRayCastBatchingManager::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleRayCastBatchingManager@@8"
// hkpVehicleRayCastBatchingManager::`RTTI Base Class Array'; // "??_R2hkpVehicleRayCastBatchingManager@@8"
// hkpVehicleRayCastBatchingManager::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleRayCastBatchingManager@@8"
// hkpVehicleCastBatchingManager::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleCastBatchingManager@@8"
// hkpVehicleCastBatchingManager::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleCastBatchingManager@@8"
// hkpVehicleCastBatchingManager::`RTTI Base Class Array'; // "??_R2hkpVehicleCastBatchingManager@@8"
// hkpVehicleManager::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleManager@@8"
// hkpVehicleManager::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleManager@@8"
// hkpVehicleManager::`RTTI Base Class Array'; // "??_R2hkpVehicleManager@@8"
// const hkpVehicleCastBatchingManager::`RTTI Complete Object Locator'; // "??_R4hkpVehicleCastBatchingManager@@6B@"
// const hkpVehicleManager::`RTTI Complete Object Locator'; // "??_R4hkpVehicleManager@@6B@"
// class hkpVehicleRayCastBatchingManager::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleRayCastBatchingManager@@@8"
// class hkpVehicleCastBatchingManager::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleCastBatchingManager@@@8"
// class hkpVehicleManager::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleManager@@@8"
// class hkClass const hkpVehicleRayCastBatchingManagerClass; // "?hkpVehicleRayCastBatchingManagerClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleRayCastBatchingManagerTypeInfo; // "?hkpVehicleRayCastBatchingManagerTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleRayCastBatchingManager::staticClass(void);
// void finishLoadedObjecthkpVehicleRayCastBatchingManager(void *, int);
// void cleanupLoadedObjecthkpVehicleRayCastBatchingManager(void *);
// void const * getVtablehkpVehicleRayCastBatchingManager(void);
// public: static void * hkpVehicleRayCastBatchingManager::operator new(unsigned int, void *);
// public: hkpVehicleRayCastBatchingManager::hkpVehicleRayCastBatchingManager(class hkFinishLoadedObjectFlag);
// public: hkpVehicleCastBatchingManager::hkpVehicleCastBatchingManager(class hkFinishLoadedObjectFlag);
// public: hkpVehicleManager::hkpVehicleManager(class hkFinishLoadedObjectFlag);
// merged_84830408;
// public: static void hkpVehicleManager::operator delete(void *);
// merged_848304A8;
// public: static void hkpVehicleCastBatchingManager::operator delete(void *);
// public: virtual hkpVehicleCastBatchingManager::~hkpVehicleCastBatchingManager(void);
// merged_84830570;
// public: static void hkpVehicleRayCastBatchingManager::operator delete(void *);
// public: virtual hkpVehicleRayCastBatchingManager::~hkpVehicleRayCastBatchingManager(void);
// public: hkArray<class hkpVehicleInstance *, struct hkContainerHeapAllocator>::hkArray<class hkpVehicleInstance *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpVehicleInstance *>::hkArrayBase<class hkpVehicleInstance *>(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpVehicleRayCastBatchingManager::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleRayCastBatchingManager@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpVehicleRayCastBatchingManager(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleRayCastBatchingManager@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleRayCastBatchingManager(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleRayCastBatchingManager@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleRayCastBatchingManager(void)
//{
//    mangled_ppc("?getVtablehkpVehicleRayCastBatchingManager@@YAPBXXZ");
//};

//public: static void * hkpVehicleRayCastBatchingManager::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleRayCastBatchingManager@@SAPAXIPAX@Z");
//};

//public: hkpVehicleRayCastBatchingManager::hkpVehicleRayCastBatchingManager(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleRayCastBatchingManager@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpVehicleCastBatchingManager::hkpVehicleCastBatchingManager(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleCastBatchingManager@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpVehicleManager::hkpVehicleManager(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleManager@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84830408
//{
//    mangled_ppc("merged_84830408");
//};

//public: static void hkpVehicleManager::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleManager@@SAXPAX@Z");
//};

//merged_848304A8
//{
//    mangled_ppc("merged_848304A8");
//};

//public: static void hkpVehicleCastBatchingManager::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleCastBatchingManager@@SAXPAX@Z");
//};

//public: virtual hkpVehicleCastBatchingManager::~hkpVehicleCastBatchingManager(void)
//{
//    mangled_ppc("??1hkpVehicleCastBatchingManager@@UAA@XZ");
//};

//merged_84830570
//{
//    mangled_ppc("merged_84830570");
//};

//public: static void hkpVehicleRayCastBatchingManager::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleRayCastBatchingManager@@SAXPAX@Z");
//};

//public: virtual hkpVehicleRayCastBatchingManager::~hkpVehicleRayCastBatchingManager(void)
//{
//    mangled_ppc("??1hkpVehicleRayCastBatchingManager@@UAA@XZ");
//};

//public: hkArray<class hkpVehicleInstance *, struct hkContainerHeapAllocator>::hkArray<class hkpVehicleInstance *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpVehicleInstance@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpVehicleInstance *>::hkArrayBase<class hkpVehicleInstance *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpVehicleInstance@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

