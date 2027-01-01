/* ---------- headers */

#include "havok\hkpdynamics\hkpGenericConstraintScheme.h"

#include "havok/hkbase/hkArrayInline.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpGenericConstraintDataScheme::hkpGenericConstraintDataScheme(hkFinishLoadedObjectFlag flag)
    : m_data(flag)
    , m_commands(flag)
    , m_modifiers(flag)
    , m_motors(flag)
{
    if (flag.m_finishing)
    {
        m_solverInfo.clear();
        m_solverInfo.addHeader();
        hkpConstraintConstructionKit::computeConstraintInfo(m_commands, m_solverInfo);
        m_solverInfo.m_maxSizeOfSchema = m_solverInfo.m_sizeOfSchemas;
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpGenericConstraintDataScheme::hkpGenericConstraintDataScheme(class hkFinishLoadedObjectFlag);
// public: hkArray<int, struct hkContainerHeapAllocator>::hkArray<int, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>::hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<class hkpConstraintMotor *, struct hkContainerHeapAllocator>::hkArray<class hkpConstraintMotor *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<int>::hkArrayBase<int>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpConstraintModifier *>::hkArrayBase<class hkpConstraintModifier *>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkpConstraintMotor *>::hkArrayBase<class hkpConstraintMotor *>(class hkFinishLoadedObjectFlag);

//public: hkpGenericConstraintDataScheme::hkpGenericConstraintDataScheme(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpGenericConstraintDataScheme@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<int, struct hkContainerHeapAllocator>::hkArray<int, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@HUhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>::hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpConstraintModifier@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<class hkpConstraintMotor *, struct hkContainerHeapAllocator>::hkArray<class hkpConstraintMotor *, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@PAVhkpConstraintMotor@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<int>::hkArrayBase<int>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@H@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpConstraintModifier *>::hkArrayBase<class hkpConstraintModifier *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpConstraintModifier@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkpConstraintMotor *>::hkArrayBase<class hkpConstraintMotor *>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkpConstraintMotor@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

