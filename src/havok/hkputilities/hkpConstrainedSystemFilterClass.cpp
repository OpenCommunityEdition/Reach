/* ---------- headers */

#include "havok\hkputilities\hkpConstrainedSystemFilterClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

hkInternalClassMember const hkpConstrainedSystemFilter::Members[] =
{
    { "otherFilter", &hkpCollisionFilterClass, 0, 20, 25, 0, 0, offsetof(hkpConstrainedSystemFilter, m_otherFilter), 0 }
};

hkClass const hkpConstrainedSystemFilterClass(
    "hkpConstrainedSystemFilter", &hkpCollisionFilterClass, sizeof(hkpConstrainedSystemFilter), 0, 1, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpConstrainedSystemFilter::Members), 1,
    0, 0, 0, 0);

hkClass const & hkpConstrainedSystemFilter::staticClass()
{
    return hkpConstrainedSystemFilterClass;
}

void finishLoadedObjecthkpConstrainedSystemFilter(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConstrainedSystemFilter(flag);
}

void cleanupLoadedObjecthkpConstrainedSystemFilter(void * object)
{
    static_cast<hkpConstrainedSystemFilter *>(object)->~hkpConstrainedSystemFilter();
}

void const * getVtablehkpConstrainedSystemFilter()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpConstrainedSystemFilter)];
    } storage;
    new (storage.bytes) hkpConstrainedSystemFilter(flag);
    return storage.vtable;
}

hkTypeInfo const hkpConstrainedSystemFilterTypeInfo("hkpConstrainedSystemFilter", finishLoadedObjecthkpConstrainedSystemFilter, cleanupLoadedObjecthkpConstrainedSystemFilter, getVtablehkpConstrainedSystemFilter());

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpConstrainedSystemFilter::Members; // "?Members@hkpConstrainedSystemFilter@@2QBUhkInternalClassMember@@B"
// const hkpConstrainedSystemFilter::`vftable'{for `hkpRayCollidableFilter'}; // "??_7hkpConstrainedSystemFilter@@6BhkpRayCollidableFilter@@@"
// const hkpConstrainedSystemFilter::`vftable'{for `hkpRayShapeCollectionFilter'}; // "??_7hkpConstrainedSystemFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpConstrainedSystemFilter::`vftable'{for `hkpShapeCollectionFilter'}; // "??_7hkpConstrainedSystemFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpConstrainedSystemFilter::`vftable'{for `hkpCollidableCollidableFilter'}; // "??_7hkpConstrainedSystemFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpConstrainedSystemFilter::`vftable'{for `hkReferencedObject'}; // "??_7hkpConstrainedSystemFilter@@6BhkReferencedObject@@@"
// const hkpConstrainedSystemFilter::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpConstrainedSystemFilter@@6BhkReferencedObject@@@"
// hkpConstrainedSystemFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConstrainedSystemFilter@@8"
// hkpConstrainedSystemFilter::`RTTI Base Class Array'; // "??_R2hkpConstrainedSystemFilter@@8"
// hkpConstrainedSystemFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConstrainedSystemFilter@@8"
// hkpConstraintListener::`RTTI Base Class Descriptor at (48, -1, 0, 64)'; // "??_R1DA@?0A@EA@hkpConstraintListener@@8"
// hkpConstraintListener::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConstraintListener@@8"
// hkpConstraintListener::`RTTI Base Class Array'; // "??_R2hkpConstraintListener@@8"
// hkpConstraintListener::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConstraintListener@@8"
// const hkpConstrainedSystemFilter::`RTTI Complete Object Locator'{for `hkpCollidableCollidableFilter'}; // "??_R4hkpConstrainedSystemFilter@@6BhkpCollidableCollidableFilter@@@"
// const hkpConstrainedSystemFilter::`RTTI Complete Object Locator'{for `hkpShapeCollectionFilter'}; // "??_R4hkpConstrainedSystemFilter@@6BhkpShapeCollectionFilter@@@"
// const hkpConstrainedSystemFilter::`RTTI Complete Object Locator'{for `hkpRayShapeCollectionFilter'}; // "??_R4hkpConstrainedSystemFilter@@6BhkpRayShapeCollectionFilter@@@"
// const hkpConstrainedSystemFilter::`RTTI Complete Object Locator'{for `hkpRayCollidableFilter'}; // "??_R4hkpConstrainedSystemFilter@@6BhkpRayCollidableFilter@@@"
// const hkpConstrainedSystemFilter::`RTTI Complete Object Locator'; // "??_R4hkpConstrainedSystemFilter@@6B@"
// const hkpConstraintListener::`RTTI Complete Object Locator'; // "??_R4hkpConstraintListener@@6B@"
// class hkpConstrainedSystemFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpConstrainedSystemFilter@@@8"
// class hkpConstraintListener::`RTTI Type Descriptor'; // "??_R0?AVhkpConstraintListener@@@8"
// class hkTypeInfo const hkpConstrainedSystemFilterTypeInfo; // "?hkpConstrainedSystemFilterTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpConstrainedSystemFilterClass; // "?hkpConstrainedSystemFilterClass@@3VhkClass@@B"

