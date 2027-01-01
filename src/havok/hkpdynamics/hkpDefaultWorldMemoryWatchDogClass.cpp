/* ---------- headers */

#include "havok\hkpdynamics\hkpDefaultWorldMemoryWatchDogClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

hkInternalClassMember const hkpDefaultWorldMemoryWatchDog::Members[] =
{
    { "freeHeapMemoryRequested", 0, 0, 7, 0, 0, 0, offsetof(hkpDefaultWorldMemoryWatchDog, m_freeHeapMemoryRequested), 0 }
};

hkClass const hkpDefaultWorldMemoryWatchDogClass(
    "hkpDefaultWorldMemoryWatchDog", &hkWorldMemoryAvailableWatchDogClass, sizeof(hkpDefaultWorldMemoryWatchDog), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpDefaultWorldMemoryWatchDog::Members), 1,
    0, 0, 0, 1);

hkClass const & hkpDefaultWorldMemoryWatchDog::staticClass()
{
    return hkpDefaultWorldMemoryWatchDogClass;
}

void finishLoadedObjecthkpDefaultWorldMemoryWatchDog(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpDefaultWorldMemoryWatchDog(flag);
}

void cleanupLoadedObjecthkpDefaultWorldMemoryWatchDog(void * object)
{
    static_cast<hkpDefaultWorldMemoryWatchDog *>(object)->~hkpDefaultWorldMemoryWatchDog();
}

void const * getVtablehkpDefaultWorldMemoryWatchDog()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpDefaultWorldMemoryWatchDog)];
    } storage;
    new (storage.bytes) hkpDefaultWorldMemoryWatchDog(flag);
    return storage.vtable;
}

hkTypeInfo const hkpDefaultWorldMemoryWatchDogTypeInfo("hkpDefaultWorldMemoryWatchDog", finishLoadedObjecthkpDefaultWorldMemoryWatchDog, cleanupLoadedObjecthkpDefaultWorldMemoryWatchDog, getVtablehkpDefaultWorldMemoryWatchDog());

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpDefaultWorldMemoryWatchDog::Members; // "?Members@hkpDefaultWorldMemoryWatchDog@@2QBUhkInternalClassMember@@B"
// const hkpDefaultWorldMemoryWatchDog::`RTTI Complete Object Locator'; // "??_R4hkpDefaultWorldMemoryWatchDog@@6B@"
// hkpDefaultWorldMemoryWatchDog::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpDefaultWorldMemoryWatchDog@@8"
// hkpDefaultWorldMemoryWatchDog::`RTTI Base Class Array'; // "??_R2hkpDefaultWorldMemoryWatchDog@@8"
// hkpDefaultWorldMemoryWatchDog::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpDefaultWorldMemoryWatchDog@@8"
// hkWorldMemoryAvailableWatchDog::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkWorldMemoryAvailableWatchDog@@8"
// hkWorldMemoryAvailableWatchDog::`RTTI Class Hierarchy Descriptor'; // "??_R3hkWorldMemoryAvailableWatchDog@@8"
// hkWorldMemoryAvailableWatchDog::`RTTI Base Class Array'; // "??_R2hkWorldMemoryAvailableWatchDog@@8"
// const hkWorldMemoryAvailableWatchDog::`RTTI Complete Object Locator'; // "??_R4hkWorldMemoryAvailableWatchDog@@6B@"
// class hkpDefaultWorldMemoryWatchDog::`RTTI Type Descriptor'; // "??_R0?AVhkpDefaultWorldMemoryWatchDog@@@8"
// class hkWorldMemoryAvailableWatchDog::`RTTI Type Descriptor'; // "??_R0?AVhkWorldMemoryAvailableWatchDog@@@8"
// class hkClass const hkpDefaultWorldMemoryWatchDogClass; // "?hkpDefaultWorldMemoryWatchDogClass@@3VhkClass@@B"
// class hkTypeInfo const hkpDefaultWorldMemoryWatchDogTypeInfo; // "?hkpDefaultWorldMemoryWatchDogTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpDefaultWorldMemoryWatchDog::staticClass(void);
// void finishLoadedObjecthkpDefaultWorldMemoryWatchDog(void *, int);
// void cleanupLoadedObjecthkpDefaultWorldMemoryWatchDog(void *);
// void const * getVtablehkpDefaultWorldMemoryWatchDog(void);
// public: static void * hkWorldMemoryAvailableWatchDog::operator new(unsigned int, void *);
// public: hkpDefaultWorldMemoryWatchDog::hkpDefaultWorldMemoryWatchDog(class hkFinishLoadedObjectFlag);
// public: hkWorldMemoryAvailableWatchDog::hkWorldMemoryAvailableWatchDog(class hkFinishLoadedObjectFlag);
// merged_840123F8;
// public: virtual hkpDefaultWorldMemoryWatchDog::~hkpDefaultWorldMemoryWatchDog(void);

//public: static class hkClass const & hkpDefaultWorldMemoryWatchDog::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpDefaultWorldMemoryWatchDog@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpDefaultWorldMemoryWatchDog(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpDefaultWorldMemoryWatchDog@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpDefaultWorldMemoryWatchDog(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpDefaultWorldMemoryWatchDog@@YAXPAX@Z");
//};

//void const * getVtablehkpDefaultWorldMemoryWatchDog(void)
//{
//    mangled_ppc("?getVtablehkpDefaultWorldMemoryWatchDog@@YAPBXXZ");
//};

//public: static void * hkWorldMemoryAvailableWatchDog::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkWorldMemoryAvailableWatchDog@@SAPAXIPAX@Z");
//};

//public: hkpDefaultWorldMemoryWatchDog::hkpDefaultWorldMemoryWatchDog(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpDefaultWorldMemoryWatchDog@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkWorldMemoryAvailableWatchDog::hkWorldMemoryAvailableWatchDog(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkWorldMemoryAvailableWatchDog@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_840123F8
//{
//    mangled_ppc("merged_840123F8");
//};

//public: virtual hkpDefaultWorldMemoryWatchDog::~hkpDefaultWorldMemoryWatchDog(void)
//{
//    mangled_ppc("??1hkpDefaultWorldMemoryWatchDog@@UAA@XZ");
//};

