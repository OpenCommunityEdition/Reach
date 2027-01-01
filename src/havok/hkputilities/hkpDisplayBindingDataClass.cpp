/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkputilities\hkpDisplayBindingDataClass.h"

#undef HK_SOURCE_ROOT
#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpDisplayBindingDataRigidBodyClass_Members[] =
{
    { "rigidBody", &hkpRigidBodyClass, 0, 20, 25, 0, 0, offsetof(hkpDisplayBindingData::RigidBody, m_rigidBody), 0 },
    { "displayObject", &hkxMeshClass, 0, 20, 25, 0, 0, offsetof(hkpDisplayBindingData::RigidBody, m_displayObject), 0 },
    { "rigidBodyFromDisplayObjectTransform", 0, 0, 17, 0, 0, 0, offsetof(hkpDisplayBindingData::RigidBody, m_rigidBodyFromDisplayObjectTransform), 0 },
};

hkClass const hkpDisplayBindingDataRigidBodyClass(
    "hkpDisplayBindingDataRigidBody", &hkReferencedObjectClass, sizeof(hkpDisplayBindingData::RigidBody), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpDisplayBindingDataRigidBodyClass_Members), 3,
    0, 0, 0, 1);

hkClass const & hkpDisplayBindingData::RigidBody::staticClass()
{
    return hkpDisplayBindingDataRigidBodyClass;
}

void finishLoadedObjecthkpDisplayBindingDataRigidBody(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpDisplayBindingData::RigidBody(flag);
}

void cleanupLoadedObjecthkpDisplayBindingDataRigidBody(void * object)
{
    static_cast<hkpDisplayBindingData::RigidBody *>(object)->~RigidBody();
}

void const * getVtablehkpDisplayBindingDataRigidBody()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpDisplayBindingData::RigidBody)];
    } storage;
    new (storage.bytes) hkpDisplayBindingData::RigidBody(flag);
    return storage.vtable;
}

hkTypeInfo const hkpDisplayBindingDataRigidBodyTypeInfo(
    "hkpDisplayBindingDataRigidBody", finishLoadedObjecthkpDisplayBindingDataRigidBody, cleanupLoadedObjecthkpDisplayBindingDataRigidBody, getVtablehkpDisplayBindingDataRigidBody());

static hkInternalClassMember const hkpDisplayBindingDataPhysicsSystemClass_Members[] =
{
    { "bindings", &hkpDisplayBindingDataRigidBodyClass, 0, 22, 20, 0, 0, offsetof(hkpDisplayBindingData::PhysicsSystem, m_bindings), 0 },
    { "system", &hkpPhysicsSystemClass, 0, 20, 25, 0, 0, offsetof(hkpDisplayBindingData::PhysicsSystem, m_system), 0 },
};

hkClass const hkpDisplayBindingDataPhysicsSystemClass(
    "hkpDisplayBindingDataPhysicsSystem", &hkReferencedObjectClass, sizeof(hkpDisplayBindingData::PhysicsSystem), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpDisplayBindingDataPhysicsSystemClass_Members), 2,
    0, 0, 0, 1);

hkClass const & hkpDisplayBindingData::PhysicsSystem::staticClass()
{
    return hkpDisplayBindingDataPhysicsSystemClass;
}

void finishLoadedObjecthkpDisplayBindingDataPhysicsSystem(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpDisplayBindingData::PhysicsSystem(flag);
}

void cleanupLoadedObjecthkpDisplayBindingDataPhysicsSystem(void * object)
{
    static_cast<hkpDisplayBindingData::PhysicsSystem *>(object)->~PhysicsSystem();
}

void const * getVtablehkpDisplayBindingDataPhysicsSystem()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpDisplayBindingData::PhysicsSystem)];
    } storage;
    new (storage.bytes) hkpDisplayBindingData::PhysicsSystem(flag);
    return storage.vtable;
}

hkTypeInfo const hkpDisplayBindingDataPhysicsSystemTypeInfo(
    "hkpDisplayBindingDataPhysicsSystem", finishLoadedObjecthkpDisplayBindingDataPhysicsSystem, cleanupLoadedObjecthkpDisplayBindingDataPhysicsSystem, getVtablehkpDisplayBindingDataPhysicsSystem());

