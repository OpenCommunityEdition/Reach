/* ---------- headers */

#include "havok\hkputilities\hkpPhysicsSystemWithContactsClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpPhysicsSystemWithContacts::Members[] =
{
    { "contacts", &hkpSerializedAgentNnEntryClass, 0, 22, 20, 0, 0, offsetof(hkpPhysicsSystemWithContacts, m_contacts), 0 },
};

hkClass const hkpPhysicsSystemWithContactsClass(
    "hkpPhysicsSystemWithContacts", &hkpPhysicsSystemClass, sizeof(hkpPhysicsSystemWithContacts), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPhysicsSystemWithContacts::Members), 1,
    0, 0, 0, 0);

hkClass const & hkpPhysicsSystemWithContacts::staticClass()
{
    return hkpPhysicsSystemWithContactsClass;
}

void finishLoadedObjecthkpPhysicsSystemWithContacts(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPhysicsSystemWithContacts(flag);
}

void cleanupLoadedObjecthkpPhysicsSystemWithContacts(void * object)
{
    static_cast<hkpPhysicsSystemWithContacts *>(object)->~hkpPhysicsSystemWithContacts();
}

void const * getVtablehkpPhysicsSystemWithContacts()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpPhysicsSystemWithContacts)];
    } storage;
    new (storage.bytes) hkpPhysicsSystemWithContacts(flag);
    return storage.vtable;
}

hkTypeInfo const hkpPhysicsSystemWithContactsTypeInfo(
    "hkpPhysicsSystemWithContacts", finishLoadedObjecthkpPhysicsSystemWithContacts, cleanupLoadedObjecthkpPhysicsSystemWithContacts, getVtablehkpPhysicsSystemWithContacts());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpPhysicsSystemWithContacts::Members; // "?Members@hkpPhysicsSystemWithContacts@@2QBUhkInternalClassMember@@B"
// const hkpPhysicsSystemWithContacts::`RTTI Complete Object Locator'; // "??_R4hkpPhysicsSystemWithContacts@@6B@"
// hkpPhysicsSystemWithContacts::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPhysicsSystemWithContacts@@8"
// hkpPhysicsSystemWithContacts::`RTTI Base Class Array'; // "??_R2hkpPhysicsSystemWithContacts@@8"
// hkpPhysicsSystemWithContacts::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPhysicsSystemWithContacts@@8"
// hkpPhysicsSystem::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpPhysicsSystem@@8"
// hkpPhysicsSystem::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpPhysicsSystem@@8"
// hkpPhysicsSystem::`RTTI Base Class Array'; // "??_R2hkpPhysicsSystem@@8"
// const hkpPhysicsSystem::`RTTI Complete Object Locator'; // "??_R4hkpPhysicsSystem@@6B@"
// class hkpPhysicsSystemWithContacts::`RTTI Type Descriptor'; // "??_R0?AVhkpPhysicsSystemWithContacts@@@8"
// class hkpPhysicsSystem::`RTTI Type Descriptor'; // "??_R0?AVhkpPhysicsSystem@@@8"
// class hkTypeInfo const hkpPhysicsSystemWithContactsTypeInfo; // "?hkpPhysicsSystemWithContactsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpPhysicsSystemWithContactsClass; // "?hkpPhysicsSystemWithContactsClass@@3VhkClass@@B"

