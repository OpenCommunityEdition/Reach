/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkputilities\hkpMouseSpringActionClass.h"

#undef HK_SOURCE_ROOT

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpMouseSpringActionClass_Members[] =
{
    { "positionInRbLocal", 0, 0, 12, 0, 0, 0, offsetof(hkpMouseSpringAction, m_positionInRbLocal), 0 },
    { "mousePositionInWorld", 0, 0, 12, 0, 0, 0, offsetof(hkpMouseSpringAction, m_mousePositionInWorld), 0 },
    { "springDamping", 0, 0, 11, 0, 0, 0, offsetof(hkpMouseSpringAction, m_springDamping), 0 },
    { "springElasticity", 0, 0, 11, 0, 0, 0, offsetof(hkpMouseSpringAction, m_springElasticity), 0 },
    { "maxRelativeForce", 0, 0, 11, 0, 0, 0, offsetof(hkpMouseSpringAction, m_maxRelativeForce), 0 },
    { "objectDamping", 0, 0, 11, 0, 0, 0, offsetof(hkpMouseSpringAction, m_objectDamping), 0 },
    { "shapeKey", 0, 0, 8, 0, 0, 0, offsetof(hkpMouseSpringAction, m_shapeKey), 0 },
    { "applyCallbacks", 0, 0, 22, 0, 0, 1024, offsetof(hkpMouseSpringAction, m_applyCallbacks), 0 }
};

hkClass const hkpMouseSpringActionClass(
    "hkpMouseSpringAction", &hkpUnaryActionClass, sizeof(hkpMouseSpringAction), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMouseSpringActionClass_Members), 8,
    0, 0, 0, 0);

hkClass const & hkpMouseSpringAction::staticClass()
{
    return hkpMouseSpringActionClass;
}

void finishLoadedObjecthkpMouseSpringAction(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMouseSpringAction(flag);
}

void cleanupLoadedObjecthkpMouseSpringAction(void * object)
{
    static_cast<hkpMouseSpringAction *>(object)->~hkpMouseSpringAction();
}

void const * getVtablehkpMouseSpringAction()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpMouseSpringAction)];
    } storage;
    new (storage.bytes) hkpMouseSpringAction(flag);
    return storage.vtable;
}

hkTypeInfo const hkpMouseSpringActionTypeInfo("hkpMouseSpringAction", finishLoadedObjecthkpMouseSpringAction, cleanupLoadedObjecthkpMouseSpringAction, getVtablehkpMouseSpringAction());

/* ---------- reverse engineering */

// const hkpMouseSpringAction::`RTTI Complete Object Locator'; // "??_R4hkpMouseSpringAction@@6B@"
// hkpMouseSpringAction::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMouseSpringAction@@8"
// hkpMouseSpringAction::`RTTI Base Class Array'; // "??_R2hkpMouseSpringAction@@8"
// hkpMouseSpringAction::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMouseSpringAction@@8"
// class hkpMouseSpringAction::`RTTI Type Descriptor'; // "??_R0?AVhkpMouseSpringAction@@@8"
// class hkClass const hkpMouseSpringActionClass; // "?hkpMouseSpringActionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpMouseSpringActionTypeInfo; // "?hkpMouseSpringActionTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpMouseSpringAction::staticClass(void);
// void finishLoadedObjecthkpMouseSpringAction(void *, int);
// void cleanupLoadedObjecthkpMouseSpringAction(void *);
// void const * getVtablehkpMouseSpringAction(void);
// public: hkpMouseSpringAction::hkpMouseSpringAction(class hkFinishLoadedObjectFlag);
// merged_83F16070;
// public: virtual hkpMouseSpringAction::~hkpMouseSpringAction(void);
// public: hkArray<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), struct hkContainerHeapAllocator>::hkArray<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>::hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>(void);
// public: hkArray<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), struct hkContainerHeapAllocator>::~hkArray<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>::~hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>(void);
// public: void hkArray<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>::getCapacity(void) const;
// public: void hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>::clear(void);
// public: static void hkArrayUtil::destruct<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>(void (**)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), int, struct hkTraitBool<1>);

//public: static class hkClass const & hkpMouseSpringAction::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpMouseSpringAction@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpMouseSpringAction(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpMouseSpringAction@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpMouseSpringAction(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpMouseSpringAction@@YAXPAX@Z");
//};

//void const * getVtablehkpMouseSpringAction(void)
//{
//    mangled_ppc("?getVtablehkpMouseSpringAction@@YAPBXXZ");
//};

//public: hkpMouseSpringAction::hkpMouseSpringAction(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpMouseSpringAction@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F16070
//{
//    mangled_ppc("merged_83F16070");
//};

//public: virtual hkpMouseSpringAction::~hkpMouseSpringAction(void)
//{
//    mangled_ppc("??1hkpMouseSpringAction@@UAA@XZ");
//};

//public: hkArray<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), struct hkContainerHeapAllocator>::hkArray<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@P6AXPAVhkpMouseSpringAction@@ABVhkStepInfo@@ABVhkVector4@@@ZUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>::hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@P6AXPAVhkpMouseSpringAction@@ABVhkStepInfo@@ABVhkVector4@@@Z@@QAA@XZ");
//};

//public: hkArray<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), struct hkContainerHeapAllocator>::~hkArray<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@P6AXPAVhkpMouseSpringAction@@ABVhkStepInfo@@ABVhkVector4@@@ZUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>::~hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@P6AXPAVhkpMouseSpringAction@@ABVhkStepInfo@@ABVhkVector4@@@Z@@QAA@XZ");
//};

//public: void hkArray<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@P6AXPAVhkpMouseSpringAction@@ABVhkStepInfo@@ABVhkVector4@@@ZUhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@P6AXPAVhkpMouseSpringAction@@ABVhkStepInfo@@ABVhkVector4@@@Z@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@P6AXPAVhkpMouseSpringAction@@ABVhkStepInfo@@ABVhkVector4@@@Z@@QBAHXZ");
//};

//public: void hkArrayBase<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@P6AXPAVhkpMouseSpringAction@@ABVhkStepInfo@@ABVhkVector4@@@Z@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<void (*)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &)>(void (**)(class hkpMouseSpringAction *, class hkStepInfo const &, class hkVector4const &), int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@P6AXPAVhkpMouseSpringAction@@ABVhkStepInfo@@ABVhkVector4@@@Z@hkArrayUtil@@SAXPAP6AXPAVhkpMouseSpringAction@@ABVhkStepInfo@@ABVhkVector4@@@ZHU?$hkTraitBool@$00@@@Z");
//};