static hkInternalClassMember const hkpDisplayBindingDataClass_Members[] =
{
    { "rigidBodyBindings", &hkpDisplayBindingDataRigidBodyClass, 0, 22, 20, 0, 0, offsetof(hkpDisplayBindingData, m_rigidBodyBindings), 0 },
    { "physicsSystemBindings", &hkpDisplayBindingDataPhysicsSystemClass, 0, 22, 20, 0, 0, offsetof(hkpDisplayBindingData, m_physicsSystemBindings), 0 },
};

hkClass const hkpDisplayBindingDataClass(
    "hkpDisplayBindingData", &hkReferencedObjectClass, sizeof(hkpDisplayBindingData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpDisplayBindingDataClass_Members), 2,
    0, 0, 0, 1);

hkClass const & hkpDisplayBindingData::staticClass()
{
    return hkpDisplayBindingDataClass;
}

void finishLoadedObjecthkpDisplayBindingData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpDisplayBindingData(flag);
}

void cleanupLoadedObjecthkpDisplayBindingData(void * object)
{
    static_cast<hkpDisplayBindingData *>(object)->~hkpDisplayBindingData();
}

void const * getVtablehkpDisplayBindingData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpDisplayBindingData)];
    } storage;
    new (storage.bytes) hkpDisplayBindingData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpDisplayBindingDataTypeInfo(
    "hkpDisplayBindingData", finishLoadedObjecthkpDisplayBindingData, cleanupLoadedObjecthkpDisplayBindingData, getVtablehkpDisplayBindingData());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpDisplayBindingData::RigidBody::`RTTI Complete Object Locator'; // "??_R4RigidBody@hkpDisplayBindingData@@6B@"
// hkpDisplayBindingData::RigidBody::`RTTI Class Hierarchy Descriptor'; // "??_R3RigidBody@hkpDisplayBindingData@@8"
// hkpDisplayBindingData::RigidBody::`RTTI Base Class Array'; // "??_R2RigidBody@hkpDisplayBindingData@@8"
// hkpDisplayBindingData::RigidBody::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@RigidBody@hkpDisplayBindingData@@8"
// const hkpDisplayBindingData::PhysicsSystem::`RTTI Complete Object Locator'; // "??_R4PhysicsSystem@hkpDisplayBindingData@@6B@"
// hkpDisplayBindingData::PhysicsSystem::`RTTI Class Hierarchy Descriptor'; // "??_R3PhysicsSystem@hkpDisplayBindingData@@8"
// hkpDisplayBindingData::PhysicsSystem::`RTTI Base Class Array'; // "??_R2PhysicsSystem@hkpDisplayBindingData@@8"
// hkpDisplayBindingData::PhysicsSystem::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@PhysicsSystem@hkpDisplayBindingData@@8"
// const hkpDisplayBindingData::`RTTI Complete Object Locator'; // "??_R4hkpDisplayBindingData@@6B@"
// hkpDisplayBindingData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpDisplayBindingData@@8"
// hkpDisplayBindingData::`RTTI Base Class Array'; // "??_R2hkpDisplayBindingData@@8"
// hkpDisplayBindingData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpDisplayBindingData@@8"
// struct hkpDisplayBindingData::RigidBody::`RTTI Type Descriptor'; // "??_R0?AURigidBody@hkpDisplayBindingData@@@8"
// struct hkpDisplayBindingData::PhysicsSystem::`RTTI Type Descriptor'; // "??_R0?AUPhysicsSystem@hkpDisplayBindingData@@@8"
// struct hkpDisplayBindingData::`RTTI Type Descriptor'; // "??_R0?AUhkpDisplayBindingData@@@8"
// class hkClass const hkpDisplayBindingDataRigidBodyClass; // "?hkpDisplayBindingDataRigidBodyClass@@3VhkClass@@B"
// class hkClass const hkpDisplayBindingDataPhysicsSystemClass; // "?hkpDisplayBindingDataPhysicsSystemClass@@3VhkClass@@B"
// class hkTypeInfo const hkpDisplayBindingDataRigidBodyTypeInfo; // "?hkpDisplayBindingDataRigidBodyTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpDisplayBindingDataClass; // "?hkpDisplayBindingDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpDisplayBindingDataPhysicsSystemTypeInfo; // "?hkpDisplayBindingDataPhysicsSystemTypeInfo@@3VhkTypeInfo@@B"
// class hkTypeInfo const hkpDisplayBindingDataTypeInfo; // "?hkpDisplayBindingDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpDisplayBindingData::RigidBody::staticClass(void);
// public: static class hkClass const & hkpDisplayBindingData::PhysicsSystem::staticClass(void);
// public: static class hkClass const & hkpDisplayBindingData::staticClass(void);
// void finishLoadedObjecthkpDisplayBindingDataRigidBody(void *, int);
// void cleanupLoadedObjecthkpDisplayBindingDataRigidBody(void *);
// void const * getVtablehkpDisplayBindingDataRigidBody(void);
// void finishLoadedObjecthkpDisplayBindingDataPhysicsSystem(void *, int);
// void cleanupLoadedObjecthkpDisplayBindingDataPhysicsSystem(void *);
// void const * getVtablehkpDisplayBindingDataPhysicsSystem(void);
// void finishLoadedObjecthkpDisplayBindingData(void *, int);
// void cleanupLoadedObjecthkpDisplayBindingData(void *);
// void const * getVtablehkpDisplayBindingData(void);
// public: hkpDisplayBindingData::RigidBody::RigidBody(class hkFinishLoadedObjectFlag);
// merged_83F16FD8;
// public: virtual hkpDisplayBindingData::RigidBody::~RigidBody(void);
// public: hkRefPtr<class hkpRigidBody>::hkRefPtr<class hkpRigidBody>(class hkFinishLoadedObjectFlag);
// public: hkRefPtr<class hkpRigidBody>::~hkRefPtr<class hkpRigidBody>(void);
// public: hkRefPtr<class hkxMesh>::hkRefPtr<class hkxMesh>(class hkFinishLoadedObjectFlag);
// public: hkRefPtr<class hkxMesh>::~hkRefPtr<class hkxMesh>(void);
// public: hkpDisplayBindingData::PhysicsSystem::PhysicsSystem(class hkFinishLoadedObjectFlag);
// merged_83F17178;
// public: virtual hkpDisplayBindingData::PhysicsSystem::~PhysicsSystem(void);
// public: hkArray<class hkRefPtr<struct hkpDisplayBindingData::RigidBody>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<struct hkpDisplayBindingData::RigidBody>, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >::hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >(class hkFinishLoadedObjectFlag);
// public: hkArray<class hkRefPtr<struct hkpDisplayBindingData::RigidBody>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<struct hkpDisplayBindingData::RigidBody>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >::~hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >(void);
// public: hkRefPtr<class hkpPhysicsSystem>::hkRefPtr<class hkpPhysicsSystem>(class hkFinishLoadedObjectFlag);
// public: hkRefPtr<class hkpPhysicsSystem>::~hkRefPtr<class hkpPhysicsSystem>(void);
// public: void hkArray<class hkRefPtr<struct hkpDisplayBindingData::RigidBody>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >::clear(void);
// public: static void hkArrayUtil::destruct<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >(class hkRefPtr<struct hkpDisplayBindingData::RigidBody> *, int, struct hkTraitBool<0>);
// public: void * hkRefPtr<struct hkpDisplayBindingData::RigidBody>::`scalar deleting destructor'(unsigned int);
// public: static void hkRefPtr<struct hkpDisplayBindingData::RigidBody>::operator delete(void *);
// public: hkRefPtr<struct hkpDisplayBindingData::RigidBody>::~hkRefPtr<struct hkpDisplayBindingData::RigidBody>(void);
// public: hkpDisplayBindingData::hkpDisplayBindingData(class hkFinishLoadedObjectFlag);
// merged_83F17748;
// public: virtual hkpDisplayBindingData::~hkpDisplayBindingData(void);
// public: hkArray<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >::hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >(class hkFinishLoadedObjectFlag);
// public: hkArray<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >::~hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >(void);
// public: void hkArray<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >::clear(void);
// public: static void hkArrayUtil::destruct<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >(class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> *, int, struct hkTraitBool<0>);
// public: void * hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>::`scalar deleting destructor'(unsigned int);
// public: static void hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>::operator delete(void *);
// public: hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>::~hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>(void);