// public: static class hkClass const & hkpConstrainedSystemFilter::staticClass(void);
// void finishLoadedObjecthkpConstrainedSystemFilter(void *, int);
// void cleanupLoadedObjecthkpConstrainedSystemFilter(void *);
// void const * getVtablehkpConstrainedSystemFilter(void);
// public: hkpConstrainedSystemFilter::hkpConstrainedSystemFilter(class hkFinishLoadedObjectFlag);
// public: virtual void hkpConstraintListener::constraintDeletedCallback(class hkpConstraintInstance *);
// public: virtual void hkpConstraintListener::constraintBreakingCallback(struct hkpConstraintBrokenEvent const &);
// public: virtual void hkpConstraintListener::constraintRepairedCallback(struct hkpConstraintRepairedEvent const &);
// public: virtual class hkClass const * hkpConstrainedSystemFilter::getClassType(void) const;
// merged_83F18420;
// public: hkpConstraintListener::hkpConstraintListener(void);
// public: virtual void hkpConstraintListener::constraintAddedCallback(class hkpConstraintInstance *);
// public: virtual void hkpConstraintListener::constraintRemovedCallback(class hkpConstraintInstance *);
// merged_83F184A8;
// public: virtual hkpConstraintListener::~hkpConstraintListener(void);
// [thunk]: public: virtual void * hkpConstrainedSystemFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpConstrainedSystemFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpConstrainedSystemFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpConstrainedSystemFilter::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpConstrainedSystemFilter::`vector deleting destructor'(unsigned int);

//public: static class hkClass const & hkpConstrainedSystemFilter::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpConstrainedSystemFilter@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpConstrainedSystemFilter(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpConstrainedSystemFilter@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpConstrainedSystemFilter(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConstrainedSystemFilter@@YAXPAX@Z");
//};

//void const * getVtablehkpConstrainedSystemFilter(void)
//{
//    mangled_ppc("?getVtablehkpConstrainedSystemFilter@@YAPBXXZ");
//};

//public: hkpConstrainedSystemFilter::hkpConstrainedSystemFilter(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpConstrainedSystemFilter@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual void hkpConstraintListener::constraintDeletedCallback(class hkpConstraintInstance *)
//{
//    mangled_ppc("?constraintDeletedCallback@hkpConstraintListener@@UAAXPAVhkpConstraintInstance@@@Z");
//};

//public: virtual void hkpConstraintListener::constraintBreakingCallback(struct hkpConstraintBrokenEvent const &)
//{
//    mangled_ppc("?constraintBreakingCallback@hkpConstraintListener@@UAAXABUhkpConstraintBrokenEvent@@@Z");
//};

//public: virtual void hkpConstraintListener::constraintRepairedCallback(struct hkpConstraintRepairedEvent const &)
//{
//    mangled_ppc("?constraintRepairedCallback@hkpConstraintListener@@UAAXABUhkpConstraintRepairedEvent@@@Z");
//};

//public: virtual class hkClass const * hkpConstrainedSystemFilter::getClassType(void) const
//{
//    mangled_ppc("?getClassType@hkpConstrainedSystemFilter@@UBAPBVhkClass@@XZ");
//};

//merged_83F18420
//{
//    mangled_ppc("merged_83F18420");
//};

//public: hkpConstraintListener::hkpConstraintListener(void)
//{
//    mangled_ppc("??0hkpConstraintListener@@QAA@XZ");
//};

//public: virtual void hkpConstraintListener::constraintAddedCallback(class hkpConstraintInstance *)
//{
//    mangled_ppc("?constraintAddedCallback@hkpConstraintListener@@UAAXPAVhkpConstraintInstance@@@Z");
//};

//public: virtual void hkpConstraintListener::constraintRemovedCallback(class hkpConstraintInstance *)
//{
//    mangled_ppc("?constraintRemovedCallback@hkpConstraintListener@@UAAXPAVhkpConstraintInstance@@@Z");
//};

//merged_83F184A8
//{
//    mangled_ppc("merged_83F184A8");
//};

//public: virtual hkpConstraintListener::~hkpConstraintListener(void)
//{
//    mangled_ppc("??1hkpConstraintListener@@UAA@XZ");
//};

//[thunk]: public: virtual void * hkpConstrainedSystemFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConstrainedSystemFilter@@W7AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpConstrainedSystemFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConstrainedSystemFilter@@WM@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpConstrainedSystemFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConstrainedSystemFilter@@WBA@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpConstrainedSystemFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConstrainedSystemFilter@@WDA@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpConstrainedSystemFilter::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpConstrainedSystemFilter@@WBE@AAPAXI@Z");
//};

