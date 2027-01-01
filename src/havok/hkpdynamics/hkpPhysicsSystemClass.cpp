/* ---------- headers */

#include "havok\hkpdynamics\hkpPhysicsSystemClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkInternalClassMember const hkpPhysicsSystem::Members[] =
{
    { "rigidBodies", &hkpRigidBodyClass, 0, 22, 20, 0, 0, offsetof(hkpPhysicsSystem, m_rigidBodies), 0 },
    { "constraints", &hkpConstraintInstanceClass, 0, 22, 20, 0, 0, offsetof(hkpPhysicsSystem, m_constraints), 0 },
    { "actions", &hkpActionClass, 0, 22, 20, 0, 0, offsetof(hkpPhysicsSystem, m_actions), 0 },
    { "phantoms", &hkpPhantomClass, 0, 22, 20, 0, 0, offsetof(hkpPhysicsSystem, m_phantoms), 0 },
    { "name", 0, 0, 33, 0, 0, 0, offsetof(hkpPhysicsSystem, m_name), 0 },
    { "userData", 0, 0, 30, 0, 0, 0, offsetof(hkpPhysicsSystem, m_userData), 0 },
    { "active", 0, 0, 1, 0, 0, 0, offsetof(hkpPhysicsSystem, m_active), 0 },
};

static hkpPhysicsSystemDefaultStruct const hkpPhysicsSystemDefaults =
{
    { -1, -1, -1, -1, -1, -1, offsetof(hkpPhysicsSystemDefaultStruct, active) },
    true
};

hkClass const hkpPhysicsSystemClass(
    "hkpPhysicsSystem", &hkReferencedObjectClass, sizeof(hkpPhysicsSystem), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPhysicsSystem::Members), 7,
    &hkpPhysicsSystemDefaults, 0, 0, 0);

hkClass const & hkpPhysicsSystem::staticClass()
{
    return hkpPhysicsSystemClass;
}

void finishLoadedObjecthkpPhysicsSystem(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPhysicsSystem(flag);
}

void cleanupLoadedObjecthkpPhysicsSystem(void * object)
{
    static_cast<hkpPhysicsSystem *>(object)->~hkpPhysicsSystem();
}

void const * getVtablehkpPhysicsSystem()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpPhysicsSystem)];
    } storage;
    new (storage.bytes) hkpPhysicsSystem(flag);
    return storage.vtable;
}

hkTypeInfo const hkpPhysicsSystemTypeInfo(
    "hkpPhysicsSystem", finishLoadedObjecthkpPhysicsSystem,
    cleanupLoadedObjecthkpPhysicsSystem, getVtablehkpPhysicsSystem());

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpPhysicsSystem::Members; // "?Members@hkpPhysicsSystem@@2QBUhkInternalClassMember@@B"
// class hkClass const hkpPhysicsSystemClass; // "?hkpPhysicsSystemClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPhysicsSystemTypeInfo; // "?hkpPhysicsSystemTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpPhysicsSystem::staticClass(void);
// void finishLoadedObjecthkpPhysicsSystem(void *, int);
// void cleanupLoadedObjecthkpPhysicsSystem(void *);
// void const * getVtablehkpPhysicsSystem(void);
// public: static void * hkpPhysicsSystem::operator new(unsigned int, void *);

//public: static class hkClass const & hkpPhysicsSystem::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPhysicsSystem@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpPhysicsSystem(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpPhysicsSystem@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpPhysicsSystem(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPhysicsSystem@@YAXPAX@Z");
//};

//void const * getVtablehkpPhysicsSystem(void)
//{
//    mangled_ppc("?getVtablehkpPhysicsSystem@@YAPBXXZ");
//};

//public: static void * hkpPhysicsSystem::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpPhysicsSystem@@SAPAXIPAX@Z");
//};

