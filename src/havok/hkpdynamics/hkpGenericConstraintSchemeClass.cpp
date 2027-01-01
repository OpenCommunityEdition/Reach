/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkGeometryClass.h" // hkIsPodType<hkVector4>
#include "havok\hkpdynamics\hkpGenericConstraintSchemeClass.h"

#undef HK_SOURCE_ROOT

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpGenericConstraintDataSchemeConstraintInfoClass_Members[] =
{
    { "maxSizeOfSchema", 0, 0, 7, 0, 0, 0, offsetof(hkpGenericConstraintDataScheme::ConstraintInfo, m_maxSizeOfSchema), 0 },
    { "sizeOfSchemas", 0, 0, 7, 0, 0, 0, offsetof(hkpGenericConstraintDataScheme::ConstraintInfo, m_sizeOfSchemas), 0 },
    { "numSolverResults", 0, 0, 7, 0, 0, 0, offsetof(hkpGenericConstraintDataScheme::ConstraintInfo, m_numSolverResults), 0 },
    { "numSolverElemTemps", 0, 0, 7, 0, 0, 0, offsetof(hkpGenericConstraintDataScheme::ConstraintInfo, m_numSolverElemTemps), 0 }
};

hkClass const hkpGenericConstraintDataSchemeConstraintInfoClass(
    "hkpGenericConstraintDataSchemeConstraintInfo", 0, sizeof(hkpGenericConstraintDataScheme::ConstraintInfo), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpGenericConstraintDataSchemeConstraintInfoClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpGenericConstraintDataScheme::ConstraintInfo::staticClass()
{
    return hkpGenericConstraintDataSchemeConstraintInfoClass;
}

void cleanupLoadedObjecthkpGenericConstraintDataSchemeConstraintInfo(void * object)
{
    static_cast<hkpGenericConstraintDataScheme::ConstraintInfo *>(object)->~ConstraintInfo();
}

hkTypeInfo const hkpGenericConstraintDataSchemeConstraintInfoTypeInfo("hkpGenericConstraintDataSchemeConstraintInfo", 0, cleanupLoadedObjecthkpGenericConstraintDataSchemeConstraintInfo, 0);

static hkInternalClassMember const hkpGenericConstraintDataSchemeClass_Members[] =
{
    { "info", &hkpGenericConstraintDataSchemeConstraintInfoClass, 0, 25, 0, 0, 1024, offsetof(hkpGenericConstraintDataScheme, m_info), 0 },
    { "data", 0, 0, 22, 12, 0, 0, offsetof(hkpGenericConstraintDataScheme, m_data), 0 },
    { "commands", 0, 0, 22, 7, 0, 0, offsetof(hkpGenericConstraintDataScheme, m_commands), 0 },
    { "modifiers", 0, 0, 22, 20, 0, 1024, offsetof(hkpGenericConstraintDataScheme, m_modifiers), 0 },
    { "motors", &hkpConstraintMotorClass, 0, 22, 20, 0, 0, offsetof(hkpGenericConstraintDataScheme, m_motors), 0 }
};

hkClass const hkpGenericConstraintDataSchemeClass(
    "hkpGenericConstraintDataScheme", 0, sizeof(hkpGenericConstraintDataScheme), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpGenericConstraintDataSchemeClass_Members), 5,
    0, 0, 0, 0);

hkClass const & hkpGenericConstraintDataScheme::staticClass()
{
    return hkpGenericConstraintDataSchemeClass;
}

void finishLoadedObjecthkpGenericConstraintDataScheme(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpGenericConstraintDataScheme(flag);
}

void cleanupLoadedObjecthkpGenericConstraintDataScheme(void * object)
{
    static_cast<hkpGenericConstraintDataScheme *>(object)->~hkpGenericConstraintDataScheme();
}

hkTypeInfo const hkpGenericConstraintDataSchemeTypeInfo("hkpGenericConstraintDataScheme", finishLoadedObjecthkpGenericConstraintDataScheme, cleanupLoadedObjecthkpGenericConstraintDataScheme, 0);

