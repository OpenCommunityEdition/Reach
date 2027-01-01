/* ---------- headers */

#include "havok\hkpdynamics\hkpAabbPhantomClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

hkInternalClassMember const hkpAabbPhantom::Members[] =
{
    { "aabb", &hkAabbClass, 0, 25, 0, 0, 0, offsetof(hkpAabbPhantom, m_aabb), 0 },
    { "overlappingCollidables", 0, 0, 22, 20, 0, 1024, offsetof(hkpAabbPhantom, m_overlappingCollidables), 0 },
    { "orderDirty", 0, 0, 1, 0, 0, 1024, offsetof(hkpAabbPhantom, m_orderDirty), 0 }
};

hkClass const hkpAabbPhantomClass(
    "hkpAabbPhantom", &hkpPhantomClass, sizeof(hkpAabbPhantom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpAabbPhantom::Members), 3,
    0, 0, 0, 0);

hkClass const & hkpAabbPhantom::staticClass()
{
    return hkpAabbPhantomClass;
}

void finishLoadedObjecthkpAabbPhantom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpAabbPhantom(flag);
}

void cleanupLoadedObjecthkpAabbPhantom(void * object)
{
    static_cast<hkpAabbPhantom *>(object)->~hkpAabbPhantom();
}

void const * getVtablehkpAabbPhantom()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpAabbPhantom)];
    } storage;
    new (storage.bytes) hkpAabbPhantom(flag);
    return storage.vtable;
}

hkTypeInfo const hkpAabbPhantomTypeInfo("hkpAabbPhantom", finishLoadedObjecthkpAabbPhantom, cleanupLoadedObjecthkpAabbPhantom, getVtablehkpAabbPhantom());

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpAabbPhantom::Members; // "?Members@hkpAabbPhantom@@2QBUhkInternalClassMember@@B"
// const hkpAabbPhantom::`RTTI Complete Object Locator'; // "??_R4hkpAabbPhantom@@6B@"
// hkpAabbPhantom::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpAabbPhantom@@8"
// hkpAabbPhantom::`RTTI Base Class Array'; // "??_R2hkpAabbPhantom@@8"
// hkpAabbPhantom::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpAabbPhantom@@8"
// class hkpAabbPhantom::`RTTI Type Descriptor'; // "??_R0?AVhkpAabbPhantom@@@8"
// class hkClass const hkpAabbPhantomClass; // "?hkpAabbPhantomClass@@3VhkClass@@B"
// class hkTypeInfo const hkpAabbPhantomTypeInfo; // "?hkpAabbPhantomTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpAabbPhantom::staticClass(void);
// void finishLoadedObjecthkpAabbPhantom(void *, int);
// void cleanupLoadedObjecthkpAabbPhantom(void *);
// void const * getVtablehkpAabbPhantom(void);
// public: hkpAabbPhantom::hkpAabbPhantom(class hkFinishLoadedObjectFlag);
// protected: virtual class hkMotionState * hkpAabbPhantom::getMotionState(void);
// merged_84013268;
// private: void hkpAabbPhantom::ensureSpuAlignment(void);
// public: hkArray<class hkpCollidable *, struct hkContainerHeapAllocator>::hkArray<class hkpCollidable *, struct hkContainerHeapAllocator>(void);
// public: void hkArray<class hkpCollidable *, struct hkContainerHeapAllocator>::reserveExactly(int);
// public: hkArrayBase<class hkpCollidable *>::hkArrayBase<class hkpCollidable *>(void);
// public: int hkArrayBase<class hkpCollidable *>::getCapacity(void) const;
// public: void hkArrayBase<class hkpCollidable *>::_reserveExactly(class hkMemoryAllocator &, int);
// public: class hkpCollidable ** hkArrayBase<class hkpCollidable *>::begin(void);

//public: static class hkClass const & hkpAabbPhantom::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpAabbPhantom@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpAabbPhantom(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpAabbPhantom@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpAabbPhantom(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpAabbPhantom@@YAXPAX@Z");
//};

//void const * getVtablehkpAabbPhantom(void)
//{
//    mangled_ppc("?getVtablehkpAabbPhantom@@YAPBXXZ");
//};

//public: hkpAabbPhantom::hkpAabbPhantom(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpAabbPhantom@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//protected: virtual class hkMotionState * hkpAabbPhantom::getMotionState(void)
//{
//    mangled_ppc("?getMotionState@hkpAabbPhantom@@MAAPAVhkMotionState@@XZ");
//};

//merged_84013268
//{
//    mangled_ppc("merged_84013268");
//};

//private: void hkpAabbPhantom::ensureSpuAlignment(void)
//{
//    mangled_ppc("?ensureSpuAlignment@hkpAabbPhantom@@AAAXXZ");
//};

//public: hkArray<class hkpCollidable *, struct hkContainerHeapAllocator>::hkArray<class hkpCollidable *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpCollidable@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<class hkpCollidable *, struct hkContainerHeapAllocator>::reserveExactly(int)
//{
//    mangled_ppc("?reserveExactly@?$hkArray@PAVhkpCollidable@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkArrayBase<class hkpCollidable *>::hkArrayBase<class hkpCollidable *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpCollidable@@@@QAA@XZ");
//};

//public: int hkArrayBase<class hkpCollidable *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAVhkpCollidable@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkpCollidable *>::_reserveExactly(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserveExactly@?$hkArrayBase@PAVhkpCollidable@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: class hkpCollidable ** hkArrayBase<class hkpCollidable *>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@PAVhkpCollidable@@@@QAAPAPAVhkpCollidable@@XZ");
//};

