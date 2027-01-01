/* ---------- headers */

#include "havok\hkpcollide\hkpDefaultConvexListFilterClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

hkClass const hkpDefaultConvexListFilterClass(
    "hkpDefaultConvexListFilter", &hkpConvexListFilterClass, sizeof(hkpDefaultConvexListFilter), 0, 0, 0, 0,
    0, 0,
    0, 0, 0, 0);

hkClass const & hkpDefaultConvexListFilter::staticClass()
{
    return hkpDefaultConvexListFilterClass;
}

void finishLoadedObjecthkpDefaultConvexListFilter(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpDefaultConvexListFilter(flag);
}

void cleanupLoadedObjecthkpDefaultConvexListFilter(void * object)
{
    static_cast<hkpDefaultConvexListFilter *>(object)->~hkpDefaultConvexListFilter();
}

void const * getVtablehkpDefaultConvexListFilter()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpDefaultConvexListFilter)];
    } storage;
    new (storage.bytes) hkpDefaultConvexListFilter(flag);
    return storage.vtable;
}

hkTypeInfo const hkpDefaultConvexListFilterTypeInfo("hkpDefaultConvexListFilter", finishLoadedObjecthkpDefaultConvexListFilter, cleanupLoadedObjecthkpDefaultConvexListFilter, getVtablehkpDefaultConvexListFilter());

/* ---------- reverse engineering */

// const hkpDefaultConvexListFilter::`RTTI Complete Object Locator'; // "??_R4hkpDefaultConvexListFilter@@6B@"
// hkpDefaultConvexListFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpDefaultConvexListFilter@@8"
// hkpDefaultConvexListFilter::`RTTI Base Class Array'; // "??_R2hkpDefaultConvexListFilter@@8"
// hkpDefaultConvexListFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpDefaultConvexListFilter@@8"
// hkpConvexListFilter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConvexListFilter@@8"
// hkpConvexListFilter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConvexListFilter@@8"
// hkpConvexListFilter::`RTTI Base Class Array'; // "??_R2hkpConvexListFilter@@8"
// const hkpConvexListFilter::`RTTI Complete Object Locator'; // "??_R4hkpConvexListFilter@@6B@"
// class hkpDefaultConvexListFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpDefaultConvexListFilter@@@8"
// class hkpConvexListFilter::`RTTI Type Descriptor'; // "??_R0?AVhkpConvexListFilter@@@8"
// class hkClass const hkpDefaultConvexListFilterClass; // "?hkpDefaultConvexListFilterClass@@3VhkClass@@B"
// class hkTypeInfo const hkpDefaultConvexListFilterTypeInfo; // "?hkpDefaultConvexListFilterTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpDefaultConvexListFilter::staticClass(void);
// void finishLoadedObjecthkpDefaultConvexListFilter(void *, int);
// void cleanupLoadedObjecthkpDefaultConvexListFilter(void *);
// void const * getVtablehkpDefaultConvexListFilter(void);
// public: static void * hkpConvexListFilter::operator new(unsigned int, void *);
// public: hkpDefaultConvexListFilter::hkpDefaultConvexListFilter(class hkFinishLoadedObjectFlag);
// public: hkpConvexListFilter::hkpConvexListFilter(class hkFinishLoadedObjectFlag);
// merged_83F77CD0;
// public: static void hkpConvexListFilter::operator delete(void *);
// public: virtual hkpConvexListFilter::~hkpConvexListFilter(void);
// merged_83F77D98;
// public: virtual hkpDefaultConvexListFilter::~hkpDefaultConvexListFilter(void);

//public: static class hkClass const & hkpDefaultConvexListFilter::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpDefaultConvexListFilter@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpDefaultConvexListFilter(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpDefaultConvexListFilter@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpDefaultConvexListFilter(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpDefaultConvexListFilter@@YAXPAX@Z");
//};

//void const * getVtablehkpDefaultConvexListFilter(void)
//{
//    mangled_ppc("?getVtablehkpDefaultConvexListFilter@@YAPBXXZ");
//};

//public: static void * hkpConvexListFilter::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpConvexListFilter@@SAPAXIPAX@Z");
//};

//public: hkpDefaultConvexListFilter::hkpDefaultConvexListFilter(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpDefaultConvexListFilter@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpConvexListFilter::hkpConvexListFilter(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpConvexListFilter@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83F77CD0
//{
//    mangled_ppc("merged_83F77CD0");
//};

//public: static void hkpConvexListFilter::operator delete(void *)
//{
//    mangled_ppc("??3hkpConvexListFilter@@SAXPAX@Z");
//};

//public: virtual hkpConvexListFilter::~hkpConvexListFilter(void)
//{
//    mangled_ppc("??1hkpConvexListFilter@@UAA@XZ");
//};

//merged_83F77D98
//{
//    mangled_ppc("merged_83F77D98");
//};

//public: virtual hkpDefaultConvexListFilter::~hkpDefaultConvexListFilter(void)
//{
//    mangled_ppc("??1hkpDefaultConvexListFilter@@UAA@XZ");
//};