/* ---------- reverse engineering */

// class hkClass const hkpGenericConstraintDataSchemeConstraintInfoClass; // "?hkpGenericConstraintDataSchemeConstraintInfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkpGenericConstraintDataSchemeConstraintInfoTypeInfo; // "?hkpGenericConstraintDataSchemeConstraintInfoTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpGenericConstraintDataSchemeClass; // "?hkpGenericConstraintDataSchemeClass@@3VhkClass@@B"
// class hkTypeInfo const hkpGenericConstraintDataSchemeTypeInfo; // "?hkpGenericConstraintDataSchemeTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpGenericConstraintDataScheme::ConstraintInfo::staticClass(void);
// public: static class hkClass const & hkpGenericConstraintDataScheme::staticClass(void);
// void cleanupLoadedObjecthkpGenericConstraintDataSchemeConstraintInfo(void *);
// void finishLoadedObjecthkpGenericConstraintDataScheme(void *, int);
// void cleanupLoadedObjecthkpGenericConstraintDataScheme(void *);
// public: static void * hkpGenericConstraintDataScheme::operator new(unsigned int, void *);
// public: void * hkpGenericConstraintDataScheme::`scalar deleting destructor'(unsigned int);
// public: static void hkpGenericConstraintDataScheme::operator delete(void *);
// public: hkpGenericConstraintDataScheme::~hkpGenericConstraintDataScheme(void);
// public: hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>::~hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkpConstraintModifier *>::~hkArrayBase<class hkpConstraintModifier *>(void);
// public: void hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkpConstraintModifier *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<class hkpConstraintModifier *>::getCapacity(void) const;
// public: void hkArrayBase<class hkpConstraintModifier *>::clear(void);
// public: static void hkArrayUtil::destruct<class hkpConstraintModifier *>(class hkpConstraintModifier **, int, struct hkTraitBool<1>);

//public: static class hkClass const & hkpGenericConstraintDataScheme::ConstraintInfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@ConstraintInfo@hkpGenericConstraintDataScheme@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpGenericConstraintDataScheme::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpGenericConstraintDataScheme@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpGenericConstraintDataSchemeConstraintInfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpGenericConstraintDataSchemeConstraintInfo@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpGenericConstraintDataScheme(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpGenericConstraintDataScheme@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpGenericConstraintDataScheme(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpGenericConstraintDataScheme@@YAXPAX@Z");
//};

//public: static void * hkpGenericConstraintDataScheme::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpGenericConstraintDataScheme@@SAPAXIPAX@Z");
//};

//public: void * hkpGenericConstraintDataScheme::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GhkpGenericConstraintDataScheme@@QAAPAXI@Z");
//};

//public: static void hkpGenericConstraintDataScheme::operator delete(void *)
//{
//    mangled_ppc("??3hkpGenericConstraintDataScheme@@SAXPAX@Z");
//};

//public: hkpGenericConstraintDataScheme::~hkpGenericConstraintDataScheme(void)
//{
//    mangled_ppc("??1hkpGenericConstraintDataScheme@@QAA@XZ");
//};

//public: hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>::~hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAVhkpConstraintModifier@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkpConstraintModifier *>::~hkArrayBase<class hkpConstraintModifier *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAVhkpConstraintModifier@@@@QAA@XZ");
//};

//public: void hkArray<class hkpConstraintModifier *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAVhkpConstraintModifier@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkpConstraintModifier *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAVhkpConstraintModifier@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<class hkpConstraintModifier *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAVhkpConstraintModifier@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkpConstraintModifier *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAVhkpConstraintModifier@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<class hkpConstraintModifier *>(class hkpConstraintModifier **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAVhkpConstraintModifier@@@hkArrayUtil@@SAXPAPAVhkpConstraintModifier@@HU?$hkTraitBool@$00@@@Z");
//};

