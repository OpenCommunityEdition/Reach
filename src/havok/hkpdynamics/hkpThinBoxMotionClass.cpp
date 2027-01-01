/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpdynamics\hkpThinBoxMotionClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const hkpThinBoxMotionClass(
    "hkpThinBoxMotion", &hkpBoxMotionClass, sizeof(hkpThinBoxMotion), 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0);

hkClass const & hkpThinBoxMotion::staticClass()
{
    return hkpThinBoxMotionClass;
}

void finishLoadedObjecthkpThinBoxMotion(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpThinBoxMotion(flag);
}

void cleanupLoadedObjecthkpThinBoxMotion(void * object)
{
    static_cast<hkpThinBoxMotion *>(object)->~hkpThinBoxMotion();
}

void const * getVtablehkpThinBoxMotion()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpThinBoxMotion)];
    } storage;
    new (storage.bytes) hkpThinBoxMotion(flag);
    return storage.vtable;
}

hkTypeInfo const hkpThinBoxMotionTypeInfo(
    "hkpThinBoxMotion", finishLoadedObjecthkpThinBoxMotion,
    cleanupLoadedObjecthkpThinBoxMotion, getVtablehkpThinBoxMotion());


#include "havok/hkbase/hkMemoryRouter.h"

hkpBoxMotion::hkpBoxMotion(hkFinishLoadedObjectFlag flag) : hkpMotion(flag)
{
}

void hkpMotion::operator delete(void * object)
{
    hkpMotion * motion = static_cast<hkpMotion *>(object);
    hkMemoryRouter::getInstance().heap().blockFree(object, motion->m_memSizeAndFlags);
}

void * hkpMotion::operator new(unsigned int, void * storage)
{
    return storage;
}

hkpMotion::hkpMotion(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag)
{
    if (flag.m_finishing)
    {
        m_gravityFactor = 1.0f;
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpThinBoxMotion::`RTTI Complete Object Locator'; // "??_R4hkpThinBoxMotion@@6B@"
// hkpThinBoxMotion::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpThinBoxMotion@@8"
// hkpThinBoxMotion::`RTTI Base Class Array'; // "??_R2hkpThinBoxMotion@@8"
// hkpThinBoxMotion::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpThinBoxMotion@@8"
// hkpBoxMotion::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpBoxMotion@@8"
// hkpBoxMotion::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpBoxMotion@@8"
// hkpBoxMotion::`RTTI Base Class Array'; // "??_R2hkpBoxMotion@@8"
// hkpMotion::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMotion@@8"
// hkpMotion::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMotion@@8"
// hkpMotion::`RTTI Base Class Array'; // "??_R2hkpMotion@@8"
// const hkpBoxMotion::`RTTI Complete Object Locator'; // "??_R4hkpBoxMotion@@6B@"
// const hkpMotion::`RTTI Complete Object Locator'; // "??_R4hkpMotion@@6B@"
// class hkpThinBoxMotion::`RTTI Type Descriptor'; // "??_R0?AVhkpThinBoxMotion@@@8"
// class hkpBoxMotion::`RTTI Type Descriptor'; // "??_R0?AVhkpBoxMotion@@@8"
// class hkpMotion::`RTTI Type Descriptor'; // "??_R0?AVhkpMotion@@@8"
// class hkClass const hkpThinBoxMotionClass; // "?hkpThinBoxMotionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpThinBoxMotionTypeInfo; // "?hkpThinBoxMotionTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpThinBoxMotion::staticClass(void);
// void finishLoadedObjecthkpThinBoxMotion(void *, int);
// void cleanupLoadedObjecthkpThinBoxMotion(void *);
// void const * getVtablehkpThinBoxMotion(void);
// public: hkpThinBoxMotion::hkpThinBoxMotion(class hkFinishLoadedObjectFlag);
// public: hkpBoxMotion::hkpBoxMotion(class hkFinishLoadedObjectFlag);
// merged_84010840;
// public: virtual hkpBoxMotion::~hkpBoxMotion(void);
// merged_840108B0;
// public: virtual hkpThinBoxMotion::~hkpThinBoxMotion(void);
// public: static void hkpMotion::operator delete(void *);
// public: static void * hkpMotion::operator new(unsigned int, void *);
// public: hkpMotion::hkpMotion(class hkFinishLoadedObjectFlag);
// merged_84010A18;
// public: virtual hkpMotion::~hkpMotion(void);
// public: hkEnum<enum hkpMotion::MotionType, unsigned char>::hkEnum<enum hkpMotion::MotionType, unsigned char>(void);

//public: static class hkClass const & hkpThinBoxMotion::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpThinBoxMotion@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpThinBoxMotion(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpThinBoxMotion@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpThinBoxMotion(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpThinBoxMotion@@YAXPAX@Z");
//};

//void const * getVtablehkpThinBoxMotion(void)
//{
//    mangled_ppc("?getVtablehkpThinBoxMotion@@YAPBXXZ");
//};

//public: hkpThinBoxMotion::hkpThinBoxMotion(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpThinBoxMotion@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpBoxMotion::hkpBoxMotion(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpBoxMotion@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84010840
//{
//    mangled_ppc("merged_84010840");
//};

//public: virtual hkpBoxMotion::~hkpBoxMotion(void)
//{
//    mangled_ppc("??1hkpBoxMotion@@UAA@XZ");
//};

//merged_840108B0
//{
//    mangled_ppc("merged_840108B0");
//};

//public: virtual hkpThinBoxMotion::~hkpThinBoxMotion(void)
//{
//    mangled_ppc("??1hkpThinBoxMotion@@UAA@XZ");
//};

//public: static void hkpMotion::operator delete(void *)
//{
//    mangled_ppc("??3hkpMotion@@SAXPAX@Z");
//};

//public: static void * hkpMotion::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpMotion@@SAPAXIPAX@Z");
//};

//public: hkpMotion::hkpMotion(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpMotion@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84010A18
//{
//    mangled_ppc("merged_84010A18");
//};

//public: virtual hkpMotion::~hkpMotion(void)
//{
//    mangled_ppc("??1hkpMotion@@UAA@XZ");
//};

//public: hkEnum<enum hkpMotion::MotionType, unsigned char>::hkEnum<enum hkpMotion::MotionType, unsigned char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4MotionType@hkpMotion@@E@@QAA@XZ");
//};