// public: static class hkClass const & hkpPhysicsSystemWithContacts::staticClass(void);
// void finishLoadedObjecthkpPhysicsSystemWithContacts(void *, int);
// void cleanupLoadedObjecthkpPhysicsSystemWithContacts(void *);
// void const * getVtablehkpPhysicsSystemWithContacts(void);
// public: static void * hkpPhysicsSystemWithContacts::operator new(unsigned int, void *);
// public: hkpPhysicsSystemWithContacts::hkpPhysicsSystemWithContacts(class hkFinishLoadedObjectFlag);
// public: hkpPhysicsSystem::hkpPhysicsSystem(class hkFinishLoadedObjectFlag);
// public: virtual class hkBool hkpPhysicsSystem::hasContacts(void);
// merged_83F15998;
// public: static void hkpPhysicsSystem::operator delete(void *);
// public: virtual class hkBool hkpPhysicsSystemWithContacts::hasContacts(void);
// merged_83F15A70;
// public: static void hkpPhysicsSystemWithContacts::operator delete(void *);
// public: hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator>::hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<class hkpConstraintInstance *, struct hkContainerHeapAllocator>::hkArray<class hkpConstraintInstance *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<class hkpAction *, struct hkContainerHeapAllocator>::hkArray<class hkpAction *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<class hkpPhantom *, struct hkContainerHeapAllocator>::hkArray<class hkpPhantom *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkpSerializedAgentNnEntry *, struct hkContainerHeapAllocator>::hkArray<struct hkpSerializedAgentNnEntry *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpRigidBody *>::hkArrayBase<class hkpRigidBody *>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpConstraintInstance *>::hkArrayBase<class hkpConstraintInstance *>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpAction *>::hkArrayBase<class hkpAction *>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpPhantom *>::hkArrayBase<class hkpPhantom *>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkpSerializedAgentNnEntry *>::hkArrayBase<struct hkpSerializedAgentNnEntry *>(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpPhysicsSystemWithContacts::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPhysicsSystemWithContacts@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpPhysicsSystemWithContacts(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPhysicsSystemWithContacts@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPhysicsSystemWithContacts(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPhysicsSystemWithContacts@@YAXPAX@Z");
//};

//void const * getVtablehkpPhysicsSystemWithContacts(void)
//{
//    mangled_ppc("?getVtablehkpPhysicsSystemWithContacts@@YAPBXXZ");
//};

//public: static void * hkpPhysicsSystemWithContacts::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpPhysicsSystemWithContacts@@SAPAXIPAX@Z");
//};

//public: hkpPhysicsSystemWithContacts::hkpPhysicsSystemWithContacts(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpPhysicsSystemWithContacts@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpPhysicsSystem::hkpPhysicsSystem(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpPhysicsSystem@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual class hkBool hkpPhysicsSystem::hasContacts(void)
//{
//    mangled_ppc("?hasContacts@hkpPhysicsSystem@@UAA?AVhkBool@@XZ");
//};

//merged_83F15998
//{
//    mangled_ppc("merged_83F15998");
//};

//public: static void hkpPhysicsSystem::operator delete(void *)
//{
//    mangled_ppc("??3hkpPhysicsSystem@@SAXPAX@Z");
//};

//public: virtual class hkBool hkpPhysicsSystemWithContacts::hasContacts(void)
//{
//    mangled_ppc("?hasContacts@hkpPhysicsSystemWithContacts@@UAA?AVhkBool@@XZ");
//};

//merged_83F15A70
//{
//    mangled_ppc("merged_83F15A70");
//};

//public: static void hkpPhysicsSystemWithContacts::operator delete(void *)
//{
//    mangled_ppc("??3hkpPhysicsSystemWithContacts@@SAXPAX@Z");
//};

//public: hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator>::hkArray<class hkpRigidBody *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpRigidBody@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<class hkpConstraintInstance *, struct hkContainerHeapAllocator>::hkArray<class hkpConstraintInstance *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpConstraintInstance@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<class hkpAction *, struct hkContainerHeapAllocator>::hkArray<class hkpAction *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpAction@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<class hkpPhantom *, struct hkContainerHeapAllocator>::hkArray<class hkpPhantom *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpPhantom@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkpSerializedAgentNnEntry *, struct hkContainerHeapAllocator>::hkArray<struct hkpSerializedAgentNnEntry *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAUhkpSerializedAgentNnEntry@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpRigidBody *>::hkArrayBase<class hkpRigidBody *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpRigidBody@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpConstraintInstance *>::hkArrayBase<class hkpConstraintInstance *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpConstraintInstance@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpAction *>::hkArrayBase<class hkpAction *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpAction@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpPhantom *>::hkArrayBase<class hkpPhantom *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpPhantom@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkpSerializedAgentNnEntry *>::hkArrayBase<struct hkpSerializedAgentNnEntry *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUhkpSerializedAgentNnEntry@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

