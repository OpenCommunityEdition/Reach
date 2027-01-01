/* ---------- headers */

#include "havok\hkpVehicle\hkpRejectChassisListenerClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpRejectChassisListenerClass_Members[] =
{
    { "chassis", 0, 0, 20, 0, 0, 1024, offsetof(hkpRejectChassisListener, m_chassis), 0 }
};

hkClass const hkpRejectChassisListenerClass(
    "hkpRejectChassisListener", &hkReferencedObjectClass, sizeof(hkpRejectChassisListener), 0, 1, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpRejectChassisListenerClass_Members), 1,
    0, 0, 0, 1);

hkClass const & hkpRejectChassisListener::staticClass()
{
    return hkpRejectChassisListenerClass;
}

void finishLoadedObjecthkpRejectChassisListener(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpRejectChassisListener(flag);
}

void cleanupLoadedObjecthkpRejectChassisListener(void * object)
{
    static_cast<hkpRejectChassisListener *>(object)->~hkpRejectChassisListener();
}

void const * getVtablehkpRejectChassisListener()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpRejectChassisListener)];
    } storage;
    new (storage.bytes) hkpRejectChassisListener(flag);
    return storage.vtable;
}

hkTypeInfo const hkpRejectChassisListenerTypeInfo("hkpRejectChassisListener", finishLoadedObjecthkpRejectChassisListener, cleanupLoadedObjecthkpRejectChassisListener, getVtablehkpRejectChassisListener());

/* ---------- reverse engineering */

// class hkClass const hkpRejectChassisListenerClass; // "?hkpRejectChassisListenerClass@@3VhkClass@@B"
// class hkTypeInfo const hkpRejectChassisListenerTypeInfo; // "?hkpRejectChassisListenerTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpRejectChassisListener::staticClass(void);
// void finishLoadedObjecthkpRejectChassisListener(void *, int);
// void cleanupLoadedObjecthkpRejectChassisListener(void *);
// void const * getVtablehkpRejectChassisListener(void);
// public: static void * hkpRejectChassisListener::operator new(unsigned int, void *);

//public: static class hkClass const & hkpRejectChassisListener::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpRejectChassisListener@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpRejectChassisListener(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpRejectChassisListener@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpRejectChassisListener(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpRejectChassisListener@@YAXPAX@Z");
//};

//void const * getVtablehkpRejectChassisListener(void)
//{
//    mangled_ppc("?getVtablehkpRejectChassisListener@@YAPBXXZ");
//};

//public: static void * hkpRejectChassisListener::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpRejectChassisListener@@SAPAXIPAX@Z");
//};

