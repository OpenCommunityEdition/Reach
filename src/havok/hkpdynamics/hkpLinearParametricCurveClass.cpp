#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpdynamics\hkpLinearParametricCurveClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpLinearParametricCurveClass_Members[] =
{
    { "smoothingFactor", 0, 0, 11, 0, 0, 0, offsetof(hkpLinearParametricCurve, m_smoothingFactor), 0 },
    { "closedLoop", 0, 0, 1, 0, 0, 0, offsetof(hkpLinearParametricCurve, m_closedLoop), 0 },
    { "dirNotParallelToTangentAlongWholePath", 0, 0, 12, 0, 0, 0, offsetof(hkpLinearParametricCurve, m_dirNotParallelToTangentAlongWholePath), 0 },
    { "points", 0, 0, 22, 12, 0, 0, offsetof(hkpLinearParametricCurve, m_points), 0 },
    { "distance", 0, 0, 22, 11, 0, 0, offsetof(hkpLinearParametricCurve, m_distance), 0 }
};

hkClass const hkpLinearParametricCurveClass(
    "hkpLinearParametricCurve", &hkpParametricCurveClass, sizeof(hkpLinearParametricCurve), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpLinearParametricCurveClass_Members), 5,
    0, 0, 0, 0);

hkClass const & hkpLinearParametricCurve::staticClass()
{
    return hkpLinearParametricCurveClass;
}

void finishLoadedObjecthkpLinearParametricCurve(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpLinearParametricCurve(flag);
}

void cleanupLoadedObjecthkpLinearParametricCurve(void * object)
{
    static_cast<hkpLinearParametricCurve *>(object)->~hkpLinearParametricCurve();
}

void const * getVtablehkpLinearParametricCurve()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpLinearParametricCurve)];
    } storage;
    new (storage.bytes) hkpLinearParametricCurve(flag);
    return storage.vtable;
}

hkTypeInfo const hkpLinearParametricCurveTypeInfo("hkpLinearParametricCurve", finishLoadedObjecthkpLinearParametricCurve, cleanupLoadedObjecthkpLinearParametricCurve, getVtablehkpLinearParametricCurve());


/* ---------- private code */

/* ---------- reverse engineering */

// const hkpLinearParametricCurve::`RTTI Complete Object Locator'; // "??_R4hkpLinearParametricCurve@@6B@"
// hkpLinearParametricCurve::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpLinearParametricCurve@@8"
// hkpLinearParametricCurve::`RTTI Base Class Array'; // "??_R2hkpLinearParametricCurve@@8"
// hkpLinearParametricCurve::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpLinearParametricCurve@@8"
// hkpParametricCurve::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpParametricCurve@@8"
// hkpParametricCurve::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpParametricCurve@@8"
// hkpParametricCurve::`RTTI Base Class Array'; // "??_R2hkpParametricCurve@@8"
// const hkpParametricCurve::`RTTI Complete Object Locator'; // "??_R4hkpParametricCurve@@6B@"
// class hkpLinearParametricCurve::`RTTI Type Descriptor'; // "??_R0?AVhkpLinearParametricCurve@@@8"
// class hkpParametricCurve::`RTTI Type Descriptor'; // "??_R0?AVhkpParametricCurve@@@8"
// class hkClass const hkpLinearParametricCurveClass; // "?hkpLinearParametricCurveClass@@3VhkClass@@B"
// class hkTypeInfo const hkpLinearParametricCurveTypeInfo; // "?hkpLinearParametricCurveTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpLinearParametricCurve::staticClass(void);
// void finishLoadedObjecthkpLinearParametricCurve(void *, int);
// void cleanupLoadedObjecthkpLinearParametricCurve(void *);
// void const * getVtablehkpLinearParametricCurve(void);
// public: static void * hkpParametricCurve::operator new(unsigned int, void *);
// public: hkpLinearParametricCurve::hkpLinearParametricCurve(class hkFinishLoadedObjectFlag);
// public: hkpParametricCurve::hkpParametricCurve(class hkFinishLoadedObjectFlag);
// merged_84011DF0;
// public: static void hkpParametricCurve::operator delete(void *);
// public: virtual hkpParametricCurve::~hkpParametricCurve(void);
// merged_84011EB8;
// public: virtual hkpLinearParametricCurve::~hkpLinearParametricCurve(void);

//public: static class hkClass const & hkpLinearParametricCurve::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpLinearParametricCurve@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpLinearParametricCurve(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpLinearParametricCurve@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpLinearParametricCurve(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpLinearParametricCurve@@YAXPAX@Z");
//};

//void const * getVtablehkpLinearParametricCurve(void)
//{
//    mangled_ppc("?getVtablehkpLinearParametricCurve@@YAPBXXZ");
//};

//public: static void * hkpParametricCurve::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpParametricCurve@@SAPAXIPAX@Z");
//};

//public: hkpLinearParametricCurve::hkpLinearParametricCurve(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpLinearParametricCurve@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpParametricCurve::hkpParametricCurve(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpParametricCurve@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84011DF0
//{
//    mangled_ppc("merged_84011DF0");
//};

//public: static void hkpParametricCurve::operator delete(void *)
//{
//    mangled_ppc("??3hkpParametricCurve@@SAXPAX@Z");
//};

//public: virtual hkpParametricCurve::~hkpParametricCurve(void)
//{
//    mangled_ppc("??1hkpParametricCurve@@UAA@XZ");
//};

//merged_84011EB8
//{
//    mangled_ppc("merged_84011EB8");
//};

//public: virtual hkpLinearParametricCurve::~hkpLinearParametricCurve(void)
//{
//    mangled_ppc("??1hkpLinearParametricCurve@@UAA@XZ");
//};

