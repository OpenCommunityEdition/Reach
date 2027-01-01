/* ---------- headers */

#include "havok\hkpdynamics\hkpRigidBodyClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkClass const hkpRigidBodyClass(
    "hkpRigidBody", &hkpEntityClass, sizeof(hkpRigidBody), 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0);

hkClass const & hkpRigidBody::staticClass()
{
    return hkpRigidBodyClass;
}

void finishLoadedObjecthkpRigidBody(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpRigidBody(flag);
}

void cleanupLoadedObjecthkpRigidBody(void * object)
{
    static_cast<hkpRigidBody *>(object)->~hkpRigidBody();
}

void const * getVtablehkpRigidBody()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpRigidBody)];
    } storage;
    new (storage.bytes) hkpRigidBody(flag);
    return storage.vtable;
}

hkTypeInfo const hkpRigidBodyTypeInfo(
    "hkpRigidBody", finishLoadedObjecthkpRigidBody,
    cleanupLoadedObjecthkpRigidBody, getVtablehkpRigidBody());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpRigidBody::`RTTI Complete Object Locator'; // "??_R4hkpRigidBody@@6B@"
// hkpRigidBody::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpRigidBody@@8"
// hkpRigidBody::`RTTI Base Class Array'; // "??_R2hkpRigidBody@@8"
// hkpRigidBody::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpRigidBody@@8"
// hkpEntity::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpEntity@@8"
// hkpEntity::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpEntity@@8"
// hkpEntity::`RTTI Base Class Array'; // "??_R2hkpEntity@@8"
// class hkpRigidBody::`RTTI Type Descriptor'; // "??_R0?AVhkpRigidBody@@@8"
// class hkpEntity::`RTTI Type Descriptor'; // "??_R0?AVhkpEntity@@@8"
// class hkClass const hkpRigidBodyClass; // "?hkpRigidBodyClass@@3VhkClass@@B"
// class hkTypeInfo const hkpRigidBodyTypeInfo; // "?hkpRigidBodyTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpRigidBody::staticClass(void);
// void finishLoadedObjecthkpRigidBody(void *, int);
// void cleanupLoadedObjecthkpRigidBody(void *);
// void const * getVtablehkpRigidBody(void);
// public: hkpRigidBody::hkpRigidBody(class hkFinishLoadedObjectFlag);
// merged_840111C0;
// public: static void hkpEntity::operator delete(void *);

//public: static class hkClass const & hkpRigidBody::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpRigidBody@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpRigidBody(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpRigidBody@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpRigidBody(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpRigidBody@@YAXPAX@Z");
//};

//void const * getVtablehkpRigidBody(void)
//{
//    mangled_ppc("?getVtablehkpRigidBody@@YAPBXXZ");
//};

//public: hkpRigidBody::hkpRigidBody(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpRigidBody@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_840111C0
//{
//    mangled_ppc("merged_840111C0");
//};

//public: static void hkpEntity::operator delete(void *)
//{
//    mangled_ppc("??3hkpEntity@@SAXPAX@Z");
//};