//public: static class hkClass const & hkpDisplayBindingData::RigidBody::staticClass(void)
//{
//    mangled_ppc("?staticClass@RigidBody@hkpDisplayBindingData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpDisplayBindingData::PhysicsSystem::staticClass(void)
//{
//    mangled_ppc("?staticClass@PhysicsSystem@hkpDisplayBindingData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpDisplayBindingData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpDisplayBindingData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpDisplayBindingDataRigidBody(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpDisplayBindingDataRigidBody@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpDisplayBindingDataRigidBody(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpDisplayBindingDataRigidBody@@YAXPAX@Z");
//};

//void const * getVtablehkpDisplayBindingDataRigidBody(void)
//{
//    mangled_ppc("?getVtablehkpDisplayBindingDataRigidBody@@YAPBXXZ");
//};

//void finishLoadedObjecthkpDisplayBindingDataPhysicsSystem(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpDisplayBindingDataPhysicsSystem@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpDisplayBindingDataPhysicsSystem(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpDisplayBindingDataPhysicsSystem@@YAXPAX@Z");
//};

//void const * getVtablehkpDisplayBindingDataPhysicsSystem(void)
//{
//    mangled_ppc("?getVtablehkpDisplayBindingDataPhysicsSystem@@YAPBXXZ");
//};

