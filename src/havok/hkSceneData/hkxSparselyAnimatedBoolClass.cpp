#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkSceneData\hkxSparselyAnimatedBoolClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkxSparselyAnimatedBoolClass_Members[] =
{
    { "bools", 0, 0, 22, 1, 0, 0, offsetof(hkxSparselyAnimatedBool, m_bools), 0 },
    { "times", 0, 0, 22, 11, 0, 0, offsetof(hkxSparselyAnimatedBool, m_times), 0 }
};

hkClass const hkxSparselyAnimatedBoolClass(
    "hkxSparselyAnimatedBool", &hkReferencedObjectClass, sizeof(hkxSparselyAnimatedBool), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxSparselyAnimatedBoolClass_Members), 2,
    0, 0, 0, 1);

hkClass const & hkxSparselyAnimatedBool::staticClass()
{
    return hkxSparselyAnimatedBoolClass;
}

void finishLoadedObjecthkxSparselyAnimatedBool(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxSparselyAnimatedBool(flag);
}

void cleanupLoadedObjecthkxSparselyAnimatedBool(void * object)
{
    static_cast<hkxSparselyAnimatedBool *>(object)->~hkxSparselyAnimatedBool();
}

void const * getVtablehkxSparselyAnimatedBool()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxSparselyAnimatedBool)];
    } storage;
    new (storage.bytes) hkxSparselyAnimatedBool(flag);
    return storage.vtable;
}

hkTypeInfo const hkxSparselyAnimatedBoolTypeInfo("hkxSparselyAnimatedBool", finishLoadedObjecthkxSparselyAnimatedBool, cleanupLoadedObjecthkxSparselyAnimatedBool, getVtablehkxSparselyAnimatedBool());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxSparselyAnimatedBool::`RTTI Complete Object Locator'; // "??_R4hkxSparselyAnimatedBool@@6B@"
// hkxSparselyAnimatedBool::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxSparselyAnimatedBool@@8"
// hkxSparselyAnimatedBool::`RTTI Base Class Array'; // "??_R2hkxSparselyAnimatedBool@@8"
// hkxSparselyAnimatedBool::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxSparselyAnimatedBool@@8"
// class hkxSparselyAnimatedBool::`RTTI Type Descriptor'; // "??_R0?AVhkxSparselyAnimatedBool@@@8"
// class hkClass const hkxSparselyAnimatedBoolClass; // "?hkxSparselyAnimatedBoolClass@@3VhkClass@@B"
// class hkTypeInfo const hkxSparselyAnimatedBoolTypeInfo; // "?hkxSparselyAnimatedBoolTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkxSparselyAnimatedBool::staticClass(void);
// void finishLoadedObjecthkxSparselyAnimatedBool(void *, int);
// void cleanupLoadedObjecthkxSparselyAnimatedBool(void *);
// void const * getVtablehkxSparselyAnimatedBool(void);
// public: static void * hkxSparselyAnimatedBool::operator new(unsigned int, void *);
// public: hkxSparselyAnimatedBool::hkxSparselyAnimatedBool(class hkFinishLoadedObjectFlag);
// merged_84847F70;
// public: static void hkxSparselyAnimatedBool::operator delete(void *);
// public: virtual hkxSparselyAnimatedBool::~hkxSparselyAnimatedBool(void);

//public: static class hkClass const & hkxSparselyAnimatedBool::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkxSparselyAnimatedBool@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkxSparselyAnimatedBool(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkxSparselyAnimatedBool@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkxSparselyAnimatedBool(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkxSparselyAnimatedBool@@YAXPAX@Z");
//};

//void const * getVtablehkxSparselyAnimatedBool(void)
//{
//    mangled_ppc("?getVtablehkxSparselyAnimatedBool@@YAPBXXZ");
//};

//public: static void * hkxSparselyAnimatedBool::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkxSparselyAnimatedBool@@SAPAXIPAX@Z");
//};

//public: hkxSparselyAnimatedBool::hkxSparselyAnimatedBool(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxSparselyAnimatedBool@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84847F70
//{
//    mangled_ppc("merged_84847F70");
//};

//public: static void hkxSparselyAnimatedBool::operator delete(void *)
//{
//    mangled_ppc("??3hkxSparselyAnimatedBool@@SAXPAX@Z");
//};

//public: virtual hkxSparselyAnimatedBool::~hkxSparselyAnimatedBool(void)
//{
//    mangled_ppc("??1hkxSparselyAnimatedBool@@UAA@XZ");
//};

