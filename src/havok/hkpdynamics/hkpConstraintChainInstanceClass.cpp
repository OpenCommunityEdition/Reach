/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintChainInstanceClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpConstraintChainInstanceClass_Members[] =
{
    { "chainedEntities", &hkpEntityClass, 0, 22, 20, 0, 0, offsetof(hkpConstraintChainInstance, m_chainedEntities), 0 },
    { "action", &hkpConstraintChainInstanceActionClass, 0, 20, 25, 0, 0, offsetof(hkpConstraintChainInstance, m_action), 0 }
};

hkClass const hkpConstraintChainInstanceClass(
    "hkpConstraintChainInstance", &hkpConstraintInstanceClass, sizeof(hkpConstraintChainInstance), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpConstraintChainInstanceClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpConstraintChainInstance::staticClass()
{
    return hkpConstraintChainInstanceClass;
}

void finishLoadedObjecthkpConstraintChainInstance(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConstraintChainInstance(flag);
}

void cleanupLoadedObjecthkpConstraintChainInstance(void * object)
{
    static_cast<hkpConstraintChainInstance *>(object)->~hkpConstraintChainInstance();
}

void const * getVtablehkpConstraintChainInstance()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpConstraintChainInstance)];
    } storage;
    new (storage.bytes) hkpConstraintChainInstance(flag);
    return storage.vtable;
}

hkTypeInfo const hkpConstraintChainInstanceTypeInfo("hkpConstraintChainInstance", finishLoadedObjecthkpConstraintChainInstance, cleanupLoadedObjecthkpConstraintChainInstance, getVtablehkpConstraintChainInstance());

/* ---------- reverse engineering */

// const hkpConstraintChainInstance::`RTTI Complete Object Locator'; // "??_R4hkpConstraintChainInstance@@6B@"
// hkpConstraintChainInstance::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConstraintChainInstance@@8"
// hkpConstraintChainInstance::`RTTI Base Class Array'; // "??_R2hkpConstraintChainInstance@@8"
// hkpConstraintChainInstance::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConstraintChainInstance@@8"
// class hkpConstraintChainInstance::`RTTI Type Descriptor'; // "??_R0?AVhkpConstraintChainInstance@@@8"
// class hkClass const hkpConstraintChainInstanceClass; // "?hkpConstraintChainInstanceClass@@3VhkClass@@B"
// class hkTypeInfo const hkpConstraintChainInstanceTypeInfo; // "?hkpConstraintChainInstanceTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpConstraintChainInstance::staticClass(void);
// void finishLoadedObjecthkpConstraintChainInstance(void *, int);
// void cleanupLoadedObjecthkpConstraintChainInstance(void *);
// void const * getVtablehkpConstraintChainInstance(void);
// public: static void * hkpConstraintChainInstance::operator new(unsigned int, void *);
// public: hkpConstraintChainInstance::hkpConstraintChainInstance(class hkFinishLoadedObjectFlag);
// public: virtual enum hkpConstraintInstance::InstanceType hkpConstraintChainInstance::getType(void) const;
// merged_840127E8;
// public: static void hkpConstraintChainInstance::operator delete(void *);

//public: static class hkClass const & hkpConstraintChainInstance::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpConstraintChainInstance@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpConstraintChainInstance(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpConstraintChainInstance@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpConstraintChainInstance(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpConstraintChainInstance@@YAXPAX@Z");
//};

//void const * getVtablehkpConstraintChainInstance(void)
//{
//    mangled_ppc("?getVtablehkpConstraintChainInstance@@YAPBXXZ");
//};

//public: static void * hkpConstraintChainInstance::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpConstraintChainInstance@@SAPAXIPAX@Z");
//};

//public: hkpConstraintChainInstance::hkpConstraintChainInstance(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpConstraintChainInstance@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual enum hkpConstraintInstance::InstanceType hkpConstraintChainInstance::getType(void) const
//{
//    mangled_ppc("?getType@hkpConstraintChainInstance@@UBA?AW4InstanceType@hkpConstraintInstance@@XZ");
//};

//merged_840127E8
//{
//    mangled_ppc("merged_840127E8");
//};

//public: static void hkpConstraintChainInstance::operator delete(void *)
//{
//    mangled_ppc("??3hkpConstraintChainInstance@@SAXPAX@Z");
//};