//void finishLoadedObjecthkpDisplayBindingData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpDisplayBindingData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpDisplayBindingData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpDisplayBindingData@@YAXPAX@Z");
//};

//void const * getVtablehkpDisplayBindingData(void)
//{
//    mangled_ppc("?getVtablehkpDisplayBindingData@@YAPBXXZ");
//};

//public: hkpDisplayBindingData::RigidBody::RigidBody(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0RigidBody@hkpDisplayBindingData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F16FD8
//{
//    mangled_ppc("merged_83F16FD8");
//};

//public: virtual hkpDisplayBindingData::RigidBody::~RigidBody(void)
//{
//    mangled_ppc("??1RigidBody@hkpDisplayBindingData@@UAA@XZ");
//};

//public: hkRefPtr<class hkpRigidBody>::hkRefPtr<class hkpRigidBody>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkRefPtr@VhkpRigidBody@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkRefPtr<class hkpRigidBody>::~hkRefPtr<class hkpRigidBody>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkpRigidBody@@@@QAA@XZ");
//};

//public: hkRefPtr<class hkxMesh>::hkRefPtr<class hkxMesh>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkRefPtr@VhkxMesh@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkRefPtr<class hkxMesh>::~hkRefPtr<class hkxMesh>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkxMesh@@@@QAA@XZ");
//};

//public: hkpDisplayBindingData::PhysicsSystem::PhysicsSystem(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0PhysicsSystem@hkpDisplayBindingData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F17178
//{
//    mangled_ppc("merged_83F17178");
//};

//public: virtual hkpDisplayBindingData::PhysicsSystem::~PhysicsSystem(void)
//{
//    mangled_ppc("??1PhysicsSystem@hkpDisplayBindingData@@UAA@XZ");
//};

//public: hkArray<class hkRefPtr<struct hkpDisplayBindingData::RigidBody>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<struct hkpDisplayBindingData::RigidBody>, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >::hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<class hkRefPtr<struct hkpDisplayBindingData::RigidBody>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<struct hkpDisplayBindingData::RigidBody>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >::~hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@@@QAA@XZ");
//};

//public: hkRefPtr<class hkpPhysicsSystem>::hkRefPtr<class hkpPhysicsSystem>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkRefPtr@VhkpPhysicsSystem@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkRefPtr<class hkpPhysicsSystem>::~hkRefPtr<class hkpPhysicsSystem>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkpPhysicsSystem@@@@QAA@XZ");
//};

//public: void hkArray<class hkRefPtr<struct hkpDisplayBindingData::RigidBody>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<struct hkpDisplayBindingData::RigidBody> >(class hkRefPtr<struct hkpDisplayBindingData::RigidBody> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void * hkRefPtr<struct hkpDisplayBindingData::RigidBody>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@QAAPAXI@Z");
//};

//public: static void hkRefPtr<struct hkpDisplayBindingData::RigidBody>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@SAXPAX@Z");
//};

//public: hkRefPtr<struct hkpDisplayBindingData::RigidBody>::~hkRefPtr<struct hkpDisplayBindingData::RigidBody>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@URigidBody@hkpDisplayBindingData@@@@QAA@XZ");
//};

//public: hkpDisplayBindingData::hkpDisplayBindingData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpDisplayBindingData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F17748
//{
//    mangled_ppc("merged_83F17748");
//};

//public: virtual hkpDisplayBindingData::~hkpDisplayBindingData(void)
//{
//    mangled_ppc("??1hkpDisplayBindingData@@UAA@XZ");
//};

//public: hkArray<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >::hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >::~hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@@@QAA@XZ");
//};

//public: void hkArray<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> >(class hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void * hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@QAAPAXI@Z");
//};

//public: static void hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@SAXPAX@Z");
//};

//public: hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>::~hkRefPtr<struct hkpDisplayBindingData::PhysicsSystem>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@UPhysicsSystem@hkpDisplayBindingData@@@@QAA@XZ");
//};

