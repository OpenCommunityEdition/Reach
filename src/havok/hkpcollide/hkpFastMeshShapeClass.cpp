/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpFastMeshShapeClass.h"

#undef HK_SOURCE_ROOT
#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpMeshShape::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

hkClass const hkpFastMeshShapeClass(
    "hkpFastMeshShape", &hkpMeshShapeClass, sizeof(hkpFastMeshShape), 0, 0, 0, 0,
    0, 0,
    0, 0, 0, 0);

hkClass const & hkpFastMeshShape::staticClass()
{
    return hkpFastMeshShapeClass;
}

void finishLoadedObjecthkpFastMeshShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpFastMeshShape(flag);
}

void cleanupLoadedObjecthkpFastMeshShape(void * object)
{
    static_cast<hkpFastMeshShape *>(object)->~hkpFastMeshShape();
}

void const * getVtablehkpFastMeshShape()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpFastMeshShape)];
    } storage;
    new (storage.bytes) hkpFastMeshShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpFastMeshShapeTypeInfo(
    "hkpFastMeshShape", finishLoadedObjecthkpFastMeshShape, cleanupLoadedObjecthkpFastMeshShape, getVtablehkpFastMeshShape());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpFastMeshShape::`vftable'{for `hkpShapeContainer'}; // "??_7hkpFastMeshShape@@6BhkpShapeContainer@@@"
// const hkpFastMeshShape::`vftable'{for `hkpShape'}; // "??_7hkpFastMeshShape@@6BhkpShape@@@"
// const hkpFastMeshShape::`RTTI Complete Object Locator'{for `hkpShape'}; // "??_R4hkpFastMeshShape@@6BhkpShape@@@"
// hkpFastMeshShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpFastMeshShape@@8"
// hkpFastMeshShape::`RTTI Base Class Array'; // "??_R2hkpFastMeshShape@@8"
// hkpFastMeshShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpFastMeshShape@@8"
// hkpMeshShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMeshShape@@8"
// hkpMeshShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMeshShape@@8"
// hkpMeshShape::`RTTI Base Class Array'; // "??_R2hkpMeshShape@@8"
// const hkpFastMeshShape::`RTTI Complete Object Locator'{for `hkpShapeContainer'}; // "??_R4hkpFastMeshShape@@6BhkpShapeContainer@@@"
// class hkpFastMeshShape::`RTTI Type Descriptor'; // "??_R0?AVhkpFastMeshShape@@@8"
// class hkpMeshShape::`RTTI Type Descriptor'; // "??_R0?AVhkpMeshShape@@@8"
// class hkClass const hkpFastMeshShapeClass; // "?hkpFastMeshShapeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpFastMeshShapeTypeInfo; // "?hkpFastMeshShapeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpFastMeshShape::staticClass(void);
// void finishLoadedObjecthkpFastMeshShape(void *, int);
// void cleanupLoadedObjecthkpFastMeshShape(void *);
// void const * getVtablehkpFastMeshShape(void);
// public: hkpFastMeshShape::hkpFastMeshShape(class hkFinishLoadedObjectFlag);
// merged_83F776D8;
// public: static void hkpMeshShape::operator delete(void *);
// public: virtual hkpFastMeshShape::~hkpFastMeshShape(void);
// public: virtual hkpMeshShape::~hkpMeshShape(void);
// public: hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>::~hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArrayBase<struct hkpMeshShape::Subpart>::~hkArrayBase<struct hkpMeshShape::Subpart>(void);
// public: void hkArrayBase<struct hkpMeshShape::Subpart>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkpMeshShape::Subpart>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpMeshShape::Subpart>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpMeshShape::Subpart>(struct hkpMeshShape::Subpart *, int, struct hkTraitBool<0>);
// [thunk]: public: virtual void * hkpFastMeshShape::`vector deleting destructor'(unsigned int);

//public: static class hkClass const & hkpFastMeshShape::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpFastMeshShape@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpFastMeshShape(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpFastMeshShape@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpFastMeshShape(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpFastMeshShape@@YAXPAX@Z");
//};

//void const * getVtablehkpFastMeshShape(void)
//{
//    mangled_ppc("?getVtablehkpFastMeshShape@@YAPBXXZ");
//};

//public: hkpFastMeshShape::hkpFastMeshShape(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpFastMeshShape@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F776D8
//{
//    mangled_ppc("merged_83F776D8");
//};

//public: static void hkpMeshShape::operator delete(void *)
//{
//    mangled_ppc("??3hkpMeshShape@@SAXPAX@Z");
//};

//public: virtual hkpFastMeshShape::~hkpFastMeshShape(void)
//{
//    mangled_ppc("??1hkpFastMeshShape@@UAA@XZ");
//};

//public: virtual hkpMeshShape::~hkpMeshShape(void)
//{
//    mangled_ppc("??1hkpMeshShape@@UAA@XZ");
//};

//public: hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>::~hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@USubpart@hkpMeshShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpMeshShape::Subpart, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@USubpart@hkpMeshShape@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArrayBase<struct hkpMeshShape::Subpart>::~hkArrayBase<struct hkpMeshShape::Subpart>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@USubpart@hkpMeshShape@@@@QAA@XZ");
//};

//public: void hkArrayBase<struct hkpMeshShape::Subpart>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@USubpart@hkpMeshShape@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkpMeshShape::Subpart>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@USubpart@hkpMeshShape@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpMeshShape::Subpart>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@USubpart@hkpMeshShape@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpMeshShape::Subpart>(struct hkpMeshShape::Subpart *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@USubpart@hkpMeshShape@@@hkArrayUtil@@SAXPAUSubpart@hkpMeshShape@@HU?$hkTraitBool@$0A@@@@Z");
//};

//[thunk]: public: virtual void * hkpFastMeshShape::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpFastMeshShape@@WBA@AAPAXI@Z");
//};

