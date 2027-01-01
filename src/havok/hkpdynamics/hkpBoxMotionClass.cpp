/* ---------- headers */

#include "havok\hkpdynamics\hkpBoxMotionClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const hkpBoxMotionClass(
    "hkpBoxMotion", &hkpMotionClass, sizeof(hkpBoxMotion), 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0);

hkClass const & hkpBoxMotion::staticClass()
{
    return hkpBoxMotionClass;
}

void finishLoadedObjecthkpBoxMotion(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBoxMotion(flag);
}

void cleanupLoadedObjecthkpBoxMotion(void * object)
{
    static_cast<hkpBoxMotion *>(object)->~hkpBoxMotion();
}

void const * getVtablehkpBoxMotion()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpBoxMotion)];
    } storage;
    new (storage.bytes) hkpBoxMotion(flag);
    return storage.vtable;
}

hkTypeInfo const hkpBoxMotionTypeInfo(
    "hkpBoxMotion", finishLoadedObjecthkpBoxMotion,
    cleanupLoadedObjecthkpBoxMotion, getVtablehkpBoxMotion());

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpBoxMotionClass; // "?hkpBoxMotionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpBoxMotionTypeInfo; // "?hkpBoxMotionTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpBoxMotion::staticClass(void);
// void finishLoadedObjecthkpBoxMotion(void *, int);
// void cleanupLoadedObjecthkpBoxMotion(void *);
// void const * getVtablehkpBoxMotion(void);

//public: static class hkClass const & hkpBoxMotion::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpBoxMotion@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpBoxMotion(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpBoxMotion@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpBoxMotion(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpBoxMotion@@YAXPAX@Z");
//};

//void const * getVtablehkpBoxMotion(void)
//{
//    mangled_ppc("?getVtablehkpBoxMotion@@YAPBXXZ");
//};

