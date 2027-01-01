#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkSceneData\hkxSparselyAnimatedStringClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkxSparselyAnimatedStringClass_Members[] =
{
    { "strings", 0, 0, 22, 33, 0, 0, offsetof(hkxSparselyAnimatedString, m_strings), 0 },
    { "times", 0, 0, 22, 11, 0, 0, offsetof(hkxSparselyAnimatedString, m_times), 0 }
};

hkClass const hkxSparselyAnimatedStringClass(
    "hkxSparselyAnimatedString", &hkReferencedObjectClass, sizeof(hkxSparselyAnimatedString), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkxSparselyAnimatedStringClass_Members), 2,
    0, 0, 0, 2);

hkClass const & hkxSparselyAnimatedString::staticClass()
{
    return hkxSparselyAnimatedStringClass;
}

void finishLoadedObjecthkxSparselyAnimatedString(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkxSparselyAnimatedString(flag);
}

void cleanupLoadedObjecthkxSparselyAnimatedString(void * object)
{
    static_cast<hkxSparselyAnimatedString *>(object)->~hkxSparselyAnimatedString();
}

void const * getVtablehkxSparselyAnimatedString()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkxSparselyAnimatedString)];
    } storage;
    new (storage.bytes) hkxSparselyAnimatedString(flag);
    return storage.vtable;
}

hkTypeInfo const hkxSparselyAnimatedStringTypeInfo("hkxSparselyAnimatedString", finishLoadedObjecthkxSparselyAnimatedString, cleanupLoadedObjecthkxSparselyAnimatedString, getVtablehkxSparselyAnimatedString());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxSparselyAnimatedString::`RTTI Complete Object Locator'; // "??_R4hkxSparselyAnimatedString@@6B@"
// hkxSparselyAnimatedString::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxSparselyAnimatedString@@8"
// hkxSparselyAnimatedString::`RTTI Base Class Array'; // "??_R2hkxSparselyAnimatedString@@8"
// hkxSparselyAnimatedString::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxSparselyAnimatedString@@8"
// class hkxSparselyAnimatedString::`RTTI Type Descriptor'; // "??_R0?AVhkxSparselyAnimatedString@@@8"
// class hkClass const hkxSparselyAnimatedStringClass; // "?hkxSparselyAnimatedStringClass@@3VhkClass@@B"
// class hkTypeInfo const hkxSparselyAnimatedStringTypeInfo; // "?hkxSparselyAnimatedStringTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkxSparselyAnimatedString::staticClass(void);
// void finishLoadedObjecthkxSparselyAnimatedString(void *, int);
// void cleanupLoadedObjecthkxSparselyAnimatedString(void *);
// void const * getVtablehkxSparselyAnimatedString(void);
// public: static void * hkxSparselyAnimatedString::operator new(unsigned int, void *);
// public: hkxSparselyAnimatedString::hkxSparselyAnimatedString(class hkFinishLoadedObjectFlag);
// merged_84847BC8;
// public: static void hkxSparselyAnimatedString::operator delete(void *);
// public: virtual hkxSparselyAnimatedString::~hkxSparselyAnimatedString(void);

//public: static class hkClass const & hkxSparselyAnimatedString::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkxSparselyAnimatedString@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkxSparselyAnimatedString(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkxSparselyAnimatedString@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkxSparselyAnimatedString(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkxSparselyAnimatedString@@YAXPAX@Z");
//};

//void const * getVtablehkxSparselyAnimatedString(void)
//{
//    mangled_ppc("?getVtablehkxSparselyAnimatedString@@YAPBXXZ");
//};

//public: static void * hkxSparselyAnimatedString::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkxSparselyAnimatedString@@SAPAXIPAX@Z");
//};

//public: hkxSparselyAnimatedString::hkxSparselyAnimatedString(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxSparselyAnimatedString@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84847BC8
//{
//    mangled_ppc("merged_84847BC8");
//};

//public: static void hkxSparselyAnimatedString::operator delete(void *)
//{
//    mangled_ppc("??3hkxSparselyAnimatedString@@SAXPAX@Z");
//};

//public: virtual hkxSparselyAnimatedString::~hkxSparselyAnimatedString(void)
//{
//    mangled_ppc("??1hkxSparselyAnimatedString@@UAA@XZ");
//};

